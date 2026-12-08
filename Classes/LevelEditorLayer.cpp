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

#include "GameSoundManager.h"
#include "FMODAudioEngine.h"
#include "support/zip_support/ZipUtils.h"
USING_NS_CC;

// 0x235560 (static helper without a symbol; splits str on delim, skips the empty token at the very end)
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

// inlined into LevelEditorLayer::create @0x236d50
LevelEditorLayer::LevelEditorLayer()
{
	unk_0x120 = false;
	m_lastStartSection = 0;
	m_lastEndSection = 0;
	m_groupIDFilter = 0;
	m_startPosObject = nullptr;
	m_objectBox = nullptr;
	m_objectBox2 = nullptr;
	m_snapCamera = 0;
	m_sectionCenterY = 0;
	m_newPlayer2Segment = false;
	unk_0x151 = false;
	m_cameraPortal = nullptr;
	m_dualModeCamera = nullptr;
	m_uiLayer = nullptr;
	m_bgSprite = nullptr;
	m_batchNode = nullptr;
	m_sections = nullptr;
	m_undoList = nullptr;
	m_redoList = nullptr;
	m_objectCount = 0;
	m_gridLayer = nullptr;
	m_gameLayer = nullptr;
	m_level = nullptr;
	m_levelSettings = nullptr;
	m_levelDistance = 0;
	m_playerState = 0;
	m_player = nullptr;
	m_dualMode = false;
	m_minPortalY = 0;
	m_maxPortalY = 0;
}

// 0x223e80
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
	GameManager::sharedState()->setEditMode(false);
}

// 0x236f80
CCScene* LevelEditorLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	LevelEditorLayer* layer = LevelEditorLayer::create(level);
	scene->addChild(layer);
	scene->setObjType(CCObjectType::LevelEditorLayer);
	return scene;
}

// 0x236d50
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

// 0x236440
bool LevelEditorLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	m_objectCount = 0;
	GameSoundManager::sharedManager()->stopBackgroundMusic();

	m_level = level;
	m_level->retain();
	GameManager::sharedState()->setEditMode(true);

	m_sections = CCArray::create();
	m_sections->retain();
	m_undoList = CCArray::create();
	m_undoList->retain();
	m_redoList = CCArray::create();
	m_redoList->retain();

	// the binary passes a file-static CCPoint(0, 0)
	m_objectBox = OBB2D::create(CCPointZero, 1, 1, 0);
	m_objectBox->retain();
	m_objectBox2 = OBB2D::create(CCPointZero, 1, 1, 0);
	m_objectBox2->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize(); // unused in the binary

	m_gameLayer = CCLayer::create();
	addChild(m_gameLayer, 1);

	CCTexture2D* sheet = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet.png", false);
	CCTexture2D* sheet02 = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet02.png", false);

	// the binary creates a GJ_GameSheet batch node, adds it and sets manual sort, then creates a second
	// one into the same member (m_batchNode) that it adds with z 1; the first stays in m_gameLayer unused
	m_batchNode = CCSpriteBatchNode::createWithTexture(sheet, 29);
	m_gameLayer->addChild(m_batchNode);
	m_batchNode->setManualSortChildren(true);
	m_batchNode = CCSpriteBatchNode::createWithTexture(sheet, 29);
	m_gameLayer->addChild(m_batchNode, 1);
	m_batchNode2 = CCSpriteBatchNode::createWithTexture(sheet02, 29);
	m_gameLayer->addChild(m_batchNode2, 2);

	m_gridLayer = DrawGridLayer::create(m_gameLayer, this);
	m_gameLayer->addChild(m_gridLayer, -1);

	m_uiLayer = EditorUI::create(this);
	addChild(m_uiLayer, 100);

	m_player = PlayerObject::create(GameManager::sharedState()->getPlayerFrame(), GameManager::sharedState()->getPlayerShip(), m_gameLayer);
	m_player->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor()));
	m_player->setSecondColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
	m_player->updateGlowColor();
	m_batchNode2->addChild(m_player, 10);
	m_player->setM_ID(1);
	m_player->setVisible(false);
	m_player->setGameDelegate(this);

	m_player2 = PlayerObject::create(GameManager::sharedState()->getPlayerFrame(), GameManager::sharedState()->getPlayerShip(), m_gameLayer);
	m_player2->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
	m_player2->setSecondColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor()));
	m_player2->updateGlowColor();
	m_player2->retain();
	m_player2->setIsSecondPlayer(true);
	m_player2->setM_ID(2);
	m_player2->setOpacity(0);
	m_player2->setGameDelegate(this);

	m_deathCross = CCSprite::createWithSpriteFrameName("d_cross_01_001.png");
	m_batchNode->addChild(m_deathCross, 10);
	m_deathCross->setColor(ccc3(255, 0, 0));
	m_deathCross->setVisible(false);
	m_deathCross->setScale(0.7f);

	m_oldLevelString = ZipUtils::decompressString(m_level->getLevelString(), false);
	createObjectsFromSetup(m_oldLevelString);

	if (!m_levelSettings) {
		m_levelSettings = LevelSettingsObject::create();
		m_levelSettings->setLevel(m_level);
		m_levelSettings->retain();
	}

	m_gridLayer->updateTimeMarkers();
	createBackground();

	if (m_level->getLastCameraPos().x != CCPointZero.x || m_level->getLastCameraPos().y != CCPointZero.y) {
		m_gameLayer->setPosition(m_level->getLastCameraPos());
		m_uiLayer->updateSlider();
	}

	if (m_level->getLastEditorZoom() != 0.f) {
		m_gameLayer->setScale(m_level->getLastEditorZoom());
		m_uiLayer->updateSlider();
	}

	levelSettingsUpdated();

	schedule(schedule_selector(LevelEditorLayer::updateVisibility), 0.05f);
	schedule(schedule_selector(LevelEditorLayer::sortBatchnodeChildren), 0.125f);
	return true;
}

