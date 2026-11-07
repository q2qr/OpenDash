#include "PlayLayer.h"
#include "SimpleAudioEngine.h"
#include "GameManager.h"
#include "AppDelegate.h"
#include "LevelTools.h"
#include "PauseLayer.h"
#include "GameStatsManager.h"
#include "RetryLevelLayer.h"
#include "EndLevelLayer.h"
#include "GameSoundManager.h"
#include "AudioEffectsLayer.h"
#include "GameEffectsManager.h"
#include "SpeedObject.h"
#include "CCLightFlash.h"
#include "GUI/CCControlExtension/CCControlUtils.h"
using namespace CocosDenshion;
USING_NS_CC;
USING_NS_CC_EXT;

// file-static floats written by PlayLayer::init (GOT+0x999c .. GOT+0x99ac)
static float s_screenRight; // 0x999c
static float s_screenLeft; // 0x99a0
static float s_screenTop; // 0x99a4
static float s_screenBottom; // 0x99a8
static float s_screenRightHalf; // 0x99ac

// 0x19b7a0 (static helper without a symbol; splits on ';')
static CCArray* splitToCCArray(std::string str)
{
	CCArray* arr = CCArray::create();
	size_t start = 0;
	size_t end = str.find(";", 0);
	size_t len = str.length();
	while (true) {
		std::string token = str.substr(start, end - start);
		if (token.length() != 0 || start != len)
			arr->addObject(CCString::create(std::string(token.c_str())));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find(";", start);
	}
	return arr;
}

// 0x199d50
int xComp(void const* a, void const* b)
{
	return (int)(*(GameObject**)a)->getSpawnXPos() - (int)(*(GameObject**)b)->getSpawnXPos();
}

// inlined into PlayLayer::create (0x1a95a0)
PlayLayer::PlayLayer()
{
	unk_0x110 = 0;
	unk_0x114 = 0;
	unk_0x118 = 0;
	unk_0x11c = 0;
	unk_0x120 = false;
	m_levelSettings = nullptr;
	m_endObject = nullptr;
	m_checkpoints = nullptr;
	m_speedObjects = nullptr;
	m_startSpeedObjects = nullptr;
	m_activeEnterEffect = EnterEffect::unk1;
	m_background = nullptr;
	unk_0x140 = nullptr;
	unk_0x144 = nullptr;
	unk_0x148 = nullptr;
	unk_0x14c = nullptr;
	m_ground = nullptr;
	m_flyGroundBottom = nullptr;
	m_flyGroundTop = nullptr;
	unk_0x15c = 0;
	unk_0x160 = false;
	unk_0x161 = false;
	m_sections = nullptr;
	m_hazards = nullptr;
	m_activeObjects = nullptr;
	m_spawnObjects = nullptr;
	m_sortedSpawnObjects = nullptr;
	m_objects = nullptr;
	m_stateObjects = nullptr;
	m_glitter = nullptr;
	m_pickedUpItems = nullptr;
	m_circleWaves = nullptr;
	m_audioEffectsLayer = nullptr;
	unk_0x190 = 0;
	unk_0x194 = 0;
	m_rollGroundBottom = nullptr;
	m_rollGroundTop = nullptr;
	unk_0x1a0 = 0;
	unk_0x1a4 = 0;
	m_playerDead = false;
	unk_0x1a9 = false;
	m_cameraMovingX = false;
	m_cameraMovingY = false;
	unk_0x1ac = false;
	unk_0x1b0 = 0;
	unk_0x1b4 = 0;
	unk_0x1b8 = 0;
	m_levelLength = 0;
	unk_0x1c0 = 0;
	m_attemptLabel = nullptr;
	m_shaking = false;
	m_shakeStrength = 0;
	m_showingHint = false;
	unk_0x1d4 = 0;
	unk_0x1d8 = 0;
	m_particles = nullptr;
	m_claimedParticles = nullptr;
	unk_0x1e4 = nullptr;
	m_lineColorRef = nullptr;
	m_objColorRef = nullptr;
	m_gColorRef = nullptr;
	m_tintObjColorRef = nullptr;
	m_progressBar = nullptr;
	m_progressFill = nullptr;
	unk_0x200 = 0;
	unk_0x204 = 0;
	unk_0x208 = 0;
	unk_0x20c = 0;
	m_recordActions = false;
	unk_0x211 = false;
	unk_0x212 = false;
	m_replayActions = nullptr;
	m_replayTime = 0.0;
	unk_0x224 = false;
	m_playbackMode = false;
	m_cameraPortal = nullptr;
	m_isFlipped = false;
	m_flipValue = 0;
	m_GEM = nullptr;
	m_uiLayer = nullptr;
	m_player = nullptr;
	m_level = nullptr;
	m_testMode = false;
	m_practiceMode = false;
	m_isResetting = false;
	m_batchNode = nullptr;
	m_batchNodeBottom = nullptr;
	m_batchNodeAdd = nullptr;
	m_gameLayer = nullptr;
	m_bigActionContainer = nullptr;
	m_cleanReset = false;
	m_attempts = 0;
	m_jumps = 0;
	m_didJump = false;
	m_clkTimer = 0;
	m_showingEndLayer = false;
	m_endTriggered = false;
	m_resetQueued = false;
	m_lastRunPercent = 0;
	m_didAwardStars = false;
	m_activeBGColorAction = nullptr;
	m_activeGColorAction = nullptr;
	m_activeLineColorAction = nullptr;
	m_activeObjColorAction = nullptr;
	m_activeTintObjColorAction = nullptr;
	m_shouldRestartAfterStopped = false;
	m_tintObjectsUseBlend = false;
}

// 0x19b400
PlayLayer::~PlayLayer()
{
	CC_SAFE_RELEASE(m_bigActionContainer);
	CC_SAFE_RELEASE(m_GEM);
	CC_SAFE_RELEASE(m_sections);
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_hazards);
	CC_SAFE_RELEASE(m_activeObjects);
	CC_SAFE_RELEASE(m_objects);
	CC_SAFE_RELEASE(m_sortedSpawnObjects);
	CC_SAFE_RELEASE(m_spawnObjects);
	CC_SAFE_RELEASE(m_checkpoints);
	CC_SAFE_RELEASE(m_stateObjects);
	CC_SAFE_RELEASE(m_levelSettings);
	if (m_particles) {
		CCDictElement* element;
		CCDICT_FOREACH(m_particles, element) {
			CCArray* particles = (CCArray*)element->getObject();
			for (unsigned int i = 0; i < particles->count(); i++)
				((CCNode*)particles->objectAtIndex(i))->cleanup();
		}
	}
	CC_SAFE_RELEASE(m_particles);
	CC_SAFE_RELEASE(m_pickedUpItems);
	CC_SAFE_RELEASE(m_claimedParticles);
	CC_SAFE_RELEASE(m_replayActions);
	CC_SAFE_RELEASE(m_activeBGColorAction);
	CC_SAFE_RELEASE(m_activeLineColorAction);
	CC_SAFE_RELEASE(m_activeObjColorAction);
	CC_SAFE_RELEASE(m_activeGColorAction);
	CC_SAFE_RELEASE(m_activeTintObjColorAction);
	CC_SAFE_RELEASE(m_circleWaves);
	CC_SAFE_RELEASE(m_speedObjects);
	CC_SAFE_RELEASE(m_startSpeedObjects);
	GameManager::sharedState()->setPlayLayer(nullptr);
}

// 0x1a95a0
PlayLayer* PlayLayer::create(GJGameLevel* level)
{
	PlayLayer* ret = new PlayLayer();
	if (ret->init(level)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x1a9a80
CCScene* PlayLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	PlayLayer* layer = PlayLayer::create(level);
	scene->addChild(layer);
	scene->setObjType(CCObjectType::PlayLayer);
	return scene;
}

// 0x1a7dc0
bool PlayLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	GameManager::sharedState()->getRecordGameplay();
	m_testMode = false;

	s_screenRight = CCDirector::sharedDirector()->getScreenRight();
	s_screenLeft = CCDirector::sharedDirector()->getScreenLeft();
	s_screenTop = CCDirector::sharedDirector()->getScreenTop();
	s_screenBottom = CCDirector::sharedDirector()->getScreenBottom();
	s_screenRightHalf = s_screenRight * 0.5f;

	m_playbackMode = false;
	m_recordActions = level->getLevelType() == (GJLevelType)2;
	m_activeEnterEffect = EnterEffect::unk1;
	m_startPos = ccp(0, 105);
	unk_0x1c0 = 0;
	m_replayTime = 0.0;
	m_clkTimer = 0;
	m_attempts = 0;
	m_jumps = 0;
	m_endTriggered = false;
	m_isResetting = true;

	GameManager::sharedState()->setEditMode(false);
	GameManager::sharedState()->setPlayLayer(this);
	GameManager::sharedState()->setWasHigh(false);

	m_level = level;
	m_level->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_particles = CCDictionary::create();
	m_particles->retain();
	m_claimedParticles = CCDictionary::create();
	m_claimedParticles->retain();

	m_gameLayer = CCLayer::create();
	addChild(m_gameLayer, 1);

	m_pickedUpItems = CCDictionary::create();
	m_pickedUpItems->retain();

	m_checkpoints = CCArray::create();
	m_checkpoints->retain();
	m_speedObjects = CCArray::create();
	m_speedObjects->retain();
	m_startSpeedObjects = CCArray::create();
	m_startSpeedObjects->retain();
	m_circleWaves = CCArray::create();
	m_circleWaves->retain();
	m_hazards = CCArray::create();
	m_hazards->retain();
	m_activeObjects = CCArray::create();
	m_activeObjects->retain();
	m_objects = CCArray::create();
	m_objects->retain();
	m_spawnObjects = CCArray::create();
	m_spawnObjects->retain();
	m_stateObjects = CCArray::create();
	m_stateObjects->retain();
	m_bigActionContainer = CCArray::create();
	m_bigActionContainer->retain();

	unk_0x1e4 = CCNode::create();
	addChild(unk_0x1e4);
	unk_0x1e4->setVisible(false);
	m_objColorRef = CCSprite::create();
	addChild(m_objColorRef);
	m_objColorRef->setVisible(false);
	m_tintObjColorRef = CCSprite::create();
	addChild(m_tintObjColorRef);
	m_tintObjColorRef->setVisible(false);
	m_lineColorRef = CCSprite::create();
	addChild(m_lineColorRef);
	m_lineColorRef->setVisible(false);
	m_gColorRef = CCSprite::create();
	addChild(m_gColorRef);
	m_gColorRef->setVisible(false);

	CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet.png");
	m_batchNode = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_gameLayer->addChild(m_batchNode, 1);
	m_batchNodeAdd = CCSpriteBatchNode::createWithTexture(texture, 29);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };
	m_batchNodeAdd->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAdd, 0);
	m_batchNodeBottom = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_gameLayer->addChild(m_batchNodeBottom, -1);

	m_flyGroundBottom = GJFlyGroundLayer::create();
	addChild(m_flyGroundBottom, 5);
	m_flyGroundTop = GJFlyGroundLayer::create();
	addChild(m_flyGroundTop, 5);

	unk_0x1b8 = (int)(roundf(CCRANDOM_0_1() * 2) + 1);

	m_glitter = CCParticleSystemQuad::create("glitterEffect.plist");
	m_glitter->setPositionType(kCCPositionTypeFree);
	m_gameLayer->addChild(m_glitter, 0);
	m_glitter->setPosVar(ccp(CCDirector::sharedDirector()->getScreenScaleFactorW() * 480 / 1.8f, CCDirector::sharedDirector()->getScreenScaleFactorH() * 320 * 0.5f));
	m_glitter->stopSystem();

	m_player = PlayerObject::create(GameManager::sharedState()->getPlayerFrame(), GameManager::sharedState()->getPlayerShip(), nullptr);
	m_player->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor()));
	m_player->setSecondColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
	m_player->updateGlowColor();
	m_batchNode->addChild(m_player, 10);

	m_sections = CCArray::create();
	m_sections->retain();

	createObjectsFromSetup(m_level->getLevelString());

	if (!m_levelSettings) {
		m_levelSettings = LevelSettingsObject::create();
		m_levelSettings->retain();
	}

	m_background = CCSprite::create(GameManager::sharedState()->getBGTexture(m_levelSettings->getBGIdx()));
	ccTexParams texParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_background->getTexture()->setTexParameters(&texParams);
	addChild(m_background, -1);
	m_background->setAnchorPoint(ccp(0, 0));
	m_background->setScale(CCDirector::sharedDirector()->getScreenScaleFactorMax());
	ccBlendFunc bgBlend = { GL_ONE, GL_ZERO };
	m_background->setBlendFunc(bgBlend);
	m_background->setColor(ccc3(40, 125, 255));
	CCRect bgRect = m_background->getTextureRect();
	unk_0x15c = bgRect.size.width * m_background->getScale();
	bgRect.size.width *= 2;
	m_background->setTextureRect(bgRect);

	m_ground = GJGroundLayer::create(m_levelSettings->getGIdx());
	addChild(m_ground, 4);
	m_rollGroundBottom = GJGroundLayer::create(m_levelSettings->getGIdx());
	addChild(m_rollGroundBottom, 4);
	m_rollGroundTop = GJGroundLayer::create(m_levelSettings->getGIdx());
	addChild(m_rollGroundTop, 4);
	m_rollGroundTop->setScaleY(-1);

	ccBlendFunc normalBlend = { GL_ONE, GL_ZERO };
	unk_0x140 = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	unk_0x140->setAnchorPoint(ccp(0, 1));
	unk_0x140->setBlendFunc(normalBlend);
	CCRect squareRect = unk_0x140->getTextureRect();
	unk_0x140->setScaleX((winSize.width + 20) / squareRect.size.width);
	unk_0x140->setScaleY(((winSize.height - 320) * 0.5f + 10 + 20) / squareRect.size.height);
	unk_0x140->setPosition(ccp(-10, 0));
	unk_0x140->setColor(ccc3(0, 102, 255));
	m_flyGroundBottom->addChild(unk_0x140, 5);

	unk_0x144 = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	unk_0x144->setAnchorPoint(ccp(0, 0));
	unk_0x144->setScaleX((winSize.width + 20) / squareRect.size.width);
	unk_0x144->setScaleY(((winSize.height - 320) * 0.5f + 10 + 20) / squareRect.size.height);
	unk_0x144->setPosition(ccp(-10, 0));
	unk_0x144->setColor(ccc3(0, 102, 255));
	m_flyGroundTop->addChild(unk_0x144, 5);
	unk_0x144->setBlendFunc(normalBlend);

	unk_0x148 = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	m_flyGroundBottom->addChild(unk_0x148, 6);
	unk_0x148->setPosition(ccp(winSize.width * 0.5f, 0.5f));
	unk_0x148->setBlendFunc(additive);
	unk_0x148->setAnchorPoint(ccp(0.5f, 1));

	unk_0x14c = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	m_flyGroundTop->addChild(unk_0x14c, 6);
	unk_0x14c->setPosition(ccp(winSize.width * 0.5f, 0.5f));
	unk_0x14c->setBlendFunc(additive);
	unk_0x14c->setAnchorPoint(ccp(0.5f, 1));
	// TODO: the anchor/position constants for unk_0x14c were read as identical to unk_0x148; re-check against 0x1a8ba1..0x1a8c76

	unk_0x1a0 = winSize.height * 0.5f - 160 + 10;
	unk_0x1a4 = 160 + winSize.height * 0.5f - 10;
	m_flyGroundBottom->setPosition(ccp(0, unk_0x1a0));
	m_flyGroundTop->setPosition(ccp(0, unk_0x1a4));

	m_GEM = GameEffectsManager::create(this);
	m_GEM->retain();

	m_uiLayer = UILayer::create();
	addChild(m_uiLayer, 10);

	m_glitter->setStartColor(ccc4FFromccc3B(m_player->getGlowColor1()));
	m_glitter->setEndColor(ccc4f(0, 0, 0, 1));

	m_player->setPosition(m_startPos);

	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	SimpleAudioEngine::sharedEngine()->preloadBackgroundMusic(LevelTools::getAudioFileName(m_level->getAudioTrack()));

	m_audioEffectsLayer = AudioEffectsLayer::create(LevelTools::getAudioString(m_level->getAudioTrack()));
	m_background->addChild((CCNode*)m_audioEffectsLayer, 1);
	((CCNode*)m_audioEffectsLayer)->setVisible(false);

	m_attempts = 0;
	m_attemptLabel = CCLabelBMFont::create("Attempt 1", "bigFont.fnt");
	m_gameLayer->addChild(m_attemptLabel, 3);

	runAction(CCSequence::create(CCDelayTime::create(1.0f), CCCallFunc::create(this, callfunc_selector(PlayLayer::startGame)), nullptr));

	m_cleanReset = true;
	unk_0x1a9 = true;
	updateCamera(0);
	m_attemptLabel->setPosition(ccp(m_cameraPos.x + winSize.width * 0.5f, m_cameraPos.y + winSize.height * 0.5f + 125));

	m_progressBar = CCSprite::create("slidergroove2.png");
	addChild(m_progressBar, 10);
	m_progressFill = CCSprite::create("sliderBar2.png");
	unk_0x204 = 8;
	unk_0x200 = m_progressBar->getTextureRect().size.width - 4;
	ccTexParams fillParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_progressFill->getTexture()->setTexParameters(&fillParams);
	m_progressFill->setColor(m_player->getGlowColor1());
	m_progressBar->addChild(m_progressFill, -1);
	m_progressFill->setAnchorPoint(ccp(0, 0));
	m_progressFill->setPosition(ccp(2, 4));
	m_progressBar->setPosition(ccp(winSize.width * 0.5f, winSize.height - 8));
	updateProgressbar();
	toggleProgressbar();

	m_player->setVisible(m_testMode);

	tintBackground(m_levelSettings->getStartBGColor(), 0);
	tintGround(m_levelSettings->getStartGColor(), 0);
	tintLine(m_levelSettings->getStartLineColor(), 0);
	tintObjects(m_levelSettings->getStartObjColor(), 0);
	tintColorObjects(m_levelSettings->getStartTintObjColor(), 0);
	updateLevelColors();

	animateOutFlyGround(true);
	animateOutRollGround(true);

	m_player->togglePlayerScale(m_levelSettings->getStartMiniMode());
	switch (m_levelSettings->getStartMode()) {
	case 2:
		switchToRollMode(nullptr, true);
		break;
	case 3:
		switchToFlyMode(nullptr, true, true);
		break;
	case 1:
		switchToFlyMode(nullptr, true, false);
		break;
	}

	unk_0x120 = true;
	updateVisibility();
	updateCamera(0);
	toggleAudioRain(false);
	toggleGlitter(false);
	GameManager::sharedState()->resetMusic();
	return true;
}

