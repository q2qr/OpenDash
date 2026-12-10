#include "LevelEditorLayer.h"
#include "AppDelegate.h"
#include "GameManager.h"
#include "EditorUI.h"
#include "DrawGridLayer.h"
#include "UndoObject.h"
#include "GameObjectCopy.h"
#include "ObjectToolbox.h"
#include "LevelTools.h"
#include "GameToolbox.h"
#include "PlayerObject.h"
#include "StartPosObject.h"
#include "OBB2D.h"
#include "GJGroundLayer.h"
#include "TeleportPortalObject.h"
#include "EffectGameObject.h"
#include "AnimatedGameObject.h"
#include "GJSpecialColorSelect.h"
#include "GJEffectManager.h"
#include "ColorAction.h"
#include "ColorActionSprite.h"
#include "GJSpriteColor.h"
#include "CCMoveCNode.h"
#include "GroupCommandObject.h"
#include "PulseEffectAction.h"

#include "GameSoundManager.h"
#include "FMODAudioEngine.h"
#include "support/zip_support/ZipUtils.h"
USING_NS_CC;

// 0x2b1440 (static helper without a symbol; splits str on delim, skips the empty token at the very end)
static std::vector<std::string> splitToVector(std::string const& str, char const* delim)
{
	std::vector<std::string> result;
	size_t start = 0;
	size_t end = str.find(delim, 0);
	size_t len = str.length();
	while (true) {
		std::string token = str.substr(start, end - start);
		if (token.length() != 0 || start != len)
			result.push_back(token);
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find(delim, start);
	}
	return result;
}

// 0x294db0 (global `xComp2(void const*, void const*)` in the binary; qsort comparator of m_spawnObjects:
// spawn x position, then effect order)
static int xComp2(void const* a, void const* b)
{
	EffectGameObject* objA = *(EffectGameObject**)a;
	EffectGameObject* objB = *(EffectGameObject**)b;
	int posA = (int)objA->getSpawnXPos();
	int posB = (int)objB->getSpawnXPos();
	if (posA == posB) {
		posA += objA->getEffectOrder();
		posB += objB->getEffectOrder();
	}
	return posA - posB;
}

// 0x294e30 (global `xCompReal(void const*, void const*)` in the binary; qsort comparator on the x position)
static int xCompReal(void const* a, void const* b)
{
	GameObject* objA = *(GameObject**)a;
	GameObject* objB = *(GameObject**)b;
	return (int)objA->getPosition().x - (int)objB->getPosition().x;
}

// inlined into LevelEditorLayer::create @0x2b3d60
LevelEditorLayer::LevelEditorLayer()
{
	unk_0x17c = false;
	m_copyStateObject = nullptr;
	m_dontApplyLayerFilter = false;
	m_coinCount = 0;
	m_toggleTriggersDirty = false;
	m_colorTriggersDirty = false;
	m_pulseTriggersDirty = false;
	m_alphaTriggersDirty = false;
	m_isLoading = false;
	m_dontHideSections = false;
	m_lastStartSection = 0;
	m_lastEndSection = 0;
	m_pendingTimeMod = 0;
	m_groupIDFilter = 0;
	m_startPosObject = nullptr;
	m_objectBox = nullptr;
	m_objectBox2 = nullptr;
	m_snapCamera = 0;
	m_sectionCenterY = 0;
	m_newPlayer2Segment = false;
	m_objectRectRotated = false;
	m_cameraPortal = nullptr;
	m_dualModeCamera = nullptr;
	m_uiLayer = nullptr;
	m_bgSprite = nullptr;
	m_sections = nullptr;
	m_undoList = nullptr;
	m_redoList = nullptr;
	m_objectCount = 0;
	m_gridLayer = nullptr;
	m_level = nullptr;
	m_levelDistance = 0;
	m_playerState = 0;
	m_dualMode = false;
	m_minPortalY = 0;
	m_maxPortalY = 0;
	m_groundLayer = nullptr;
}

// 0x296ec0
LevelEditorLayer::~LevelEditorLayer()
{
	CC_SAFE_RELEASE(m_sections);
	CC_SAFE_RELEASE(m_undoList);
	CC_SAFE_RELEASE(m_redoList);
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_levelSettings);
	CC_SAFE_RELEASE(m_objectBox);
	CC_SAFE_RELEASE(m_objectBox2);
	CC_SAFE_RELEASE(m_player2);
	CC_SAFE_RELEASE(m_startPosObject);
	CC_SAFE_RELEASE(m_changedColors);
	CC_SAFE_RELEASE(m_activatedObjects);
	CC_SAFE_RELEASE(m_spawnObjects);
	CC_SAFE_RELEASE(m_copyStateObject);
	for (int i = 0; i < 1101; i++) {
		if (m_groups[i]) {
			m_groups[i]->release();
			m_groups[i] = nullptr;
		}
	}
	CC_SAFE_RELEASE(m_objects);
	CC_SAFE_RELEASE(m_pulseTriggers);
	CC_SAFE_RELEASE(m_colorTriggers);
	CC_SAFE_RELEASE(m_alphaTriggers);
	CC_SAFE_RELEASE(m_toggleTriggers);
	CC_SAFE_RELEASE(m_moveTriggers);
	CC_SAFE_RELEASE(m_spawnTriggers);
	CC_SAFE_RELEASE(unk_0x19c);
	CC_SAFE_RELEASE(m_visibleObjects);
	if (m_drawPoints) {
		delete[] m_drawPoints;
		m_drawPoints = nullptr;
	}
	CC_SAFE_RELEASE(unk_0x1a8);
	CC_SAFE_RELEASE(unk_0x1ac);
	CC_SAFE_RELEASE(unk_0x1b0);
	GameManager::sharedState()->setEditorLayer(nullptr);
	GameManager::sharedState()->setEditMode(false);
}

// 0x2b4170
CCScene* LevelEditorLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	LevelEditorLayer* layer = LevelEditorLayer::create(level);
	scene->addChild(layer);
	scene->setObjType(CCObjectType::LevelEditorLayer);
	return scene;
}

// 0x2b3d60
LevelEditorLayer* LevelEditorLayer::create(GJGameLevel* level)
{
	LevelEditorLayer* pRet = new LevelEditorLayer();
	if (pRet && pRet->init(level))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// 0x2b3060
bool LevelEditorLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	m_isLoading = true;
	m_previewMode = GameManager::sharedState()->getGameVariable("0036");
	m_objectCount = 0;
	GameSoundManager::sharedManager()->stopBackgroundMusic();

	m_level = level;
	m_level->retain();
	GameManager::sharedState()->setEditMode(true);
	GameManager::sharedState()->setEditorLayer(this);

	m_objects = CCArray::create();
	m_objects->retain();
	m_pulseTriggers = CCArray::create();
	m_pulseTriggers->retain();
	m_colorTriggers = CCArray::create();
	m_colorTriggers->retain();
	m_alphaTriggers = CCArray::create();
	m_alphaTriggers->retain();
	m_spawnTriggers = CCArray::create();
	m_spawnTriggers->retain();
	m_toggleTriggers = CCArray::create();
	m_toggleTriggers->retain();
	unk_0x19c = CCDictionary::create();
	unk_0x19c->retain();
	m_visibleObjects = CCArray::createWithCapacity(100);
	m_visibleObjects->retain();
	unk_0x1a8 = CCDictionary::create();
	unk_0x1a8->retain();
	unk_0x1ac = CCArray::create();
	unk_0x1ac->retain();
	unk_0x1b0 = CCNode::create();
	unk_0x1b0->retain();
	m_toggleDataDirty = true;
	m_moveTriggers = CCArray::create();
	m_moveTriggers->retain();
	m_changedColors = CCDictionary::create();
	m_changedColors->retain();
	m_sections = CCArray::create();
	m_sections->retain();
	m_undoList = CCArray::create();
	m_undoList->retain();
	m_redoList = CCArray::create();
	m_redoList->retain();
	m_activatedObjects = CCArray::create();
	m_activatedObjects->retain();
	m_spawnObjects = CCArray::create();
	m_spawnObjects->retain();

	m_objectVector.resize(1101, nullptr);
	m_colorObjects.resize(1101, nullptr);
	m_groups.resize(1101, nullptr);
	unk_0x2a4.resize(1101, false);
	for (int i = 0; i < 1101; i++) {
		m_objectVector[i] = nullptr;
		m_colorObjects[i] = nullptr;
		m_groups[i] = nullptr;
		unk_0x2a4[i] = false;
	}

	// the binary passes a file-static CCPoint(0, 0)
	m_objectBox = OBB2D::create(CCPointZero, 1, 1, 0);
	m_objectBox->retain();
	m_objectBox2 = OBB2D::create(CCPointZero, 1, 1, 0);
	m_objectBox2->retain();

	m_drawPoints = new CCPoint[400];
	memset(m_drawPoints, 0, sizeof(CCPoint) * 400);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize(); // unused in the binary

	setupLayers();
	m_gridLayer = DrawGridLayer::create(m_gameLayer, this);
	m_gameLayer->addChild(m_gridLayer, GameManager::sharedState()->getGameVariable("0039") ? 9 : -100);

	m_player = PlayerObject::create(GameManager::sharedState()->getPlayerFrame(), GameManager::sharedState()->getPlayerShip(), m_gameLayer);
	m_player->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor()));
	m_player->setSecondColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
	m_player->updateGlowColor();
	m_batchNodePlayer->addChild(m_player, 10);
	m_player->setM_ID(1);
	m_player->setVisible(false);

	m_player2 = PlayerObject::create(GameManager::sharedState()->getPlayerFrame(), GameManager::sharedState()->getPlayerShip(), m_gameLayer);
	m_player2->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
	m_player2->setSecondColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor()));
	m_player2->updateGlowColor();
	m_player2->retain();
	m_player2->setIsSecondPlayer(true);
	m_player2->setM_ID(2);
	m_player2->setOpacity(0);

	m_deathCross = CCSprite::createWithSpriteFrameName("d_cross_01_001.png");
	m_batchNode->addChild(m_deathCross, 10);
	m_deathCross->setColor(ccc3(255, 0, 0));
	m_deathCross->setVisible(false);
	m_deathCross->setScale(0.7f);

	m_oldLevelString = ZipUtils::decompressString(m_level->getLevelString(), false, 11);
	createObjectsFromSetup(m_oldLevelString);
	createTextLayers();

	if (!m_levelSettings) {
		m_levelSettings = LevelSettingsObject::create();
		m_levelSettings->setLevel(m_level);
		m_levelSettings->retain();
	}

	ColorAction* p1Color = m_levelSettings->getColorManager()->getColorAction(1005);
	p1Color->setDuration(0);
	p1Color->setFromColor(m_player->getGlowColor1()); // direct store to 0xf4 in the binary
	p1Color->setBlend(true);
	ColorAction* p2Color = m_levelSettings->getColorManager()->getColorAction(1006);
	p2Color->setDuration(0);
	p2Color->setFromColor(m_player->getGlowColor2());
	p2Color->setBlend(true);

	m_uiLayer = EditorUI::create(this);
	addChild(m_uiLayer, 100);
	createGroundLayer();
	m_gridLayer->updateTimeMarkers();
	createBackground();

	if (m_level->getLastCameraPos().x != CCPointZero.x || m_level->getLastCameraPos().y != CCPointZero.y) {
		m_gameLayer->setPosition(m_level->getLastCameraPos());
		m_uiLayer->updateSlider();
	}

	if (m_level->getLastEditorZoom() != 0.f) {
		m_gameLayer->setScale(m_level->getLastEditorZoom());
		m_uiLayer->updateSlider();
		updateGroundWidth();
	}

	levelSettingsUpdated();

	schedule(schedule_selector(LevelEditorLayer::updateVisibility), 0.05f);
	schedule(schedule_selector(LevelEditorLayer::sortBatchnodeChildren), 0.125f);
	schedule(schedule_selector(LevelEditorLayer::updateGround));
	updateEditorMode();
	m_isLoading = false;
	return true;
}

// 0x2985e0
void LevelEditorLayer::draw()
{
	CCNode::draw();
	if (!GameManager::sharedState()->getGameVariable("0044"))
		return;

	glLineWidth(1);
	int count = 0;
	for (int i = m_lastStartSection - 1; i <= m_lastEndSection + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (!obj->isVisible() || !validGroup(obj))
				continue;
			if (!(obj->getIsTriggerSaved() && obj->getTouchTriggered()) && obj->getObjectKey() != 1275)
				continue;

			CCPoint p1, p2, p3, p4;
			CCRect rect = obj->getObjectRect();
			if ((int)obj->getRotation() % 90 == 0) {
				p1 = rect.origin;
				p3 = CCPoint(rect.origin.x + rect.size.width, rect.origin.y + rect.size.height);
				p2 = CCPoint(p1.x, p3.y);
				p4 = CCPoint(p3.x, p1.y);
			}
			else {
				obj->calculateOrientedBox();
				OBB2D* box = obj->getOrientedBox();
				p1 = box->m_corners[0];
				p2 = box->m_corners[1];
				p3 = box->m_corners[2];
				p4 = box->m_corners[3];
			}
			p1 = convertToNodeSpace(m_gameLayer->convertToWorldSpace(p1));
			p2 = convertToNodeSpace(m_gameLayer->convertToWorldSpace(p2));
			p3 = convertToNodeSpace(m_gameLayer->convertToWorldSpace(p3));
			p4 = convertToNodeSpace(m_gameLayer->convertToWorldSpace(p4));
			if (count > 391)
				break;
			m_drawPoints[count] = p1;
			m_drawPoints[count + 1] = p2;
			m_drawPoints[count + 2] = p2;
			m_drawPoints[count + 3] = p3;
			m_drawPoints[count + 4] = p3;
			m_drawPoints[count + 5] = p4;
			m_drawPoints[count + 6] = p4;
			m_drawPoints[count + 7] = p1;
			count += 8;
		}
	}
	if (count == 0)
		return;
	ccDrawColor4B(0, 255, 255, 100);
	glLineWidth(1);
	ccDrawLines(m_drawPoints, count);
}

// 0x296550
void LevelEditorLayer::sortBatchnodeChildren(float dt)
{
	m_batchNodeAddTop->manualSortAllChildren();
	m_batchNode->manualSortAllChildren();
	m_batchNodeAdd->manualSortAllChildren();
	m_batchNodePlayer->manualSortAllChildren();
	m_batchNodeAddPlayer->manualSortAllChildren();
	m_batchNodeText->manualSortAllChildren();
	m_batchNodeAddText->manualSortAllChildren();
	m_batchNodeAddMid->manualSortAllChildren();
	m_batchNodeBottom->manualSortAllChildren();
	m_batchNodeAddBottom->manualSortAllChildren();
	m_batchNodeBottom2->manualSortAllChildren();
	m_batchNodeAddBottom2->manualSortAllChildren();
}

// 0x2975a0
void LevelEditorLayer::createBackground()
{
	if (m_bgSprite)
		removeBackground();

	m_bgSprite = CCSprite::create(GameManager::sharedState()->getBGTexture(m_levelSettings->getBGIdx()));
	m_bgSprite->setAnchorPoint(ccp(0, 0));
	addChild(m_bgSprite, -1);
	m_bgSprite->setScale(AppDelegate::get()->bgScale());
	m_bgSprite->setColor(ccc3(166, 166, 166));
}

// 0x297330
void LevelEditorLayer::removeGroundLayer()
{
	if (m_groundLayer) {
		m_groundLayer->removeFromParent();
		m_groundLayer = nullptr;
	}
}

// 0x297360
bool LevelEditorLayer::shouldBlend(int colorID)
{
	if (!m_previewMode || colorID == 0)
		return false;
	if (colorID > 0 && (unsigned int)(colorID - 1005) <= 2) // 1005..1007 (player colors, LBG)
		return true;
	// the binary compares the channel sprite's tag (vtable 0x12c) with 1
	return m_levelSettings->getColorManager()->getColorSprite(colorID)->getTag() == 1;
}