// 0x208f10
void LevelEditorLayer::draw()
{
	CCNode::draw();
}

// 0x2099a0
void LevelEditorLayer::sortBatchnodeChildren(float dt)
{
	m_batchNode->manualSortAllChildren();
}

// 0x2240a0
void LevelEditorLayer::createBackground()
{
	if (m_bgSprite)
		removeBackground();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize(); // unused in the binary
	m_bgSprite = CCSprite::create(GameManager::sharedState()->getBGTexture(m_levelSettings->getBGIdx()));
	m_bgSprite->setAnchorPoint(ccp(0, 0));
	addChild(m_bgSprite, -1);
	m_bgSprite->setScale(AppDelegate::get()->bgScale());
	m_bgSprite->setColor(ccc3(166, 166, 166));
}

// 0x224070
void LevelEditorLayer::removeBackground()
{
	if (m_bgSprite) {
		m_bgSprite->removeFromParent();
		m_bgSprite = nullptr;
	}
}

// 0x236ff0
void LevelEditorLayer::levelSettingsUpdated()
{
	if (m_level->getSongID())
		m_gridLayer->loadTimeMarkers(m_levelSettings->getSongString());
	else
		m_gridLayer->loadTimeMarkers(LevelTools::getAudioString(m_level->getAudioTrack()));
}

// 0x20b540
void LevelEditorLayer::updateVisibility(float dt)
{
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
	CCArray* toAdd = CCArray::create();

	for (int i = m_lastStartSection; i <= m_lastEndSection; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++)
			((GameObject*)objects->objectAtIndex(j))->setShouldHide(true);
	}

	for (int i = startSection; i <= endSection; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			obj->setStartPos(obj->getPosition());
			if (viewRect.intersectsRect(getObjectRect(obj, true))) {
				obj->setShouldHide(false);
				if (!obj->getParent())
					toAdd->addObject(obj);
				// playtesting shows everything; otherwise objects outside the group filter are dimmed
				unsigned char opacity = 255;
				if (playerState != 1 && !validGroup(obj))
					opacity = 50;
				obj->setOpacity(opacity);
				if (obj->getHasColor())
					obj->getColorSprite()->setOpacity(opacity);
			}
		}
	}

	if (!unk_0x120) {
		for (int i = m_lastStartSection; i <= m_lastEndSection; i++) {
			if (i < 0 || (unsigned int)i >= m_sections->count())
				continue;
			CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
			for (unsigned int j = 0; j < objects->count(); j++) {
				GameObject* obj = (GameObject*)objects->objectAtIndex(j);
				if (obj->getShouldHide()) {
					obj->removeFromParentAndCleanup(false);
					if (obj->getHasColor())
						obj->getColorSprite()->removeFromParentAndCleanup(false);
				}
				else {
					obj->setShouldHide(true);
				}
			}
		}
	}

	for (unsigned int i = 0; i < toAdd->count(); i++) {
		GameObject* obj = (GameObject*)toAdd->objectAtIndex(i);
		if (obj->getHasColor())
			m_batchNode->addChild(obj->getColorSprite(), obj->getObjectZ());
		m_batchNode->addChild(obj, obj->getObjectZ());
	}

	unk_0x120 = false;
	m_lastStartSection = startSection;
	m_lastEndSection = endSection;
}