// 0x1a67a0
void PlayLayer::createObjectsFromSetup(std::string setup)
{
	GJLevelType levelType = m_level->getLevelType();
	if (setup != " " && setup != "") {
		CCArray* objectStrings = splitToCCArray(std::string(setup.c_str()));
		m_levelSettings = LevelSettingsObject::objectFromString(std::string(((CCString*)objectStrings->objectAtIndex(0))->getCString()));
		m_levelSettings->retain();
		// TODO(LevelSettingsObject::updateColors @0x1d35a0): missing from LevelSettingsObject -- binary: m_levelSettings->updateColors(m_player->getGlowColor1(), m_player->getGlowColor2());
		m_tintObjectsUseBlend = m_levelSettings->getTintObjectsUseBlend();

		for (unsigned int i = 1; i < objectStrings->count(); i++) {
			GameObject* obj = GameObject::objectFromString(std::string(((CCString*)objectStrings->objectAtIndex(i))->getCString()));
			if (!obj)
				continue;
			if (obj->getType() == SecretCoin && levelType != (GJLevelType)1)
				continue;

			obj->setVisible(false);
			if (obj->getStartPos().x > unk_0x1c0)
				unk_0x1c0 = obj->getStartPos().x;

			if (obj->getBlendAdditive()) {
				if (obj->getUsePlayerColor())
					obj->setColor(m_player->getGlowColor1());
				else if (obj->getUsePlayerColor2())
					obj->setColor(m_player->getGlowColor2());
				obj->setObjectParent(m_batchNodeAdd);
			}
			else if (obj->getObjectZ() < 0) {
				obj->setObjectParent(m_batchNodeBottom);
			}
			else {
				obj->setObjectParent(m_batchNode);
			}

			addToSection(obj);
			m_objects->addObject(obj);
			if (obj->getShouldSpawn() && !obj->getTouchTriggered()) {
				m_spawnObjects->addObject(obj);
				obj->calculateSpawnXPos();
			}

			if (obj->getCopyPlayerColor1())
				obj->setTintColor(m_player->getGlowColor1());
			else if (obj->getCopyPlayerColor2())
				obj->setTintColor(m_player->getGlowColor2());

			if (obj->getFrame().find("rod_0") != std::string::npos) {
				// binary calls GameObject::getBallFrame(int) without an object (static in the binary)
				GameObject* ball = GameObject::create(obj->getBallFrame(unk_0x1b8));
				ball->setColor(m_player->getGlowColor1());
				ball->setObjectParent(m_batchNodeAdd);
				ball->setObjectKey(37);
				ball->customSetup();
				int notFlipped = !obj->isFlipY();
				CCPoint world = obj->convertToWorldSpace(ccp(0.5f * obj->getTextureRect().size.width, (float)notFlipped * obj->getTextureRect().size.height + (float)(notFlipped * 10)));
				ball->setStartPos(m_batchNodeAdd->convertToNodeSpace(world));
				ball->setScale(0.1f);
				addToSection(ball);
				ball->setVisible(false);
			}
			else if (obj->getFrame().find("portal_") != std::string::npos) {
				const char* backFrame;
				if (obj->getFrame() == "portal_01_front_001.png")
					backFrame = "portal_01_back_001.png";
				else if (obj->getFrame() == "portal_02_front_001.png")
					backFrame = "portal_02_back_001.png";
				else if (obj->getFrame() == "portal_03_front_001.png")
					backFrame = "portal_03_back_001.png";
				else if (obj->getFrame() == "portal_04_front_001.png")
					backFrame = "portal_04_back_001.png";
				else if (obj->getFrame() == "portal_05_front_001.png")
					backFrame = "portal_05_back_001.png";
				else if (obj->getFrame() == "portal_06_front_001.png")
					backFrame = "portal_06_back_001.png";
				else if (obj->getFrame() == "portal_07_front_001.png")
					backFrame = "portal_07_back_001.png";
				else if (obj->getFrame() == "portal_08_front_001.png")
					backFrame = "portal_08_back_001.png";
				else if (obj->getFrame() == "portal_09_front_001.png")
					backFrame = "portal_09_back_001.png";
				else
					backFrame = "portal_10_back_001.png";

				GameObject* back = GameObject::create(backFrame);
				back->setObjectKey(38);
				back->customSetup();
				back->setStartPos(obj->getPosition());
				back->setObjectParent(m_batchNode);
				back->setObjectZ(-1);
				back->setFlipX(obj->isFlipX());
				back->setFlipY(obj->isFlipY());
				back->setRotation(obj->getRotation());
				back->setStartRotation(obj->getRotation());
				addToSection(back);
			}
			else {
				int key = obj->getObjectKey();
				if (key == 31) {
					if (obj->getPosition().x > m_startPos.x) {
						m_startPos = obj->getPosition();
						m_testMode = true;
					}
				}
				else if (key >= 200 && key <= 203 && obj->getEditorSelected()) {
					int speed = 0;
					switch (key) {
					case 200: speed = 1; break;
					case 201: speed = 0; break;
					case 202: speed = 2; break;
					case 203: speed = 3; break;
					}
					m_startSpeedObjects->addObject(SpeedObject::create(speed, obj->getRealPosition().x - obj->getObjectRect().size.width * 0.5f));
				}
			}
		}
	}

	m_levelLength = unk_0x1c0 + 340;
	if (!(m_levelLength > s_screenRight + 300))
		m_levelLength = s_screenRight + 300;

	m_endObject = EndPortalObject::create();
	m_endObject->setStartPos(ccp(m_levelLength, 225));
	m_endObject->setObjectParent(m_batchNode);
	m_endObject->setObjectZ(11);
	addToSection(m_endObject);
	// TODO(EndPortalObject::updateColors @0x217590): missing from EndPortalObject -- binary: m_endObject->updateColors(m_player->getGlowColor1());
	m_endObject->setVisible(false);
	m_spawnObjects->addObject(m_endObject);
	m_endObject->calculateSpawnXPos();
}

// 0x1a3d80
void PlayLayer::update(float dt)
{
	float step = dt * 60;

	if (!m_player->getIsLocked())
		m_player->setPosition(m_realPlayerPos);
	m_player->setTouchedRing(nullptr);

	for (unsigned int i = 0; i < m_stateObjects->count(); i++)
		((GameObject*)m_stateObjects->objectAtIndex(i))->setStateVar(false);
	for (unsigned int i = 0; i < m_activeObjects->count(); i++)
		((GameObject*)m_activeObjects->objectAtIndex(i))->update(step);

	int steps = 4;
	float rounded = roundf(step * 4);
	if (rounded > 4)
		steps = (int)rounded;

	m_player->setLastP(m_player->getPosition());

	for (int i = 0; !m_playerDead && i < steps; i++) {
		m_replayTime += dt / steps;
		if (unk_0x211)
			saveRecordAction(true);
		else if (unk_0x212)
			saveRecordAction(false);
		updateReplay((float)m_replayTime);
		m_player->update(step / steps);
		checkCollisions(step / steps);
	}

	if (m_player->isFlying())
		m_player->updateShipRotation(step);

	for (unsigned int i = 0; i < m_stateObjects->count(); i++)
		((GameObject*)m_stateObjects->objectAtIndex(i))->updateState();

	bool flipping = false;
	CCPoint flipPos;
	if (!m_player->getIsLocked()) {
		m_realPlayerPos = m_player->getPosition();
		float flip = m_flipValue;
		if (flip != 0 && flip != 1) {
			if (unk_0x1d8 == -1)
				flip = 1 - flip;
			flipPos = m_player->getPosition() + ccp(flip * 150, 0);
			flipping = true;
		}
	}

	updateCamera(step);
	updateVisibility();
	checkSpawnObjects();
	m_clkTimer += dt;
	m_audioEffectsLayer->audioStep(dt);
	updateLevelColors();
	if (flipping)
		m_player->setPosition(flipPos);
	updateProgressbar();
	updateEffectPositions();
}