// 0x2973f0
void LevelEditorLayer::createGroundLayer()
{
	if (m_groundLayer)
		removeGroundLayer();
	m_groundLayer = GJGroundLayer::create(m_levelSettings->getGIdx(), m_levelSettings->getGLineIdx());
	m_gameLayer->addChild(m_groundLayer, 10);
	m_groundLayer->hideShadows();
	m_groundLayer->setVisible(GameManager::sharedState()->getGameVariable("0037"));
	m_groundLayer->getLine()->setColor(ccc3(225, 225, 225));
	m_groundLayer->updateLineBlend(m_previewMode ? shouldBlend(1002) : false);
	m_groundLayer->updateGround01Color(ccc3(166, 166, 166));
	m_groundLayer->updateGround02Color(ccc3(166, 166, 166));
	m_groundLayer->updateGroundWidth();
}

// 0x2968d0
void LevelEditorLayer::updateGround(float dt)
{
	if (!m_groundLayer->isVisible())
		return;
	// the binary converts a file-static CCPoint(0, 0)
	CCPoint pos = m_gameLayer->convertToNodeSpace(CCPointZero);
	m_groundLayer->setPosition(CCPoint(pos.x, 0));
	int x = (int)m_groundLayer->getPosition().x;
	float width = m_groundLayer->getGroundWidth();
	m_groundLayer->updateGroundPos(CCPoint(-(float)(x % (int)width), m_groundLayer->getGroundSprite3()->getPosition().y));
}

// 0x2a6170
void LevelEditorLayer::updateGroundWidth()
{
	m_groundLayer->updateGroundWidth();
	if (m_previewMode)
		updateLevelColors();
}

// 0x29a0d0
void LevelEditorLayer::toggleGround(bool visible)
{
	m_groundLayer->setVisible(visible);
}

// 0x29a100
void LevelEditorLayer::toggleGrid(bool visible)
{
	m_gridLayer->setVisible(visible);
}

// 0x297570
void LevelEditorLayer::removeBackground()
{
	if (m_bgSprite) {
		m_bgSprite->removeFromParent();
		m_bgSprite = nullptr;
	}
}

// 0x2b23d0
void LevelEditorLayer::levelSettingsUpdated()
{
	if (m_level->getSongID())
		m_gridLayer->loadTimeMarkers(m_levelSettings->getSongString());
	else
		m_gridLayer->loadTimeMarkers(LevelTools::getAudioString(m_level->getAudioTrack()));
}

// 0x2a6770
void LevelEditorLayer::updateVisibility(float dt)
{
	if (m_previewMode && m_playerState != 1)
		updateGameObjects();

	ccColor3B animColor = GameToolbox::transformColor(m_bgSprite->getColor(), 0, -0.2f, 0.3f);
	int playerState = m_playerState;
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint pos = m_gameLayer->getPosition();
	pos = pos * (1.0f / m_gameLayer->getScale());
	pos = -pos;
	float scale = m_gameLayer->getScale();
	float viewWidth = winSize.width / scale;
	float viewHeight = winSize.height / scale;
	CCRect viewRect(pos.x - (viewWidth - winSize.width) * 0.5f - 15, pos.y - (viewHeight - winSize.height) * 0.5f - 15,
		viewWidth + 30, viewHeight + 30);
	int startSection = (int)(floorf(viewRect.origin.x / 100) - 1);
	int endSection = (int)(ceilf((viewRect.origin.x + viewRect.size.width) / 100) + 1);

	for (int i = m_lastStartSection; i <= m_lastEndSection; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++)
			((GameObject*)objects->objectAtIndex(j))->setShouldHide(true); // a direct store to 0x2ce in the binary
	}

	CCObject* item;
	for (int i = startSection; i <= endSection; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		CCARRAY_FOREACH(objects, item) {
			GameObject* obj = (GameObject*)item;
			if ((!obj->getGroupDisabled() || obj->getIsSelected()) && viewRect.intersectsRect(getObjectRect(obj, true))) {
				obj->setShouldHide(false);
				m_visibleObjects->addObject(obj);
			}
			else {
				obj->setShouldHide(true);
			}
		}
	}

	if (!m_dontHideSections) {
		for (int i = m_lastStartSection; i <= m_lastEndSection; i++) {
			if (i < 0 || (unsigned int)i >= m_sections->count())
				continue;
			CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
			CCARRAY_FOREACH(objects, item)
				((GameObject*)item)->deactivateObject(false);
		}
	}

	CCARRAY_FOREACH(m_activatedObjects, item) {
		GameObject* obj = (GameObject*)item;
		if (startSection > obj->getSectionIdx() || endSection < obj->getSectionIdx())
			obj->deactivateObject(true);
	}
	m_activatedObjects->removeAllObjects();

	CCARRAY_FOREACH(m_visibleObjects, item) {
		GameObject* obj = (GameObject*)item;
		if (m_playerState != 1) {
			obj->updateStartPos();
			obj->setPosition(obj->getRealPosition());
		}
		if (obj->m_isActive) {
			CCObject* mainChanged = m_changedColors->objectForKey(obj->getMainColorMode());
			bool secondaryChanged = false;
			if (obj->hasSecondaryColor())
				secondaryChanged = m_changedColors->objectForKey(obj->getSecondaryColorMode()) != nullptr;
			bool reorder = m_reorderObjects || obj->getNeedsReorder();
			if (reorder || mainChanged || secondaryChanged) {
				obj->addMainSpriteToParent(reorder);
				obj->addColorSpriteToParent(reorder);
				obj->setNeedsReorder(false);
			}
		}
		obj->activateObject();

		float opacity = 255;
		if (playerState != 1 && !validGroup(obj))
			opacity = 50;

		if (m_previewMode && !obj->getIsSelected()) {
			GJEffectManager* manager = m_levelSettings->getColorManager();
			obj->getMainColor()->setCustomOpacityMod(manager->activeOpacityForIndex(obj->getMainColorMode()));
			if (obj->hasSecondaryColor())
				obj->getSecondaryColor()->setCustomOpacityMod(manager->activeOpacityForIndex(obj->getSecondaryColorMode()));

			int mainMode = obj->getMainColorMode();
			ccColor3B mainColor = ccc3(255, 255, 255);
			mainColor = m_levelSettings->getColorManager()->activeColorForIndex(mainMode);
			for (int g = 0; g < obj->getGroupCount(); g++) {
				bool detail = obj->getIsDetailColorObject();
				mainColor = m_levelSettings->getColorManager()->colorForGroupID(obj->getGroupID(g), mainColor, !detail);
			}
			ccHSVValue hsv = obj->getSpriteColor01()->getHSVValue();
			if (!(hsv.h == ccHSVValueDefault.h && hsv.s == ccHSVValueDefault.s && hsv.v == ccHSVValueDefault.v
				&& hsv.absoluteSaturation == ccHSVValueDefault.absoluteSaturation
				&& hsv.absoluteBrightness == ccHSVValueDefault.absoluteBrightness))
				mainColor = m_levelSettings->getColorManager()->colorForEffect(mainColor, obj->getSpriteColor01()->getHSVValue());
			obj->updateMainColor(mainColor);
			float mainOpacity = 1.0f;
			if (mainMode > 0)
				mainOpacity = m_levelSettings->getColorManager()->activeOpacityForIndex(mainMode);
			for (int g = 0; g < obj->getGroupCount(); g++)
				mainOpacity *= m_levelSettings->getColorManager()->opacityModForGroup(obj->getGroupID(g));
			obj->getSpriteColor01()->setCustomOpacityMod(mainOpacity);

			if (obj->hasSecondaryColor()) {
				int secondaryMode = obj->getSecondaryColorMode();
				ccColor3B secondaryColor = ccc3(255, 255, 255);
				if (secondaryMode == 1012) {
					ccHSVValue lighter = { 0, 0.65f, 0.15f, false, true };
					secondaryColor = m_levelSettings->getColorManager()->colorForEffect(mainColor, lighter);
				}
				else {
					if (secondaryMode > 0)
						secondaryColor = m_levelSettings->getColorManager()->activeColorForIndex(secondaryMode);
					for (int g = 0; g < obj->getGroupCount(); g++)
						secondaryColor = m_levelSettings->getColorManager()->colorForGroupID(obj->getGroupID(g), secondaryColor, false);
				}
				ccHSVValue hsv2 = obj->getSpriteColor02()->getHSVValue();
				if (!(hsv2.h == ccHSVValueDefault.h && hsv2.s == ccHSVValueDefault.s && hsv2.v == ccHSVValueDefault.v
					&& hsv2.absoluteSaturation == ccHSVValueDefault.absoluteSaturation
					&& hsv2.absoluteBrightness == ccHSVValueDefault.absoluteBrightness))
					secondaryColor = m_levelSettings->getColorManager()->colorForEffect(secondaryColor, obj->getSpriteColor02()->getHSVValue());
				obj->updateSecondaryColor(secondaryColor);
				float secondaryOpacity = 1.0f;
				if (secondaryMode > 0)
					secondaryOpacity = m_levelSettings->getColorManager()->activeOpacityForIndex(secondaryMode);
				for (int g = 0; g < obj->getGroupCount(); g++)
					secondaryOpacity *= m_levelSettings->getColorManager()->opacityModForGroup(obj->getGroupID(g));
				obj->getSpriteColor02()->setCustomOpacityMod(secondaryOpacity);
			}
			if (obj->getIsAnimated())
				((AnimatedGameObject*)obj)->updateChildSpriteColor(animColor);
		}
		else {
			if (!m_previewMode && obj->getColorSprite()) {
				GLubyte colorOpacity = (GLubyte)(opacity * 0.7f);
				obj->getColorSprite()->setOpacity(colorOpacity);
				obj->getColorSprite()->setChildOpacity(colorOpacity);
				if (obj->getIsAnimated())
					((AnimatedGameObject*)obj)->updateChildSpriteColor(ccc3(255, 255, 255));
			}
			obj->getMainColor()->setCustomOpacityMod(1.0f);
			if (!m_previewMode && obj->isColorObject())
				opacity *= 0.7f;
		}

		if (m_previewMode && m_reorderObjects && obj->getColorSprite())
			obj->setOpacity(0);
		GLubyte objOpacity = (GLubyte)opacity;
		obj->setOpacity(objOpacity);
		if (!m_previewMode && obj->getNeedsUpdateColor() && !obj->getIsSelected())
			obj->updateObjectEditorColor();
		else
			obj->setNeedsUpdateColor(false);
		obj->setPosition(obj->getRealPosition());

		int key = obj->getObjectKey();
		if (key == 1006 || key == 1007 || key == 899 || key == 901 || key == 1049 || key == 1268) {
			CCLabelBMFont* label = (CCLabelBMFont*)obj->getChildByTag(999);
			if (label)
				label->setOpacity(objOpacity);
		}
	}

	m_visibleObjects->removeAllObjects();
	m_lastEndSection = endSection;
	m_dontHideSections = false;
	m_lastStartSection = startSection;
	m_changedColors->removeAllObjects();
	m_reorderObjects = false;
}

// 0x298530
bool LevelEditorLayer::validGroup(GameObject* obj)
{
	if (m_groupIDFilter == -1)
		return true;
	if (m_groupIDFilter == 0)
		return obj->getEditorLayerID() == 0 && obj->getEditorLayerID2() == 0;
	return m_groupIDFilter == obj->getEditorLayerID() || m_groupIDFilter == obj->getEditorLayerID2();
}

// 0x2978b0
int LevelEditorLayer::sectionForPos(float x)
{
	int section = (int)(x / 100.f);
	return section < 0 ? 0 : section;
}

// 0x2978e0
void LevelEditorLayer::addToSection(GameObject* obj)
{
	int section = sectionForPos(obj->getRealPosition().x);
	while (m_sections->count() < (unsigned int)(section + 1))
		m_sections->addObject(CCArray::create());

	((CCArray*)m_sections->objectAtIndex(section))->addObject(obj);
	obj->setSectionIdx(section);
	if (!obj->dontCountTowardsLimit())
		m_objectCount++;

	int x = (int)obj->getPosition().x;
	if (x > m_levelDistance)
		m_levelDistance = x;
}

// 0x2979d0
CCPoint LevelEditorLayer::getGridPos(CCPoint pos)
{
	return CCPoint(pos.x / 30.f, pos.y / 30.f);
}

// 0x2993b0
bool LevelEditorLayer::typeExistsAtPosition(int key, CCPoint pos, bool flipX, bool flipY, float rotation)
{
	CCPoint gridPos = getGridPos(pos);
	int section = sectionForPos(pos.x);

	for (int i = section - 1; i <= section + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (validGroup(obj)
				&& obj->getObjectKey() == key
				&& obj->getRotation() == rotation
				&& obj->isFlipX() == flipX
				&& obj->isFlipY() == flipY) {
				CCSize size(obj->getTextureRect().size.width * obj->getRScaleX(),
					obj->getTextureRect().size.height * obj->getRScaleY());
				CCRect rect(obj->getPosition().x - size.width * 0.5f,
					obj->getPosition().y - size.height * 0.5f,
					size.width, size.height);
				CCPoint objGridPos = getGridPos(obj->getPosition());
				if (rect.containsPoint(pos) && gridPos.x == objGridPos.x && gridPos.y == objGridPos.y)
					return true;
			}
		}
	}
	return false;
}

// 0x297a30
CCPoint LevelEditorLayer::getRelativeOffset(GameObject* obj)
{
	return GameToolbox::getRelativeOffset(obj, obj->getUnflippedOffsetPositionFromCenter());
}

// 0x297aa0
// ignoreRotation: always return the axis-aligned rect (updateVisibility passes true)
CCRect LevelEditorLayer::getObjectRect(GameObject* obj, bool ignoreRotation)
{
	m_objectRectRotated = false;
	CCSize size;
	CCSize baseSize;
	if (obj->getUseCustomEditorHitbox()) {
		baseSize = obj->getCustomHitBox();
		size = CCSize(obj->getCustomHitBox().width * obj->getRScaleX(), obj->getCustomHitBox().height * obj->getRScaleY());
	}
	else if (obj->getUseCustomContentSize()) {
		return obj->getObjectRect();
	}
	else if (obj->getColorSprite() || obj->getHasCustomChildren() || obj->getIsAnimated()) {
		baseSize = obj->getContentSize();
		size = CCSize(obj->getContentSize().width * obj->getRScaleX(), obj->getContentSize().height * obj->getRScaleY());
	}
	else {
		baseSize = obj->getTextureRect().size;
		size = CCSize(obj->getTextureRect().size.width * obj->getRScaleX(), obj->getTextureRect().size.height * obj->getRScaleY());
	}
	size.width = MAX(size.width, 15.f);
	size.height = MAX(size.height, 15.f);

	// the binary copies a file-static CCPoint(0, 0)
	CCPoint offset = CCPointZero;
	if (ignoreRotation || (int)obj->getRotation() % 90 == 0 || !obj->getParent()) {
		if (obj->getIsRotated()) {
			float w = size.width;
			size.width = size.height;
			size.height = w;
		}
		if (!obj->getColorSprite() && !obj->getHasCustomChildren())
			offset = getRelativeOffset(obj);
		return CCRect(obj->getPosition().x + offset.x - size.width * 0.5f,
			obj->getPosition().y + offset.y - size.height * 0.5f,
			size.width, size.height);
	}

	if (!obj->getColorSprite() && !obj->getHasCustomChildren())
		offset = obj->getOffsetPosition();
	CCPoint center = obj->convertToWorldSpace(CCPoint(baseSize.width * 0.5f + offset.x, baseSize.height * 0.5f + offset.y));
	center = m_gameLayer->convertToNodeSpace(center);
	m_objectBox->calculateWithCenter(center, size.width, size.height, -obj->getRotation() * 0.0174533f);
	m_objectRectRotated = true;
	return m_objectBox->getBoundingRect();
}

// 0x298140
void LevelEditorLayer::updateOBB2(CCRect rect)
{
	CCPoint center = rect.origin + CCPoint(rect.size.width * 0.5f, rect.size.height * 0.5f);
	m_objectBox2->calculateWithCenter(center, rect.size.width, rect.size.height, 0);
}

// 0x298210
CCArray* LevelEditorLayer::getAllObjects()
{
	return m_objects;
}

// 0x29a700
float LevelEditorLayer::getLastObjectX()
{
	CCArray* objects = getAllObjects();
	float lastX = 0;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if (obj->getPosition().x > lastX)
			lastX = obj->getPosition().x;
	}
	return lastX;
}