// 0x224e90
bool LevelEditorLayer::validGroup(GameObject* obj)
{
	if (m_groupIDFilter == -1)
		return true;
	return m_groupIDFilter == obj->getGroupID();
}

// 0x224370
int LevelEditorLayer::sectionForPos(CCPoint pos)
{
	float section = floorf(pos.x / 100.f);
	return section > 0 ? (int)section : 0;
}

// 0x1cf310
void LevelEditorLayer::addToSection(GameObject* obj)
{
	int section = sectionForPos(obj->getPosition());
	while (m_sections->count() < (unsigned int)(section + 1))
		m_sections->addObject(CCArray::create());

	((CCArray*)m_sections->objectAtIndex(section))->addObject(obj);
	obj->setSectionIdx(section);
	m_objectCount++;

	int x = (int)obj->getPosition().x;
	if (x > m_levelDistance)
		m_levelDistance = x;

	if (!obj->getIsSelected())
		obj->deselectObject();
}

// 0x1cf400
CCPoint LevelEditorLayer::getGridPos(CCPoint pos)
{
	return CCPoint(pos.x / 30.f, pos.y / 30.f);
}

// 0x225ce0
bool LevelEditorLayer::typeExistsAtPosition(int key, CCPoint pos, bool flipX, bool flipY, float rotation)
{
	CCPoint gridPos = getGridPos(pos);
	int section = sectionForPos(pos);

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

// 0x20b060
CCPoint LevelEditorLayer::getRelativeOffset(GameObject* obj)
{
	return GameToolbox::getRelativeOffset(obj, obj->getUnflippedOffsetPositionFromCenter());
}

// 0x2245a0
// ignoreRotation: always return the axis-aligned rect (updateVisibility passes true)
CCRect LevelEditorLayer::getObjectRect(GameObject* obj, bool ignoreRotation)
{
	unk_0x151 = false;
	CCSize size;
	if (obj->getHasColor() || obj->getHasCustomChildren())
		size = CCSize(obj->getContentSize().width * obj->getRScaleX(), obj->getContentSize().height * obj->getRScaleY());
	else
		size = CCSize(obj->getTextureRect().size.width * obj->getRScaleX(), obj->getTextureRect().size.height * obj->getRScaleY());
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
		if (!obj->getHasColor() && !obj->getHasCustomChildren())
			offset = getRelativeOffset(obj);
		return CCRect(obj->getPosition().x + offset.x - size.width * 0.5f,
			obj->getPosition().y + offset.y - size.height * 0.5f,
			size.width, size.height);
	}

	if (!obj->getHasColor() && !obj->getHasCustomChildren())
		offset = obj->getOffsetPosition();
	CCPoint center = obj->convertToWorldSpace(CCPoint(size.width * 0.5f + offset.x, size.height * 0.5f + offset.y));
	center = m_gameLayer->convertToNodeSpace(center);
	m_objectBox->calculateWithCenter(center, size.width, size.height, -obj->getRotation() * 0.0174533f);
	unk_0x151 = true;
	return m_objectBox->getBoundingRect();
}

// 0x224a70
void LevelEditorLayer::updateOBB2(CCRect rect)
{
	CCPoint center = rect.origin + CCPoint(rect.size.width * 0.5f, rect.size.height * 0.5f);
	m_objectBox2->calculateWithCenter(center, rect.size.width, rect.size.height, 0);
}