// 0x19ea60
void PlayLayer::updateCamera(float dt)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float xOffset = 75 - winSize.width * 0.5f;
	CCPoint camPos = m_cameraPos;
	float targetY = camPos.y;
	CCPoint playerPos = m_player->getPosition();
	float rate;

	if (m_player->isFlying() && !m_player->getRollMode()) {
		targetY = unk_0x110 - winSize.height * 0.5f;
		if (!(targetY > 0))
			targetY = 0;
		rate = 30;
	}
	else {
		float bottomMargin;
		float topMargin;
		if (m_player->getGravityFlipped()) {
			bottomMargin = 90;
			topMargin = 120;
		}
		else {
			bottomMargin = 120;
			topMargin = 90;
		}
		if (m_player->getPosition().y > camPos.y + winSize.height - topMargin)
			targetY = playerPos.y - winSize.height + topMargin;
		else if (bottomMargin + camPos.y > m_player->getPosition().y)
			targetY = playerPos.y - bottomMargin;

		rate = 10;
		if (!m_player->getGravityFlipped() && m_player->getLastGroundPos().y == 105) {
			if (camPos.y + winSize.height - topMargin >= m_player->getPosition().y)
				targetY = 0;
		}
	}

	rate = rate / dt;
	float newY = camPos.y + (targetY - camPos.y) / rate;
	newY = newY > 0 ? newY : 0;
	float maxY = 1740 - winSize.height;
	newY = newY < maxY ? newY : maxY;
	camPos.y = newY;
	camPos = ccp(xOffset + m_player->getPosition().x, newY);

	if (unk_0x1a9)
		camPos.x = camPos.x > 15 ? camPos.x : 15;

	if (!m_cameraMovingX || !m_cameraMovingY) {
		float levelLength = m_levelLength;
		float width = winSize.width;
		float screenLeft = CCDirector::sharedDirector()->getScreenLeft();
		if (m_levelLength > 0) {
			float maxX = levelLength - width + screenLeft;
			camPos.x = camPos.x < maxX ? camPos.x : maxX;
			if (50 > maxX - camPos.x)
				moveCameraToPos(ccp(maxX, m_endObject->getPosition().y - winSize.height * 0.5f));
		}
		if (!m_cameraMovingX)
			m_cameraPos.x = camPos.x;
		if (!m_cameraMovingY)
			m_cameraPos.y = camPos.y;
	}

	CCPoint pos = m_cameraPos;
	if (m_shaking) {
		pos.x = CCRANDOM_MINUS1_1() * m_shakeStrength + pos.x;
		pos.y = CCRANDOM_MINUS1_1() * m_shakeStrength + pos.y;
	}

	if (m_flipValue == 1) {
		unk_0x1d8 = -1;
		m_attemptLabel->setScaleX(-1);
	}
	else if (m_flipValue == 0) {
		unk_0x1d8 = 1;
		m_attemptLabel->setScaleX(1);
	}

	m_gameLayer->getCamera()->setCenterXYZ(pos.x, pos.y, 0);
	float eyeZ = m_gameLayer->getCamera()->getZEye() * unk_0x1d8;
	m_gameLayer->getCamera()->setEyeXYZ(pos.x, pos.y, eyeZ);

	float flipMod;
	if (0.5f < m_flipValue)
		flipMod = (m_flipValue - 0.5f) * -2;
	else
		flipMod = 1 - (m_flipValue + m_flipValue);

	float offset;
	if (unk_0x1d4 == 0)
		offset = 0;
	else
		offset = xOffset - pos.x - unk_0x1d4;

	CCPoint bgPos = ccp(m_background->getPosition().x + 0.1f * offset * flipMod, -pos.y * 0.1f);
	float bgWidth = unk_0x15c;
	if (-bgWidth > bgPos.x) {
		do bgPos.x += bgWidth; while (-bgWidth > bgPos.x);
	}
	if (bgPos.x > 0) {
		do bgPos.x -= bgWidth; while (bgPos.x > 0);
	}
	m_background->setPosition(bgPos);

	CCPoint groundPos = ccp(m_ground->getGroundSprite()->getPosition().x + offset * flipMod, 90);
	// the binary wraps bgPos.x a second time here (no effect, bgPos is not used again)
	bgWidth = unk_0x15c;
	if (-bgWidth > bgPos.x) {
		do bgPos.x += bgWidth; while (-bgWidth > bgPos.x);
	}
	if (bgPos.x > 0) {
		do bgPos.x -= bgWidth; while (bgPos.x > 0);
	}
	float groundWidth = m_ground->getGroundWidth();
	if (-groundWidth > groundPos.x) {
		do groundPos.x += groundWidth; while (-groundWidth > groundPos.x);
	}
	if (groundPos.x > 0) {
		do groundPos.x -= groundWidth; while (groundPos.x > 0);
	}
	m_ground->getGroundSprite()->setPosition(groundPos);
	m_rollGroundBottom->getGroundSprite()->setPosition(groundPos);
	m_rollGroundTop->getGroundSprite()->setPosition(groundPos);

	m_ground->setPosition(ccp(0, 1 - pos.y));
	m_glitter->setPosition(ccp(winSize.width * 0.5f + pos.x, winSize.height * 0.5f + pos.y));

	unk_0x1d4 = xOffset - pos.x;

	if (m_rollGroundBottom->getIsActive() || m_flyGroundBottom->getIsActive())
		m_ground->setVisible(false);
	else
		m_ground->setVisible(m_ground->getPosition().y + 90 >= 0);
}

// 0x1a2af0
void PlayLayer::updateVisibility()
{
	float audioScale = m_audioEffectsLayer->getAudioScale();
	bool flipping = isFlipping();
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float camX = m_cameraPos.x;
	int startSection = (int)(floorf(camX / 100) - 1);
	int endSection = (int)(ceilf((camX + winSize.width) / 100) + 1);
	CCRect viewRect = CCRect(camX, m_cameraPos.y, winSize.width, winSize.height);

	ccColor3B lightBG = getLightBGColor();
	ccColor3B specialLight = lightBG;
	ccColor3B bgColor = getBGColor();
	bool useMixedLight = false;
	float bgSum = (float)(bgColor.r + bgColor.g + bgColor.b);
	if (150 > bgSum) {
		specialLight = getMixedColor(lightBG, m_player->getGlowColor1(), bgSum / 150);
		useMixedLight = true;
	}

	float halfOffset = winSize.width * 0.5f - 75;
	float rightStart = halfOffset + 110;
	float rightRange = CCDirector::sharedDirector()->getScreenRight() - rightStart - 90;
	float leftRange = halfOffset - 30;
	bool playerDead = m_player->getIsDead();
	ccColor3B objColor = m_objColorRef->getColor();
	ccColor3B tintObjColor = m_tintObjColorRef->getColor();

	for (int s = startSection; s <= endSection; s++) {
		if (s < 0 || s >= (int)m_sections->count())
			continue;
		CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < section->count(); i++) {
			GameObject* obj = (GameObject*)section->objectAtIndex(i);
			if (!viewRect.intersectsRect(obj->getObjectTextureRect()) && !obj->getIgnoreScreenCheck())
				continue;

			obj->getObjectRect();
			obj->activateObject();

			if (obj->getUseAudioScale()) {
				if (obj->getCustomAudioScale()) {
					float range = obj->getMaxAudioScale() - obj->getMinAudioScale();
					obj->setScale(obj->getMinAudioScale() + (audioScale - 0.1f) * range);
				}
				else {
					obj->setScale(audioScale);
				}
			}

			CCPoint realPos = obj->getRealPosition();
			float extra = 0;
			if (obj->getType() == Decoration)
				extra = 0.4f * obj->getTextureRect().size.width;
			float mod = getRelativeMod(realPos, 70, 70, extra);

			if (obj->getIsTintObject())
				obj->setObjectColor(objColor);
			obj->setChildColor(tintObjColor);
			if (obj->getUseBGColor())
				obj->setObjectColor(specialLight);
			if (obj->getObjectKey() == 143)
				obj->setGlowColor(lightBG);
			if (obj->getDontTransform())
				continue;

			bool fade = true;
			if (obj->getDontFade() && !(obj->getDontFadeTinted() && m_tintObjectsUseBlend)) {
				if ((obj->getEnterEffect() == 0 || obj->getEnterEffect() == 1) && m_activeEnterEffect == EnterEffect::unk1) {
					obj->setOpacity(255);
					fade = false;
				}
			}
			if (fade)
				obj->setOpacity((GLubyte)(int)(mod * 255));

			if (obj->getGlowUseBGColor()) {
				if (obj->getUseSpecialLight())
					obj->setGlowColor(specialLight);
				else
					obj->setGlowColor(lightBG);
			}

			if (obj->getInvisibleMode()) {
				float mod2 = getRelativeMod(realPos, 50, 70, extra);
				if (playerDead) {
					obj->setGlowColor(lightBG);
				}
				else {
					float camX2 = m_cameraPos.x;
					float dist;
					float range;
					if (realPos.x > rightStart + camX2) {
						dist = realPos.x - extra - camX2 - rightStart;
						range = rightRange;
					}
					else {
						dist = halfOffset + camX2 - realPos.x - extra;
						range = leftRange;
					}
					dist = dist / (range < 1 ? 1 : range);

					float opacity;
					float glowMod;
					if (1 > dist) {
						if (dist > 0) {
							opacity = (dist * 0.95f + 0.05f) * 255;
							glowMod = dist;
						}
						else {
							opacity = 12.75f;
							glowMod = 0;
						}
					}
					else {
						opacity = 255;
						glowMod = 1;
					}

					float fadeOpacity = mod2 * 255;
					obj->setOpacity(opacity > fadeOpacity ? (GLubyte)(int)fadeOpacity : (GLubyte)(int)opacity);
					float glowOpacity = (glowMod * 0.85f + 0.15f) * 255;
					obj->setGlowOpacity(glowOpacity > fadeOpacity ? (GLubyte)(int)fadeOpacity : (GLubyte)(int)glowOpacity);

					float ratio = obj->getOpacity() / 255.0f;
					if (ratio > 0.8f) {
						ccColor3B base = useMixedLight ? specialLight : ccWHITE;
						obj->setGlowColor(getMixedColor(lightBG, base, (1 - (ratio - 0.8f) / 0.2f) * 0.3f + 0.7f));
					}
					else {
						obj->setGlowColor(lightBG);
					}
				}
			}

			applyEnterEffect(obj);

			if (flipping) {
				float flip = m_flipValue;
				if (unk_0x1d8 == -1)
					flip = 1 - flip;
				CCPoint objPos = obj->getPosition();
				obj->setPosition(ccp(((s_screenRight + s_screenLeft) - (objPos.x - m_cameraPos.x) * 2) * flip + objPos.x, objPos.y));

				float rotation = fabsf(obj->getRotation());
				bool sideways = rotation == 90 || rotation == 270;
				if (obj->getUseAudioScale())
					continue;
				if (unk_0x1d8 == 1) {
					if (m_flipValue < 0.5f)
						continue;
				}
				else {
					if (0.5f < m_flipValue)
						continue;
				}
				if (sideways)
					obj->setScaleY(-obj->getScaleY());
				else
					obj->setScaleX(-obj->getScaleX());
			}
		}
	}

	if (!unk_0x120 && unk_0x1b0 <= unk_0x1b4) {
		for (int s = unk_0x1b0; s <= unk_0x1b4; s++) {
			if (s < 0 || s >= (int)m_sections->count())
				continue;
			CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
			for (unsigned int i = 0; i < section->count(); i++)
				((GameObject*)section->objectAtIndex(i))->deactivateObject();
		}
	}
	// as in the binary (0x1a2fe9..0x1a30a7) there is no in-new-range test: activateObject clears m_shouldHide, so the
	// first deactivateObject on a still-visible object only re-arms it

	unk_0x1b0 = startSection;
	unk_0x120 = false;
	unk_0x1b4 = endSection;
	unk_0x224 = false;
}