// 0x299040
CCArray* LevelEditorLayer::objectsAtPosition(CCPoint pos)
{
	updateOBB2(CCRect(pos.x, pos.y, 1, 1));
	CCArray* result = CCArray::create();
	int section = sectionForPos(pos.x);
	for (int i = section - 1; i <= section + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (!validGroup(obj))
				continue;
			CCRect objRect = getObjectRect(obj, false);
			// rotated objects (getObjectRect set m_objectRectRotated) are tested with their OBB against the 1x1 OBB
			if (m_objectRectRotated ? m_objectBox->overlaps(m_objectBox2) : objRect.containsPoint(pos))
				result->addObject(obj);
		}
	}
	return result;
}

// 0x299200
GameObject* LevelEditorLayer::objectAtPosition(CCPoint pos)
{
	updateOBB2(CCRect(pos.x, pos.y, 1, 1));
	int section = sectionForPos(pos.x);
	for (int i = section - 1; i <= section + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (!validGroup(obj))
				continue;
			CCRect objRect = getObjectRect(obj, false);
			if (m_objectRectRotated ? m_objectBox->overlaps(m_objectBox2) : objRect.containsPoint(pos))
				return obj;
		}
	}
	return nullptr;
}

// 0x298c40
// ignoreLayer: skip the validGroup (editor layer) filter
CCArray* LevelEditorLayer::objectsInRect(CCRect rect, bool ignoreLayer)
{
	updateOBB2(rect);
	int startSection = sectionForPos(rect.origin.x) - 1;
	int endSection = sectionForPos(rect.origin.x + rect.size.width) + 1;
	CCArray* result = CCArray::create();

	for (int i = startSection; i <= endSection; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (!ignoreLayer && !validGroup(obj))
				continue;
			CCRect objRect = getObjectRect(obj, false);
			if (m_objectRectRotated ? m_objectBox->overlaps(m_objectBox2) : rect.intersectsRect(objRect))
				result->addObject(obj);
		}
	}
	return result;
}

// 0x298ec0
float LevelEditorLayer::rotationForSlopeNearObject(GameObject* obj)
{
	obj->updateStartPos();
	CCArray* objects = objectsInRect(CCRect(obj->getObjectRect(1, 1)), true);
	GameObject* slope = nullptr;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* other = (GameObject*)objects->objectAtIndex(i);
		if (other->getType() == Slope) {
			slope = other;
			break;
		}
	}
	if (!slope)
		return -1;

	slope->determineSlopeDirection();
	int rotation = (int)(slope->getSlopeAngle() * 57.2958f);
	if (slope->getUpSlope())
		rotation = -rotation;
	if ((slope->slopeFloorTop() && !obj->isFlipY()) || (!slope->slopeFloorTop() && obj->isFlipY()))
		rotation = (rotation > 0 ? rotation + 180 : rotation - 180) % 360;
	return (float)rotation;
}

// 0x298220
void LevelEditorLayer::removeObjectFromSection(GameObject* obj)
{
	((CCArray*)m_sections->objectAtIndex(obj->getSectionIdx()))->fastRemoveObject(obj);
	if (!obj->dontCountTowardsLimit())
		m_objectCount--;
}

// 0x298290
void LevelEditorLayer::reorderObjectSection(GameObject* obj)
{
	if (sectionForPos(obj->getRealPosition().x) == obj->getSectionIdx())
		return;
	removeObjectFromSection(obj);
	addToSection(obj);
}

// 0x2a0bb0
void LevelEditorLayer::removeAllObjects()
{
	CCArray* objects = CCArray::createWithCapacity(m_objects->count());
	objects->addObjectsFromArray(m_objects);
	CCObject* item;
	CCARRAY_FOREACH(objects, item)
		removeObject((GameObject*)item, true);
	m_sections->removeAllObjects();
	m_redoList->removeAllObjects();
	m_undoList->removeAllObjects();
	m_objectCount = 0;
}

// 0x298310
void LevelEditorLayer::addToRedoList(UndoObject* obj)
{
	unsigned int limit = GameManager::sharedState()->getGameVariable("0013") ? 1000 : 200;
	if (m_redoList->count() >= limit)
		m_redoList->removeObjectAtIndex(0, true);
	m_redoList->addObject(obj);
}

// 0x2983b0
bool LevelEditorLayer::hasAction(bool undo)
{
	if (undo)
		return m_undoList->count() != 0;
	return m_redoList->count() != 0;
}

// 0x298410
void LevelEditorLayer::addToUndoList(UndoObject* obj, bool keepRedo)
{
	if (!keepRedo)
		m_redoList->removeAllObjects();
	unsigned int limit = GameManager::sharedState()->getGameVariable("0013") ? 1000 : 200;
	if (m_undoList->count() >= limit)
		m_undoList->removeObjectAtIndex(0, true);
	m_undoList->addObject(obj);
}

// 0x2984d0
int LevelEditorLayer::getSectionCount()
{
	return m_sections->count() > 1 ? m_sections->count() : 1;
}

// 0x2a06c0
void LevelEditorLayer::removeSpecial(GameObject* obj)
{
	int key = obj->getObjectKey();
	if (key == 747) {
		TeleportPortalObject* portal = (TeleportPortalObject*)obj;
		TeleportPortalObject* target = portal->getTargetPortal();
		if (target) {
			target->retain();
			portal->setPortalTargetY(target->getStartPos().y - portal->getStartPos().y);
			removeObject(target, true);
			portal->setTargetPortal(nullptr);
			target->release();
		}
	}
	else if (key == 1329) {
		m_coinCount--;
	}

	if (obj->getIsTriggerSaved()) {
		m_gridLayer->removeFromEffects((EffectGameObject*)obj);
	}
	else if (obj->getEditorSelected()) {
		switch (obj->getObjectKey()) {
		case 13:
		case 47:
		case 111:
		case 660:
			m_gridLayer->removeFromGuides(obj);
			break;
		case 200:
		case 201:
		case 202:
		case 203:
			m_gridLayer->removeFromSpeedObjects(obj);
			break;
		}
	}

	switch (obj->getObjectKey()) {
	case 1007:
		m_alphaTriggers->removeObject(obj, true);
		break;
	case 1049:
		m_toggleTriggers->removeObject(obj, true);
		m_toggleDataDirty = true;
		break;
	case 1268:
		m_spawnTriggers->removeObject(obj, true);
		break;
	case 901:
		m_moveTriggers->removeObject(obj, true);
		break;
	case 1006:
		m_pulseTriggers->removeObject(obj, true);
		break;
	default:
		if (obj->isColorTrigger())
			m_colorTriggers->removeObject(obj, true);
		break;
	}
	m_objects->removeObject(obj, true);
	removeFromGroup(obj);
}

// 0x2a09d0
void LevelEditorLayer::removeObject(GameObject* obj, bool noUndo)
{
	if (!obj)
		return;
	if (!noUndo) {
		m_redoList->removeAllObjects();
		addToUndoList(UndoObject::create(obj, kUndoCommandDelete), false);
	}
	removeObjectFromSection(obj);
	removeSpecial(obj);
	obj->deactivateObject(true);
}

// 0x2a0a80
void LevelEditorLayer::removeAllObjectsOfType(int type)
{
	if (type == 749)
		return;
	CCArray* toRemove = CCArray::create();
	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (obj->getObjectKey() == type)
				toRemove->addObject(obj);
		}
	}
	addToUndoList(UndoObject::createWithArray(toRemove, kUndoCommandDeleteMulti), false);
	for (unsigned int i = 0; i < toRemove->count(); i++)
		removeObject((GameObject*)toRemove->objectAtIndex(i), true);
}

// 0x29fdb0
void LevelEditorLayer::addSpecial(GameObject* obj)
{
	int key = obj->getObjectKey();
	if (key == 1006 || key == 1007 || key == 1049 || key == 1268 || key == 899 || key == 901) {
		if (!obj->getChildByTag(999)) {
			int id = ((EffectGameObject*)obj)->getTargetID();
			if (obj->getObjectKey() == 899)
				id = obj->getCustomColorIdx();
			const char* text = CCString::createWithFormat("%i", id)->getCString();
			if (id > 999)
				text = GJSpecialColorSelect::textForColorIdx(id);
			CCLabelBMFont* label = CCLabelBMFont::create(text, "bigFont.fnt");
			label->setScale(0.5f);
			obj->addChild(label, 1);
			label->setPosition(CCPoint(obj->getContentSize().width * 0.5f, obj->getContentSize().height * 0.5f - 5));
			label->setTag(999);
			label->limitLabelWidth(20, 0.5f, 0);
		}
	}
	else if (key == 1329) {
		m_coinCount++;
	}
	else if (key == 747) {
		CCPoint pos = obj->getPosition();
		TeleportPortalObject* portal = (TeleportPortalObject*)obj;
		if (portal->getPortalTargetY() == 0)
			pos.y = 100 + pos.y;
		else
			pos.y = portal->getPortalTargetY() + pos.y;
		pos.x -= 10;
		TeleportPortalObject* exit = (TeleportPortalObject*)createObject(749, pos, true);
		exit->setFlipX(!obj->isFlipX());
		exit->setRotation2(obj->getRotation());
		exit->copyGroups(obj);
		for (int i = 0; i < obj->getGroupCount(); i++)
			exit->addToGroup2(obj->getGroupID(i));
		portal->setTargetPortal(exit);
		exit->setLockX(true);
	}

	if (obj->getObjectKey() == 1049)
		((EffectGameObject*)obj)->updateSpecialColor();
	if (obj->getIsTriggerSaved())
		m_gridLayer->addToEffects((EffectGameObject*)obj);
	if (obj->getType() == Slope)
		obj->determineSlopeDirection();
	if (obj->getEditorSelected()) {
		switch (obj->getObjectKey()) {
		case 13:
		case 47:
		case 111:
		case 660:
			m_gridLayer->addToGuides(obj);
			break;
		case 200:
		case 201:
		case 202:
		case 203:
			m_gridLayer->addToSpeedObjects(obj);
			break;
		}
	}

	switch (obj->getObjectKey()) {
	case 1007:
		m_alphaTriggers->addObject(obj);
		m_alphaTriggersDirty = true;
		break;
	case 1049:
		m_toggleTriggers->addObject(obj);
		m_toggleTriggersDirty = true;
		m_toggleDataDirty = true;
		break;
	case 1268:
		m_spawnTriggers->addObject(obj);
		m_spawnTriggersDirty = true;
		break;
	case 901:
		m_moveTriggers->addObject(obj);
		break;
	case 1006:
		m_pulseTriggers->addObject(obj);
		m_pulseTriggersDirty = true;
		break;
	default:
		if (obj->isColorTrigger()) {
			m_colorTriggers->addObject(obj);
			m_colorTriggersDirty = true;
		}
		break;
	}
	m_objects->addObject(obj);
	addToGroup(obj);
}

// 0x2a1010
void LevelEditorLayer::handleAction(bool undo, CCArray* actions)
{
	if (actions->count() == 0)
		return;

	UndoObject* action = (UndoObject*)actions->lastObject();
	action->retain();
	actions->removeLastObject(true);
	UndoCommand command = action->getCommand();
	UndoObject* reverse = action;

	// redo runs the opposite of undo for the four add/remove commands; the binary jumps into the undo cases
	if (!undo) {
		if (command == kUndoCommandNew)
			command = kUndoCommandDelete;
		else if (command == kUndoCommandDelete)
			command = kUndoCommandNew;
		else if (command == kUndoCommandPaste)
			command = kUndoCommandDeleteMulti;
		else if (command == kUndoCommandDeleteMulti)
			command = kUndoCommandPaste;
	}

	switch (command) {
	case kUndoCommandDelete: {
		GameObject* obj = action->getObject()->getObject();
		addToSection(obj);
		addSpecial(obj);
		if (obj->getWasSelected())
			m_uiLayer->selectObjects(CCArray::createWithObject(obj));
		break;
	}
	case kUndoCommandNew: {
		GameObject* obj = action->getObject()->getObject();
		removeObjectFromSection(obj);
		removeSpecial(obj);
		obj->setWasSelected(obj->getIsSelected());
		m_uiLayer->deselectObject(obj);
		obj->removeFromParentAndCleanup(true);
		break;
	}
	case kUndoCommandPaste: {
		CCArray* objects = action->getObjects();
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			removeObjectFromSection(obj);
			removeSpecial(obj);
			obj->setWasSelected(obj->getIsSelected());
			m_uiLayer->deselectObject(obj);
			obj->removeFromParentAndCleanup(true);
		}
		break;
	}
	case kUndoCommandDeleteMulti: {
		CCArray* objects = action->getObjects();
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			addToSection(obj);
			addSpecial(obj);
			if (obj->getWasSelected())
				m_uiLayer->selectObjects(CCArray::createWithObject(obj));
		}
		break;
	}
	case kUndoCommandTransform: {
		if (action->getObjects()) {
			CCArray* copies = action->getObjects();
			CCArray* current = CCArray::create();
			for (unsigned int i = 0; i < copies->count(); i++) {
				GameObjectCopy* copy = (GameObjectCopy*)copies->objectAtIndex(i);
				current->addObject(GameObjectCopy::create(copy->getObject()));
				copy->resetObject();
				reorderObjectSection(copy->getObject());
			}
			reverse = UndoObject::createWithArray(current, command);
		}
		else {
			reverse = UndoObject::create(action->getObject()->getObject(), command);
			action->getObject()->resetObject();
			reorderObjectSection(action->getObject()->getObject());
		}
		reverse->setIsLinked(action->getIsLinked());
		break;
	}
	case kUndoCommandSelect: {
		CCArray* selected = m_uiLayer->getSelectedObjects();
		m_uiLayer->changeSelectedObjects(action->getObjects());
		action->setObjects(selected);
		break;
	}
	default:
		break;
	}

	if (undo)
		addToRedoList(reverse);
	else
		addToUndoList(reverse, true);

	if (actions->count() != 0) {
		if (undo) {
			if (((UndoObject*)actions->lastObject())->getIsLinked())
				undoLastAction();
		}
		else if (action->getIsLinked()) {
			redoLastAction();
		}
	}
	action->release();
}

// 0x2a1540
void LevelEditorLayer::undoLastAction()
{
	handleAction(true, m_undoList);
}

// 0x2a1580
void LevelEditorLayer::redoLastAction()
{
	handleAction(false, m_redoList);
}

// 0x2a03c0
GameObject* LevelEditorLayer::createObject(int key, CCPoint pos, bool noUndo)
{
	GameObject* obj = GameObject::createWithKey(key);
	if (obj->getObjectKey() == 9)
		obj->setObjectZ(2);
	obj->customSetup();
	obj->addColorSprite();
	obj->setupCustomSprites();
	if (m_groupIDFilter != -1)
		obj->setEditorLayerID(m_groupIDFilter);
	obj->setStartPos(pos);
	addToSection(obj);
	addSpecial(obj);
	if (!noUndo) {
		m_redoList->removeAllObjects();
		addToUndoList(UndoObject::create(obj, kUndoCommandNew), false);
	}
	return obj;
}

// 0x2a0500
GameObject* LevelEditorLayer::addObjectFromString(std::string str)
{
	GameObject* obj = GameObject::objectFromString(str);
	if (obj) {
		if ((obj->getObjectKey() == 1329 && m_coinCount > 2) || obj->getObjectKey() == 142)
			return nullptr;
		addToSection(obj);
		addSpecial(obj);
	}
	return obj;
}

// 0x2b1af0
CCArray* LevelEditorLayer::createObjectsFromString(std::string str, bool noUndo)
{
	if (str == " " || str == "")
		return nullptr;

	m_redoList->removeAllObjects();
	CCArray* result = CCArray::create();
	std::vector<std::string> objectStrings = splitToVector(str, ";");
	for (unsigned int i = 0; i < objectStrings.size(); i++) {
		if (!m_isLoading && m_objectCount > 29999) {
			m_uiLayer->showMaxError();
			break;
		}
		GameObject* obj = addObjectFromString(objectStrings[i]);
		if (!obj)
			continue;
		if (m_groupIDFilter != -1 && !m_dontApplyLayerFilter
			&& obj->getEditorLayerID() != m_groupIDFilter && obj->getEditorLayerID2() != m_groupIDFilter)
			obj->setEditorLayerID(m_groupIDFilter);
		result->addObject(obj);
		if (!noUndo)
			addToUndoList(UndoObject::create(obj, kUndoCommandNew), false);
	}
	return result;
}