// 0x224b40
CCArray* LevelEditorLayer::getAllObjects()
{
	CCArray* objects = CCArray::create();
	for (unsigned int i = 0; i < m_sections->count(); i++)
		objects->addObjectsFromArray((CCArray*)m_sections->objectAtIndex(i));
	return objects;
}

// 0x20bb30
CCArray* LevelEditorLayer::objectsAtPosition(CCPoint pos)
{
	updateOBB2(CCRect(pos.x, pos.y, 1, 1));
	CCArray* result = CCArray::create();
	int section = sectionForPos(pos);
	for (int i = section - 1; i <= section + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (!validGroup(obj))
				continue;
			CCRect objRect = getObjectRect(obj, false);
			// rotated objects (getObjectRect set unk_0x151) are tested with their OBB against the 1x1 OBB
			if (unk_0x151 ? m_objectBox->overlaps(m_objectBox2) : objRect.containsPoint(pos))
				result->addObject(obj);
		}
	}
	return result;
}

// 0x20bc60
GameObject* LevelEditorLayer::objectAtPosition(CCPoint pos)
{
	updateOBB2(CCRect(pos.x, pos.y, 1, 1));
	int section = sectionForPos(pos);
	for (int i = section - 1; i <= section + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (!validGroup(obj))
				continue;
			CCRect objRect = getObjectRect(obj, false);
			if (unk_0x151 ? m_objectBox->overlaps(m_objectBox2) : objRect.containsPoint(pos))
				return obj;
		}
	}
	return nullptr;
}

// 0x20bd70
CCArray* LevelEditorLayer::objectsInRect(CCRect rect)
{
	updateOBB2(rect);
	int startSection = sectionForPos(CCPoint(rect.origin.x, 0.f)) - 1;
	int endSection = sectionForPos(CCPoint(rect.origin.x + rect.size.width, 0.f)) + 1;
	CCArray* result = CCArray::create();

	for (int i = startSection; i <= endSection; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (!validGroup(obj))
				continue;
			CCRect objRect = getObjectRect(obj, false);
			if (unk_0x151 ? m_objectBox->overlaps(m_objectBox2) : rect.intersectsRect(objRect))
				result->addObject(obj);
		}
	}
	return result;
}

// 0x20bee0
float LevelEditorLayer::rotationForSlopeNearObject(GameObject* obj)
{
	obj->setStartPos(obj->getPosition());
	CCArray* objects = objectsInRect(CCRect(obj->getObjectRect(1, 1)));
	GameObject* slope = nullptr;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* other = (GameObject*)objects->objectAtIndex(i);
		if (other->getType() == unk26) {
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

// 0x1cfe90
void LevelEditorLayer::removeObjectFromSection(GameObject* obj)
{
	((CCArray*)m_sections->objectAtIndex(obj->getSectionIdx()))->removeObject(obj, true);
	m_objectCount--;
}

// 0x1cff00
void LevelEditorLayer::reorderObjectSection(GameObject* obj)
{
	removeObjectFromSection(obj);
	addToSection(obj);
}

// 0x210120
void LevelEditorLayer::removeAllObjects()
{
	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			removeSpecial(obj);
			obj->removeFromParentAndCleanup(true);
		}
	}
	m_sections->removeAllObjects();
	m_redoList->removeAllObjects();
	m_undoList->removeAllObjects();
	m_objectCount = 0;
}

// 0x20c130
void LevelEditorLayer::addToRedoList(UndoObject* obj)
{
	unsigned int limit = GameManager::sharedState()->getGameVariable("0013") ? 1000 : 200;
	if (m_redoList->count() >= limit)
		m_redoList->removeObjectAtIndex(0, true);
	m_redoList->addObject(obj);
}

// 0x20c1d0
bool LevelEditorLayer::hasAction(bool undo)
{
	if (undo)
		return m_undoList->count() != 0;
	return m_redoList->count() != 0;
}

// 0x20c230
void LevelEditorLayer::addToUndoList(UndoObject* obj, bool keepRedo)
{
	if (!keepRedo)
		m_redoList->removeAllObjects();
	unsigned int limit = GameManager::sharedState()->getGameVariable("0013") ? 1000 : 200;
	if (m_undoList->count() >= limit)
		m_undoList->removeObjectAtIndex(0, true);
	m_undoList->addObject(obj);
}