// 0x1a1a20
void PlayLayer::checkCollisions(float dt)
{
	float scaleOffset;
	if (m_player->getPlayerScale() == 1)
		scaleOffset = 0;
	else
		scaleOffset = (1 - m_player->getPlayerScale()) * 30 * 0.5f;

	float groundY = 105 - scaleOffset;
	bool checkTop = true;
	if (groundY > m_player->getPosition().y && !m_player->isFlying()) {
		if (m_player->getGravityFlipped()) {
			if (!m_player->isSafeFlip()) {
				destroyPlayer();
				return;
			}
			m_player->setPosition(ccp(m_player->getPosition().x, groundY));
			m_player->hitGround(true);
			m_player->setOnGround(false);
			return;
		}
		if (!m_player->getIsJumping()) {
			m_player->setPosition(ccp(m_player->getPosition().x, groundY));
			m_player->hitGround(false);
		}
		checkTop = false;
	}
	if (checkTop && m_player->getPosition().y > scaleOffset + 1890) {
		destroyPlayer();
		return;
	}

	if (m_player->isFlying() || m_player->getRollMode()) {
		float ceiling = unk_0x11c - 15 + scaleOffset;
		if (m_player->getPosition().y > ceiling) {
			m_player->setPosition(ccp(m_player->getPosition().x, ceiling));
			m_player->hitGround(!m_player->getGravityFlipped());
		}
		else {
			float floor = unk_0x118 + 15 - scaleOffset;
			if (floor > m_player->getPosition().y) {
				m_player->setPosition(ccp(m_player->getPosition().x, floor));
				m_player->hitGround(m_player->getGravityFlipped());
			}
		}
	}

	int section = sectionForPos(m_player->getPosition());
	for (int s = section - 1; s <= section + 1; s++) {
		if (s < 0 || s >= (int)m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (obj->getIsSleeping())
				continue;
			if (obj->getType() == Hazard) {
				m_hazards->addObject(obj);
				continue;
			}
			if (obj->getIsDisabled())
				continue;
			if (obj->getHasBeenActivated())
				continue;

			CCRect playerRect = m_player->getObjectRect();
			CCRect objRect = obj->getObjectRect();
			if (!playerRect.intersectsRect(objRect))
				continue;
			if (obj->getRadius() > 0 && !objectIntersectsCircle(m_player, obj))
				continue;

			switch (obj->getType()) {
			case InvertGravityPortal:
				if (!m_player->getGravityFlipped())
					playGravityEffect(true);
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				m_player->flipGravity(true, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case NormalGravityPortal:
				if (m_player->getGravityFlipped())
					playGravityEffect(false);
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				m_player->flipGravity(false, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case ShipPortal:
				switchToFlyMode(obj, false, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case CubePortal:
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				exitFlyMode();
				exitBirdMode();
				exitRollMode();
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case YellowPad:
			case GravityPad: {
				m_player->setPortalP(obj->getPosition() + ccp(0, -10));
				obj->triggerActivated();
				float force = 1.0f;
				if (obj->getType() == GravityPad) {
					if (m_player->getFlyMode())
						force = 0.35f;
					else if (m_player->getBirdMode())
						force = 0.4f;
					else if (m_player->getRollMode())
						force = 0.7f;
					else
						force = 0.65f;
				}
				m_player->setPortalObject(obj);
				m_player->propellPlayer(force);
				break;
			}
			case unk11: {
				bool flipY = obj->isFlipY();
				bool upsideDown = fabsf(obj->getRotation()) == 180;
				bool flip = flipY ? upsideDown : !upsideDown;
				if (flip == m_player->getGravityFlipped())
					continue;
				playGravityEffect(flip);
				m_player->setPortalP(obj->getPosition() + ccp(0, -10));
				obj->triggerActivated();
				m_player->setPortalObject(obj);
				m_player->propellPlayer(0.8f);
				m_player->flipGravity(flip, true);
				break;
			}
			case unk12:
			case unk13:
			case unk14:
				m_player->setTouchedRing(obj);
				obj->powerOnObject();
				if (!m_player->isFlying())
					m_player->ringJump();
				break;
			case unk15:
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				toggleFlipped(true, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk16:
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				toggleFlipped(false, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk17:
				switchToRollMode(obj, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk18:
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				m_player->togglePlayerScale(false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk19:
				m_player->setPortalP(obj->getPosition());
				m_player->setPortalObject(obj);
				m_player->togglePlayerScale(true);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk20:
				switchToFlyMode(obj, false, true);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk21:
				obj->triggerObject();
				obj->triggerActivated();
				break;
			case SecretCoin:
				if (m_practiceMode)
					continue;
				obj->triggerObject();
				obj->triggerActivated();
				obj->destroyObject();
				if (!hasUniqueCoin(obj))
					pickupItem(obj);
				break;
			default:
				m_player->collidedWithObject(dt, obj);
				break;
			}
		}
	}

	for (unsigned int i = 0; i < m_hazards->count(); i++) {
		GameObject* hazard = (GameObject*)m_hazards->objectAtIndex(i);
		CCRect playerRect = m_player->getObjectRect();
		CCRect hazardRect = hazard->getObjectRect();
		if (!playerRect.intersectsRect(hazardRect))
			continue;
		if (hazard->getRadius() > 0 && !objectIntersectsCircle(m_player, hazard))
			continue;
		if (!m_playbackMode) {
			destroyPlayer();
			return;
		}
	}
	m_hazards->removeAllObjects();
}

// 0x1a1420
void PlayLayer::destroyPlayer()
{
	if (m_player->getIsLocked() || m_playerDead)
		return;

	if (!m_showingHint && m_level->getLevelID() == 1 && !m_player->getHasJumped() && m_attempts > 1)
		showHint();
	if (!m_showingHint && m_level->getLevelID() == 3 && !m_player->getHasRingJumped() && m_attempts > 1)
		showHint();

	m_playerDead = true;
	m_player->playerDestroyed();

	bool newBest = false;
	if (!m_testMode) {
		int percent = (int)(m_player->getPosition().x / m_levelLength * 100);
		newBest = !m_practiceMode && percent > m_level->getNormalPercent();
		m_level->savePercentage(percent, m_practiceMode);
		if (m_level->getLevelType() == (GJLevelType)1)
			GameManager::sharedState()->reportPercentageForLevel(m_level->getLevelID(), percent, m_practiceMode);
	}
	if (!m_practiceMode)
		m_lastRunPercent = (int)(m_player->getPosition().x / m_levelLength * 100);
	if (!m_practiceMode)
		SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);

	GameSoundManager::sharedManager()->playEffect("explode_11.ogg", 1, 0, 0.65f);

	if (!GameManager::sharedState()->getAutoRetryLevel() && !m_practiceMode) {
		GameManager::sharedState()->getPlayLayer()->getUILayer()->disableMenu();
		runAction(CCSequence::create(CCDelayTime::create(0.5f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showRetryLayer)), nullptr));
	}
	else {
		m_resetQueued = true;
		float delay = 1.0f;
		if (newBest) {
			delay = 1.4f;
			showNewBest();
		}
		stopActionByTag(16);
		CCSequence* seq = CCSequence::create(CCDelayTime::create(delay), CCCallFunc::create(this, callfunc_selector(PlayLayer::delayedResetLevel)), nullptr);
		seq->setTag(16);
		runAction(seq);
	}
}

// 0x1a5a80
void PlayLayer::resetLevel()
{
	m_replayTime = 0.0;
	m_isResetting = true;
	m_resetQueued = false;
	m_showingEndLayer = false;
	m_endTriggered = false;
	m_didAwardStars = false;
	m_didJump = false;
	m_recordString = "";
	unk_0x20c = 0;
	m_uiLayer->enableMenu();
	stopCameraShake();
	m_activeEnterEffect = EnterEffect::unk1;
	stopActionByTag(10);
	stopActionByTag(11);
	m_cameraMovingX = false;
	m_cameraMovingY = false;
	toggleGlitter(false);
	m_playerDead = false;
	unk_0x1a9 = m_cleanReset;
	clearPickedUpItems();
	m_speedObjects->removeAllObjects();
	m_claimedParticles->removeAllObjects();

	for (unsigned int i = 0; i < m_objects->count(); i++) {
		GameObject* obj = (GameObject*)m_objects->objectAtIndex(i);
		obj->resetObject();
		obj->setEnterEffect(1);
	}

	m_isFlipped = false;
	m_flipValue = 0;
	unk_0x1d4 = 0;
	unk_0x1d8 = 1;
	stopActionByTag(14);
	m_cameraPortal = nullptr;
	m_audioEffectsLayer->resetAudioVars();
	m_player->resetObject();
	animateOutFlyGround(true);
	animateOutRollGround(true);

	CC_SAFE_RELEASE_NULL(m_sortedSpawnObjects);
	m_sortedSpawnObjects = CCArray::create();
	m_sortedSpawnObjects->retain();
	for (unsigned int i = 0; i < m_spawnObjects->count(); i++)
		m_sortedSpawnObjects->addObject(m_spawnObjects->objectAtIndex(i));
	qsort(m_sortedSpawnObjects->data->arr, m_sortedSpawnObjects->data->num, sizeof(CCObject*), xComp);

	unk_0x224 = false;
	m_tintObjectsUseBlend = m_levelSettings->getTintObjectsUseBlend();
	unk_0x1e4->stopAllActions();
	unk_0x1e4->setVisible(false);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_cameraPos.y = m_player->getPosition().y - winSize.height + 90;
	updateCamera(0);

	if (unk_0x120) {
		for (int s = unk_0x1b0; s <= unk_0x1b4; s++) {
			if (s < 0 || s >= (int)m_sections->count())
				continue;
			CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
			for (unsigned int i = 0; i < section->count(); i++) {
				GameObject* obj = (GameObject*)section->objectAtIndex(i);
				obj->setShouldHide(true);
				obj->deactivateObject();
			}
		}
	}
	updateVisibility();
	m_cleanReset = false;

	tintBackground(m_levelSettings->getStartBGColor(), 0);
	tintGround(m_levelSettings->getStartGColor(), 0);
	tintLine(m_levelSettings->getStartLineColor(), 0);
	tintObjects(m_levelSettings->getStartObjColor(), 0);
	tintColorObjects(m_levelSettings->getStartTintObjColor(), 0);

	loadLastCheckpoint();

	if (m_checkpoints->count() == 0) {
		m_player->togglePlayerScale(m_levelSettings->getStartMiniMode());
		switch (m_levelSettings->getStartMode()) {
		case 2:
			switchToRollMode(nullptr, true);
			break;
		case 3:
			switchToFlyMode(nullptr, true, true);
			break;
		case 1:
			switchToFlyMode(nullptr, true, false);
			break;
		}
		switch (m_levelSettings->getStartSpeed()) {
		case 2:
			m_player->updateTimeMod(1.1f);
			break;
		case 3:
			m_player->updateTimeMod(1.3f);
			break;
		case 1:
			m_player->updateTimeMod(0.7f);
			break;
		}
	}

	m_realPlayerPos = m_player->getPosition();
	updateLevelColors();
	updateCamera(0);
	updateVisibility();
	updateAttempts();
	GameStatsManager::sharedState()->incrementStat("2");
	m_level->setAttempts(m_level->getAttempts() + 1);
	updateProgressbar();

	const char* music = LevelTools::getAudioFileName(m_level->getAudioTrack());
	if (m_practiceMode) {
		SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
	else if (m_player->getPosition().x > 0) {
		if (!SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying())
			SimpleAudioEngine::sharedEngine()->playBackgroundMusic(music, false);
		// TODO(SimpleAudioEngine::setBackgroundMusicTime): needed here -- binary: SimpleAudioEngine::sharedEngine()->setBackgroundMusicTime(timeForXPos(m_player->getPosition().x, true));
		SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
	else {
		if (SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying())
			SimpleAudioEngine::sharedEngine()->rewindBackgroundMusic();
		else
			SimpleAudioEngine::sharedEngine()->playBackgroundMusic(music, false);
	}

	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode)
		tryStartRecord();
	m_isResetting = false;
}

// 0x5fb114 / 0x5fb120 (index speed - 1), 311.58011f for any other speed
static const float s_speedValues[3] = { 251.16008f, 387.42014f, 468.00015f };
// 0x5fb104 (index objectKey - 200)
static const int s_speedObjectSpeeds[4] = { 1, 0, 2, 3 };

// 0x1999b0
ColorAction* PlayLayer::getActiveBGColorAction() const
{
	return m_activeBGColorAction;
}

// 0x1999c0
ColorAction* PlayLayer::getActiveGColorAction() const
{
	return m_activeGColorAction;
}

// 0x1999d0
ColorAction* PlayLayer::getActiveLineColorAction() const
{
	return m_activeLineColorAction;
}

// 0x1999e0
ColorAction* PlayLayer::getActiveObjColorAction() const
{
	return m_activeObjColorAction;
}

// 0x1999f0
ColorAction* PlayLayer::getActiveTintObjColorAction() const
{
	return m_activeTintObjColorAction;
}

// 0x19a400
void PlayLayer::setActiveBGColorAction(ColorAction* action)
{
	if (m_activeBGColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeBGColorAction);
		m_activeBGColorAction = action;
	}
}

// 0x19a390
void PlayLayer::setActiveGColorAction(ColorAction* action)
{
	if (m_activeGColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeGColorAction);
		m_activeGColorAction = action;
	}
}

// 0x19a320
void PlayLayer::setActiveLineColorAction(ColorAction* action)
{
	if (m_activeLineColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeLineColorAction);
		m_activeLineColorAction = action;
	}
}

// 0x19a2b0
void PlayLayer::setActiveObjColorAction(ColorAction* action)
{
	if (m_activeObjColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeObjColorAction);
		m_activeObjColorAction = action;
	}
}

// 0x19a240
void PlayLayer::setActiveTintObjColorAction(ColorAction* action)
{
	if (m_activeTintObjColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeTintObjColorAction);
		m_activeTintObjColorAction = action;
	}
}

// 0x199db0
void PlayLayer::stopCameraShake()
{
	m_shaking = false;
}

// 0x199dc0
void PlayLayer::gravityEffectFinished()
{
	unk_0x20c--;
	if (unk_0x20c < 0)
		unk_0x20c = 0;
}

// 0x199df0
void PlayLayer::animateOutFlyGroundFinished()
{
	m_flyGroundBottom->setVisible(false);
	m_flyGroundTop->setVisible(false);
}

// 0x199e40
void PlayLayer::animateOutRollGroundFinished()
{
	m_rollGroundBottom->setVisible(false);
	m_rollGroundTop->setVisible(false);
}

// 0x19a470
void PlayLayer::onEnterTransitionDidFinish()
{
	AppDelegate::get()->setPaused(false);
	CCLayer::onEnterTransitionDidFinish();
}

// 0x19a6d0
void PlayLayer::flipFinished()
{
	m_player->levelFlipFinished();
}

// 0x19a710
void PlayLayer::circleWaveWillBeRemoved(CCCircleWave* wave)
{
	m_circleWaves->removeObject(wave, true);
}

// 0x19a750
void PlayLayer::showRetryLayer()
{
	m_showingEndLayer = true;
	RetryLevelLayer* layer = RetryLevelLayer::create();
	addChild(layer, 100);
	layer->showLayer(false);
}

// 0x19a7c0
void PlayLayer::showEndLayer()
{
	m_showingEndLayer = true;
	EndLevelLayer* layer = EndLevelLayer::create();
	addChild(layer, 100);
	layer->showLayer(false);
}

// 0x19a830
void PlayLayer::spawnCircle()
{
	CCCircleWave* wave = CCCircleWave::create(10, CCDirector::sharedDirector()->getScreenRight(), 0.5f, true);
	wave->setLineWidth(4);
	wave->setColor(m_player->getGlowColor1());
	wave->setPosition(m_endObject->getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->setCircleMode(CircleMode::Outline);
}

// 0x19a950
void PlayLayer::onExit()
{
	if (!AppDelegate::get()->getPaused()) {
		AppDelegate::get()->setPaused(true);
		CCLayer::onExit();
	}
}

// 0x19c520
ccColor3B PlayLayer::transformColor(ccColor3B color, float vAdd, float sSub, float sMin)
{
	RGBA rgba;
	rgba.r = color.r / 255.0;
	rgba.g = color.g / 255.0;
	rgba.b = color.b / 255.0;
	rgba.a = 1;
	HSV hsv = CCControlUtils::HSVfromRGB(rgba);
	hsv.v = MIN(hsv.v + vAdd, 1.0);
	hsv.s = MAX(hsv.s - sSub, (double)sMin);
	RGBA result = CCControlUtils::RGBfromHSV(hsv);
	return ccc3((GLubyte)(result.r * 255.0), (GLubyte)(result.g * 255.0), (GLubyte)(result.b * 255.0));
}

// 0x19c6c0
ccColor3B PlayLayer::getLightBGColor()
{
	return transformColor(m_background->getColor(), 0.2f, 0.2f, 0.01f);
}

// 0x19c740
ccColor3B PlayLayer::getMixedColor(ccColor3B color1, ccColor3B color2, float ratio)
{
	float r = color1.r * ratio + color2.r * (1 - ratio);
	float g = color1.g * ratio + color2.g * (1 - ratio);
	float b = color1.b * ratio + color2.b * (1 - ratio);
	ccColor3B result;
	if (r > 255)
		result.r = 255;
	else if (r <= 0)
		result.r = 0;
	else
		result.r = (GLubyte)(int)r;
	if (g > 255)
		result.g = 255;
	else if (g <= 0)
		result.g = 0;
	else
		result.g = (GLubyte)(int)g;
	if (b > 255)
		result.b = 255;
	else if (b <= 0)
		result.b = 0;
	else
		result.b = (GLubyte)(int)b;
	return result;
}

// 0x19c830
std::string PlayLayer::getParticleKey(int objType, const char* file, int zOrder, tCCPositionType positionType)
{
	return std::string(CCString::createWithFormat("%i%s%i%i", objType, file, zOrder, positionType)->getCString());
}

// 0x19ca90
std::string PlayLayer::getParticleKey2(std::string key)
{
	return std::string(CCString::createWithFormat("%s%s", key.c_str(), "2")->getCString());
}

// 0x19d520
bool PlayLayer::hasUniqueCoin(GameObject* obj)
{
	return GameStatsManager::sharedState()->hasUniqueItem(m_level->getCoinKey(obj->getUniqueID()));
}

// 0x19d580
int PlayLayer::sectionForPos(CCPoint pos)
{
	return (int)floorf(pos.x / 100);
}

// 0x19d5c0
void PlayLayer::addToSection(GameObject* obj)
{
	int section = sectionForPos(obj->getPosition());
	while (m_sections->count() < (unsigned int)(section + 1))
		m_sections->addObject(CCArray::create());
	((CCArray*)m_sections->objectAtIndex(section))->addObject(obj);
	obj->setSectionIdx(section);
}

// 0x19d690
void PlayLayer::removeObjectFromSection(GameObject* obj)
{
	((CCArray*)m_sections->objectAtIndex(obj->getSectionIdx()))->removeObject(obj, true);
}

// 0x19d6f0
void PlayLayer::reorderObjectSection(GameObject* obj)
{
	if (sectionForPos(obj->getRealPosition()) != obj->getSectionIdx()) {
		removeObjectFromSection(obj);
		addToSection(obj);
	}
}

// 0x19d780
void PlayLayer::registerActiveObject(GameObject* obj)
{
	if (!m_activeObjects->containsObject(obj))
		m_activeObjects->addObject(obj);
}

// 0x19d7e0
void PlayLayer::unregisterActiveObject(GameObject* obj)
{
	m_activeObjects->removeObject(obj, true);
}

// 0x19d820
void PlayLayer::registerStateObject(GameObject* obj)
{
	if (!m_stateObjects->containsObject(obj))
		m_stateObjects->addObject(obj);
}

// 0x19d880
void PlayLayer::unregisterStateObject(GameObject* obj)
{
	m_stateObjects->removeObject(obj, true);
}

// 0x19d8c0
void PlayLayer::updateLevelColors()
{
	ccColor3B gColor = m_gColorRef->getColor();
	m_ground->getGroundSprite()->setColor(gColor);
	unk_0x140->setColor(gColor);
	unk_0x144->setColor(gColor);
	m_rollGroundBottom->getGroundSprite()->setColor(gColor);
	m_rollGroundTop->getGroundSprite()->setColor(gColor);

	ccColor3B lineColor = m_lineColorRef->getColor();
	m_ground->getLine()->setColor(lineColor);
	unk_0x148->setColor(lineColor);
	unk_0x14c->setColor(lineColor);
	m_rollGroundBottom->getLine()->setColor(lineColor);
	m_rollGroundTop->getLine()->setColor(lineColor);
}

// 0x19da30
bool PlayLayer::objectIntersectsCircle(GameObject* obj1, GameObject* obj2)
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

// 0x19dc80
void PlayLayer::setActiveEnterEffect(EnterEffect effect)
{
	m_activeEnterEffect = effect;
}

// 0x19dca0
float PlayLayer::getRelativeMod(CCPoint pos, float rightMod, float leftMod, float offset)
{
	float camX = m_cameraPos.x;
	float half = s_screenRightHalf;
	float dist;
	float mod;
	if (pos.x > camX + half) {
		dist = pos.x - offset - camX - half;
		mod = rightMod;
	}
	else {
		dist = camX + half - pos.x - offset;
		mod = leftMod;
	}
	float result = (half - dist) / (mod < 1 ? 1 : mod);
	if (result < 1)
		return result > 0 ? result : 0;
	return 1;
}

// 0x19e500
void PlayLayer::updateTintObjectsUseBlend(bool use)
{
	if (m_tintObjectsUseBlend != use) {
		m_tintObjectsUseBlend = use;
		unk_0x224 = true;
	}
}

// 0x19e520
ccColor3B PlayLayer::getBGColor()
{
	return m_background->getColor();
}

// 0x19e560
ccColor3B PlayLayer::getGColor()
{
	return m_ground->getGroundSprite()->getColor();
}

// 0x19e7c0
void PlayLayer::visit()
{
	if (unk_0x1e4->isVisible())
		visitWithColorFlash();
	else
		CCNode::visit();
}

// 0x19e820
ccColor3B PlayLayer::getLineColor()
{
	return m_ground->getLine()->getColor();
}

// 0x19e860
ccColor3B PlayLayer::getObjColor()
{
	return m_objColorRef->getColor();
}

// 0x19e8a0
ccColor3B PlayLayer::getTintObjColor()
{
	return m_tintObjColorRef->getColor();
}

// 0x19e8e0
void PlayLayer::cameraMoveX(float value, float duration, float rate)
{
	stopActionByTag(10);
	m_cameraMovingX = true;
	CCAction* action = CCEaseInOut::create(CCActionTween::create(duration, "cTX", m_cameraPos.x, value), rate);
	action->setTag(10);
	runAction(action);
}

// 0x19e960
void PlayLayer::cameraMoveY(float value, float duration, float rate)
{
	stopActionByTag(11);
	m_cameraMovingY = true;
	CCAction* action = CCEaseInOut::create(CCActionTween::create(duration, "cTY", m_cameraPos.y, value), rate);
	action->setTag(11);
	runAction(action);
}

// 0x19e9e0
void PlayLayer::moveCameraToPos(CCPoint pos)
{
	cameraMoveX(pos.x, 1.2f, 1.8f);
	cameraMoveY(pos.y, 1.2f, 1.8f);
}

// 0x19f830
void PlayLayer::updateProgressbar()
{
	float percent = 0.0001f;
	if (m_player->getPosition().x / m_levelLength * 100 > 0.01f)
		percent = m_player->getPosition().x / m_levelLength * 100 / 100;
	float width = percent * unk_0x200;
	width = width < unk_0x200 ? width : unk_0x200;
	m_progressFill->setTextureRect(CCRect(0, 0, width, unk_0x204));
}

// 0x19f930
void PlayLayer::toggleProgressbar()
{
	m_progressBar->setVisible(GameManager::sharedState()->getShowProgressBar());
}

// 0x19f990
void PlayLayer::pickupItem(GameObject* obj)
{
	m_pickedUpItems->setObject(obj, std::string(CCString::createWithFormat("%i", obj->getUniqueID())->getCString()));
}

// 0x19fa60
bool PlayLayer::hasItem(int uniqueID)
{
	return m_pickedUpItems->objectForKey(std::string(CCString::createWithFormat("%i", uniqueID)->getCString())) != nullptr;
}

// 0x19fb20
void PlayLayer::processItems()
{
	CCArray* keys = m_pickedUpItems->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		CCString* key = (CCString*)keys->objectAtIndex(i);
		GameObject* obj = (GameObject*)m_pickedUpItems->objectForKey(std::string(key->getCString()));
		if (obj->getType() != SecretCoin)
			continue;
		const char* coinKey = m_level->getCoinKey(obj->getUniqueID());
		if (!GameStatsManager::sharedState()->hasUniqueItem(coinKey)) {
			GameStatsManager::sharedState()->storeUniqueItem(coinKey);
			GameStatsManager::sharedState()->incrementStat("8");
			obj->setupCoinAnimation();
		}
	}
}

// 0x1a0060
void PlayLayer::clearPickedUpItems()
{
	m_pickedUpItems->removeAllObjects();
}

// 0x1a0090
float PlayLayer::timeForXPos(float xPos, bool useStartSpeedObjects)
{
	unsigned int startIdx = m_levelSettings->getStartSpeed() - 1;
	float rate = startIdx <= 2 ? s_speedValues[startIdx] : 311.58011f;
	CCArray* speedObjects = useStartSpeedObjects ? m_startSpeedObjects : m_speedObjects;
	if (speedObjects->count() == 0)
		return xPos / rate;

	float lastX = 0;
	float accX = 0;
	float time = 0;
	for (unsigned int i = 0; i < speedObjects->count(); i++) {
		SpeedObject* obj = (SpeedObject*)speedObjects->objectAtIndex(i);
		float dist = obj->getXPos() - lastX;
		float nextX = accX + dist;
		if (nextX >= xPos)
			break;
		time += dist / rate;
		unsigned int idx = obj->getSpeedMod() - 1;
		rate = 311.58011f;
		if (idx <= 2)
			rate = s_speedValues[idx];
		lastX = obj->getXPos();
		accX = nextX;
	}
	return (xPos - accX) / rate + time;
}

// 0x1a0220
void PlayLayer::animateInFlyGround(bool instant)
{
	if (unk_0x160)
		return;
	unk_0x160 = true;
	m_flyGroundBottom->deactivateGround();
	m_flyGroundTop->deactivateGround();
	m_flyGroundBottom->setVisible(true);
	m_flyGroundTop->setVisible(true);
	if (instant) {
		m_flyGroundBottom->setPosition(ccp(0, unk_0x1a0));
		m_flyGroundTop->setPosition(ccp(0, unk_0x1a4));
		m_flyGroundBottom->showGround();
		m_flyGroundTop->showGround();
	}
	else {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(0.5f, ccp(0, unk_0x1a0)), 2);
		CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(0.5f, ccp(0, unk_0x1a4)), 2);
		m_flyGroundBottom->runAction(bottomMove);
		m_flyGroundTop->runAction(topMove);
		m_flyGroundBottom->fadeInGround(0.5f);
		m_flyGroundTop->fadeInGround(0.5f);
	}
}