// 0x2b5e50
std::string LevelEditorLayer::getLevelString()
{
	std::string levelString = "";
	levelString += m_levelSettings->getSaveString();
	levelString += ";";

	m_levelDistance = 0;
	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (obj->shouldNotSave())
				continue;
			levelString += obj->getSaveString();
			levelString += ";";
			int x = (int)obj->getPosition().x;
			if (x > m_levelDistance)
				m_levelDistance = x;
		}
	}
	return levelString;
}

// 0x2b1630
void LevelEditorLayer::createObjectsFromSetup(std::string str)
{
	if (str == " " || str == "")
		return;

	std::vector<std::string> objectStrings = splitToVector(str, ";");
	m_levelSettings = LevelSettingsObject::objectFromString(objectStrings[0]);
	m_levelSettings->setLevel(m_level);
	m_levelSettings->retain();
	GameManager::sharedState()->loadFont(m_levelSettings->getFontIdx());

	for (unsigned int i = 1; i < objectStrings.size(); i++)
		addObjectFromString(objectStrings[i]);
}

// 0x29bec0 (same code as PlayLayer::objectIntersectsCircle)
bool LevelEditorLayer::objectIntersectsCircle(GameObject* obj1, GameObject* obj2)
{
	CCRect rect = obj1->getObjectRect();
	float radius = obj2->getObjectRadius();
	CCPoint center = obj2->getRealPosition();
	if (rect.containsPoint(center))
		return true;
	if (radius > fabsf(ccpDistance(ccp(rect.getMaxX(), rect.getMaxY()), center)))
		return true;
	if (radius > fabsf(ccpDistance(ccp(rect.getMaxX(), rect.getMinY()), center)))
		return true;
	if (radius > fabsf(ccpDistance(ccp(rect.getMinX(), rect.getMinY()), center)))
		return true;
	if (radius > fabsf(ccpDistance(ccp(rect.getMinX(), rect.getMaxY()), center)))
		return true;
	return false;
}

// 0x296700
void LevelEditorLayer::flipGravity(PlayerObject* player, bool flip, bool instant)
{
	if (player->getGravityFlipped() == flip)
		return;
	player->flipGravity(flip, instant);

	if (m_dualMode
		&& m_player->getFlyMode() == m_player2->getFlyMode()
		&& m_player->getRollMode() == m_player2->getRollMode()
		&& m_player->getBirdMode() == m_player2->getBirdMode()
		&& m_player->getDartMode() == m_player2->getDartMode()
		&& m_player->getRobotMode() == m_player2->getRobotMode()) {
		PlayerObject* other = player->getM_ID() != m_player->getM_ID() ? m_player : m_player2;
		other->flipGravity(!flip, instant);
	}
}

// 0x29c1e0
void LevelEditorLayer::switchToFlyMode(PlayerObject* player, GameObject* portal, bool instant, int mode)
{
	willSwitchToMode(mode, player);
	GameObject* camera = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : portal;
	if (camera) {
		player->setPortalP(camera->getPosition());
		player->setPortalObject(camera);
		m_cameraPortal = camera;
	}
	// 5 ship, 19 bird, anything else (26) dart
	if (mode == 5)
		player->toggleFlyMode(true);
	else if (mode == 19)
		player->toggleBirdMode(true);
	else
		player->toggleDartMode(true);
}

// 0x29c2f0
void LevelEditorLayer::switchToRollMode(PlayerObject* player, GameObject* portal, bool instant)
{
	willSwitchToMode(16, player);
	GameObject* camera = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : portal;
	if (camera) {
		player->setPortalP(camera->getPosition());
		player->setPortalObject(camera);
		m_cameraPortal = camera;
	}
	player->toggleRollMode(true);
}

// 0x29c3c0
void LevelEditorLayer::switchToRobotMode(PlayerObject* player, GameObject* portal, bool instant)
{
	willSwitchToMode(27, player);
	GameObject* camera = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : portal;
	if (camera) {
		player->setPortalP(camera->getPosition());
		player->setPortalObject(camera);
		m_cameraPortal = camera;
	}
	player->toggleRobotMode(true);
}

// 0x29c490
void LevelEditorLayer::pushButton(int button, bool player1)
{
	if (GameManager::sharedState()->getGameVariable("0010"))
		player1 = !player1;
	if (player1 || !m_levelSettings->getTwoPlayerMode())
		m_player->pushButton((PlayerButton)button);
	if (m_dualMode && (!player1 || !m_levelSettings->getTwoPlayerMode()))
		m_player2->pushButton((PlayerButton)button);
}

// 0x29c560
void LevelEditorLayer::releaseButton(int button, bool player1)
{
	if (GameManager::sharedState()->getGameVariable("0010"))
		player1 = !player1;
	if (player1 || !m_levelSettings->getTwoPlayerMode())
		m_player->releaseButton((PlayerButton)button);
	if (m_dualMode && (!player1 || !m_levelSettings->getTwoPlayerMode()))
		m_player2->releaseButton((PlayerButton)button);
}

// 0x29c630
void LevelEditorLayer::onPausePlaytest()
{
	m_playerState = 2;
	m_player->pauseSchedulerAndActions();
	m_player2->pauseSchedulerAndActions();
	unscheduleUpdate();
	GameSoundManager::sharedManager()->stopBackgroundMusic();
}

// 0x29c6a0
void LevelEditorLayer::setStartPosObject(StartPosObject* obj)
{
	if (obj != m_startPosObject) {
		CC_SAFE_RETAIN(obj);
		CC_SAFE_RELEASE(m_startPosObject);
		m_startPosObject = obj;
	}
}

// 0x29c710
void LevelEditorLayer::spawnPlayer2()
{
	if (!m_player2->getParent())
		m_batchNodePlayer->addChild(m_player2, 9);
	m_player2->spawnFromPlayer(m_player);
}

// 0x29c790
void LevelEditorLayer::removePlayer2()
{
	m_player2->removeFromParentAndCleanup(true);
	m_player2->releaseButton(PlayerButton::Jump);
	m_player2->removeAllParticles();
}

// 0x29c800
void LevelEditorLayer::enterDualMode(GameObject* portal, bool instant)
{
	if (portal) {
		m_player->setPortalP(portal->getPosition());
		m_player->setPortalObject(portal);
		m_cameraPortal = portal;
	}
}

// 0x29c8a0
void LevelEditorLayer::animateInDualGround(GameObject* portal, float height, bool instant)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize(); // unused in the binary
	float y;
	if (m_dualMode && m_dualModeCamera)
		y = m_dualModeCamera->getStartPos().y;
	else if (m_dualMode && m_startPosObject)
		y = m_startPosObject->getStartPos().y;
	else if (portal)
		y = portal->getStartPos().y;
	else
		y = m_player->getPosition().y;

	float halfHeight = height * 0.5f;
	float floorY = floorf((y - halfHeight + 10) / 30) * 30;
	floorY = floorY > 90 ? floorY : 90;
	m_minPortalY = floorY;
	m_maxPortalY = height + floorY - 20;
	m_sectionCenterY = floorY + halfHeight - 10;
}

// 0x29ca30 (a float table for modes 5..26 in the binary)
float LevelEditorLayer::getGroundHeightForMode(int mode)
{
	switch (mode) {
	case 5:
		return 320;
	case 16:
		return 260;
	case 19:
		return 320;
	case 26:
		return 320;
	default:
		return 290;
	}
}

// 0x29ca60
PlayerObject* LevelEditorLayer::getOtherPlayer(PlayerObject* player)
{
	return player->getM_ID() == m_player->getM_ID() ? m_player2 : m_player;
}

// 0x29cad0
void LevelEditorLayer::updateDualGround(PlayerObject* player, int mode, bool instant)
{
	GameObject* portal = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : m_cameraPortal;
	float height = getGroundHeightForMode(mode);
	if (m_dualMode) {
		if (height == 260)
			height = 290;
		PlayerObject* other = getOtherPlayer(player);
		float otherHeight;
		if (other->isFlying())
			otherHeight = getGroundHeightForMode(5);
		else if (other->getRollMode())
			otherHeight = getGroundHeightForMode(16);
		else
			otherHeight = getGroundHeightForMode(6);
		height = otherHeight > height ? otherHeight : height;
	}
	if (height == 290 && !m_dualMode)
		return;
	animateInDualGround(portal, height, instant);
}

// 0x29cc60
void LevelEditorLayer::playerWillSwitchMode(PlayerObject* player, GameObject* portal)
{
	if (!portal)
		return;
	m_cameraPortal = portal;
	updateDualGround(player, portal->getType(), false);
	if (!m_dualMode)
		return;

	PlayerObject* other = getOtherPlayer(player);
	bool flip = false; // any other portal type returns without flipping

	switch (portal->getType()) {
	case CubePortal:
		if (other->isFlying() || other->getRollMode())
			return;
		flip = true;
		break;
	case ShipPortal:
		flip = other->getFlyMode();
		break;
	case unkKey47:
		flip = other->getRollMode();
		break;
	case unkKey111:
		flip = other->getBirdMode();
		break;
	default:
		break;
	}
	if (flip)
		player->flipGravity(!other->getGravityFlipped(), true);
}

// 0x29cd90
void LevelEditorLayer::toggleDualMode(GameObject* portal, bool dual, PlayerObject* player, bool instant)
{
	if (m_dualMode == dual)
		return;
	m_dualMode = dual;
	m_player->setDualMode(dual);
	m_player2->setDualMode(m_dualMode);

	if (m_dualMode) {
		m_newPlayer2Segment = true;
		spawnPlayer2();
		if (m_levelSettings->getTwoPlayerMode())
			m_player2->releaseButton(PlayerButton::Jump);
		if (portal)
			m_dualModeCamera = portal;
	}
	else {
		if (player && player->getM_ID() == m_player2->getM_ID())
			m_player->copyAttributes(m_player2);
		removePlayer2();
		// results unused in the binary
		if (!m_player->isFlying())
			m_player->getRollMode();
		m_dualModeCamera = nullptr;
	}
	playerWillSwitchMode(player, portal);
}

// 0x2a61c0
void LevelEditorLayer::onStopPlaytest()
{
	setStartPosObject(nullptr);
	m_playerState = 0;
	m_player->releaseButton(PlayerButton::Jump);
	m_player->pauseSchedulerAndActions();
	unscheduleUpdate();
	toggleDualMode(nullptr, false, m_player, true);

	if (m_player->getIsDead()) {
		m_deathCross->setPosition(m_player->getPosition());
		m_deathCross->setVisible(true);
	}
	else if (m_dualMode && m_player2->getIsDead()) {
		m_deathCross->setPosition(m_player2->getPosition());
		m_deathCross->setVisible(true);
	}
	m_player->setVisible(false);
	m_player2->setVisible(false);

	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			obj->updateStartValues();
			obj->resetObject();
		}
	}
	resetMovingObjects();
	m_levelSettings->getColorManager()->resetMoveActions();
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	updateGroundWidth();
}

// 0x29cf10
void LevelEditorLayer::updateTimeMod(float timeMod, bool apply)
{
	if (!apply) {
		m_pendingTimeMod = timeMod;
		return;
	}
	m_pendingTimeMod = 0;
	m_player->updateTimeMod(timeMod);
	if (m_dualMode)
		m_player2->updateTimeMod(timeMod);
}

// 0x29cfa0
void LevelEditorLayer::setupLevelStart(LevelSettingsObject* settings)
{
	if (settings->getGravityFlipped())
		m_player->flipGravity(true, true);
	if (settings->getStartDualMode())
		toggleDualMode(nullptr, true, nullptr, true);
	m_player->togglePlayerScale(settings->getStartMiniMode());
	if (m_dualMode) {
		m_player2->togglePlayerScale(settings->getStartMiniMode());
		m_player2->flipGravity(!m_player->getGravityFlipped(), true);
	}

	int mode;
	switch (settings->getStartMode()) {
	case 1:
		switchToFlyMode(m_player, nullptr, true, 5);
		mode = 5;
		if (m_dualMode)
			switchToFlyMode(m_player2, nullptr, true, 5);
		break;
	case 2:
		switchToRollMode(m_player, nullptr, true);
		mode = 16;
		if (m_dualMode)
			switchToRollMode(m_player2, nullptr, true);
		break;
	case 3:
		switchToFlyMode(m_player, nullptr, true, 19);
		mode = 19;
		if (m_dualMode)
			switchToFlyMode(m_player2, nullptr, true, 19);
		break;
	case 4:
		switchToFlyMode(m_player, nullptr, true, 26);
		mode = 26;
		if (m_dualMode)
			switchToFlyMode(m_player2, nullptr, true, 26);
		break;
	case 5:
		switchToRobotMode(m_player, nullptr, true);
		mode = 27;
		if (m_dualMode)
			switchToRobotMode(m_player2, nullptr, true);
		break;
	default:
		mode = 6;
		break;
	}
	updateDualGround(m_player, mode, true);

	switch (settings->getStartSpeed()) {
	case 1:
		updateTimeMod(0.7f, true);
		break;
	case 2:
		updateTimeMod(1.1f, true);
		break;
	case 3:
		updateTimeMod(1.3f, true);
		break;
	default:
		break;
	}
}

// 0x2a7b10
void LevelEditorLayer::playMusic()
{
	if (!GameManager::sharedState()->getGameVariable("0002"))
		return;
	GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, false);
	FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(m_gridLayer->timeForXPos(m_player->getPosition().x) + m_levelSettings->getSongOffset());
}

// 0x2a7cb0
void LevelEditorLayer::onResumePlaytest()
{
	m_lastEditorScale = m_gameLayer->getScale();
	if (GameManager::sharedState()->getGameVariable("0001"))
		m_gameLayer->setScale(m_lastEditorScale < 0.7f ? m_lastEditorScale : 0.7f);
	m_playerState = 1;
	m_player->resumeSchedulerAndActions();
	m_player2->pauseSchedulerAndActions(); // pause, not resume, in the binary
	scheduleUpdate();

	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			obj->updateStartValues();
			obj->setObjectRectDirty(true);
			if (obj->getType() == Slope)
				obj->determineSlopeDirection();
		}
	}

	recreateGroups();
	dirtifyTriggers();
	playMusic();
}

// 0x2a8230
void LevelEditorLayer::onPlaytest()
{
	m_snapCamera = 1;
	m_pointTimer = 0;
	m_lastEditorScale = m_gameLayer->getScale();
	m_lastEditorScale = m_gameLayer->getScale(); // stored twice in the binary
	if (GameManager::sharedState()->getGameVariable("0001"))
		m_gameLayer->setScale(m_lastEditorScale < 0.7f ? m_lastEditorScale : 0.7f);

	m_clkTimer = 0;
	m_dualModeCamera = nullptr;
	m_cameraPortal = nullptr;
	m_dualMode = false;
	m_pendingTimeMod = 0;
	m_gridLayer->clearPlayerPoints();
	m_player->setVisible(true);
	m_player2->setVisible(true);
	m_deathCross->setVisible(false);

	CCPoint startPos(0, 105);
	setStartPosObject(nullptr);
	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			obj->updateStartValues();
			obj->resetObject();
			obj->setObjectRectDirty(true);
			if (obj->getType() == Slope)
				obj->determineSlopeDirection();
			if (obj->getPosition().x >= 0 && obj->getObjectKey() == 31) {
				startPos = obj->getPosition();
				setStartPosObject((StartPosObject*)obj);
			}
		}
	}

	m_levelSettings->getColorManager()->resetEffects();
	recreateGroups();
	dirtifyTriggers();
	m_spawnObjects->removeAllObjects();
	for (unsigned int i = 0; i < m_moveTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)m_moveTriggers->objectAtIndex(i);
		if (!obj->getTouchTriggered() && !obj->getSpawnedByTrigger())
			m_spawnObjects->addObject(obj);
		obj->calculateSpawnXPos();
	}
	qsort(m_spawnObjects->data->arr, m_spawnObjects->data->num, sizeof(CCObject*), xComp2);

	m_player->setStartPos(startPos);
	m_player->resetObject();
	m_player2->setStartPos(startPos);
	m_player2->resetObject();
	m_player2->setOpacity(0);
	setupLevelStart(m_startPosObject ? m_startPosObject->getSettings() : m_levelSettings);
	if (m_startPosObject)
		preloadMoveActions();
	m_player->resumeSchedulerAndActions();
	m_player2->resumeSchedulerAndActions();
	m_playerState = 1;
	scheduleUpdate();

	playMusic();
	updateGroundWidth();
}