// 0x1d00e0
int LevelEditorLayer::getSectionCount()
{
	return m_sections->count() > 1 ? m_sections->count() : 1;
}

// 0x1d2620
void LevelEditorLayer::removeSpecial(GameObject* obj)
{
	if (obj->getHasColor())
		obj->getColorSprite()->removeFromParentAndCleanup(true);

	if (obj->getType() == Decoration && obj->getShouldSpawn()) { // type 7
		m_gridLayer->removeFromEffects(obj);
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
}

// 0x210200
void LevelEditorLayer::removeObject(GameObject* obj, bool noUndo)
{
	if (!obj)
		return;
	m_redoList->removeAllObjects();
	if (!noUndo)
		addToUndoList(UndoObject::create(obj, kUndoCommandDelete), false);
	removeObjectFromSection(obj);
	removeSpecial(obj);
	obj->removeFromParentAndCleanup(true);
}

// 0x2102b0
void LevelEditorLayer::removeAllObjectsOfType(int type)
{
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

// 0x20f6e0
void LevelEditorLayer::addSpecial(GameObject* obj)
{
	if (obj->getHasColor())
		obj->getColorSprite()->setOpacity(175);

	if (obj->getType() == Decoration && obj->getShouldSpawn()) // type 7
		m_gridLayer->addToEffects(obj);
	if (obj->getType() == unk26)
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
}

// 0x2103d0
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

// 0x210900
void LevelEditorLayer::undoLastAction()
{
	handleAction(true, m_undoList);
}

// 0x210940
void LevelEditorLayer::redoLastAction()
{
	handleAction(false, m_redoList);
}

// 0x20f890
GameObject* LevelEditorLayer::createObject(int key, CCPoint pos)
{
	GameObject* obj = GameObject::createObject(ObjectToolbox::sharedState()->intKeyToFrame(key));
	obj->setObjectKey(key);
	if (obj->getObjectKey() == 9)
		obj->setObjectZ(2);
	obj->customSetup();
	obj->addColorSprite();
	if (m_groupIDFilter != -1)
		obj->setGroupID(m_groupIDFilter);
	obj->setStartPos(pos);
	addToSection(obj);
	addSpecial(obj);
	m_redoList->removeAllObjects();
	addToUndoList(UndoObject::create(obj, kUndoCommandNew), false);
	return obj;
}

// 0x20f9c0
GameObject* LevelEditorLayer::addObjectFromString(std::string str)
{
	GameObject* obj = GameObject::objectFromString(str);
	if (obj) {
		addToSection(obj);
		addSpecial(obj);
	}
	return obj;
}

// 0x20fa80
CCArray* LevelEditorLayer::createObjectsFromString(std::string str, bool noUndo)
{
	if (str == " " || str == "")
		return nullptr;

	m_redoList->removeAllObjects();
	CCArray* result = CCArray::create();
	std::vector<std::string> objectStrings = splitToVector(str, ";");
	for (unsigned int i = 0; i < objectStrings.size(); i++) {
		GameObject* obj = addObjectFromString(objectStrings[i]);
		if (!obj)
			continue;
		if (m_groupIDFilter != -1)
			obj->setGroupID(m_groupIDFilter);
		result->addObject(obj);
		if (!noUndo)
			addToUndoList(UndoObject::create(obj, kUndoCommandNew), false);
	}
	return result;
}

// 0x1d4b00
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
			levelString += obj->getSaveString();
			levelString += ";";
			int x = (int)obj->getPosition().x;
			if (x > m_levelDistance)
				m_levelDistance = x;
		}
	}
	return levelString;
}

// 0x1d5dd0
void LevelEditorLayer::createObjectsFromSetup(std::string str)
{
	if (str == " " || str == "")
		return;

	std::vector<std::string> objectStrings = splitToVector(str, ";");
	m_levelSettings = LevelSettingsObject::objectFromString(objectStrings[0]);
	m_levelSettings->setLevel(m_level);
	m_levelSettings->retain();

	for (unsigned int i = 1; i < objectStrings.size(); i++)
		addObjectFromString(objectStrings[i]);
}