// 0x1a0450
void PlayLayer::animateOutFlyGround(bool instant)
{
	unk_0x160 = false;
	CCPoint bottomPos = ccp(0, CCDirector::sharedDirector()->getScreenBottom() - 2);
	CCPoint topPos = ccp(0, CCDirector::sharedDirector()->getScreenTop() + 2);
	m_flyGroundBottom->deactivateGround();
	m_flyGroundTop->deactivateGround();
	if (!instant) {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(0.4f, bottomPos), 1.5f);
		CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(0.4f, topPos), 1.5f);
		CCSequence* seq = CCSequence::create(CCDelayTime::create(0.6f), CCCallFunc::create(this, callfunc_selector(PlayLayer::animateOutFlyGroundFinished)), nullptr);
		m_flyGroundBottom->runAction(bottomMove);
		m_flyGroundTop->runAction(topMove);
		m_flyGroundBottom->runAction(seq);
		m_flyGroundBottom->fadeOutGround(0.4f);
		m_flyGroundTop->fadeOutGround(0.4f);
	}
	else {
		animateOutFlyGroundFinished();
		m_flyGroundBottom->setPosition(bottomPos);
		m_flyGroundTop->setPosition(topPos);
	}
}

// 0x1a0650
void PlayLayer::animateInRollGround(bool instant)
{
	if (unk_0x161)
		return;
	unk_0x161 = true;
	m_rollGroundBottom->setVisible(true);
	m_rollGroundTop->setVisible(true);
	m_rollGroundBottom->deactivateGround();
	m_rollGroundTop->deactivateGround();
	if (instant) {
		m_rollGroundBottom->setPosition(ccp(0, unk_0x190));
		m_rollGroundTop->setPosition(ccp(0, unk_0x194));
		m_rollGroundBottom->showGround();
		m_rollGroundTop->showGround();
	}
	else {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(0.5f, ccp(0, unk_0x190)), 2);
		CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(0.5f, ccp(0, unk_0x194)), 2);
		m_rollGroundBottom->runAction(bottomMove);
		m_rollGroundTop->runAction(topMove);
		m_rollGroundBottom->fadeInGround(0.5f);
		m_rollGroundTop->fadeInGround(0.5f);
	}
}

// 0x1a0880
void PlayLayer::animateOutRollGround(bool instant)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	unk_0x161 = false;
	float groundY = m_rollGroundBottom->getGroundSprite()->getPosition().y;
	CCPoint bottomPos = ccp(0, CCDirector::sharedDirector()->getScreenBottom() - 2 - groundY);
	CCPoint topPos = ccp(0, CCDirector::sharedDirector()->getScreenTop() + 2 - (winSize.height - groundY));
	m_rollGroundBottom->deactivateGround();
	m_rollGroundTop->deactivateGround();
	if (!instant) {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(0.4f, bottomPos), 1.5f);
		CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(0.4f, topPos), 1.5f);
		CCSequence* seq = CCSequence::create(CCDelayTime::create(0.6f), CCCallFunc::create(this, callfunc_selector(PlayLayer::animateOutRollGroundFinished)), nullptr);
		m_rollGroundBottom->runAction(bottomMove);
		m_rollGroundTop->runAction(topMove);
		m_rollGroundTop->runAction(seq);
		m_rollGroundBottom->fadeOutGround(0.4f);
		m_rollGroundTop->fadeOutGround(0.4f);
	}
	else {
		animateOutRollGroundFinished();
		m_rollGroundBottom->setPosition(bottomPos);
		m_rollGroundTop->setPosition(topPos);
	}
}