// 0x2a8910
void LevelEditorLayer::update(float dt)
{
	updateGameObjects();
	bool ignoreDamage = GameManager::sharedState()->getGameVariable("0009");
	m_player->resetCollisionLog();
	if (m_dualMode)
		m_player2->resetCollisionLog();
	m_player->setTookDamage(false);
	m_player2->setTookDamage(false);

	float step = dt * 60;
	int steps = 4;
	float rounded = roundf(step * 4);
	if (rounded > 4)
		steps = (int)rounded;

	m_player->setLastP(m_player->getPosition());
	if (m_dualMode)
		m_player2->setLastP(m_player2->getPosition());
	m_player->setTouchedRing(nullptr);
	if (m_dualMode)
		m_player2->setTouchedRing(nullptr);

	float subStep = step / steps;
	if (steps > 0) {
		double subStepD = subStep;
		float subDt = dt / steps;
		for (int i = 0; i < steps; i++) {
			if (m_pendingTimeMod != 0)
				updateTimeMod(m_pendingTimeMod, true);

			float deltaY = m_player->getPosition().y - m_player->getLastPosition().y;
			float yVelocity = fabsf(deltaY - m_player->getLastYVel()) <= 16 * subStep ? deltaY : 0;
			m_levelSettings->getColorManager()->setPlayerXVelocity(
				(float)(m_player->getTimeMod() * m_player->getPlayerXVelocity() * subStepD));
			m_levelSettings->getColorManager()->setPlayerYVelocity(yVelocity);
			m_levelSettings->getColorManager()->prepareMoveActions(subDt);
			processMoveActionsStep();

			bool dualMode = m_dualMode;
			checkSpawnObjects();
			m_player->update(subStep);
			if (checkCollisions(m_player, subStep) == 1) {
				m_player->setTookDamage(true);
				if (!ignoreDamage)
					m_player->playerDestroyed(false);
			}
			if (dualMode && m_dualMode) {
				m_player2->update(subStep);
				if (checkCollisions(m_player2, subStep) == 1) {
					m_player2->setTookDamage(true);
					if (!ignoreDamage)
						m_player2->playerDestroyed(false);
				}
			}

			m_pointTimer += subDt;
			if (m_pointTimer >= 0.0333333f) {
				m_pointTimer = 0;
				m_gridLayer->addPlayerPoint(m_player->getPosition());
				if (m_dualMode) {
					m_gridLayer->addPlayer2Point(m_player2->getPosition(), m_newPlayer2Segment);
					m_newPlayer2Segment = false;
				}
			}
		}
	}

	m_player->updateRotation(step);
	if (m_dualMode) {
		m_player2->updateRotation(step);
		if (m_dualMode && m_player->getRollMode() && m_player2->getRollMode()
			&& m_player->getGravityFlipped() == m_player2->getGravityFlipped()) {
			float radius1 = m_player->getScale() * 30 * 0.5f;
			float radius2 = m_player2->getScale() * 30 * 0.5f;
			if (radius1 + radius2 + 5 > fabsf(m_player->getPosition().y - m_player2->getPosition().y)
				&& (m_player->getOnGround() || m_player2->getOnGround())) {
				PlayerObject* other = m_player2;
				if (!m_player->getOnGround() && m_player2->getOnGround())
					other = m_player;
				other->hardFlipGravity();
			}
		}
	}

	if (m_player->getTookDamage() && !ignoreDamage) {
		m_player->playerDestroyed(false);
		m_deathCross->setPosition(m_player->getPosition());
		m_deathCross->setVisible(true);
		onStopPlaytest();
		m_uiLayer->playtestStopped();
	}
	else if (m_dualMode && m_player2->getTookDamage() && !ignoreDamage) {
		m_player2->playerDestroyed(false);
		m_deathCross->setPosition(m_player2->getPosition());
		m_deathCross->setVisible(true);
		onStopPlaytest();
		m_uiLayer->playtestStopped();
	}

	if (GameManager::sharedState()->getGameVariable("0001") && m_playerState == 1) {
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		CCPoint playerPos(m_player->getPosition().x, m_player->getPosition().y);
		CCPoint target(playerPos.x - winSize.width * 0.5f + 75, playerPos.y - winSize.height * 0.5f);
		float smoothing;
		if (m_player->isFlying() || m_player->getRollMode() || m_dualMode) {
			float limitY = m_uiLayer->getLimitY();
			float y = m_sectionCenterY - winSize.height * 0.5f - (limitY + 15) * 0.5f;
			target.y = -30 < y ? y : -30;
			smoothing = 20;
		}
		else {
			if (!m_player->getGravityFlipped() && m_player->getLastGroundPos().y == 105
				&& winSize.height + target.y - 90 >= m_player->getPosition().y)
				target.y = -30;
			smoothing = 10;
		}
		float cameraY = (target.y - m_cameraPos.y) / (smoothing / step) + m_cameraPos.y;
		if (m_snapCamera != 0)
			cameraY = target.y;
		m_cameraPos.x = target.x;
		m_snapCamera = 0;
		m_cameraPos.y = MAX(cameraY, -30.f);
		m_gameLayer->setPosition((-m_cameraPos) * m_gameLayer->getScale());
		m_uiLayer->constrainGameLayerPosition();
		m_uiLayer->updateSlider();
	}

	m_clkTimer += dt;
	m_player->setClkTimer(m_clkTimer);
	m_player2->setClkTimer(m_clkTimer);
}

// 0x29d380; returns 1 when the player died, 0 otherwise
int LevelEditorLayer::checkCollisions(PlayerObject* player, float dt)
{
	player->preCollision();

	float scaleOffset;
	if (player->getPlayerScale() == 1)
		scaleOffset = 0;
	else
		scaleOffset = (1 - player->getPlayerScale()) * player->getGroundHeight() * 0.5f;

	float groundY = 105 - scaleOffset;
	bool checkTop = true;
	if (groundY > player->getPosition().y && !player->isFlying() && !m_dualMode) {
		if (player->getGravityFlipped()) {
			if (!player->isSafeFlip(0.1f))
				return 1;
			player->setPosition(ccp(player->getPosition().x, groundY));
			player->hitGround(true);
			player->setOnGround(false);
			player->setWasOnSlope(false);
			return 0;
		}
		if (!player->getIsJumping()) {
			player->setPosition(ccp(player->getPosition().x, groundY));
			player->hitGround(false);
			player->setWasOnSlope(false);
		}
		checkTop = false;
	}
	if (checkTop && player->getPosition().y > scaleOffset + 2190)
		return 1;

	// dual mode bounds push the cube/bird back instead of landing it
	bool dualBounds = false;
	if (!player->isFlying() && !player->getRollMode())
		dualBounds = m_dualMode;

	if (player->isFlying() || player->getRollMode() || m_dualMode) {
		float top = m_maxPortalY;
		float bottom = m_minPortalY;

		float halfHeight = player->getGroundHeight() * 0.5f;
		float ceiling = top - halfHeight + scaleOffset;
		if (player->getPosition().y > ceiling) {
			if (player->getWasOnSlope() && player->getPosition().y > ceiling + 15)
				return 1;
			float diff = top - m_maxPortalY; // always 0 (PlayLayer subtracts its own section top here)
			bool hit;
			if (dualBounds && !player->getGravityFlipped()) {
				if (!player->isSafeFlip(0.2f) && !player->isSafeMode(0.2f))
					return 1;
				player->setPosition(ccp(player->getPosition().x, ceiling));
				player->pushDown();
				hit = -0.5f > diff;
			}
			else {
				player->setPosition(ccp(player->getPosition().x, ceiling));
				if (player->getYVelocity() > 0) {
					hit = -0.5f > diff;
					player->hitGround(player->getGravityFlipped() ? hit : true);
				}
				else
					hit = -0.5f > diff;
			}
			if (hit && player->getYVelocity() >= 0)
				player->specialGroundHit();
			player->setWasOnSlope(false);
		}
		else {
			float floor = halfHeight + bottom - scaleOffset;
			if (floor > player->getPosition().y) {
				if (player->getWasOnSlope() && floor - 15 > player->getPosition().y)
					return 1;
				float diff = bottom - m_minPortalY; // always 0 (PlayLayer subtracts its own section bottom here)
				bool hit;
				if (dualBounds && player->getGravityFlipped()) {
					if (!player->isSafeFlip(0.2f) && !player->isSafeMode(0.2f))
						return 1;
					player->setPosition(ccp(player->getPosition().x, floor));
					player->pushDown();
					hit = diff > 0.5f;
				}
				else {
					player->setPosition(ccp(player->getPosition().x, floor));
					hit = diff > 0.5f;
					player->hitGround(player->getGravityFlipped() ? true : hit);
				}
				if (hit && player->getYVelocity() <= 0)
					player->specialGroundHit();
				player->setWasOnSlope(false);
			}
		}
	}

	// solid blocks and hazards are collected and collided with after the triggers
	CCArray* solids = CCArray::create();
	CCArray* hazards = CCArray::create();
	// the binary keeps a reference to the player's cached rect (getObjectRect() returns CCRect& in 2.011)
	// and caches its edges; it re-reads them at the same points as below
	CCRect playerRect = player->getObjectRect();
	float playerMaxX = playerRect.getMaxX();
	float playerMinX = playerRect.getMinX();
	float playerMaxY = playerRect.getMaxY();
	float playerMinY = playerRect.getMinY();

	int section = sectionForPos(player->getPosition().x);
	for (int s = section - 1; s <= section + 1; s++) {
		if (s < 0 || (unsigned int)s >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (obj->getType() == Decoration || obj->m_groupDisabled || obj->m_isSleeping)
				continue;
			if (obj->getType() == Hazard) {
				hazards->addObject(obj);
				continue;
			}
			if (obj->getType() == unkKey143 || obj->getType() == None) {
				solids->addObject(obj);
				continue;
			}
			if (obj->hasBeenActivatedByPlayer(player))
				continue;

			CCRect objRect;
			if (obj->getType() == Slope)
				objRect = obj->getObjectRect(2, 2);
			else
				objRect = obj->getObjectRect();
			if (obj->getRadius() > 0) {
				if (!objectIntersectsCircle(player, obj))
					continue;
			}
			else if (objRect.getMinX() > playerMaxX || playerMinX > objRect.getMaxX()
				|| objRect.getMinY() > playerMaxY || playerMinY > objRect.getMaxY())
				continue;

			bool hit = true;
			if (obj->getIsOriented()) {
				OBB2D* objBox = obj->getOrientedBox();
				player->updateOrientedBox();
				OBB2D* playerBox = player->getOrientedBox();
				hit = objBox->overlaps1Way(playerBox) && playerBox->overlaps1Way(objBox);
			}
			if (obj->getType() == Slope)
				objRect = obj->getObjectRect(); // result unused
			if (!hit)
				continue;

			switch (obj->getType()) {
			case InvertGravityPortal:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				flipGravity(player, true, false);
				obj->activatedByPlayer(player);
				break;
			case NormalGravityPortal:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				flipGravity(player, false, false);
				obj->activatedByPlayer(player);
				break;
			case ShipPortal:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 5);
				obj->activatedByPlayer(player);
				break;
			case CubePortal:
				playerWillSwitchMode(player, obj);
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->toggleFlyMode(false);
				player->toggleBirdMode(false);
				player->toggleRollMode(false);
				player->toggleDartMode(false);
				player->toggleRobotMode(false);
				obj->activatedByPlayer(player);
				break;
			case YellowPad:
			case GravityPad: {
				player->setPortalP(obj->getPosition() + CCPoint(0, -10));
				obj->activatedByPlayer(player);
				float power = 1.0f;
				if (obj->getType() == GravityPad) {
					if (player->getFlyMode())
						power = 0.35f;
					else if (player->getBirdMode())
						power = 0.4f;
					else if (player->getRollMode())
						power = 0.7f;
					else
						power = 0.65f;
				}
				player->setPortalObject(obj);
				player->propellPlayer(power);
				break;
			}
			case unkKey67: {
				bool flip = !obj->isFacingDown();
				if (flip == player->getGravityFlipped())
					break;
				player->setPortalP(obj->getPosition() + CCPoint(0, -10));
				obj->activatedByPlayer(player);
				player->setPortalObject(obj);
				player->propellPlayer(0.8f);
				flipGravity(player, flip, true);
				break;
			}
			case unkKey36:
			case unkKey141:
			case unkKey84:
			case unkKey1022:
				player->setTouchedRing(obj);
				obj->powerOnObject();
				if (!player->isFlying())
					player->ringJump();
				break;
			case unkKey47:
				playerWillSwitchMode(player, obj);
				switchToRollMode(player, obj, false);
				obj->activatedByPlayer(player);
				break;
			case unkKey99:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->togglePlayerScale(false);
				obj->activatedByPlayer(player);
				break;
			case unkKey101:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->togglePlayerScale(true);
				obj->activatedByPlayer(player);
				break;
			case unkKey111:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 19);
				obj->activatedByPlayer(player);
				break;
			case unkKey660:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 26);
				obj->activatedByPlayer(player);
				break;
			case unkKey745:
				playerWillSwitchMode(player, obj);
				switchToRobotMode(player, obj, false);
				obj->activatedByPlayer(player);
				break;
			case unkTrigger:
				if (!obj->getTouchTriggered())
					break;
				switch (obj->getObjectKey()) {
				case 200:
					updateTimeMod(0.7f, false);
					break;
				case 201:
					updateTimeMod(0.9f, false);
					break;
				case 202:
					updateTimeMod(1.1f, false);
					break;
				case 203:
					updateTimeMod(1.3f, false);
					break;
				case 901:
					triggerMoveCommand((EffectGameObject*)obj);
					break;
				case 1268:
					obj->triggerActivated(); // called again below in the binary
					spawnGroup(((EffectGameObject*)obj)->getTargetID(), player->getPosition().x);
					break;
				case 1049:
					m_toggleDataDirty = true;
					generateToggleData(m_toggleTriggers);
					break;
				}
				obj->triggerActivated();
				break;
			case unkKey286:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleDualMode(obj, true, player, false);
				obj->triggerActivated();
				break;
			case unkKey287:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleDualMode(obj, false, player, false);
				obj->triggerActivated();
				break;
			case Slope:
				player->collidedWithSlope(dt, obj, false);
				playerRect = player->getObjectRect();
				playerMaxX = playerRect.getMaxX();
				playerMinX = playerRect.getMinX();
				playerMaxY = playerRect.getMaxY();
				playerMinY = playerRect.getMinY();
				break;
			case unkKey747: {
				TeleportPortalObject* portal = (TeleportPortalObject*)obj;
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				if (portal->getTargetPortal())
					portal->setPortalTargetY(portal->getTargetPortal()->getStartPos().y - portal->getStartPos().y);
				player->setPosition(CCPoint(player->getPosition().x, obj->getRealPosition().y + portal->getPortalTargetY()));
				playerRect = player->getObjectRect();
				playerMaxX = playerRect.getMaxX();
				playerMinX = playerRect.getMinX();
				playerMaxY = playerRect.getMaxY();
				playerMinY = playerRect.getMinY();
				obj->activatedByPlayer(player);
				// the binary passes a file-static CCPoint(0, 0)
				player->setLastGroundPos(CCPointZero);
				break;
			}
			default:
				break;
			}
		}
	}

	// moving-object test only while standing on something the player stuck to
	bool testMoving = false;
	if (player->getLastGroundObject())
		testMoving = player->getDidStick();
	playerRect = player->getObjectRect();
	playerMaxX = playerRect.getMaxX();
	playerMinX = playerRect.getMinX();
	playerMaxY = playerRect.getMaxY();
	playerMinY = playerRect.getMinY();
	// last solid first
	for (unsigned int i = 0; i < solids->count(); i++) {
		GameObject* obj = (GameObject*)solids->objectAtIndex(solids->count() - 1 - i);
		if (obj->getGroupDisabled())
			continue;
		CCRect objRect = obj->getObjectRect();
		if (testMoving && obj->getGroupCount() > 0)
			testMoving = !player->testForMoving(dt, obj);
		if (objRect.getMinX() > playerMaxX || playerMinX > objRect.getMaxX()
			|| objRect.getMinY() > playerMaxY || playerMinY > objRect.getMaxY())
			continue;
		player->collidedWithObject(dt, obj);
		playerRect = player->getObjectRect();
		playerMaxX = playerRect.getMaxX();
		playerMinX = playerRect.getMinX();
		playerMaxY = playerRect.getMaxY();
		playerMinY = playerRect.getMinY();
	}
	solids->removeAllObjects();

	playerRect = player->getObjectRect();
	playerMaxX = playerRect.getMaxX();
	playerMinX = playerRect.getMinX();
	playerMaxY = playerRect.getMaxY();
	playerMinY = playerRect.getMinY();
	player->updateOrientedBox();
	for (unsigned int i = 0; i < hazards->count(); i++) {
		GameObject* hazard = (GameObject*)hazards->objectAtIndex(i);
		CCRect hazardRect = hazard->getObjectRect();
		if (hazard->getRadius() > 0) {
			if (!objectIntersectsCircle(player, hazard))
				continue;
		}
		else if (hazardRect.getMinX() > playerMaxX || playerMinX > hazardRect.getMaxX()
			|| hazardRect.getMinY() > playerMaxY || playerMinY > hazardRect.getMaxY())
			continue;
		if (hazard->getIsOriented()) {
			OBB2D* hazardBox = hazard->getOrientedBox();
			OBB2D* playerBox = player->getOrientedBox();
			if (!hazardBox->overlaps1Way(playerBox) || !playerBox->overlaps1Way(hazardBox))
				continue;
		}
		return 1;
	}
	hazards->removeAllObjects();
	player->postCollision(dt);
	return 0;
}