// 0x20c350 (same code as PlayLayer::objectIntersectsCircle)
bool LevelEditorLayer::objectIntersectsCircle(GameObject* obj1, GameObject* obj2)
{
	CCRect rect = obj1->getObjectRect();
	float radius = obj2->getRadius();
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

// 0x20c5a0
void LevelEditorLayer::flipGravity(PlayerObject* player, bool flip, bool instant)
{
	if (player->getGravityFlipped() == flip)
		return;
	player->flipGravity(flip, instant);

	// the binary compares player 1's bird mode with player 2's roll mode
	if (m_dualMode
		&& m_player->getFlyMode() == m_player2->getFlyMode()
		&& m_player->getRollMode() == m_player2->getRollMode()
		&& m_player->getBirdMode() == m_player2->getRollMode()) {
		PlayerObject* other = player->getM_ID() != m_player->getM_ID() ? m_player : m_player2;
		other->flipGravity(!flip, instant);
	}
}

// 0x20c710
void LevelEditorLayer::switchToFlyMode(PlayerObject* player, GameObject* portal, bool instant, int mode)
{
	player->toggleRollMode(false);
	GameObject* camera = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : portal;
	if (camera) {
		player->setPortalP(camera->getPosition());
		player->setPortalObject(camera);
		m_cameraPortal = camera;
	}
	// 5 ship, 20 bird, anything else (27) dart
	if (mode == 5)
		player->toggleFlyMode(true);
	else if (mode == 20)
		player->toggleBirdMode(true);
	else
		player->toggleDartMode(true);
}

// 0x20c810
void LevelEditorLayer::switchToRollMode(PlayerObject* player, GameObject* portal, bool instant)
{
	player->toggleFlyMode(false);
	player->toggleBirdMode(false);
	player->toggleDartMode(false);
	GameObject* camera = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : portal;
	if (camera) {
		player->setPortalP(camera->getPosition());
		player->setPortalObject(camera);
		m_cameraPortal = camera;
	}
	player->toggleRollMode(true);
}

// 0x20c8f0
void LevelEditorLayer::pushButton(int button, bool player1)
{
	if (GameManager::sharedState()->getGameVariable("0010"))
		player1 = !player1;
	if (player1 || !m_levelSettings->getTwoPlayerMode())
		m_player->pushButton((PlayerButton)button);
	if (m_dualMode && (!player1 || !m_levelSettings->getTwoPlayerMode()))
		m_player2->pushButton((PlayerButton)button);
}

// 0x20c9c0
void LevelEditorLayer::releaseButton(int button, bool player1)
{
	if (GameManager::sharedState()->getGameVariable("0010"))
		player1 = !player1;
	if (player1 || !m_levelSettings->getTwoPlayerMode())
		m_player->releaseButton((PlayerButton)button);
	if (m_dualMode && (!player1 || !m_levelSettings->getTwoPlayerMode()))
		m_player2->releaseButton((PlayerButton)button);
}

// 0x20ca90
void LevelEditorLayer::onPausePlaytest()
{
	m_playerState = 2;
	m_player->pauseSchedulerAndActions();
	m_player2->pauseSchedulerAndActions();
	unscheduleUpdate();
	GameSoundManager::sharedManager()->stopBackgroundMusic();
}

// 0x20cb00
void LevelEditorLayer::setStartPosObject(StartPosObject* obj)
{
	if (obj != m_startPosObject) {
		CC_SAFE_RETAIN(obj);
		CC_SAFE_RELEASE(m_startPosObject);
		m_startPosObject = obj;
	}
}

// 0x20cb70
void LevelEditorLayer::spawnPlayer2()
{
	if (!m_player2->getParent())
		m_batchNode2->addChild(m_player2, 9);
	m_player2->spawnFromPlayer(m_player);
}

// 0x20cbf0
void LevelEditorLayer::removePlayer2()
{
	m_player2->removeFromParentAndCleanup(true);
	m_player2->releaseButton(PlayerButton::Jump);
	m_player2->removeAllParticles();
}

// 0x20cc60
void LevelEditorLayer::enterDualMode(GameObject* portal, bool instant)
{
	if (portal) {
		m_player->setPortalP(portal->getPosition());
		m_player->setPortalObject(portal);
		m_cameraPortal = portal;
	}
}

// 0x20cd00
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

// 0x20ce90
float LevelEditorLayer::getGroundHeightForMode(int mode)
{
	switch (mode) {
	case 5:
		return 320;
	case 17:
		return 260;
	case 20:
		return 320;
	case 27:
		return 320;
	default:
		return 290;
	}
}

// 0x20cec0
PlayerObject* LevelEditorLayer::getOtherPlayer(PlayerObject* player)
{
	return player->getM_ID() == m_player->getM_ID() ? m_player2 : m_player;
}

// 0x20cf30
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
			otherHeight = getGroundHeightForMode(17);
		else
			otherHeight = getGroundHeightForMode(6);
		height = otherHeight > height ? otherHeight : height;
	}
	if (height == 290 && !m_dualMode)
		return;
	animateInDualGround(portal, height, instant);
}