// 0x1a0ae0
void PlayLayer::exitRollMode()
{
	m_player->toggleRollMode(false);
	animateOutRollGround(false);
}

// 0x1a0b30
void PlayLayer::toggleGlitter(bool visible)
{
	if (!GameManager::sharedState()->getPerformanceMode()) {
		if (visible)
			m_glitter->resumeSystem();
		else
			m_glitter->stopSystem();
	}
}

// 0x1a0ba0
void PlayLayer::switchToFlyMode(GameObject* portal, bool instant, bool birdMode)
{
	exitRollMode();
	if (portal) {
		m_player->setPortalP(portal->getPosition());
		m_player->setPortalObject(portal);
		m_cameraPortal = portal;
	}
	if (birdMode)
		m_player->toggleBirdMode(true);
	else
		m_player->toggleFlyMode(true);
	toggleGlitter(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float floorY = 90;
	if (portal) {
		floorY = floorf((portal->getStartPos().y - 160 + 10) / 30) * 30;
		floorY = floorY > 90 ? floorY : 90;
	}
	unk_0x118 = floorY;
	unk_0x11c = floorY + 320 - 20;
	unk_0x110 = floorY + 160 - 10;
	unk_0x1a4 = winSize.height * 0.5f + 160 - 10 - 1;
	unk_0x1a0 = winSize.height * 0.5f - 160 + 10 + 1;
	animateInFlyGround(instant);
	unk_0x114 = unk_0x110 - winSize.height * 0.5f;
	if (instant) {
		m_cameraMovingY = true;
		m_cameraPos.y = unk_0x114;
	}
	else {
		cameraMoveY(unk_0x114, 0.5f, 1.4f);
	}
}

// 0x1a0e50
void PlayLayer::exitAirMode()
{
	toggleGlitter(false);
	animateOutFlyGround(false);
	m_cameraMovingY = false;
}

// 0x1a0ea0
void PlayLayer::exitBirdMode()
{
	m_player->toggleBirdMode(false);
	exitAirMode();
}

// 0x1a0ef0
void PlayLayer::exitFlyMode()
{
	m_player->toggleFlyMode(false);
	exitAirMode();
}

// 0x1a0f40
void PlayLayer::switchToRollMode(GameObject* portal, bool instant)
{
	exitFlyMode();
	exitBirdMode();
	if (portal) {
		m_player->setPortalP(portal->getPosition());
		m_player->setPortalObject(portal);
		m_cameraPortal = portal;
	}
	m_player->toggleRollMode(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float floorY = 90;
	if (portal) {
		floorY = floorf((portal->getStartPos().y - 130 + 10) / 30) * 30;
		floorY = floorY > 90 ? floorY : 90;
	}
	unk_0x118 = floorY;
	unk_0x11c = floorY + 260 - 20;
	unk_0x110 = floorY + 130 - 10;
	float groundY = m_rollGroundBottom->getGroundSprite()->getPosition().y;
	unk_0x190 = winSize.height * 0.5f - 130 + 10 - groundY + 1;
	unk_0x194 = 130 + winSize.height * 0.5f - 10 - (winSize.height - groundY) - 1;
	animateInRollGround(instant);
	unk_0x114 = unk_0x110 - winSize.height * 0.5f;
	if (instant) {
		m_cameraMovingY = true;
		m_cameraPos.y = unk_0x114;
	}
	else {
		cameraMoveY(unk_0x114, 0.5f, 1.4f);
	}
}

// 0x1a1230
void PlayLayer::toggleAudioRain(bool active)
{
	m_audioEffectsLayer->setRainActive(active);
}

// 0x1a6420
void PlayLayer::delayedResetLevel()
{
	if (m_resetQueued)
		resetLevel();
}

// 0x1a17f0
void PlayLayer::addCircle(CCCircleWave* wave)
{
	m_circleWaves->addObject(wave);
}

// 0x1a1820
void PlayLayer::updateEffectPositions()
{
	for (unsigned int i = 0; i < m_circleWaves->count(); i++)
		((CCCircleWave*)m_circleWaves->objectAtIndex(i))->updatePosition(0);
}

// 0x1a1880
void PlayLayer::toggleFlipped(bool flipped, bool instant)
{
	if (m_isFlipped == flipped)
		return;
	m_isFlipped = flipped;
	m_player->deactivateStreak();
	if (instant) {
		m_flipValue = flipped ? 1 : 0;
		return;
	}
	m_player->spawnPortalCircle(flipped ? ccc3(255, 150, 0) : ccc3(0, 255, 255), 50);
	float target = flipped ? 1 : 0;
	m_player->levelWillFlip();
	CCSequence* seq = CCSequence::create(
		CCEaseInOut::create(CCActionTween::create(0.5f, "fTX", m_flipValue, target), 1.2f),
		CCDelayTime::create(0.1f),
		CCCallFunc::create(this, callfunc_selector(PlayLayer::flipFinished)),
		nullptr);
	seq->setTag(14);
	runAction(seq);
}

// 0x1a2aa0
bool PlayLayer::isFlipping()
{
	return m_flipValue != 0 && m_flipValue != 1;
}

// 0x1a3950
void PlayLayer::recordAction(bool pressed)
{
	if (m_recordActions) {
		if (!pressed)
			unk_0x212 = true;
		else
			unk_0x211 = true;
	}
}

// 0x1a3980
void PlayLayer::saveRecordAction(bool pressed)
{
	if (m_recordActions) {
		m_recordString += CCString::createWithFormat("%0.2f;%i;", m_replayTime, (int)pressed)->getCString();
		if (pressed)
			unk_0x211 = false;
		else
			unk_0x212 = false;
	}
}

// 0x1a3a40
void PlayLayer::setupReplay(std::string replay)
{
	if (m_playbackMode) {
		CC_SAFE_RELEASE(m_replayActions);
		m_replayActions = splitToCCArray(std::string(replay.c_str()));
		m_replayActions->retain();
	}
}

// 0x1a3b10
void PlayLayer::updateReplay(float time)
{
	while (m_playbackMode && m_replayActions && m_replayActions->count()) {
		if (!(time > ((CCString*)m_replayActions->objectAtIndex(0))->floatValue() + 0.0041666667f))
			return;
		if (((CCString*)m_replayActions->objectAtIndex(1))->boolValue())
			m_player->pushButton(PlayerButton::Jump);
		else
			m_player->releaseButton(PlayerButton::Jump);
		m_replayActions->removeObjectAtIndex(0, true);
		m_replayActions->removeObjectAtIndex(0, true);
	}
}

// 0x1a3c20
CheckpointObject* PlayLayer::getLastCheckpoint()
{
	if (m_checkpoints->count())
		return (CheckpointObject*)m_checkpoints->lastObject();
	return nullptr;
}

// 0x1a3c70
void PlayLayer::checkSpawnObjects()
{
	while (m_sortedSpawnObjects->count()) {
		GameObject* obj = (GameObject*)m_sortedSpawnObjects->objectAtIndex(0);
		if (!(m_player->getPosition().x > obj->getSpawnXPos()))
			return;
		if (!(m_practiceMode && getLastCheckpoint() && getLastCheckpoint()->getPlayerPos().x > obj->getSpawnXPos()))
			obj->triggerObject();
		m_sortedSpawnObjects->removeObjectAtIndex(0, true);
	}
}

// 0x1a4260
void PlayLayer::startRecording()
{
	m_shouldRestartAfterStopped = false;
}

// 0x1a4270
void PlayLayer::tryStartRecord()
{
	startRecording();
}

// 0x1a42a0
void PlayLayer::updateAttempts()
{
	m_attempts++;
	GameManager::sharedState()->setTotalAttempts(GameManager::sharedState()->getTotalAttempts() + 1);
	m_attemptLabel->setString(CCString::createWithFormat("Attempt %i", m_attempts)->getCString());
	if (m_attempts != 1) {
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x + 50, winSize.height * 0.5f + m_cameraPos.y + 125));
	}
}

// 0x1a43d0
void PlayLayer::incrementJumps()
{
	m_didJump = true;
	GameStatsManager::sharedState()->incrementStat("1");
	m_jumps++;
	m_level->setJumps(m_level->getJumps() + 1);
}

// 0x1a4450
void PlayLayer::pauseGame()
{
	if (m_endTriggered || AppDelegate::get()->getPaused())
		return;
	m_player->releaseButton(PlayerButton::Jump);
	SimpleAudioEngine::sharedEngine()->pauseAllEffects();
	SimpleAudioEngine::sharedEngine()->pauseBackgroundMusic();
	GameManager::sharedState()->getRecordGameplay();
	PauseLayer* pauseLayer = PauseLayer::create();
	getParent()->addChild(pauseLayer, 10);
	onExit();
}

// 0x1a46d0
void PlayLayer::onQuit()
{
	stopAllActions();
	unscheduleAllSelectors();
	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	GameManager::sharedState()->returnToLastScene(GameManager::sharedState()->getPlayLayer()->getLevel());
	GameManager::sharedState()->fadeInMusic("menuLoop.mp3");
}

// 0x1a4940
void PlayLayer::removeLastCheckpoint()
{
	if (m_checkpoints->count()) {
		GameObject* obj = ((CheckpointObject*)m_checkpoints->lastObject())->getObject();
		removeObjectFromSection(obj);
		obj->removeGlow();
		obj->removeMeAndCleanup();
		m_checkpoints->removeLastObject(true);
	}
}

// 0x1a49d0
void PlayLayer::storeCheckpoint(CheckpointObject* checkpoint)
{
	m_checkpoints->addObject(checkpoint);
	addToSection(checkpoint->getObject());
}

// 0x1a4cd0
CheckpointObject* PlayLayer::createCheckpoint()
{
	CheckpointObject* checkpoint = CheckpointObject::create();
	m_player->saveToCheckpoint(checkpoint);
	checkpoint->setTimeStamp((double)m_clkTimer);
	checkpoint->setBgColorAction(checkpoint->getColorAction(m_activeBGColorAction, getBGColor()));
	checkpoint->setGColorAction(checkpoint->getColorAction(m_activeGColorAction, getGColor()));
	checkpoint->setLineColorAction(checkpoint->getColorAction(m_activeLineColorAction, getLineColor()));
	checkpoint->setObjColorAction(checkpoint->getColorAction(m_activeObjColorAction, getObjColor()));
	checkpoint->setTintObjColorAction(checkpoint->getColorAction(m_activeTintObjColorAction, getTintObjColor()));
	checkpoint->setActiveEnterEffect(m_activeEnterEffect);
	checkpoint->setTintObjectsUseBlend(m_tintObjectsUseBlend);

	CCPoint cameraPos = GameManager::sharedState()->getPlayLayer()->getCameraPos();
	if (GameManager::sharedState()->getPlayLayer()->getPlayer()->isFlying() || GameManager::sharedState()->getPlayLayer()->getPlayer()->getRollMode())
		cameraPos.y = unk_0x114;
	checkpoint->setCameraPos(cameraPos);
	checkpoint->setIsFlipped(m_isFlipped);

	GameObject* obj = GameObject::create("checkpoint_01_001.png");
	obj->setObjectParent(m_batchNode);
	obj->setObjectKey(44);
	obj->customSetup();
	if (GameManager::sharedState()->getPlayLayer()->isFlipping())
		obj->setStartPos(m_realPlayerPos);
	else
		obj->setStartPos(m_player->getPosition());
	checkpoint->setObject(obj);
	return checkpoint;
}

// 0x1a5050
void PlayLayer::markCheckpoint()
{
	if (!m_player->getIsDead()) {
		CheckpointObject* checkpoint = createCheckpoint();
		storeCheckpoint(checkpoint);
		checkpoint->getObject()->activateObject();
	}
}

// 0x1a50c0
void PlayLayer::tintColorObjects(ccColor3B color, float duration)
{
	m_tintObjColorRef->stopAllActions();
	setActiveTintObjColorAction(ColorAction::create(getTintObjColor(), color, duration, (double)m_clkTimer));
	if (duration > 0)
		m_tintObjColorRef->runAction(CCTintTo::create(duration, color.r, color.g, color.b));
	else
		m_tintObjColorRef->setColor(color);
}

// 0x1a51e0
void PlayLayer::tintObjects(ccColor3B color, float duration)
{
	m_objColorRef->stopAllActions();
	setActiveObjColorAction(ColorAction::create(getObjColor(), color, duration, (double)m_clkTimer));
	if (duration > 0)
		m_objColorRef->runAction(CCTintTo::create(duration, color.r, color.g, color.b));
	else
		m_objColorRef->setColor(color);
}

// 0x1a5300
void PlayLayer::tintLine(ccColor3B color, float duration)
{
	m_lineColorRef->stopAllActions();
	setActiveLineColorAction(ColorAction::create(getLineColor(), color, duration, (double)m_clkTimer));
	if (duration > 0)
		m_lineColorRef->runAction(CCTintTo::create(duration, color.r, color.g, color.b));
	else
		m_lineColorRef->setColor(color);
}

// 0x1a5420
void PlayLayer::tintGround(ccColor3B color, float duration)
{
	m_gColorRef->stopAllActions();
	setActiveGColorAction(ColorAction::create(getGColor(), color, duration, (double)m_clkTimer));
	if (duration > 0)
		m_gColorRef->runAction(CCTintTo::create(duration, color.r, color.g, color.b));
	else
		m_gColorRef->setColor(color);
}