// 0x29c110
void LevelEditorLayer::willSwitchToMode(int mode, PlayerObject* player)
{
	if (mode == 5) {
		player->toggleRollMode(false);
		player->toggleBirdMode(false);
		player->toggleDartMode(false);
		player->toggleRobotMode(false);
		return;
	}
	player->toggleFlyMode(false);
	if (mode == 16) {
		player->toggleBirdMode(false);
		player->toggleDartMode(false);
		player->toggleRobotMode(false);
		return;
	}
	player->toggleRollMode(false);
	if (mode == 19) {
		player->toggleDartMode(false);
		player->toggleRobotMode(false);
		return;
	}
	player->toggleBirdMode(false);
	if (mode == 26) {
		player->toggleRobotMode(false);
		return;
	}
	player->toggleDartMode(false);
	if (mode == 27)
		return;
	player->toggleRobotMode(false);
}

// 0x29bb90
void LevelEditorLayer::checkSpawnObjects()
{
	while (m_spawnObjects->count()) {
		EffectGameObject* obj = (EffectGameObject*)m_spawnObjects->objectAtIndex(0);
		if (!(m_player->getPosition().x > obj->getSpawnXPos()))
			return;
		if (!obj->getGroupDisabled())
			triggerMoveCommand(obj);
		m_spawnObjects->removeObjectAtIndex(0, true);
	}
}

// 0x29baa0
void LevelEditorLayer::triggerMoveCommand(EffectGameObject* obj)
{
	m_levelSettings->getColorManager()->createMoveCommand(obj->getMoveCommandPos(), obj->getTargetID(),
		obj->getEffectDuration(), obj->getMoveCommandEasing(), obj->getMoveLockX(), obj->getMoveLockY());
}

// 0x29bc40
void LevelEditorLayer::spawnGroup(int group, float spawnPos)
{
	if (group <= 0)
		return;
	CCArray* objects = getGroup(group);
	if (objects->count() > 1)
		qsort(objects->data->arr, objects->data->num, sizeof(CCObject*), xCompReal);

	int order = 0;
	CCObject* item;
	CCARRAY_FOREACH(objects, item) {
		EffectGameObject* obj = (EffectGameObject*)item;
		if (!obj->getSpawnedByTrigger() || !obj->getIsTriggerSaved() || obj->hasBeenActivated())
			continue;
		obj->triggerActivated();
		obj->setEffectOrder(order++);
		if (obj->getObjectKey() == 901)
			triggerMoveCommand(obj);
		if (obj->getEffectSpawnPos() == spawnPos)
			continue;
		obj->setEffectSpawnPos(spawnPos);
		switch (obj->getObjectKey()) {
		case 899:
		case 900:
		case 915:
		case 105:
		case 744:
		case 29:
		case 30:
			m_colorTriggersDirty = true;
			break;
		case 1006:
			m_pulseTriggersDirty = true;
			break;
		case 1007:
			m_alphaTriggersDirty = true;
			break;
		case 1049:
			m_toggleTriggersDirty = true;
			m_toggleDataDirty = true;
			break;
		case 1268:
			m_spawnTriggersDirty = true;
			break;
		}
	}
}

// 0x29a790
CCArray* LevelEditorLayer::getGroup(int group)
{
	if (!m_groups[group]) {
		m_groups[group] = CCArray::create();
		m_groups[group]->retain();
	}
	return m_groups[group];
}

// 0x29a8f0
void LevelEditorLayer::addToGroup(GameObject* obj, int group)
{
	CCArray* objects = getGroup(group);
	if (!objects->containsObject(obj))
		objects->addObject(obj);
}

// 0x29a960
void LevelEditorLayer::addToGroup(GameObject* obj)
{
	for (int i = 0; i < obj->getGroupCount(); i++)
		addToGroup(obj, obj->getGroupID(i));
}

// 0x29a800
void LevelEditorLayer::removeFromGroup(GameObject* obj, int group)
{
	getGroup(group)->removeObject(obj, true);
	if (obj->getGroupCount() <= 0)
		obj->resetGroupDisabled();
}

// 0x29a880
void LevelEditorLayer::removeFromGroup(GameObject* obj)
{
	for (int i = 0; i < obj->getGroupCount(); i++)
		removeFromGroup(obj, obj->getGroupID(i));
}

// 0x29b5e0
void LevelEditorLayer::recreateGroups()
{
	for (int i = 0; i < 1101; i++) {
		if (m_groups[i]) {
			m_groups[i]->release();
			m_groups[i] = nullptr;
		}
	}
	CCArray* objects = getAllObjects();
	for (unsigned int i = 0; i < objects->count(); i++)
		addToGroup((GameObject*)objects->objectAtIndex(i));
}

// 0x29a650
void LevelEditorLayer::resetObjectVector()
{
	for (int i = 0; i < 1101; i++)
		m_objectVector[i] = nullptr;
}

// 0x29a670
void LevelEditorLayer::addObjectsRecursiveFromArray(CCArray* objects, int colorID)
{
	CCArray* children = m_colorObjects[colorID];
	if (!children)
		return;
	m_colorObjects[colorID] = nullptr;
	for (unsigned int i = 0; i < children->count(); i++) {
		GameObject* obj = (GameObject*)children->objectAtIndex(i);
		objects->addObject(obj);
		addObjectsRecursiveFromArray(objects, obj->getColorIndex());
	}
}

// 0x29be90
void LevelEditorLayer::dirtifyTriggers()
{
	m_toggleTriggersDirty = true;
	m_toggleDataDirty = true;
	m_colorTriggersDirty = true;
	m_pulseTriggersDirty = true;
	m_alphaTriggersDirty = true;
	m_spawnTriggersDirty = true;
}

// 0x2a3660
float LevelEditorLayer::timeForXPos(float xPos)
{
	return m_gridLayer->timeForXPos(xPos);
}

// 0x29ef90
bool LevelEditorLayer::canPasteState()
{
	return m_copyStateObject != nullptr;
}

// 0x29efa0
void LevelEditorLayer::copyObjectState(GameObject* obj)
{
	if (!obj)
		return;
	if (!m_copyStateObject) {
		m_copyStateObject = GameObject::createWithKey(207);
		m_copyStateObject->customSetup();
		m_copyStateObject->addColorSprite();
		m_copyStateObject->setupCustomSprites();
		m_copyStateObject->retain();
	}
	m_copyStateObject->duplicateColorMode(obj);
	m_copyStateObject->duplicateAttributes(obj);
}

// 0x29b800
void LevelEditorLayer::updateLevelFont(int fontID)
{
	if (m_levelSettings->getFontIdx() == fontID)
		return;

	CCArray* textObjects = CCArray::create();
	CCArray* objects = getAllObjects();
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if (obj->getObjectKey() == 914)
			textObjects->addObject(obj);
	}

	CCTexture2D* defaultTexture = CCTextureCache::sharedTextureCache()->addImage("bigFont.png", false);
	for (unsigned int i = 0; i < textObjects->count(); i++) {
		GameObject* obj = (GameObject*)textObjects->objectAtIndex(i);
		obj->deactivateObject(true);
		obj->removeAllChildren();
		obj->setTexture(defaultTexture);
	}

	m_batchNodeText->removeFromParent();
	m_batchNodeText = nullptr;
	m_batchNodeAddText->removeFromParent();
	m_batchNodeAddText = nullptr;
	m_levelSettings->setFontIdx(fontID);
	CCTexture2D* fontTexture = CCTextureCache::sharedTextureCache()->addImage(GameManager::sharedState()->getFontTexture(fontID), false);
	createTextLayers();

	for (unsigned int i = 0; i < textObjects->count(); i++) {
		GameObject* obj = (GameObject*)textObjects->objectAtIndex(i);
		obj->setTexture(fontTexture);
		obj->updateTextObject(obj->getTextBlockString(), false);
		obj->setNeedsUpdateColor(true);
		obj->setObjectColor(ccc3(255, 255, 255));
	}
}

// 0x29f050
void LevelEditorLayer::pasteColorState(GameObject* obj, CCArray* objects)
{
	if (!m_copyStateObject)
		return;
	if (obj) {
		obj->duplicateColorMode(m_copyStateObject);
		return;
	}
	if (!objects)
		return;
	CCObject* item;
	CCARRAY_FOREACH(objects, item)
		((GameObject*)item)->duplicateColorMode(m_copyStateObject);
}

// 0x29f100
void LevelEditorLayer::pasteAtributeState(GameObject* obj, CCArray* objects)
{
	if (!m_copyStateObject)
		return;
	if (obj) {
		obj->duplicateAttributes(m_copyStateObject);
		return;
	}
	if (!objects)
		return;
	CCObject* item;
	CCARRAY_FOREACH(objects, item)
		((GameObject*)item)->duplicateAttributes(m_copyStateObject);
}

// 0x299700 (marks the trigger lists of a moved trigger dirty)
void LevelEditorLayer::objectMoved(GameObject* obj)
{
	switch (obj->getObjectKey()) {
	case 29:
	case 30:
	case 105:
	case 744:
	case 899:
	case 900:
	case 915:
		m_colorTriggersDirty = true;
		break;
	case 1006:
		m_pulseTriggersDirty = true;
		break;
	case 1007:
		m_alphaTriggersDirty = true;
		break;
	case 1049:
		m_toggleTriggersDirty = true;
		m_toggleDataDirty = true;
		break;
	case 1268:
		m_spawnTriggersDirty = true;
		break;
	case 22: case 23: case 24: case 25: case 26: case 27: case 28:
	case 31: case 32: case 33:
	case 56: case 57: case 58: case 59:
	case 901:
		break;
	default:
		return;
	}
	m_gridLayer->setEffectSortDirty(true);
}

// 0x29b670
void LevelEditorLayer::resetMovingObjects()
{
	CCArray* objects = getAllObjects();
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->setTempOffset(0, 0);
		obj->setPosition(obj->getRealPosition());
		int oldSection = obj->getSectionIdx();
		if (sectionForPos(obj->getRealPosition().x) != oldSection)
			reorderObjectSection(obj);
		int newSection = obj->getSectionIdx();
		if (newSection == oldSection)
			continue;
		// moved out of the visible sections: hide it and let updateVisibility deactivate it
		if (newSection >= m_lastStartSection && newSection <= m_lastEndSection)
			continue;
		if (oldSection < m_lastStartSection || oldSection > m_lastEndSection)
			continue;
		if (!m_activatedObjects->containsObject(obj))
			m_activatedObjects->addObject(obj);
		obj->setShouldHide(true);
	}
}

// 0x299eb0
void LevelEditorLayer::updateEditorMode()
{
	m_previewMode = GameManager::sharedState()->getGameVariable("0036");
	m_reorderObjects = true;
	m_bgSprite->setColor(ccc3(166, 166, 166));
	m_groundLayer->updateGround01Color(ccc3(166, 166, 166));
	m_groundLayer->updateGround02Color(ccc3(166, 166, 166));
	m_groundLayer->getLine()->setColor(ccc3(225, 225, 225));
	m_groundLayer->getLine()->setOpacity(255);
	m_groundLayer->updateLineBlend(m_previewMode ? shouldBlend(1002) : false);

	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			obj->updateStartValues();
			obj->resetObject();
		}
	}

	if (m_previewMode)
		return;
	CCArray* objects = getAllObjects();
	for (unsigned int i = 0; i < objects->count(); i++)
		((GameObject*)objects->objectAtIndex(i))->setNeedsUpdateColor(true);
}

// 0x299830
int LevelEditorLayer::getNextFreeGroupID()
{
	CCDictionary* usedIDs = CCDictionary::create();
	CCNode* marker = CCNode::create();
	CCArray* objects = getAllObjects();
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		for (int g = 0; g < obj->getGroupCount(); g++) {
			int group = obj->getGroupID(g);
			if (!usedIDs->objectForKey(group))
				usedIDs->setObject(marker, group);
		}
		int key = obj->getObjectKey();
		if (key != 1006 && key != 1007 && key != 1049 && key != 1268)
			continue;
		// pulse triggers only count when they target a group
		if (obj->getObjectKey() == 1006 && ((EffectGameObject*)obj)->getPulseTargetType() != 1)
			continue;
		int target = ((EffectGameObject*)obj)->getTargetID();
		if (!usedIDs->objectForKey(target))
			usedIDs->setObject(marker, target);
	}

	int id = 1;
	while (usedIDs->objectForKey(id)) {
		if (id + 1 == 1001)
			return id;
		id++;
	}
	return id;
}

// 0x299a00
int LevelEditorLayer::getNextColorChannel()
{
	CCDictionary* usedIDs = CCDictionary::create();
	CCNode* marker = CCNode::create();
	CCArray* objects = getAllObjects();
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		int mainMode = obj->getMainColorMode();
		int secondaryMode = obj->getSecondaryColorMode();
		if (mainMode <= 999 && !usedIDs->objectForKey(mainMode))
			usedIDs->setObject(marker, mainMode);
		if (secondaryMode <= 999 && !usedIDs->objectForKey(secondaryMode))
			usedIDs->setObject(marker, secondaryMode);
	}
	for (unsigned int i = 0; i < m_colorTriggers->count(); i++) {
		GameObject* obj = (GameObject*)m_colorTriggers->objectAtIndex(i);
		int colorID = obj->getColorIndex();
		if (colorID <= 999 && !usedIDs->objectForKey(colorID))
			usedIDs->setObject(marker, colorID);
	}

	// first channel no object uses that is unset or still at its defaults
	int id = 1;
	while (true) {
		if (!usedIDs->objectForKey(id)) {
			GJEffectManager* manager = m_levelSettings->getColorManager();
			if (!manager->colorExists(id))
				break;
			ColorAction* action = m_levelSettings->getColorManager()->getColorAction(id);
			if (action->getFromColor().r == 255 && action->getFromColor().g == 255 && action->getFromColor().b == 255
				&& action->getFromOpacity() == 1.0f
				&& action->getInheritColorIndex() == 0
				&& !action->getBlend()
				&& action->getCustom() <= 0)
				break;
		}
		if (id + 1 == 1001)
			break;
		id++;
	}
	return id > 999 ? 999 : id;
}

// 0x299c90
void LevelEditorLayer::resetUnusedColorChannels()
{
	CCDictionary* usedIDs = CCDictionary::create();
	CCNode* marker = CCNode::create();
	CCArray* objects = getAllObjects();
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		int mainMode = obj->getMainColorMode();
		int secondaryMode = obj->getSecondaryColorMode();
		if (mainMode <= 999 && !usedIDs->objectForKey(mainMode))
			usedIDs->setObject(marker, mainMode);
		if (secondaryMode <= 999 && !usedIDs->objectForKey(secondaryMode))
			usedIDs->setObject(marker, secondaryMode);
	}
	for (unsigned int i = 0; i < m_colorTriggers->count(); i++) {
		GameObject* obj = (GameObject*)m_colorTriggers->objectAtIndex(i);
		int colorID = obj->getColorIndex();
		if (colorID <= 999 && !usedIDs->objectForKey(colorID))
			usedIDs->setObject(marker, colorID);
	}

	CCDictionary* colorActions = m_levelSettings->getColorManager()->m_colorActions;
	CCDictElement* element;
	CCDICT_FOREACH(colorActions, element) {
		int colorID = ((ColorAction*)element->getObject())->getIndex();
		if (colorID >= 1 && colorID <= 999 && !usedIDs->objectForKey(colorID))
			m_levelSettings->getColorManager()->removeColorAction(colorID);
	}
}