// 0x20d0c0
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
	case unk17:
		flip = other->getRollMode();
		break;
	case unk20:
		flip = other->getBirdMode();
		break;
	default:
		break;
	}
	if (flip)
		player->flipGravity(!other->getGravityFlipped(), true);
}

// 0x20d210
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

// 0x20d3a0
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
	GameSoundManager::sharedManager()->stopBackgroundMusic();
}

// 0x20d510
void LevelEditorLayer::updateTimeMod(float timeMod)
{
	m_player->updateTimeMod(timeMod);
	if (m_dualMode)
		m_player2->updateTimeMod(timeMod);
}

// 0x20d580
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
		mode = 17;
		if (m_dualMode)
			switchToRollMode(m_player2, nullptr, true);
		break;
	case 3:
		switchToFlyMode(m_player, nullptr, true, 20);
		mode = 20;
		if (m_dualMode)
			switchToFlyMode(m_player2, nullptr, true, 20);
		break;
	case 4:
		switchToFlyMode(m_player, nullptr, true, 27);
		mode = 27;
		if (m_dualMode)
			switchToFlyMode(m_player2, nullptr, true, 27);
		break;
	default:
		mode = 6;
		break;
	}
	updateDualGround(m_player, mode, true);

	switch (settings->getStartSpeed()) {
	case 1:
		updateTimeMod(0.7f);
		break;
	case 2:
		updateTimeMod(1.1f);
		break;
	case 3:
		updateTimeMod(1.3f);
		break;
	default:
		break;
	}
}

// 0x22c360
void LevelEditorLayer::playMusic()
{
	if (!GameManager::sharedState()->getGameVariable("0002"))
		return;
	GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, false);
	FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(m_gridLayer->timeForXPos(m_player->getPosition().x) + m_levelSettings->getSongOffset());
}

// 0x22c500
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
			if (obj->getType() == unk26)
				obj->determineSlopeDirection();
		}
	}

	playMusic();
}

// 0x213030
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
			if (obj->getType() == unk26)
				obj->determineSlopeDirection();
			if (obj->getPosition().x >= 0 && obj->getObjectKey() == 31) {
				startPos = obj->getPosition();
				setStartPosObject((StartPosObject*)obj);
			}
		}
	}

	m_player->setStartPos(startPos);
	m_player->resetObject();
	m_player2->setStartPos(startPos);
	m_player2->resetObject();
	m_player2->setOpacity(0);
	setupLevelStart(m_startPosObject ? m_startPosObject->getSettings() : m_levelSettings);
	m_player->resumeSchedulerAndActions();
	m_player2->resumeSchedulerAndActions();
	m_playerState = 1;
	scheduleUpdate();

	playMusic();
}