// 0x1a5540
void PlayLayer::tintBackground(ccColor3B color, float duration)
{
	m_background->stopAllActions();
	setActiveBGColorAction(ColorAction::create(getBGColor(), color, duration, (double)m_clkTimer));
	if (duration > 0)
		m_background->runAction(CCTintTo::create(duration, color.r, color.g, color.b));
	else
		m_background->setColor(color);
}

// 0x1a5660
void PlayLayer::loadLastCheckpoint()
{
	if (m_checkpoints->count() == 0)
		return;
	CheckpointObject* checkpoint = (CheckpointObject*)m_checkpoints->lastObject();
	m_cameraPos = checkpoint->getCameraPos();
	if (checkpoint->getIsFlipped())
		toggleFlipped(true, true);
	m_player->loadFromCheckpoint(checkpoint);

	tintBackground(checkpoint->getBgColorAction()->getFromColor(), 0);
	tintGround(checkpoint->getGColorAction()->getFromColor(), 0);
	tintLine(checkpoint->getLineColorAction()->getFromColor(), 0);
	tintObjects(checkpoint->getObjColorAction()->getFromColor(), 0);
	tintColorObjects(checkpoint->getTintObjColorAction()->getFromColor(), 0);

	tintBackground(checkpoint->getBgColorAction()->getToColor(), checkpoint->getBgColorAction()->getDuration());
	tintGround(checkpoint->getGColorAction()->getToColor(), checkpoint->getGColorAction()->getDuration());
	tintLine(checkpoint->getLineColorAction()->getToColor(), checkpoint->getLineColorAction()->getDuration());
	tintObjects(checkpoint->getObjColorAction()->getToColor(), checkpoint->getObjColorAction()->getDuration());
	tintColorObjects(checkpoint->getTintObjColorAction()->getToColor(), checkpoint->getTintObjColorAction()->getDuration());

	setActiveEnterEffect(checkpoint->getActiveEnterEffect());
	m_tintObjectsUseBlend = checkpoint->getTintObjectsUseBlend();
}

// 0x1a6300
void PlayLayer::resumeAndRestart()
{
	if (AppDelegate::get()->getPaused()) {
		AppDelegate::get()->setPaused(false);
		onEnter();
		resetLevel();
	}
}

// 0x1a6370
void PlayLayer::togglePracticeMode(bool practice)
{
	if (m_practiceMode == practice)
		return;
	m_practiceMode = practice;
	m_uiLayer->toggleCheckpointsMenu(practice);
	if (practice) {
		SimpleAudioEngine::sharedEngine()->pauseBackgroundMusic();
		SimpleAudioEngine::sharedEngine()->playBackgroundMusic("StayInsideMe.mp3", true);
		return;
	}
	while (m_checkpoints->count())
		removeLastCheckpoint();
	m_cleanReset = true;
	resetLevel();
}

// 0x1a6450
void PlayLayer::fullReset()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_clkTimer = 0;
	m_replayTime = 0;
	m_attempts = 0;
	m_jumps = 0;
	unk_0x120 = true;
	m_cleanReset = true;
	if (m_practiceMode)
		togglePracticeMode(false);
	else
		resetLevel();
	m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x, winSize.height * 0.5f + m_cameraPos.y + 125));
}

// 0x1a6570
void PlayLayer::startGame()
{
	scheduleUpdate();
	m_cleanReset = true;
	m_player->setVisible(true);
	resetLevel();
}

// 0x1a66d0
void PlayLayer::addToSpeedObjects(GameObject* obj)
{
	int speed = 0;
	unsigned int idx = obj->getObjectKey() - 200;
	if (idx <= 3)
		speed = s_speedObjectSpeeds[idx];
	float x = obj->getRealPosition().x;
	m_speedObjects->addObject(SpeedObject::create(speed, x - obj->getObjectRect().size.width * 0.5f));
}

// 0x19b970
void PlayLayer::updateTweenAction(float value, const char* key)
{
	if (std::string(key) == std::string("cTX")) {
		m_cameraPos.x = value;
	}
	else if (std::string(key) == std::string("cTY")) {
		m_cameraPos.y = value;
	}
	else if (std::string(key) == std::string("fTX")) {
		m_flipValue = value;
	}
}

// 0x19c260
void PlayLayer::lightningFlash(CCPoint pos, ccColor3B color)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	// TODO(randRange): needed here (free function float randRange(float, float) @0x177b10, not in the repo)
	// CCPoint startPos = CCPoint(randRange(pos.x - 50, pos.x + 100), m_cameraPos.y + winSize.height + 50);
	// CCPoint strikePoint = pos - startPos;

	if (!GameManager::sharedState()->getPerformanceMode()) {
		// TODO(CCLightning::lightningWithStrikePoint): needed here (cocos2d::CCLightning is not in the repo / cocos2d-x fork)
		// CCLightning* lightning = CCLightning::lightningWithStrikePoint(strikePoint);
		// lightning->setPosition(startPos);
		// lightning->setColor(color);
		// lightning->setLineWidth(5.0f);
		// lightning->setBlendMode(true);
		// lightning->setAutoRemoveOnFinish(true);
		// m_gameLayer->addChild(lightning, 0);
	}

	unk_0x1e4->setVisible(true);
	unk_0x1e4->runAction(CCSequence::create(CCDelayTime::create(0.08f), CCBlink::create(0.12f, 1), CCHide::create(), NULL));
}

// 0x19c440
void PlayLayer::playFlashEffect(float duration, int blinks, float unk)
{
	unk_0x208 = unk;
	unk_0x1e4->setVisible(true);

	CCHide* hide = CCHide::create();
	CCSequence* seq;
	if (blinks > 1) {
		seq = CCSequence::create(CCBlink::create(duration, blinks - 1), hide, NULL);
	}
	else {
		seq = CCSequence::create(CCDelayTime::create(duration), hide, NULL);
	}
	seq->setTag(15);
	unk_0x1e4->runAction(seq);
}

// 0x19c8a0
CCParticleSystemQuad* PlayLayer::spawnParticle(const char* file, int zOrder, tCCPositionType positionType, CCPoint pos)
{
	if (GameManager::sharedState()->getPerformanceMode())
		return NULL;

	std::string key = getParticleKey(0, file, zOrder, positionType);
	// 0x1e0 holds a CCNode per key here; its position is only set when the node is first created
	CCNode* node = (CCNode*)m_claimedParticles->objectForKey(key);
	if (!node) {
		node = CCNode::create();
		node->setPosition(pos);
		m_claimedParticles->setObject(node, key);
	}
	else if (fabsf(ccpDistance(node->getPosition(), pos)) < 15) {
		return NULL;
	}

	CCParticleSystemQuad* particle = CCParticleSystemQuad::create(file);
	particle->setTag(zOrder);
	particle->setPositionType(positionType);
	particle->setAutoRemoveOnFinish(true);
	m_gameLayer->addChild(particle, zOrder);
	particle->setPosition(pos);
	return particle;
}

// 0x19cb00
CCParticleSystemQuad* PlayLayer::createParticle(int objType, const char* file, int zOrder, tCCPositionType positionType)
{
	if (GameManager::sharedState()->getPerformanceMode())
		return NULL;

	std::string key = getParticleKey(objType, file, zOrder, positionType);
	if (!m_particles->objectForKey(key.c_str())) {
		CCArray* particles = CCArray::create();
		CCArray* claimed = CCArray::create();
		m_particles->setObject(particles, key.c_str());
		m_particles->setObject(claimed, getParticleKey2(key));
	}

	CCArray* particles = (CCArray*)m_particles->objectForKey(key.c_str());
	CCParticleSystemQuad* particle = NULL;
	if (particles->count() < 20) {
		particle = CCParticleSystemQuad::create(file);
		particle->setTag(zOrder);
		particle->setPositionType(positionType);
		particle->stopSystem();
		particle->setVisible(false);
		particles->addObject(particle);
	}
	return particle;
}

// 0x19ceb0
CCParticleSystemQuad* PlayLayer::claimParticle(std::string key)
{
	CCArray* particles = (CCArray*)m_particles->objectForKey(key.c_str());
	if (!particles)
		return NULL;

	CCParticleSystemQuad* particle = NULL;
	if (particles->count()) {
		particle = (CCParticleSystemQuad*)particles->lastObject();
		CCArray* claimed = (CCArray*)m_particles->objectForKey(getParticleKey2(key));
		claimed->addObject(particle);
		particles->removeLastObject(true);
		if (!particle->getParent()) {
			m_gameLayer->addChild(particle, particle->getTag());
		}
		particle->setVisible(true);
	}
	return particle;
}

// 0x19d110
void PlayLayer::unclaimParticle(const char* key, CCParticleSystemQuad* particle)
{
	if (!particle)
		return;

	CCArray* particles = (CCArray*)m_particles->objectForKey(key);
	if (!particles)
		return;

	CCArray* claimed = (CCArray*)m_particles->objectForKey(getParticleKey2(key));
	particles->addObject(particle);
	claimed->removeObject(particle, true);
	particle->setVisible(false);
	particle->removeFromParentAndCleanup(false);
}

// 0x19d310
void PlayLayer::playSpeedParticle(float timeMod)
{
	if (GameManager::sharedState()->getPerformanceMode() || m_isResetting)
		return;

	const char* file;
	if (timeMod == 0.7f)
		file = "speedEffect_slow.plist";
	else if (timeMod == 1.1f)
		file = "speedEffect_fast.plist";
	else if (timeMod == 1.3f)
		file = "speedEffect_vfast.plist";
	else
		file = "speedEffect_normal.plist";

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCParticleSystemQuad* particle = CCParticleSystemQuad::create(file);
	particle->setPositionType(kCCPositionTypeGrouped);
	particle->setAutoRemoveOnFinish(true);
	addChild(particle, 100);
	particle->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenRight() + 10, winSize.height * 0.5f));
	particle->setPosVar(CCPoint(10, CCDirector::sharedDirector()->getScreenScaleFactorH() * 320 * 0.5f));
	particle->resetSystem();
}

// 0x19dd60
void PlayLayer::applyEnterEffect(GameObject* obj)
{
	CCPoint realPos = obj->getRealPosition();

	if (obj->getEnterEffect() == 0) {
		obj->setEnterEffect((int)m_activeEnterEffect);
		switch (m_activeEnterEffect) {
		case EnterEffect::unk8:
		case EnterEffect::unk9: {
			CCSize winSize = CCDirector::sharedDirector()->getWinSize();
			float midY = winSize.height * 0.5f + m_cameraPos.y;
			if (m_activeEnterEffect == EnterEffect::unk9) {
				if (realPos.y > midY)
					obj->setEnterAngle(-135);
				else
					obj->setEnterAngle(-45);
			}
			else {
				if (realPos.y > midY)
					obj->setEnterAngle(135);
				else
					obj->setEnterAngle(45);
			}
			break;
		}
		case EnterEffect::unk10:
			obj->setEnterAngle(CCRANDOM_MINUS1_1() * 180);
			break;
		case EnterEffect::unk11:
		case EnterEffect::unk12: {
			CCSize winSize = CCDirector::sharedDirector()->getWinSize();
			float midY = winSize.height * 0.5f + m_cameraPos.y;
			if (realPos.y > midY)
				obj->setEnterAngle(180);
			else
				obj->setEnterAngle(0);
			if (m_activeEnterEffect == EnterEffect::unk12)
				obj->setEnterAngle(obj->getEnterAngle() + 180);
			break;
		}
		default:
			break;
		}
	}

	float mod = getRelativeMod(realPos, 60, 60, 0);

	int effect = obj->getEnterEffect();
	if (effect == 2) {
		if (!obj->getUseAudioScale()) {
			obj->setScaleX(obj->getStartScaleX() * mod);
			obj->setScaleY(obj->getStartScaleY() * mod);
		}
		obj->setPosition(realPos);
	}
	else if (effect == 3) {
		if (!obj->getUseAudioScale()) {
			float scale = (1.0f - mod) * 0.75f + 1.0f;
			obj->setScaleX(obj->getStartScaleX() * scale);
			obj->setScaleY(obj->getStartScaleY() * scale);
		}
		obj->setPosition(realPos);
	}
	else {
		switch (effect) {
		case 4:
			obj->setPosition(realPos + CCPoint(0, (1.0f - mod) * 100));
			break;
		case 5:
			obj->setPosition(realPos + CCPoint(0, (1.0f - mod) * -100));
			break;
		case 6:
			obj->setPosition(realPos + CCPoint((1.0f - mod) * -100, 0));
			break;
		case 7:
			obj->setPosition(realPos + CCPoint((1.0f - mod) * 100, 0));
			break;
		case 8:
		case 9:
		case 10:
		case 11:
		case 12: {
			CCPoint dir = ccpForAngle(CC_DEGREES_TO_RADIANS(obj->getEnterAngle() - 90));
			float dist = (1.0f - mod) * 100;
			obj->setPosition(realPos + CCPoint(dir.x * dist, dir.y * dist));
			break;
		}
		default: // 0, 1 and > 12 (unsigned compare: negative values land here too)
			obj->setPosition(realPos);
			break;
		}
		if (!obj->getUseAudioScale()) {
			obj->setScaleX(obj->getStartScaleX());
			obj->setScaleY(obj->getStartScaleY());
		}
	}

	if (mod == 1.0f || mod == 0.0f) {
		obj->setEnterEffect(0);
	}
}

// 0x19e3f0
float PlayLayer::getRelativeModSpecial(CCPoint pos, float rightMod, float leftMod, float offset)
{
	// rightMod / leftMod are not read by the binary
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float base = winSize.width * 0.5f - 75;
	float center = base + 90;
	float camX = m_cameraPos.x;

	float dist;
	float div;
	if (pos.x > camX + center) {
		dist = pos.x - offset - camX - center;
		div = s_screenRight - center - 120;
	}
	else {
		dist = base + camX - pos.x - offset;
		div = base - 30;
	}

	float result = dist / (div < 1 ? 1 : div);
	if (result < 1)
		return result > 0 ? result : 0;
	return 1;
}