// 0x2a6410
void LevelEditorLayer::updateGameObjects()
{
	m_levelSettings->getColorManager()->resetEffects();
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float posX = m_gameLayer->convertToNodeSpace(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f)).x;
	if (m_playerState == 1) {
		posX = m_player->getPosition().x;
	} else if (m_playerState == 0) {
		// TODO(DrawGridLayer::getLastMusicX): needed here (DrawGridLayer vtable 0x228)
		if (m_uiLayer->getMusicGuideActive() && m_gridLayer->getLastMusicX() > 0.0f)
			posX = m_gridLayer->getLastMusicX();
	}

	if (m_toggleTriggersDirty) {
		qsort(m_toggleTriggers->data->arr, m_toggleTriggers->data->num, sizeof(CCObject*), xComp2);
		m_toggleTriggersDirty = false;
	}
	if (m_toggleDataDirty) {
		generateToggleData(m_toggleTriggers);
		unk_0x17c = true;
	}

	for (int i = 0; i < 1101; i++)
		unk_0x2a4[i] = false;

	for (unsigned int i = 0; i < m_toggleTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)m_toggleTriggers->objectAtIndex(i);
		unk_0x2a4[obj->getTargetID()] = true;
		bool triggered = obj->getTouchTriggered() ? true : obj->getSpawnedByTrigger();
		float spawnX = obj->spawnXPosition();
		if (posX >= spawnX) {
			if (triggered && !obj->hasBeenActivated())
				continue;
		} else if (triggered) {
			if (!obj->hasBeenActivated())
				continue;
		} else {
			if (spawnX - 30.0f > posX)
				break;
			continue;
		}
		if (!triggered && isGroupDisabledForObject(obj))
			continue;
		m_levelSettings->getColorManager()->toggleGroup(obj->getTargetID(), obj->getEnableGroup());
	}

	if (unk_0x17c)
		fullUpdateDisabledGroups();
	else
		fastUpdateDisabledGroups();
	if (m_previewMode)
		updateLevelColors();
}

// 0x2a3690
void LevelEditorLayer::updateLevelColors()
{
	resetObjectVector();
	CCDictionary* colorActions = m_levelSettings->getColorManager()->m_colorActions;
	CCDictElement* element;
	CCDICT_FOREACH(colorActions, element) {
		ColorAction* action = (ColorAction*)element->getObject();
		action->setIgnore(false);
		m_levelSettings->getColorManager()->getColorSprite(action->getIndex());
	}

	// channels that were blending before this update
	CCDictionary* blendIDs = CCDictionary::create();
	CCDictionary* colorSprites = m_levelSettings->getColorManager()->m_colorSprites;
	CCArray* keys = colorSprites->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		int key = ((CCInteger*)keys->objectAtIndex(i))->getValue();
		if (((CCNode*)colorSprites->objectForKey(key))->getTag() == 1)
			blendIDs->setObject(unk_0x1b0, key);
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float posX = m_gameLayer->convertToNodeSpace(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f)).x;
	if (m_playerState == 1) {
		posX = m_player->getPosition().x;
	} else if (m_playerState == 0) {
		// TODO(DrawGridLayer::getLastMusicX): needed here (DrawGridLayer vtable 0x228)
		if (m_uiLayer->getMusicGuideActive() && m_gridLayer->getLastMusicX() > 0.0f)
			posX = m_gridLayer->getLastMusicX();
	}
	float time = m_gridLayer->timeForXPos(posX);

	CCArray* sprites = m_levelSettings->getColorManager()->getAllColorSprites();
	for (unsigned int i = 0; i < sprites->count(); i++) {
		ColorActionSprite* sprite = (ColorActionSprite*)sprites->objectAtIndex(i);
		sprite->setColor(ccWHITE);
		sprite->setActiveColor(ccWHITE);
		sprite->setOpacity(255);
		sprite->setTag(0);
	}
	m_levelSettings->getColorManager()->getColorSprite(1005)->setColor(m_player->getGlowColor1());
	m_levelSettings->getColorManager()->getColorSprite(1006)->setColor(m_player->getGlowColor2());

	CCDictElement* actionElement;
	CCDICT_FOREACH(colorActions, actionElement) {
		ColorAction* action = (ColorAction*)actionElement->getObject();
		action->setCurrentOpacity(action->getFromOpacity());
		ColorActionSprite* sprite = m_levelSettings->getColorManager()->getColorSprite(action->getIndex());
		ccColor3B color = action->getFromColor();
		if (action->getCustom() == 1)
			color = m_player->getGlowColor1();
		else if (action->getCustom() == 2)
			color = m_player->getGlowColor2();
		sprite->setColor(color);
		sprite->setActiveColor(color);
		sprite->setOpacity((GLubyte)(int)(255.0f * action->getFromOpacity()));
		sprite->setTag(action->getBlend());
	}
	m_levelSettings->getColorManager()->processInheritedColors();

	// color triggers the position has reached, chained per channel through NextObject
	if (m_colorTriggersDirty) {
		qsort(m_colorTriggers->data->arr, m_colorTriggers->data->num, sizeof(CCObject*), xComp2);
		m_colorTriggersDirty = false;
	}
	CCArray* activeTriggers = CCArray::create();
	for (unsigned int i = 0; i < m_colorTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)m_colorTriggers->objectAtIndex(i);
		bool triggered = obj->getTouchTriggered() ? true : obj->getSpawnedByTrigger();
		float spawnX = obj->spawnXPosition();
		if (posX >= spawnX) {
			if (triggered ? !obj->hasBeenActivated() : isGroupDisabledForObject(obj))
				continue;
		} else if (triggered) {
			if (!obj->hasBeenActivated())
				continue;
		} else {
			if (spawnX - 30.0f > posX)
				break;
			continue;
		}
		int colorIdx = obj->getColorIndex();
		obj->setNextObject(nullptr);
		EffectGameObject* last = (EffectGameObject*)m_objectVector[colorIdx];
		if (last)
			last->setNextObject(obj);
		m_objectVector[colorIdx] = obj;
		activeTriggers->addObject(obj);
	}
	resetObjectVector();

	for (unsigned int k = 0; k < activeTriggers->count(); k++) {
		EffectGameObject* obj = (EffectGameObject*)activeTriggers->objectAtIndex(k);
		int colorIdx = obj->getColorIndex();
		ColorActionSprite* sprite = m_levelSettings->getColorManager()->getColorSprite(colorIdx);
		GJEffectManager* manager = m_levelSettings->getColorManager();
		float startTime = timeForXPos(obj->spawnXPosition());
		float duration = obj->getEffectDuration();
		ccColor3B toColor = obj->getTintColor();
		ccColor3B fromColor = sprite->getColor();
		float fromOpacity = (float)sprite->getOpacity();
		float toOpacity = obj->getTargetOpacity() * 255.0f;
		if (obj->getCopyPlayerColor1())
			toColor = m_player->getGlowColor1();
		else if (obj->getCopyPlayerColor2())
			toColor = m_player->getGlowColor2();
		if (obj->getCopyColorIdx() != 0 && !obj->getNextObject()) {
			obj->setWasProcessed(false);
			unk_0x1ac->addObject(obj);
		}
		float endTime = time;
		if (EffectGameObject* next = obj->getNextObject()) {
			float nextTime = timeForXPos(next->spawnXPosition());
			endTime = nextTime < time ? nextTime : time;
		}

		int copyID = 0;
		if (!m_objectVector[colorIdx] && manager->colorExists(colorIdx)) {
			ColorAction* action = manager->getColorAction(colorIdx);
			if (action->getInheritColorIndex() != 0) {
				copyID = action->getInheritColorIndex();
				fromColor = manager->activeColorForIndex(action->getInheritColorIndex());
				if (action->getCopyOpacity())
					fromOpacity = manager->activeOpacityForIndex(action->getInheritColorIndex()) * 255.0f;
			}
		}

		float maxProgress = 1.0f;
		if (obj->getCopyColorIdx() != 0) {
			// TODO: the binary looks the copied channel's trigger up with copyID (the inherited index found above, else 0),
			// not with obj->getCopyColorIdx(); kept as is
			EffectGameObject* copyObj = (EffectGameObject*)m_objectVector[copyID];
			if (!copyObj) {
				toColor = manager->activeColorForIndex(obj->getCopyColorIdx());
				if (obj->getCopyOpacity())
					toOpacity = obj->getTargetOpacity() * manager->activeOpacityForIndex(obj->getCopyColorIdx()) * 255.0f;
			} else if (copyObj->getEffectDuration() <= 0) {
				toColor = copyObj->getToColor();
				if (obj->getCopyOpacity())
					toOpacity = copyObj->getToOpacity();
			} else {
				float p = MIN((endTime - copyObj->getStartTime()) / copyObj->getEffectDuration(), maxProgress);
				toColor = GameToolbox::multipliedColorValue(copyObj->getFromColor(), copyObj->getToColor(), p);
				if (obj->getCopyOpacity())
					toOpacity = (maxProgress - p) * copyObj->getFromOpacity() + copyObj->getToOpacity() * p;
			}
			toColor = GameToolbox::transformColor(toColor, obj->getHSVValue());
		} else {
			// the previous trigger on this channel copied another channel: work out where it had got to
			EffectGameObject* prev = (EffectGameObject*)m_objectVector[colorIdx];
			if (prev)
				copyID = prev->getCopyColorIdx();
			if (copyID != 0) {
				EffectGameObject* copyObj = (EffectGameObject*)m_objectVector[copyID];
				ccColor3B copyColor;
				float copyOpacity;
				if (!copyObj) {
					copyColor = manager->activeColorForIndex(copyID);
					copyOpacity = manager->activeOpacityForIndex(copyID);
				} else if (copyObj->getEffectDuration() <= 0) {
					copyColor = copyObj->getToColor();
					copyOpacity = copyObj->getToOpacity();
				} else {
					float p = MIN((startTime - copyObj->getStartTime()) / copyObj->getEffectDuration(), maxProgress);
					copyColor = GameToolbox::multipliedColorValue(copyObj->getFromColor(), copyObj->getToColor(), p);
					copyOpacity = (maxProgress - p) * copyObj->getFromOpacity() + copyObj->getToOpacity() * p;
				}
				if (!prev) {
					fromColor = copyColor;
				} else {
					bool prevCopyOpacity = prev->getCopyOpacity();
					if (prev->getEffectDuration() <= 0) {
						fromColor = copyColor;
						if (prevCopyOpacity)
							fromOpacity = copyOpacity;
					} else {
						float p = MIN((startTime - prev->getStartTime()) / prev->getEffectDuration(), maxProgress);
						fromColor = GameToolbox::multipliedColorValue(prev->getFromColor(), copyColor, p);
						if (prevCopyOpacity)
							fromOpacity = (maxProgress - p) * prev->getFromOpacity() + copyOpacity * p;
					}
				}
			}
		}

		float progress = MIN((endTime - startTime) / duration, maxProgress);
		ccColor3B color = GameToolbox::multipliedColorValue(fromColor, toColor, progress);
		sprite->setColor(color);
		sprite->setActiveColor(color);
		sprite->setOpacity((GLubyte)(int)((maxProgress - progress) * fromOpacity + progress * toOpacity));
		m_objectVector[obj->getColorIndex()] = obj;
		obj->setFromColor(fromColor);
		obj->setToColor(toColor);
		obj->setFromOpacity(fromOpacity);
		obj->setToOpacity(toOpacity);
		obj->setStartTime(startTime);
		obj->setNextObject(nullptr);
		sprite->setTag(obj->getCustomColorBlend());
		ColorAction* action = m_levelSettings->getColorManager()->getColorAction(colorIdx);
		if (action)
			action->setIgnore(true);
	}

	// copy-color triggers (the last on their channel): follow the channels they copy, then whatever copies them
	resetObjectVector();
	for (int i = 0; i < 1101; i++)
		m_colorObjects[i] = nullptr;
	for (unsigned int k = 0; k < unk_0x1ac->count(); k++) {
		EffectGameObject* obj = (EffectGameObject*)unk_0x1ac->objectAtIndex(k);
		obj->setWasProcessed(true);
		int colorIdx = obj->getColorIndex();
		ColorActionSprite* sprite = m_levelSettings->getColorManager()->getColorSprite(colorIdx);
		GJEffectManager* manager = m_levelSettings->getColorManager();
		float startTime = obj->getStartTime();
		float duration = obj->getEffectDuration();
		ccColor3B toColor = manager->activeColorForIndex(obj->getCopyColorIdx());
		ccColor3B fromColor = obj->getFromColor();
		float fromOpacity = obj->getFromOpacity();
		float toOpacity = obj->getToOpacity();
		if (obj->getCopyOpacity())
			toOpacity = obj->getTargetOpacity() * manager->activeOpacityForIndex(obj->getCopyColorIdx()) * 255.0f;
		toColor = GameToolbox::transformColor(toColor, obj->getHSVValue());
		float progress = MIN((time - startTime) / duration, 1.0f);
		ccColor3B color = GameToolbox::multipliedColorValue(fromColor, toColor, progress);
		sprite->setColor(color);
		sprite->setActiveColor(color);
		sprite->setOpacity((GLubyte)(int)((1.0f - progress) * fromOpacity + progress * toOpacity));
		obj->setFromColor(fromColor);
		obj->setToColor(toColor);
		obj->setFromOpacity(fromOpacity);
		obj->setToOpacity(toOpacity);
		obj->setStartTime(startTime);
		obj->setNextObject(nullptr);
		sprite->setTag(obj->getCustomColorBlend());
		ColorAction* action = m_levelSettings->getColorManager()->getColorAction(colorIdx);
		if (action)
			action->setIgnore(true);

		CCArray* copiers = m_colorObjects[obj->getCopyColorIdx()];
		if (!copiers) {
			copiers = CCArray::create();
			m_colorObjects[obj->getCopyColorIdx()] = copiers;
		}
		copiers->addObject(obj);
		if (!unk_0x1a8->objectForKey(colorIdx)) {
			CCArray* dependents = m_colorObjects[colorIdx];
			if (dependents) {
				bool added = false;
				for (unsigned int j = 0; j < dependents->count(); j++) {
					EffectGameObject* dependent = (EffectGameObject*)dependents->objectAtIndex(j);
					if (dependent->getWasProcessed()) {
						dependent->setWasProcessed(false);
						unk_0x1ac->addObject(dependent);
						added = true;
					}
				}
				if (added)
					unk_0x1a8->setObject(unk_0x1b0, colorIdx);
			}
		}
	}

	// pulse triggers
	if (m_pulseTriggersDirty) {
		qsort(m_pulseTriggers->data->arr, m_pulseTriggers->data->num, sizeof(CCObject*), xComp2);
		m_pulseTriggersDirty = false;
	}
	unk_0x1ac->removeAllObjects();
	for (unsigned int i = 0; i < m_pulseTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)m_pulseTriggers->objectAtIndex(i);
		bool triggered = obj->getTouchTriggered() ? true : obj->getSpawnedByTrigger();
		float spawnX = obj->spawnXPosition();
		if (posX >= spawnX) {
			if (triggered ? !obj->hasBeenActivated() : isGroupDisabledForObject(obj))
				continue;
		} else if (triggered) {
			if (!obj->hasBeenActivated())
				continue;
		} else {
			if (spawnX - 30.0f > posX)
				break;
			continue;
		}
		float delta = time - m_gridLayer->timeForXPos(obj->spawnXPosition());
		if (!(PulseEffectAction::valueForDelta(delta, obj->getFadeInTime(), obj->getHoldTime(), obj->getFadeOutTime()) > 0))
			continue;
		PulseEffectAction* pulse = m_levelSettings->getColorManager()->runPulseEffect(obj->getTargetID(), obj->getPulseTargetType() == 1,
			obj->getFadeInTime(), obj->getHoldTime(), obj->getFadeOutTime(),
			obj->getPulseMode() == 0 ? kPulseEffectTypeColor : kPulseEffectTypeHSV, obj->getTintColor(), obj->getHSVValue(),
			obj->getCopyColorIdx(), obj->getGroupMainOnly(), obj->getGroupSecondaryOnly());
		pulse->step(delta);
		if (obj->getPulseTargetType() == 0 && m_colorObjects[obj->getTargetID()])
			addObjectsRecursiveFromArray(unk_0x1ac, obj->getTargetID());
	}
	m_levelSettings->getColorManager()->processColors();

	// copy-color triggers whose source channel a pulse changed
	for (unsigned int k = 0; k < unk_0x1ac->count(); k++) {
		EffectGameObject* obj = (EffectGameObject*)unk_0x1ac->objectAtIndex(k);
		int colorIdx = obj->getColorIndex();
		ColorActionSprite* sprite = m_levelSettings->getColorManager()->getColorSprite(colorIdx);
		GJEffectManager* manager = m_levelSettings->getColorManager();
		float startTime = obj->getStartTime();
		float duration = obj->getEffectDuration();
		ccColor3B toColor = manager->activeColorForIndex(obj->getCopyColorIdx());
		ccColor3B fromColor = obj->getFromColor();
		float fromOpacity = obj->getFromOpacity();
		float toOpacity = obj->getToOpacity();
		toColor = GameToolbox::transformColor(toColor, obj->getHSVValue());
		float progress = MIN((time - startTime) / duration, 1.0f);
		ccColor3B color = GameToolbox::multipliedColorValue(fromColor, toColor, progress);
		sprite->setColor(color);
		sprite->setActiveColor(color);
		sprite->setOpacity((GLubyte)(int)((1.0f - progress) * fromOpacity + progress * toOpacity));
		ColorAction* action = m_levelSettings->getColorManager()->getColorAction(colorIdx);
		if (action)
			action->setIgnore(true);
	}

	// alpha triggers
	if (m_alphaTriggersDirty) {
		qsort(m_alphaTriggers->data->arr, m_alphaTriggers->data->num, sizeof(CCObject*), xComp2);
		m_alphaTriggersDirty = false;
	}
	resetObjectVector();
	for (unsigned int i = 0; i < m_alphaTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)m_alphaTriggers->objectAtIndex(i);
		bool triggered = obj->getTouchTriggered() ? true : obj->getSpawnedByTrigger();
		float spawnX = obj->spawnXPosition();
		if (posX >= spawnX) {
			if (triggered ? !obj->hasBeenActivated() : isGroupDisabledForObject(obj))
				continue;
		} else if (triggered) {
			if (!obj->hasBeenActivated())
				continue;
		} else {
			if (spawnX - 30.0f > posX)
				break;
			continue;
		}
		EffectGameObject* prev = (EffectGameObject*)m_objectVector[obj->getTargetID()];
		if (prev)
			calculateOpacityValues(prev, obj, time, m_levelSettings->getColorManager());
		m_objectVector[obj->getTargetID()] = obj;
	}
	for (int i = 0; i < 1101; i++) {
		EffectGameObject* obj = (EffectGameObject*)m_objectVector[i];
		if (obj)
			calculateOpacityValues(obj, nullptr, time, m_levelSettings->getColorManager());
	}
	m_levelSettings->getColorManager()->updateActiveOpacityEffects();

	// channels whose blending changed get their objects re-parented (updateVisibility)
	keys = colorSprites->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		int key = ((CCInteger*)keys->objectAtIndex(i))->getValue();
		int tag = ((CCNode*)colorSprites->objectForKey(key))->getTag();
		if ((tag == 1) != (blendIDs->objectForKey(key) != nullptr))
			m_changedColors->setObject(unk_0x1b0, key);
	}

	m_bgSprite->setColor(m_levelSettings->getColorManager()->activeColorForIndex(1000));
	if (m_groundLayer) {
		m_groundLayer->updateGround01Color(m_levelSettings->getColorManager()->activeColorForIndex(1001));
		m_groundLayer->updateGround02Color(m_levelSettings->getColorManager()->activeColorForIndex(1009));
		m_groundLayer->getLine()->setColor(m_levelSettings->getColorManager()->activeColorForIndex(1002));
		float lineOpacity = m_levelSettings->getColorManager()->activeOpacityForIndex(1002);
		m_groundLayer->getLine()->setOpacity((GLubyte)(int)(lineOpacity * 255.0f));
		m_groundLayer->updateLineBlend(shouldBlend(1002));
	}
	m_levelSettings->getColorManager()->calculateLightBGColor(m_levelSettings->getColorManager()->activeColorForIndex(1005));
	unk_0x1ac->removeAllObjects();
	unk_0x1a8->removeAllObjects();
}