// 0x2137d0
void LevelEditorLayer::update(float dt)
{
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
		float subDt = dt / steps;
		for (int i = 0; i < steps; i++) {
			bool allowRollJump = true;
			if (m_dualMode && m_player->getRollMode() && m_player2->getRollMode())
				allowRollJump = m_player->getCanJump() && m_player2->getCanJump();
			m_player->setAllowRollJump(allowRollJump);
			m_player2->setAllowRollJump(allowRollJump);

			bool dualMode = m_dualMode;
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

// 0x20d860; returns 1 when the player died, 0 otherwise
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
	if (checkTop && player->getPosition().y > scaleOffset + 1890)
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
	int section = sectionForPos(player->getPosition());
	for (int s = section - 1; s <= section + 1; s++) {
		if (s < 0 || (unsigned int)s >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (obj->getIsSleeping())
				continue;
			if (obj->getType() == Hazard) {
				hazards->addObject(obj);
				continue;
			}
			if (obj->getType() == None || obj->getType() == unk22) {
				solids->addObject(obj);
				continue;
			}
			if (obj->getIsDisabled())
				continue;
			if (obj->hasBeenActivatedByPlayer(player))
				continue;

			CCRect playerRect = player->getObjectRect();
			CCRect objRect;
			if (obj->getType() == unk26)
				objRect = obj->getObjectRect(2, 2);
			else
				objRect = obj->getObjectRect();
			if (!playerRect.intersectsRect(objRect))
				continue;

			bool hit;
			if (obj->getRadius() > 0)
				hit = objectIntersectsCircle(player, obj);
			else if (!obj->getIsOriented())
				hit = true;
			else {
				OBB2D* objBox = obj->getOrientedBox();
				player->updateOrientedBox();
				OBB2D* playerBox = player->getOrientedBox();
				hit = objBox->overlaps1Way(playerBox) && playerBox->overlaps1Way(objBox);
			}
			if (obj->getType() == unk26)
				objRect = obj->getObjectRect(); // 0x20eade: result unused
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
			case unk11: {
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
			case unk12:
			case unk13:
			case unk14:
				player->setTouchedRing(obj);
				obj->powerOnObject();
				if (!player->isFlying())
					player->ringJump();
				break;
			case unk17:
				playerWillSwitchMode(player, obj);
				switchToRollMode(player, obj, false);
				obj->activatedByPlayer(player);
				break;
			case unk18:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->togglePlayerScale(false);
				obj->activatedByPlayer(player);
				break;
			case unk19:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->togglePlayerScale(true);
				obj->activatedByPlayer(player);
				break;
			case unk20:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 20);
				obj->activatedByPlayer(player);
				break;
			case unk27:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 27);
				obj->activatedByPlayer(player);
				break;
			case unk21:
				switch (obj->getObjectKey()) {
				case 200:
					updateTimeMod(0.7f);
					break;
				case 201:
					updateTimeMod(0.9f);
					break;
				case 202:
					updateTimeMod(1.1f);
					break;
				case 203:
					updateTimeMod(1.3f);
					break;
				}
				obj->triggerActivated();
				break;
			case unk24:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleDualMode(obj, true, player, false);
				obj->triggerActivated();
				break;
			case unk25:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleDualMode(obj, false, player, false);
				obj->triggerActivated();
				break;
			case unk26:
				player->collidedWithSlope(dt, obj);
				break;
			default:
				break;
			}
		}
	}

	// last solid first
	for (unsigned int i = 0; i < solids->count(); i++) {
		GameObject* obj = (GameObject*)solids->objectAtIndex(solids->count() - 1 - i);
		if (obj->getIsDisabled())
			continue;
		if (player->getObjectRect().intersectsRect(obj->getObjectRect()))
			player->collidedWithObject(dt, obj);
	}
	solids->removeAllObjects();

	for (unsigned int i = 0; i < hazards->count(); i++) {
		GameObject* hazard = (GameObject*)hazards->objectAtIndex(i);
		CCRect playerRect = player->getObjectRect();
		CCRect hazardRect = hazard->getObjectRect();
		player->updateOrientedBox();
		if (!playerRect.intersectsRect(hazardRect))
			continue;
		if (hazard->getRadius() > 0) {
			if (objectIntersectsCircle(player, hazard))
				return 1;
		}
		else if (!hazard->getIsOriented()) {
			return 1;
		}
		else {
			OBB2D* hazardBox = hazard->getOrientedBox();
			OBB2D* playerBox = player->getOrientedBox();
			if (hazardBox->overlaps1Way(playerBox) && playerBox->overlaps1Way(hazardBox))
				return 1;
		}
	}
	hazards->removeAllObjects();
	player->postCollision();
	return 0;
}