// 0x19e5a0
void PlayLayer::visitWithColorFlash()
{
	ccColor3B bgColor = getBGColor();
	ccColor3B gColor = getGColor();
	ccColor3B bgFlash = transformColor(bgColor, 0.2f, 0.2f, 0.01f);
	ccColor3B gFlash = transformColor(gColor, 0.2f, 0.2f, 0.0f);

	m_background->setColor(bgFlash);
	m_ground->getGroundSprite()->setColor(gFlash);
	unk_0x140->setColor(gFlash);
	unk_0x144->setColor(gFlash);
	m_rollGroundBottom->getGroundSprite()->setColor(gFlash);
	m_rollGroundTop->getGroundSprite()->setColor(gFlash);

	CCNode::visit();

	m_background->setColor(bgColor);
	m_ground->getGroundSprite()->setColor(gColor);
	unk_0x140->setColor(gColor);
	unk_0x144->setColor(gColor);
	m_rollGroundBottom->getGroundSprite()->setColor(gColor);
	m_rollGroundTop->getGroundSprite()->setColor(gColor);
}

// 0x19fc90
void PlayLayer::levelComplete()
{
	m_endTriggered = true;

	if (!m_testMode && !m_practiceMode) {
		m_level->setIsVerified(true);
		if (m_recordActions) {
			m_level->setRecordString(m_recordString);
		}
	}

	if (!m_testMode) {
		m_level->savePercentage(100, m_practiceMode);
		if (m_level->getLevelType() == GJLevelType::MainLevel) {
			GameManager::sharedState()->reportPercentageForLevel(m_level->getLevelID(), 100, m_practiceMode);
		}

		if (!m_practiceMode && m_level->getLevelType() != GJLevelType::LocalLevel) {
			if (m_level->getStars() > 0 && !GameStatsManager::sharedState()->hasCompletedStarLevel(m_level)) {
				m_didAwardStars = true;
			}
			processItems();
			GameStatsManager::sharedState()->completedLevel(m_level);
		}

		if (!m_practiceMode && m_level->getLevelType() == GJLevelType::LocalLevel) {
			m_level->setAutoLevel(!m_didJump);
		}
	}

	for (int i = 0; i < 5; i++) {
		runAction(CCSequence::create(CCDelayTime::create(i * 0.05f), CCCallFunc::create(this, callfunc_selector(PlayLayer::spawnCircle)), nullptr));
	}

	CCCircleWave* wave = CCCircleWave::create(10.0f, 250.0f, 0.5f, false);
	wave->setLineWidth(4);
	wave->setColor(m_player->getGlowColor1());
	wave->setPosition(m_endObject->getPosition());
	m_gameLayer->addChild(wave, 0);

	if (m_practiceMode) {
		runAction(CCSequence::create(CCDelayTime::create(0.1f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showCompleteText)), nullptr));
	}
	else {
		showCompleteEffect();
	}
}

// 0x19bf40
void PlayLayer::showCompleteEffect()
{
	GameSoundManager::sharedManager()->playEffect("endStart_02.ogg", 1.0f, 0.0f, 1.0f);

	float radius = sqrtf(
		CCDirector::sharedDirector()->getScreenRight() * CCDirector::sharedDirector()->getScreenRight()
		+ (CCDirector::sharedDirector()->getScreenTop() * 0.5f) * (CCDirector::sharedDirector()->getScreenTop() * 0.5f));

	CCLightFlash* flash = CCLightFlash::create();
	m_gameLayer->addChild(flash, 0);
	flash->setFlashP(getParent());
	flash->setFlashZ(100);
	flash->playEffect(m_endObject->getPosition() + CCPoint(30.0f, 0.0f), m_player->getGlowColor1(),
		1.0f, 0.0f, 30.0f, 20.0f, radius + 30.0f + 10.0f,
		0.18f, 0.04f, 0.195f, 0.04f, 0.04f,
		-90.0f, 45.0f, 155.0f, 100.0f,
		8, true, false, 0.4f);

	// binary constant is 0x3ff99999 (1.9499999f), one ulp below 1.95f
	shakeCamera(1.9499999f);
	runAction(CCSequence::create(CCDelayTime::create(1.9499999f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showCompleteText)), nullptr));
}

// 0x19ad50
void PlayLayer::showCompleteText()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint textPos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 35.0f);

	const char* frameName;
	float scale;
	if (m_practiceMode) {
		scale = 1.0f;
		frameName = "GJ_practiceComplete_001.png";
	}
	else {
		scale = 1.1f;
		frameName = "GJ_levelComplete_001.png";
	}

	CCSprite* text = CCSprite::createWithSpriteFrameName(frameName);
	addChild(text, 15);
	text->setPosition(textPos);
	text->setScale(0.01f);

	CCEaseElasticOut* scaleIn = CCEaseElasticOut::create(CCScaleTo::create(0.66f, scale), 0.6f);
	CCDelayTime* delay = CCDelayTime::create(0.88f);
	CCEaseIn* scaleOut = CCEaseIn::create(CCScaleTo::create(0.22f, 0.01f, 0.01f), 2.0f);
	CCHide* hide = CCHide::create();
	CCCallFunc* remove = CCCallFunc::create(text, callfunc_selector(CCNode::removeMeAndCleanup));
	text->runAction(CCSequence::create(scaleIn, delay, scaleOut, hide, remove, nullptr));

	CCPoint particlePos = text->getPosition();

	CCParticleSystemQuad* particle = CCParticleSystemQuad::create("levelComplete01.plist");
	particle->setAutoRemoveOnFinish(true);
	addChild(particle, 13);
	particle->setPosition(particlePos);
	particle->setStartColor(ccc4FFromccc3B(m_player->getGlowColor1()));
	particle->setEndColor(ccc4FFromccc3B(m_player->getGlowColor1()));

	CCParticleSystemQuad* particle2 = CCParticleSystemQuad::create("levelComplete01.plist");
	particle2->setAutoRemoveOnFinish(true);
	addChild(particle2, 13);
	particle2->setPosition(particle->getPosition());

	if (!m_practiceMode) {
		CCCircleWave* wave = CCCircleWave::create(10.0f, CCDirector::sharedDirector()->getScreenRight(), 0.8f, false);
		wave->setLineWidth(4);
		wave->setColor(m_player->getGlowColor1());
		wave->setPosition(m_endObject->getPosition());
		m_gameLayer->addChild(wave, 0);

		CCCircleWave* wave2 = CCCircleWave::create(10.0f, 250.0f, 0.8f, false);
		wave2->setLineWidth(4);
		wave2->setColor(m_player->getGlowColor1());
		wave2->setPosition(text->getPosition());
		addChild(wave2, 9);

		for (int i = 0; i < 5; i++) {
			runAction(CCSequence::create(CCDelayTime::create(i * 0.05f), CCCallFunc::create(this, callfunc_selector(PlayLayer::spawnCircle)), nullptr));
		}

		for (int i = 0; i < 10; i++) {
			runAction(CCSequence::create(CCDelayTime::create(i * 0.15f + CCRANDOM_MINUS1_1() * 0.08f), CCCallFunc::create(this, callfunc_selector(PlayLayer::spawnFirework)), nullptr));
		}
	}

	runAction(CCSequence::create(CCDelayTime::create(1.5f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showEndLayer)), nullptr));
}

// 0x19aaa0
void PlayLayer::spawnFirework()
{
	ccColor3B color = GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2());
	ccColor3B color2 = GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor());
	ccColor4F particleColor = ccc4FFromccc3B(color2);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint pos = CCPoint(CCRANDOM_0_1() * (winSize.width - 50.0f) + 50.0f, CCRANDOM_0_1() * (winSize.height - 50.0f) + 50.0f);

	CCCircleWave* wave = CCCircleWave::create(10.0f, CCRANDOM_0_1() * 15.0f + 35.0f, 0.5f, true);
	wave->setLineWidth(4);
	wave->setColor(color);
	wave->setPosition(pos);
	addChild(wave, 10);

	CCParticleSystemQuad* particle = CCParticleSystemQuad::create("firework.plist");
	particle->setAutoRemoveOnFinish(true);
	addChild(particle, 13);
	particle->setPosition(pos);
	particle->setStartColor(particleColor);
	particle->setEndColor(particleColor);
}

// 0x19bc60
void PlayLayer::showNewBest()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint pos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 20.0f);

	CCNode* node = CCNode::create();
	addChild(node, 15);
	node->setPosition(pos);

	CCSprite* sprite = CCSprite::createWithSpriteFrameName("GJ_newBest_001.png");
	node->addChild(sprite);
	sprite->setAnchorPoint(CCPoint(0.5f, 0.0f));

	CCLabelBMFont* label = CCLabelBMFont::create(CCString::createWithFormat("%i%%", m_lastRunPercent)->getCString(), "bigFont.fnt");
	label->setAnchorPoint(CCPoint(0.5f, 1.0f));
	node->addChild(label);
	node->setScale(0.01f);

	CCEaseElasticOut* scaleIn = CCEaseElasticOut::create(CCScaleTo::create(0.4f, 1.0f), 0.6f);
	CCDelayTime* delay = CCDelayTime::create(0.7f);
	CCEaseIn* scaleOut = CCEaseIn::create(CCScaleTo::create(0.2f, 0.01f, 0.01f), 2.0f);
	CCHide* hide = CCHide::create();
	CCCallFunc* remove = CCCallFunc::create(node, callfunc_selector(CCNode::removeMeAndCleanup));
	node->runAction(CCSequence::create(scaleIn, delay, scaleOut, hide, remove, nullptr));
}

// 0x19beb0
void PlayLayer::shakeCamera(float duration)
{
	m_shaking = true;
	m_shakeStrength = 3.0f;
	runAction(CCSequence::create(CCDelayTime::create(duration), CCCallFunc::create(this, callfunc_selector(PlayLayer::stopCameraShake)), nullptr));
}

// 0x19f530
void PlayLayer::playGravityEffect(bool flipped)
{
	if (GameManager::sharedState()->getPerformanceMode() || unk_0x20c > 3) {
		return;
	}
	unk_0x20c++;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* overlay = CCSprite::create("gravityOverlay.png");
	ccBlendFunc blendFunc = { GL_SRC_ALPHA, GL_ONE };
	overlay->setBlendFunc(blendFunc);
	overlay->setScaleX(winSize.width / overlay->getTextureRect().size.width);
	overlay->setScaleY(2.5f);

	float offset = overlay->getTextureRect().size.height * overlay->getScaleY() * 0.5f;
	CCPoint topPos = CCPoint(winSize.width * 0.5f, winSize.height + offset);
	CCPoint bottomPos = CCPoint(winSize.width * 0.5f, -offset);

	CCPoint startPos;
	CCPoint endPos;
	ccColor3B color;
	if (!flipped) {
		startPos = topPos;
		endPos = bottomPos;
		overlay->setFlipY(true);
		color = ccc3(0, 255, 255);
	}
	else {
		startPos = bottomPos;
		endPos = topPos;
		color = ccc3(255, 255, 0);
	}

	addChild(overlay, 0);
	overlay->setPosition(startPos);
	overlay->setColor(color);

	CCMoveTo* move = CCMoveTo::create(0.4f, endPos);
	overlay->runAction(CCSequence::create(move, CCCallFunc::create(overlay, callfunc_selector(CCNode::removeMeAndCleanup)), nullptr));

	runAction(CCSequence::create(CCDelayTime::create(0.4f), CCCallFunc::create(this, callfunc_selector(PlayLayer::gravityEffectFinished)), nullptr));
}

// 0x1a1260
void PlayLayer::showHint()
{
	m_showingHint = true;
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	float delayTime;
	float scale;
	const char* hintText;
	if (m_level->getLevelID() == 1) {
		scale = 0.7f;
		delayTime = 3.0f;
		hintText = "Tap to jump over the spikes";
	}
	else {
		scale = 0.6f;
		delayTime = 4.0f;
		hintText = "Tap while touching a ring to jump mid air";
	}

	CCLabelBMFont* label = CCLabelBMFont::create(hintText, "bigFont.fnt");
	label->setScale(scale);
	addChild(label, 3);
	label->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 60.0f));
	label->setOpacity(0);

	CCFadeIn* fadeIn = CCFadeIn::create(0.5f);
	CCDelayTime* delay = CCDelayTime::create(delayTime);
	CCFadeOut* fadeOut = CCFadeOut::create(0.5f);
	CCCallFunc* remove = CCCallFunc::create(label, callfunc_selector(CCNode::removeMeAndCleanup));
	label->runAction(CCSequence::create(fadeIn, delay, fadeOut, remove, nullptr));
}

// 0x1a4520
void PlayLayer::resume()
{
	if (!AppDelegate::get()->getPaused()) {
		return;
	}

	AppDelegate::get()->setPaused(false);
	onEnter();
	SimpleAudioEngine::sharedEngine()->resumeAllEffects();

	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode) {
		tryStartRecord();
	}

	if (m_practiceMode) {
		SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
		return;
	}

	if (m_player->getPosition().x > 0.0f) {
		if (!SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
			SimpleAudioEngine::sharedEngine()->playBackgroundMusic(LevelTools::getAudioFileName(m_level->getAudioTrack()), false);
		}
		// TODO: the binary calls m_player->getPosition() here once more and discards the result
		m_player->getPosition();
		float time = timeForXPos(m_player->getPosition().x, m_testMode);
		// TODO(SimpleAudioEngine::setBackgroundMusicTime): needed here (GD fork addition, missing from cocos2d-x/CocosDenshion/include/SimpleAudioEngine.h)
		// SimpleAudioEngine::sharedEngine()->setBackgroundMusicTime(time);
		(void)time;
		SimpleAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
}