// 0x2961a0
void LevelEditorLayer::calculateColorValues(EffectGameObject* obj, EffectGameObject* next, int colorID, float time, ColorActionSprite* sprite, GJEffectManager* manager)
{
	float startTime = timeForXPos(obj->spawnXPosition());
	float duration = obj->getEffectDuration();
	ccColor3B toColor = obj->getTintColor();
	ccColor3B fromColor = sprite->getColor();
	float fromOpacity = (float)sprite->getOpacity();
	float toOpacity = obj->getTargetOpacity() * 255.0f;
	if (obj->getCopyPlayerColor1())
		toColor = m_player->getGlowColor1();
	else if (obj->getCopyPlayerColor2())
		toColor = m_player->getGlowColor2();
	if (obj->getCopyColorIdx() != 0) {
		toColor = manager->activeColorForIndex(obj->getCopyColorIdx());
		toColor = GameToolbox::transformColor(toColor, obj->getHSVValue());
		if (obj->getCopyOpacity())
			toOpacity = obj->getTargetOpacity() * manager->activeOpacityForIndex(obj->getCopyColorIdx()) * 255.0f;
	}

	float maxProgress = 1.0f;
	if (next) {
		float nextTime = timeForXPos(next->spawnXPosition()) - startTime;
		if (duration > nextTime)
			maxProgress = nextTime / duration;
	}
	float progress = MIN((time - startTime) / duration, maxProgress);
	ccColor3B color = GameToolbox::multipliedColorValue(fromColor, toColor, progress);
	sprite->setColor(color);
	sprite->setActiveColor(color);
	sprite->setOpacity((GLubyte)(int)((1.0f - progress) * fromOpacity + progress * toOpacity));
}

// 0x2a0c70
void LevelEditorLayer::breakApartTextObject(GameObject* obj)
{
	if (!obj || obj->getObjectKey() != 914)
		return;
	m_uiLayer->deselectAll();
	removeObject(obj, false);
	m_batchNodeText->addChild(obj);
	std::string text = obj->getTextBlockString();
	CCArray* children = obj->getChildren();
	CCArray* created = CCArray::create();
	for (unsigned int i = 0; i < children->count(); i++) {
		CCSpriteExtra* letter = (CCSpriteExtra*)children->objectAtIndex(i);
		if (text.at(i) == ' ')
			continue;
		float height = letter->getContentSize().height;
		float yOffset = letter->getYOffset();
		float x = letter->getPosition().x;
		float xOffset = letter->getXOffset();
		CCPoint pos = m_batchNodeText->convertToNodeSpace(obj->convertToWorldSpace(CCPoint(x - xOffset, height * 0.5f + yOffset)));
		GameObject* newObj = createObject(914, pos, false);
		newObj->duplicateValues(obj);
		newObj->updateTextObject(text.substr(i, 1), false);
		newObj->setNeedsUpdateColor(true);
		created->addObject(newObj);
	}
	obj->removeFromParentAndCleanup(false);
	m_uiLayer->selectObjects(created);
}

// 0x29a130
void LevelEditorLayer::fullUpdateDisabledGroups()
{
	for (int i = 0; i < 1101; i++) {
		CCArray* group = m_groups[i];
		if (!group)
			continue;
		bool enabled = m_levelSettings->getColorManager()->isGroupEnabled(i);
		CCObject* object;
		CCARRAY_FOREACH(group, object) {
			GameObject* obj = (GameObject*)object;
			if (obj->getGroupUpdated()) {
				if (!enabled)
					obj->groupWasDisabled();
				continue;
			}
			obj->setGroupUpdated(true);
			obj->resetGroupDisabled();
			if (!enabled)
				obj->groupWasDisabled();
			unk_0x280.push_back(obj);
		}
	}
	for (std::vector<GameObject*>::iterator it = unk_0x280.begin(); it != unk_0x280.end(); ++it)
		(*it)->setGroupUpdated(false);
	unk_0x280.clear();
	unk_0x17c = false;
}

// 0x29a3b0
void LevelEditorLayer::fastUpdateDisabledGroups()
{
	for (int i = 0; i < 1101; i++) {
		if (!unk_0x2a4[i])
			continue;
		CCArray* group = m_groups[i];
		if (!group)
			continue;
		bool enabled = m_levelSettings->getColorManager()->isGroupEnabled(i);
		CCObject* object;
		CCARRAY_FOREACH(group, object) {
			GameObject* obj = (GameObject*)object;
			if (obj->getGroupUpdated()) {
				if (!enabled)
					obj->groupWasDisabled();
				continue;
			}
			obj->setGroupUpdated(true);
			obj->resetGroupDisabled();
			if (!enabled)
				obj->groupWasDisabled();
			unk_0x280.push_back(obj);
		}
	}
	for (std::vector<GameObject*>::iterator it = unk_0x280.begin(); it != unk_0x280.end(); ++it)
		(*it)->setGroupUpdated(false);
	unk_0x280.clear();
}

// 0x29a9d0
void LevelEditorLayer::processMoveActionsStep()
{
	CCDictionary* moves = m_levelSettings->getColorManager()->getDeltaMoveActionsDict();
	unk_0x25c.clear();
	unk_0x268.clear();
	if (moves) {
		CCDictElement* element;
		CCDICT_FOREACH(moves, element) {
			CCMoveCNode* node = (CCMoveCNode*)element->getObject();
			CCArray* group = getGroup(node->getTag());
			CCObjectType objType = node->getObjType();
			// TODO(CCMoveCNode): needs `friend class LevelEditorLayer` (the binary reads 0xe8/0xec directly, as PlayLayer does)
			float dx = node->m_moveOffsetX;
			float dy = node->m_moveOffsetY;
			CCObject* object;
			CCARRAY_FOREACH(group, object) {
				GameObject* obj = (GameObject*)object;
				if (!obj->m_didUpdateLastPosition) {
					if (obj->getType() == Decoration) {
						obj->m_didUpdateLastPosition = true;
						unk_0x268.push_back(obj);
					} else {
						obj->m_didUpdateLastPosition = true;
						obj->m_lastPosition = ccp(obj->getStartPos().x + obj->m_tempOffsetX, obj->getStartPos().y + obj->m_tempOffsetY);
						unk_0x25c.push_back(obj);
						obj->setObjectRectDirty(true);
						obj->setOrientedRectDirty(true);
						if (objType == CCObjectType::GameObject) // TODO: object type 13 marks player-following move nodes (as in PlayLayer)
							obj->m_updateLastPos = true;
					}
				}
				if (dy != 0)
					obj->m_tempOffsetY += node->m_moveOffsetY;
				obj->unk_0x260 = true;
				if (dx == 0)
					continue;
				if (!obj->unk_0x200)
					obj->m_tempOffsetX += node->m_moveOffsetX;
				int oldSection = obj->m_sectionIdx;
				if (sectionForPos(obj->m_tempOffsetX + obj->getStartPos().x) == oldSection)
					continue;
				reorderObjectSection(obj);
				int newSection = obj->m_sectionIdx;
				if (oldSection == newSection)
					continue;
				if ((newSection > m_lastEndSection || newSection < m_lastStartSection)
					&& oldSection >= m_lastStartSection && oldSection <= m_lastEndSection) {
					if (!m_activatedObjects->containsObject(obj))
						m_activatedObjects->addObject(obj);
					obj->setShouldHide(true);
				}
			}
		}

		for (std::vector<GameObject*>::iterator it = unk_0x25c.begin(); it != unk_0x25c.end(); ++it) {
			GameObject* obj = *it;
			obj->m_didUpdateLastPosition = false;
			obj->quickUpdatePosition();
			if (obj->m_updateLastPos) {
				obj->m_updateLastPos = false;
				obj->m_lastPosition = ccp(obj->getStartPos().x + obj->m_tempOffsetX, obj->getStartPos().y + obj->m_tempOffsetY);
			}
		}
	}
	for (std::vector<GameObject*>::iterator it = unk_0x268.begin(); it != unk_0x268.end(); ++it) {
		(*it)->m_didUpdateLastPosition = false;
		(*it)->quickUpdatePosition();
	}
}

// 0x29b1d0
void LevelEditorLayer::processLoadedMoveActions()
{
	CCDictionary* offsets = m_levelSettings->getColorManager()->getLoadedMoveOffset();
	if (offsets) {
		CCDictElement* element;
		CCDICT_FOREACH(offsets, element) {
			CCNode* offset = (CCNode*)element->getObject();
			CCArray* group = getGroup(offset->getTag());
			for (unsigned int i = 0; i < group->count(); i++) {
				GameObject* obj = (GameObject*)group->objectAtIndex(i);
				if (!obj->getDidUpdateLastPosition()) {
					obj->setDidUpdateLastPosition(true);
					unk_0x280.push_back(obj);
				}
				obj->addToTempOffset(offset->getPosition().x, offset->getPosition().y);
				obj->setObjectRectDirty(true);
				obj->unk_0x260 = true;
				obj->setOrientedRectDirty(true);
				int oldSection = obj->getSectionIdx();
				reorderObjectSection(obj);
				int newSection = obj->getSectionIdx();
				if (newSection != oldSection && (newSection > m_lastEndSection || newSection < m_lastStartSection)
					&& oldSection >= m_lastStartSection && oldSection <= m_lastEndSection) {
					if (!m_activatedObjects->containsObject(obj))
						m_activatedObjects->addObject(obj);
					obj->setShouldHide(true);
				}
			}
		}
	}

	for (std::vector<GameObject*>::iterator it = unk_0x280.begin(); it != unk_0x280.end(); ++it) {
		GameObject* obj = *it;
		obj->setGroupUpdated(false);
		obj->setDidUpdateLastPosition(false);
		obj->setLastPosition(obj->getRealPosition());
	}
	unk_0x280.clear();
}

// 0x2a7e40
void LevelEditorLayer::preloadMoveActions()
{
	if (!m_spawnObjects)
		return;
	CCArray* moveTriggers = CCArray::create();
	for (unsigned int i = 0; i < m_spawnObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_spawnObjects->objectAtIndex(i);
		if (obj->getObjectKey() != 901 || obj->getTouchTriggered() || obj->getSpawnedByTrigger())
			continue;
		moveTriggers->addObject(obj);
		obj->calculateSpawnXPos();
	}
	qsort(moveTriggers->data->arr, moveTriggers->data->num, sizeof(CCObject*), xComp2);

	float playerTime = m_gridLayer->timeForXPos(m_player->getPosition().x);
	for (unsigned int i = 0; i < moveTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)moveTriggers->objectAtIndex(i);
		if (!(m_player->getPosition().x > obj->getSpawnXPos()))
			break;
		m_spawnObjects->removeObject(obj, true);
		float objX = obj->getPosition().x;
		float objTime = m_gridLayer->timeForXPos(objX);
		float elapsed = playerTime - objTime;
		GroupCommandObject* command = m_levelSettings->getColorManager()->createMoveCommand(obj->getMoveCommandPos(), obj->getTargetID(),
			obj->getEffectDuration(), obj->getMoveCommandEasing(), obj->getMoveLockX(), obj->getMoveLockY());
		if (elapsed > obj->getEffectDuration())
			elapsed = obj->getEffectDuration();
		if (!command)
			continue;
		command->step(0);
		command->step(elapsed);
		if (command->getLockX()) {
			float x = m_gridLayer->xPosForTime(elapsed + objTime) - objX;
			command->setTotalValue(CCPoint(x, 0));
			command->setDeltaValue(CCPoint(x, command->getDeltaValue().y));
		}
	}
	processLoadedMoveActions();
}
