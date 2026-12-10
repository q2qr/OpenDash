#include "PlayLayer.h"
#include "FMODAudioEngine.h"
#include "PlatformToolbox.h"
#include "EveryplayToolbox.h"
#include "support/zip_support/ZipUtils.h"
#include "GameManager.h"
#include "AppDelegate.h"
#include "LevelTools.h"
#include "PauseLayer.h"
#include "GameStatsManager.h"
#include "RetryLevelLayer.h"
#include "EndLevelLayer.h"
#include "GameSoundManager.h"
#include "AudioEffectsLayer.h"
#include "GravityEffectSprite.h"
#include "SpeedObject.h"
#include "CCLightFlash.h"
#include "GameToolbox.h"
#include "MusicDownloadManager.h"
#include "GUI/CCControlExtension/CCControlUtils.h"
USING_NS_CC;
USING_NS_CC_EXT;

// file-static floats written by PlayLayer::init (GOT+0xbbb0 .. GOT+0xbbc0)
static float s_screenRight; // 0xbbb0
static float s_screenLeft; // 0xbbb4
static float s_screenTop; // 0xbbb8
static float s_screenBottom; // 0xbbbc
static float s_screenRightHalf; // 0xbbc0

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

// 0x1cb350
int xComp(void const* a, void const* b)
{
	return (int)(*(GameObject**)a)->getSpawnXPos() - (int)(*(GameObject**)b)->getSpawnXPos();
}

// 0x1d6960
PlayLayer::PlayLayer()
{
	unk_0x120 = false;
	unk_0x12c = 0;
	unk_0x130 = 0;
	unk_0x134 = 0;
	unk_0x138 = 0;
	unk_0x13c = false;
	unk_0x13d = false;
	unk_0x140 = 0;
	m_startPosObject = nullptr;
	m_levelSettings = nullptr;
	m_endObject = nullptr;
	m_checkpoints = nullptr;
	// m_speedObjects / m_startSpeedObjects (0x158 / 0x15c) are not initialized by the binary
	m_activeEnterEffect = EnterEffect::unk1;
	m_background = nullptr;
	unk_0x168 = 0;
	unk_0x16c = false;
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
	unk_0x19c = 0;
	unk_0x1a0 = 0;
	m_groundBottom = nullptr;
	m_groundTop = nullptr;
	m_playerDead = false;
	unk_0x1b5 = false;
	m_cameraMovingX = false;
	m_cameraMovingY = false;
	unk_0x1b8 = false;
	unk_0x1bc = 0;
	unk_0x1c0 = 0;
	unk_0x1c4 = 0;
	unk_0x1c8 = 0;
	unk_0x1cc = false;
	m_levelLength = 0;
	unk_0x1d4 = 0;
	m_attemptLabel = nullptr;
	m_shaking = false;
	m_shakeStrength = 0;
	m_showingHint = false;
	unk_0x1e8 = 0;
	unk_0x1ec = 0;
	unk_0x1f0 = 0;
	m_particles = nullptr;
	m_claimedParticles = nullptr;
	unk_0x200 = nullptr;
	m_lineColorRef = nullptr;
	m_objColorRef = nullptr;
	m_gColorRef = nullptr;
	// m_3DLineColorRef (0x210) is not initialized by the binary
	m_custom01ColorRef = nullptr;
	m_custom02ColorRef = nullptr;
	m_custom03ColorRef = nullptr;
	m_custom04ColorRef = nullptr;
	m_progressBar = nullptr;
	m_progressFill = nullptr;
	unk_0x22c = 0;
	unk_0x230 = 0;
	unk_0x234 = 0;
	unk_0x238 = 0;
	unk_0x23c = 0;
	unk_0x240 = 0;
	unk_0x244 = nullptr;
	m_recordActions = false;
	unk_0x249 = false;
	unk_0x24a = false;
	unk_0x24b = false;
	unk_0x24c = false;
	m_replayActions = nullptr;
	m_custom01BlendDirty = false;
	m_replayTime = 0.0;
	m_custom02BlendDirty = false;
	m_custom03BlendDirty = false;
	m_3DLineBlendDirty = false;
	m_custom04BlendDirty = false;
	unk_0x268 = 0;
	unk_0x26c = 0;
	unk_0x270 = false;
	m_meteringEnabled = false;
	m_playbackMode = false;
	m_cameraPortal = nullptr;
	m_dualModeCamera = nullptr;
	m_isFlipped = false;
	m_flipValue = 0;
	m_uiLayer = nullptr;
	m_player = nullptr;
	m_player2 = nullptr;
	m_level = nullptr;
	m_testMode = false;
	m_practiceMode = false;
	m_isResetting = false;
	m_batchNode = nullptr;
	m_batchNodeBottom = nullptr;
	m_batchNodeAdd = nullptr;
	m_batchNodeAddBottom = nullptr;
	// m_batchNodePlayer / m_batchNodeAddPlayer (0x2b4 / 0x2b8) are not initialized by the binary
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
	m_active3DLineColorAction = nullptr;
	m_activeColor01Action = nullptr;
	m_activeColor02Action = nullptr;
	m_activeColor03Action = nullptr;
	m_activeColor04Action = nullptr;
	m_shouldRestartAfterStopped = false;
	m_customColor01Blend = false;
	m_customColor02Blend = false;
	m_customColor03Blend = false;
	m_customColor04Blend = false;
	m_customColor3DBlend = false;
}

// 0x1d6210
PlayLayer::~PlayLayer()
{
	PlatformToolbox::showCursor();
	CC_SAFE_RELEASE(m_bigActionContainer);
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
	CC_SAFE_RELEASE(unk_0x244);
	CC_SAFE_RELEASE(m_player2);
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
	CC_SAFE_RELEASE(m_active3DLineColorAction);
	CC_SAFE_RELEASE(m_activeColor01Action);
	CC_SAFE_RELEASE(m_activeColor02Action);
	CC_SAFE_RELEASE(m_activeColor03Action);
	CC_SAFE_RELEASE(m_activeColor04Action);
	CC_SAFE_RELEASE(m_circleWaves);
	CC_SAFE_RELEASE(m_speedObjects);
	CC_SAFE_RELEASE(m_startSpeedObjects);
	CC_SAFE_RELEASE(unk_0x1fc);
	GameManager::sharedState()->setPlayLayer(nullptr);
	GameSoundManager::sharedManager()->disableMetering();
}

// 0x1ea2f0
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

// 0x1ea390
CCScene* PlayLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	PlayLayer* layer = PlayLayer::create(level);
	scene->addChild(layer);
	scene->setObjType(CCObjectType::PlayLayer);
	return scene;
}

// 0x1e8750
bool PlayLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	if (!GameManager::sharedState()->getGameVariable("0024"))
		PlatformToolbox::hideCursor();
	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio(-500);
	unk_0x120 = false;
	GameManager::sharedState()->setDidPlayGame(true);
	if (GameManager::sharedState()->getRecordGameplay())
		stopRecording();
	m_testMode = false;

	s_screenRight = CCDirector::sharedDirector()->getScreenRight();
	s_screenLeft = CCDirector::sharedDirector()->getScreenLeft();
	s_screenTop = CCDirector::sharedDirector()->getScreenTop();
	s_screenBottom = CCDirector::sharedDirector()->getScreenBottom();
	s_screenRightHalf = CCDirector::sharedDirector()->getScreenRight() * 0.5f;

	m_playbackMode = false;
	m_recordActions = level->getLevelType() == (GJLevelType)2;
	m_activeEnterEffect = EnterEffect::unk1;
	m_startPos = ccp(0, 105);
	unk_0x1d4 = 0;
	m_replayTime = 0.0;
	m_clkTimer = 0;
	m_attempts = 0;
	m_jumps = 0;
	m_endTriggered = false;
	m_isResetting = true;
	m_dualMode = false;

	unk_0x238 = 4;
	if (AppDelegate::get()->getIsLowMemoryDevice() || AppDelegate::get()->getEnableFPSTricks())
		unk_0x238 = 2;
	unk_0x1f0 = 20;
	if (AppDelegate::get()->getIsLowMemoryDevice() || AppDelegate::get()->getEnableFPSTricks())
		unk_0x1f0 = 10;

	unk_0x244 = CCArray::create();
	unk_0x244->retain();
	for (int i = 0; i < unk_0x238; i++)
		unk_0x244->addObject(GravityEffectSprite::create());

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
	unk_0x1fc = CCArray::create();
	unk_0x1fc->retain();

	m_gameLayer = CCLayer::create();
	addChild(m_gameLayer, 1);
	unk_0x124 = CCDrawNode::create();
	addChild(unk_0x124, 10);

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

	unk_0x200 = CCNode::create();
	addChild(unk_0x200);
	unk_0x200->setVisible(false);
	m_gColorRef = CCSprite::create();
	addChild(m_gColorRef);
	m_gColorRef->setVisible(false);
	m_lineColorRef = CCSprite::create();
	addChild(m_lineColorRef);
	m_lineColorRef->setVisible(false);
	m_objColorRef = CCSprite::create();
	addChild(m_objColorRef);
	m_objColorRef->setVisible(false);
	m_custom01ColorRef = CCSprite::create();
	addChild(m_custom01ColorRef);
	m_custom01ColorRef->setVisible(false);
	m_custom02ColorRef = CCSprite::create();
	addChild(m_custom02ColorRef);
	m_custom02ColorRef->setVisible(false);
	m_custom03ColorRef = CCSprite::create();
	addChild(m_custom03ColorRef);
	m_custom03ColorRef->setVisible(false);
	m_custom04ColorRef = CCSprite::create();
	addChild(m_custom04ColorRef);
	m_custom04ColorRef->setVisible(false);
	m_3DLineColorRef = CCSprite::create();
	addChild(m_3DLineColorRef);
	m_3DLineColorRef->setVisible(false);

	CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet.png", false);
	CCTexture2D* texture2 = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet02.png", false);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };
	m_batchNode = CCSpriteBatchNode::createWithTexture(texture, MAX(m_level->getCapacity001(), 100));
	m_gameLayer->addChild(m_batchNode, 2);
	m_batchNode->setTag(1001);
	m_batchNodePlayer = CCSpriteBatchNode::createWithTexture(texture2, 29);
	m_gameLayer->addChild(m_batchNodePlayer, 1);
	m_batchNodePlayer->setTag(1002);
	m_batchNodeAddPlayer = CCSpriteBatchNode::createWithTexture(texture2, 29);
	m_batchNodeAddPlayer->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddPlayer, 0);
	m_batchNodeAddPlayer->setTag(1007);
	m_batchNodeAdd = CCSpriteBatchNode::createWithTexture(texture, MAX(m_level->getCapacity002(), 100));
	m_batchNodeAdd->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAdd, 0);
	m_batchNodeAdd->setTag(1003);
	m_batchNodeBottom = CCSpriteBatchNode::createWithTexture(texture, MAX(m_level->getCapacity003(), 100));
	m_gameLayer->addChild(m_batchNodeBottom, -1);
	m_batchNodeBottom->setTag(1004);
	m_batchNodeAddBottom = CCSpriteBatchNode::createWithTexture(texture, MAX(m_level->getCapacity004(), 29));
	m_batchNodeAddBottom->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddBottom, -2);
	m_batchNodeAddBottom->setTag(1005);

	unk_0x1c4 = (int)(roundf(CCRANDOM_0_1() * 2) + 1);

	m_glitter = CCParticleSystemQuad::create("glitterEffect.plist");
	m_glitter->setPositionType(kCCPositionTypeFree);
	m_gameLayer->addChild(m_glitter, 0);
	m_glitter->setPosVar(ccp(CCDirector::sharedDirector()->getScreenScaleFactorW() * 480 / 1.8f, CCDirector::sharedDirector()->getScreenScaleFactorH() * 320 * 0.5f));
	m_glitter->stopSystem();

	m_player = PlayerObject::create(GameManager::sharedState()->getPlayerFrame(), GameManager::sharedState()->getPlayerShip(), nullptr);
	m_player->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor()));
	m_player->setSecondColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
	m_player->updateGlowColor();
	m_batchNodePlayer->addChild(m_player, 10);
	m_player->addAllParticles();
	m_player->setM_ID(1);

	m_player2 = PlayerObject::create(GameManager::sharedState()->getPlayerFrame(), GameManager::sharedState()->getPlayerShip(), nullptr);
	m_player2->setColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2()));
	m_player2->setSecondColor(GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor()));
	m_player2->updateGlowColor();
	m_player2->retain();
	m_player2->setIsSecondPlayer(true);
	m_player2->setM_ID(2);

	m_sections = CCArray::create();
	m_sections->retain();

	createObjectsFromSetup(ZipUtils::decompressString(m_level->getLevelString(), false));

	if (!m_levelSettings) {
		m_levelSettings = LevelSettingsObject::create();
		m_levelSettings->setLevel(m_level);
		m_levelSettings->retain();
	}

	m_background = CCSprite::create(GameManager::sharedState()->getBGTexture(m_levelSettings->getBGIdx()));
	ccTexParams texParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_background->getTexture()->setTexParameters(&texParams);
	addChild(m_background, -1);
	m_background->setAnchorPoint(ccp(0, 0));
	m_background->setScale(AppDelegate::get()->bgScale());
	ccBlendFunc bgBlend = { GL_ONE, GL_ZERO };
	m_background->setBlendFunc(bgBlend);
	m_background->setColor(ccc3(40, 125, 255));
	CCRect bgRect = m_background->getTextureRect();
	unk_0x168 = bgRect.size.width * m_background->getScale();
	bgRect.size.width *= 2;
	m_background->setTextureRect(bgRect);

	m_groundBottom = GJGroundLayer::create(m_levelSettings->getGIdx());
	addChild(m_groundBottom, 4);
	m_groundTop = GJGroundLayer::create(m_levelSettings->getGIdx());
	addChild(m_groundTop, 4);
	m_groundTop->setScaleY(-1);

	m_uiLayer = UILayer::create();
	addChild(m_uiLayer, 10);

	m_glitter->setStartColor(ccc4FFromccc3B(m_player->getGlowColor1()));
	m_glitter->setEndColor(ccc4f(0, 0, 0, 1));

	m_player->setPosition(m_startPos);
	if (m_dualMode)
		m_player2->setPosition(m_startPos);

	GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
	int songID = m_levelSettings->getLevel()->getSongID();
	if (songID) {
		GameSoundManager::sharedManager()->enableMetering();
		m_meteringEnabled = true;
		MusicDownloadManager::sharedState()->incrementPriorityForSong(songID);
	} else {
		GameSoundManager::sharedManager()->disableMetering();
	}

	m_audioEffectsLayer = AudioEffectsLayer::create(LevelTools::getAudioString(m_level->getAudioTrack()));
	m_background->addChild((CCNode*)m_audioEffectsLayer, 1);
	((CCNode*)m_audioEffectsLayer)->setVisible(false);

	m_attempts = 0;
	m_attemptLabel = CCLabelBMFont::create("Attempt 1", "bigFont.fnt");
	m_gameLayer->addChild(m_attemptLabel, 3);

	float startDelay;
	if (m_levelSettings->getTwoPlayerMode() && !m_testMode && m_level->getLevelType() != (GJLevelType)2) {
		m_attemptLabel->setVisible(false);
		runAction(CCSequence::create(CCDelayTime::create(0.5f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showTwoPlayerGuide)), nullptr));
		startDelay = 2.0f;
	} else {
		startDelay = 1.0f;
	}
	runAction(CCSequence::create(CCDelayTime::create(startDelay), CCCallFunc::create(this, callfunc_selector(PlayLayer::startGame)), nullptr));

	m_cleanReset = true;
	unk_0x1b5 = true;
	m_isResetting = true;
	updateCamera(0);

	m_progressBar = CCSprite::create("slidergroove2.png");
	addChild(m_progressBar, 10);
	m_progressFill = CCSprite::create("sliderBar2.png");
	unk_0x230 = 8;
	unk_0x22c = m_progressBar->getTextureRect().size.width - 4;
	ccTexParams fillParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_progressFill->getTexture()->setTexParameters(&fillParams);
	m_progressFill->setColor(m_player->getGlowColor1());
	m_progressBar->addChild(m_progressFill, -1);
	m_progressFill->setAnchorPoint(ccp(0, 0));
	m_progressFill->setPosition(ccp(2, 4));
	m_progressBar->setPosition(ccp(winSize.width * 0.5f, winSize.height - 8));
	updateProgressbar();
	toggleProgressbar();

	if (m_testMode) {
		m_player->setVisible(true);
		m_player2->setVisible(true);
	} else {
		m_player->setVisible(false);
		m_player2->setVisible(false);
	}

	updateColor(m_levelSettings->getBackgroundColor()->getColor(), 0, 0);
	updateColor(m_levelSettings->getGroundColor()->getColor(), 0, 1);
	updateColor(m_levelSettings->getLineColor()->getColor(), 0, 2);
	updateColor(m_levelSettings->getObjectColor()->getColor(), 0, 3);
	updateColor(m_levelSettings->getDLineColor()->getColor(), 0, 8);
	updateColor(m_levelSettings->getCustomColor01()->getColor(), 0, 4);
	updateColor(m_levelSettings->getCustomColor02()->getColor(), 0, 5);
	updateColor(m_levelSettings->getCustomColor03()->getColor(), 0, 6);
	updateColor(m_levelSettings->getCustomColor04()->getColor(), 0, 7);
	updateLevelColors();

	animateOutGround(true);
	setupLevelStart(m_startPosObject ? m_startPosObject->getSettings() : m_levelSettings);

	unk_0x13c = true;
	updateVisibility();
	updateCamera(0);
	toggleGlitter(false);
	m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x, winSize.height * 0.5f + m_cameraPos.y + 85));
	return true;
}

// 0x1e6870
void PlayLayer::createObjectsFromSetup(std::string setup)
{
	GJLevelType levelType = m_level->getLevelType();
	if (setup != " " && setup != "") {
		// inlined split on ';' (a trailing empty part is dropped)
		std::vector<std::string> objectStrings;
		size_t start = 0;
		size_t end = setup.find(";");
		while (true) {
			std::string part = setup.substr(start, end - start);
			if (!part.empty() || start != setup.length())
				objectStrings.push_back(part);
			if (end == std::string::npos)
				break;
			start = end + 1;
			end = setup.find(";", start);
		}

		m_levelSettings = LevelSettingsObject::objectFromString(objectStrings[0]);
		m_levelSettings->retain();
		m_levelSettings->setLevel(m_level);
		m_levelSettings->updateColors(m_player->getGlowColor1(), m_player->getGlowColor2());
		m_customColor01Blend = m_levelSettings->getCustomColor01()->getBlend();
		m_customColor02Blend = m_levelSettings->getCustomColor02()->getBlend();
		m_customColor03Blend = m_levelSettings->getCustomColor03()->getBlend();
		m_customColor04Blend = m_levelSettings->getCustomColor04()->getBlend();
		m_customColor3DBlend = m_levelSettings->getDLineColor()->getBlend();

		for (unsigned int i = 1; i < objectStrings.size(); i++) {
			GameObject* obj = GameObject::objectFromString(objectStrings[i]);
			if (!obj)
				continue;
			if (obj->getType() == unk26) {
				obj->determineSlopeDirection();
			}
			else if (obj->getType() != Decoration && obj->canRotateFree()) {
				if ((int)obj->getRotation() % 90 != 0 && obj->getRadius() <= 0)
					obj->calculateOrientedBox();
			}
			if (obj->getType() == SecretCoin && levelType != (GJLevelType)1)
				continue;

			obj->setVisible(false);
			if (obj->getStartPos().x > unk_0x1d4)
				unk_0x1d4 = obj->getStartPos().x;

			if (obj->getColorMode() == kColorModePlayerCol1) {
				obj->setChildColor(m_player->getGlowColor1());
				if (!obj->getHasColor())
					obj->setObjectColor(m_player->getGlowColor1());
			}
			else if (obj->getColorMode() == kColorModePlayerCol2) {
				obj->setChildColor(m_player->getGlowColor2());
				if (!obj->getHasColor())
					obj->setObjectColor(m_player->getGlowColor2());
			}
			if (obj->shouldBlend()) {
				if (obj->getObjectZ() < 0)
					obj->setObjectParent(m_batchNodeAddBottom);
				else
					obj->setObjectParent(m_batchNodeAdd);
			}
			else if (obj->getObjectZ() < 0 || obj->getForceBottomLayer()) {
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

			int objKey = obj->getObjectKey();
			if (objKey >= 409 && objKey <= 413) {
				GameObject* link = GameObject::create("d_link_b_01_color_001.png");
				link->setObjectKey(725);
				link->customSetup();
				link->setDefaultColorMode(kColorModeCol1);
				if (obj->getCustomColorMode())
					link->updateCustomColorMode(obj->getCustomColorMode(), true);
				if (link->getColorMode() == kColorModePlayerCol1)
					link->setObjectColor(m_player->getGlowColor1());
				else if (link->getColorMode() == kColorModePlayerCol2)
					link->setObjectColor(m_player->getGlowColor2());
				if (link->shouldBlend())
					link->setObjectParent(m_batchNodeAdd);
				else
					link->setObjectParent(m_batchNode);
				link->setStartPos(obj->getStartPos());
				addToSection(link);
				link->setVisible(false);
			}

			if (obj->getFrame().find("rod_0") != std::string::npos) {
				// binary calls GameObject::getBallFrame(int) without an object (static in the binary)
				GameObject* ball = GameObject::create(obj->getBallFrame(unk_0x1c4));
				ball->setDefaultColorMode(kColorModePlayerCol1);
				ball->setObjectKey(37);
				ball->customSetup();
				if (obj->getCustomColorMode())
					ball->updateCustomColorMode(obj->getCustomColorMode(), true);
				if (ball->getColorMode() == kColorModePlayerCol1)
					ball->setObjectColor(m_player->getGlowColor1());
				else if (ball->getColorMode() == kColorModePlayerCol2)
					ball->setObjectColor(m_player->getGlowColor2());
				if (ball->shouldBlend())
					ball->setObjectParent(m_batchNodeAdd);
				else
					ball->setObjectParent(m_batchNode);
				CCPoint world = obj->convertToWorldSpace(ccp(0.5f * obj->getTextureRect().size.width, obj->getTextureRect().size.height + 10));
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
				else if (obj->getFrame() == "portal_10_front_001.png")
					backFrame = "portal_10_back_001.png";
				else if (obj->getFrame() == "portal_11_front_001.png")
					backFrame = "portal_11_back_001.png";
				else if (obj->getFrame() == "portal_12_front_001.png")
					backFrame = "portal_12_back_001.png";
				else
					backFrame = "portal_13_back_001.png";

				GameObject* back = GameObject::create(backFrame);
				back->setObjectKey(38);
				back->customSetup();
				back->setStartPos(obj->getPosition());
				back->setObjectParent(m_batchNodeBottom);
				back->setObjectZ(12);
				back->setFlipX(obj->isFlipX());
				back->setFlipY(obj->isFlipY());
				back->setRotation(obj->getRotation());
				back->setStartRotation(obj->getRotation());
				back->setStartFlipX(obj->getStartFlipX());
				back->setStartFlipY(obj->getStartFlipY());
				addToSection(back);
				m_objects->addObject(back);
			}
			else {
				int key = obj->getObjectKey();
				if (key == 31) {
					if (obj->getPosition().x > m_startPos.x) {
						m_startPos = obj->getPosition();
						setStartPosObject((StartPosObject*)obj);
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

	m_levelLength = unk_0x1d4 + 340;
	if (!(m_levelLength > CCDirector::sharedDirector()->getScreenRight() + 300))
		m_levelLength = CCDirector::sharedDirector()->getScreenRight() + 300;

	m_endObject = EndPortalObject::create();
	m_endObject->setStartPos(ccp(m_levelLength, 225));
	m_endObject->setObjectParent(m_batchNode);
	m_endObject->setObjectZ(11);
	addToSection(m_endObject);
	m_objects->addObject(m_endObject);
	m_endObject->updateColors(m_player->getGlowColor1());
	m_endObject->setVisible(false);
	m_spawnObjects->addObject(m_endObject);
	m_endObject->calculateSpawnXPos();
}

// 0x1e57d0
void PlayLayer::update(float dt)
{
	float step = dt * 60;

	m_player->resetCollisionLog();
	if (m_dualMode)
		m_player2->resetCollisionLog();
	if (!m_player->getIsLocked())
		m_player->setPosition(m_player->getRealPlayerPos());
	if (m_dualMode && !m_player2->getIsLocked())
		m_player2->setPosition(m_player2->getRealPlayerPos());
	m_player->setTouchedRing(nullptr);
	if (m_dualMode)
		m_player2->setTouchedRing(nullptr);

	for (unsigned int i = 0; i < m_stateObjects->count(); i++)
		((GameObject*)m_stateObjects->objectAtIndex(i))->setStateVar(false);
	for (unsigned int i = 0; i < m_activeObjects->count(); i++)
		((GameObject*)m_activeObjects->objectAtIndex(i))->update(step);

	int steps = 4;
	float rounded = roundf(step * 4);
	if (rounded > 4)
		steps = (int)rounded;

	m_player->setLastP(m_player->getPosition());
	if (m_dualMode)
		m_player2->setLastP(m_player2->getPosition());

	for (int i = 0; !m_playerDead && i < steps; i++) {
		bool allowRollJump = true;
		if (m_dualMode && m_player->getRollMode() && m_player2->getRollMode())
			allowRollJump = m_player->getCanJump() && m_player2->getCanJump();
		m_player->setAllowRollJump(allowRollJump);
		m_player2->setAllowRollJump(allowRollJump);

		m_replayTime += dt / steps;
		if (unk_0x249)
			saveRecordAction(true, m_player);
		else if (unk_0x24a)
			saveRecordAction(false, m_player);
		if (unk_0x24b)
			saveRecordAction(true, m_player2);
		else if (unk_0x24c)
			saveRecordAction(false, m_player2);
		updateReplay((float)m_replayTime);

		bool dualMode = m_dualMode;
		m_player->update(step / steps);
		checkCollisions(m_player, step / steps);
		if (dualMode && m_dualMode) {
			m_player2->update(step / steps);
			checkCollisions(m_player2, step / steps);
		}
		if (m_playerDead)
			break;
		m_player->updateCheckpointTest();
	}

	m_player->updateRotation(step);
	if (m_dualMode) {
		m_player2->updateRotation(step);
		if (m_dualMode && m_player->getRollMode() && m_player2->getRollMode() && !m_levelSettings->getTwoPlayerMode()
			&& m_player->getGravityFlipped() == m_player2->getGravityFlipped()) {
			float radius1 = m_player->getScale() * 30 * 0.5f;
			float radius2 = m_player2->getScale() * 30 * 0.5f;
			if (radius1 + radius2 + 5 > fabsf(m_player->getPosition().y - m_player2->getPosition().y)
				&& (m_player->getOnGround() || m_player2->getOnGround())) {
				PlayerObject* grounded = m_player;
				PlayerObject* other = m_player2;
				float radius = radius1;
				if (!m_player->getOnGround() && m_player2->getOnGround()) {
					grounded = m_player2;
					other = m_player;
					radius = radius2;
				}
				other->hardFlipGravity();
				ccColor3B color = grounded->getGlowColor1();
				CCPoint pos = grounded->getPosition();
				CCCircleWave* wave = CCCircleWave::create(radius + 2, radius * 4, 0.3f, false, false);
				wave->setLineWidth(4);
				wave->setColor(color);
				wave->setPosition(pos);
				m_gameLayer->addChild(wave, 0);
				wave->setCircleMode(CircleMode::Outline);
				wave->followObject(grounded, false);
			}
		}
	}

	for (unsigned int i = 0; i < m_stateObjects->count(); i++)
		((GameObject*)m_stateObjects->objectAtIndex(i))->updateState();

	CCPoint flipPos;
	CCPoint flipPos2;
	bool flipping = false;
	if (!m_player->getIsLocked()) {
		m_player->setRealPlayerPos(m_player->getPosition());
		if (m_dualMode)
			m_player2->setRealPlayerPos(m_player2->getPosition());
		float flip = m_flipValue;
		if (flip != 0 && flip != 1) {
			if (unk_0x1ec == -1)
				flip = 1 - flip;
			flipPos = m_player->getPosition() + ccp(flip * 150, 0);
			flipping = true;
			if (m_dualMode)
				flipPos2 = m_player2->getPosition() + ccp(flip * 150, 0);
		}
	}

	updateCamera(step);
	updateVisibility();
	checkSpawnObjects();
	m_clkTimer += dt;
	m_player->setClkTimer(m_clkTimer);
	m_player2->setClkTimer(m_clkTimer);
	if (!m_meteringEnabled)
		m_audioEffectsLayer->audioStep(dt);
	updateLevelColors();
	if (flipping) {
		m_player->setPosition(flipPos);
		if (m_dualMode)
			m_player2->setPosition(flipPos2);
	}
	updateProgressbar();
	updateEffectPositions();
}

// 0x1da840
void PlayLayer::updateCamera(float dt)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float xOffset = 75 - winSize.width * 0.5f;
	CCPoint camPos = m_cameraPos;
	float targetY = camPos.y;
	CCPoint playerPos = m_player->getPosition();
	float rate;

	if (m_player->isFlying() || m_player->getRollMode() || m_dualMode) {
		targetY = unk_0x12c - winSize.height * 0.5f;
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
	camPos.y = newY;
	if (m_cleanReset && m_testMode)
		newY = targetY;
	newY = newY > 0 ? newY : 0;
	float maxY = 1740 - winSize.height;
	newY = newY < maxY ? newY : maxY;
	camPos.y = newY;
	camPos = ccp(xOffset + m_player->getPosition().x, newY);

	if (unk_0x1b5 && !m_testMode)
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
		float shakeX;
		float shakeY;
		if (unk_0x13d) {
			shakeX = CCRANDOM_0_1() > 0.5f ? 1 : -1;
			shakeY = CCRANDOM_0_1() > 0.5f ? 1 : -1;
		}
		else {
			shakeX = CCRANDOM_MINUS1_1();
			shakeY = CCRANDOM_MINUS1_1();
		}
		pos.x = shakeX * m_shakeStrength + pos.x;
		pos.y = shakeY * m_shakeStrength + pos.y;
	}

	if (m_flipValue == 1) {
		if (unk_0x1ec != -1)
			unk_0x270 = true;
		unk_0x1ec = -1;
		m_attemptLabel->setScaleX(-1);
	}
	else if (m_flipValue == 0) {
		if (unk_0x1ec != 1)
			unk_0x270 = true;
		unk_0x1ec = 1;
		m_attemptLabel->setScaleX(1);
	}

	m_gameLayer->getCamera()->setCenterXYZ(pos.x, pos.y, 0);
	float eyeZ = m_gameLayer->getCamera()->getZEye() * unk_0x1ec;
	m_gameLayer->getCamera()->setEyeXYZ(pos.x, pos.y, eyeZ);

	float flipMod;
	if (0.5f < m_flipValue)
		flipMod = (m_flipValue - 0.5f) * -2;
	else
		flipMod = 1 - (m_flipValue + m_flipValue);

	float offset;
	if (unk_0x1e8 == 0)
		offset = 0;
	else
		offset = xOffset - pos.x - unk_0x1e8;

	CCPoint bgPos = ccp(m_background->getPosition().x + 0.1f * offset * flipMod, -pos.y * 0.1f);
	float bgWidth = unk_0x168;
	if (-bgWidth > bgPos.x) {
		do bgPos.x += bgWidth; while (-bgWidth > bgPos.x);
	}
	if (bgPos.x > 0) {
		do bgPos.x -= bgWidth; while (bgPos.x > 0);
	}
	m_background->setPosition(bgPos);

	CCPoint groundPos = ccp(m_groundBottom->getGroundSprite()->getPosition().x + offset * flipMod, 90);
	// the binary wraps bgPos.x a second time here (no effect, bgPos is not used again)
	bgWidth = unk_0x168;
	if (-bgWidth > bgPos.x) {
		do bgPos.x += bgWidth; while (-bgWidth > bgPos.x);
	}
	if (bgPos.x > 0) {
		do bgPos.x -= bgWidth; while (bgPos.x > 0);
	}
	float groundWidth = m_groundBottom->getGroundWidth();
	if (-groundWidth > groundPos.x) {
		do groundPos.x += groundWidth; while (-groundWidth > groundPos.x);
	}
	if (groundPos.x > 0) {
		do groundPos.x -= groundWidth; while (groundPos.x > 0);
	}
	m_groundBottom->getGroundSprite()->setPosition(groundPos);
	m_groundTop->getGroundSprite()->setPosition(groundPos);

	unk_0x1c8 = 1 - pos.y;
	if (!unk_0x16c && !unk_0x1cc) {
		m_groundBottom->setPosition(ccp(0, unk_0x1c8));
	}
	else if ((unk_0x1c8 > m_groundBottom->getPosition().y || !unk_0x1cc) && !(90 < unk_0x134)) {
		if (unk_0x1cc) {
			unk_0x1cc = false;
			m_groundBottom->stopActionByTag(17);
		}
		m_groundBottom->setPosition(ccp(0, unk_0x1c8));
	}

	m_glitter->setPosition(ccp(winSize.width * 0.5f + pos.x, winSize.height * 0.5f + pos.y));
	unk_0x1e8 = xOffset - pos.x;
}

// 0x1de580
void PlayLayer::updateVisibility()
{
	float audioScale;
	if (m_meteringEnabled)
		audioScale = GameSoundManager::sharedManager()->getMeteringValue();
	else
		audioScale = m_audioEffectsLayer->getAudioScale();
	float playerAudioScale = audioScale;
	if (m_practiceMode) {
		audioScale = 0.1f;
		playerAudioScale = 0.5f;
	}
	m_player->setAudioScale(playerAudioScale);
	m_player2->setAudioScale(playerAudioScale);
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
	ccColor3B objColor = getObjColor();
	ccColor3B custom01Color = getCustom01Color();
	ccColor3B custom02Color = getCustom02Color();
	ccColor3B custom03Color = getCustom03Color();
	ccColor3B custom04Color = getCustom04Color();
	ccColor3B dLineColor = get3DLineColor();

	for (int s = startSection; s <= endSection; s++) {
		if (s < 0 || s >= (int)m_sections->count())
			continue;
		CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < section->count(); i++) {
			GameObject* obj = (GameObject*)section->objectAtIndex(i);
			if (!viewRect.intersectsRect(obj->getObjectTextureRect()) && !obj->getIgnoreScreenCheck())
				continue;

			if (obj->getHasColor() || obj->getIsColorObject()) {
				GJCustomColorMode colorMode = obj->getColorMode();
				if ((m_custom01BlendDirty && colorMode == kColorModeCol1)
					|| (m_custom02BlendDirty && colorMode == kColorModeCol2)
					|| (m_custom03BlendDirty && colorMode == kColorModeCol3)
					|| (m_custom04BlendDirty && colorMode == kColorModeCol4)
					|| (m_3DLineBlendDirty && colorMode == kColorModeDL))
					obj->reorderColorSprite();
			}
			obj->activateObject();

			if (obj->getUseAudioScale()) {
				if (obj->getCustomAudioScale()) {
					float range = obj->getMaxAudioScale() - obj->getMinAudioScale();
					obj->setRScale(obj->getMinAudioScale() + (audioScale - 0.1f) * range);
				}
				else {
					obj->setRScale(audioScale);
				}
			}

			CCPoint realPos = obj->getRealPosition();
			if (realPos.x > m_cameraPos.x + s_screenRightHalf)
				realPos.x -= obj->getFadeInPosOffset();
			else
				realPos.x += obj->getFadeInPosOffset();
			float mod = getRelativeMod(realPos, 70, 70, 0);

			if (obj->getIsTintObject())
				obj->setObjectColor(objColor);
			ccColor3B modeColor;
			bool hasModeColor = true;
			switch (obj->getColorMode()) {
			case kColorModeCol1: modeColor = custom01Color; break;
			case kColorModeCol2: modeColor = custom02Color; break;
			case kColorModeLightBG: modeColor = specialLight; break;
			case kColorModeCol3: modeColor = custom03Color; break;
			case kColorModeCol4: modeColor = custom04Color; break;
			case kColorModeDL: modeColor = dLineColor; break;
			default: hasModeColor = false; break;
			}
			if (hasModeColor) {
				obj->setChildColor(modeColor);
				if (!obj->getHasColor())
					obj->setObjectColor(modeColor);
			}
			if (obj->getObjectKey() == 143)
				obj->setGlowColor(lightBG);
			if (obj->getDontTransform())
				continue;

			bool fade = true;
			if (obj->getDontFade() && !(obj->getDontFadeTinted() && obj->shouldBlendColor())) {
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
				float mod2 = getRelativeMod(realPos, 50, 70, 0);
				if (playerDead) {
					obj->setGlowColor(lightBG);
				}
				else {
					float camX2 = m_cameraPos.x;
					float dist;
					float range;
					if (realPos.x > rightStart + camX2) {
						dist = realPos.x - camX2 - rightStart;
						range = rightRange;
					}
					else {
						dist = halfOffset + camX2 - realPos.x;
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
				if (unk_0x1ec == -1)
					flip = 1 - flip;
				CCPoint objPos = obj->getPosition();
				obj->setPosition(ccp(((s_screenRight + s_screenLeft) - (objPos.x - m_cameraPos.x) * 2) * flip + objPos.x, objPos.y));

				float rotation = fabsf(obj->getRotation());
				bool sideways = rotation == 90 || rotation == 270;
				if (obj->getUseAudioScale())
					continue;
				if (unk_0x1ec == 1) {
					if (m_flipValue < 0.5f)
						continue;
				}
				else {
					if (0.5f < m_flipValue)
						continue;
				}
				if (sideways)
					obj->setFlipY(!obj->getStartFlipY());
				else
					obj->setFlipX(!obj->getStartFlipX());
				if ((int)rotation % 90 != 0)
					obj->setRotation(-obj->getStartRotation());
			}
			else if (unk_0x270) {
				obj->setFlipX(obj->getStartFlipX());
				obj->setFlipY(obj->getStartFlipY());
				obj->setRotation(obj->getStartRotation());
			}
		}
	}

	if (!unk_0x13c && unk_0x1bc <= unk_0x1c0) {
		for (int s = unk_0x1bc; s <= unk_0x1c0; s++) {
			if (s < 0 || s >= (int)m_sections->count())
				continue;
			CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
			for (unsigned int i = 0; i < section->count(); i++)
				((GameObject*)section->objectAtIndex(i))->deactivateObject();
		}
	}
	// as in the binary (0x1a2fe9..0x1a30a7) there is no in-new-range test: activateObject clears m_shouldHide, so the
	// first deactivateObject on a still-visible object only re-arms it

	unk_0x1bc = startSection;
	unk_0x13c = false;
	unk_0x1c0 = endSection;
	m_custom01BlendDirty = false;
	m_custom02BlendDirty = false;
	m_custom03BlendDirty = false;
	m_custom04BlendDirty = false;
	m_3DLineBlendDirty = false;
	unk_0x270 = false;
}

// 0x1e4020
void PlayLayer::checkCollisions(PlayerObject* player, float dt)
{
	player->preCollision();

	float scale = player->getPlayerScale();
	float groundHeight = player->getGroundHeight();
	float scaleOffset;
	if (scale == 1)
		scaleOffset = 0;
	else
		scaleOffset = groundHeight * (1 - scale) * 0.5f;
	float halfHeight = groundHeight * 0.5f;

	float groundY = 105 - scaleOffset;
	bool checkTop = true;
	if (groundY > player->getPosition().y && !player->isFlying() && !m_dualMode) {
		if (player->getGravityFlipped()) {
			if (!player->isSafeFlip(0.1f)) {
				destroyPlayer(player);
				return;
			}
			player->setPosition(ccp(player->getPosition().x, groundY));
			player->hitGround(true);
			player->updateCollide(false, 0);
			player->setOnGround(false);
			player->setWasOnSlope(false);
			return;
		}
		if (!player->getIsJumping()) {
			player->setPosition(ccp(player->getPosition().x, groundY));
			player->hitGround(false);
			player->updateCollide(true, 0);
			player->setWasOnSlope(false);
		}
		checkTop = false;
	}
	if (checkTop && player->getPosition().y > scaleOffset + 1890) {
		destroyPlayer(player);
		return;
	}

	// dual mode bounds push the cube/bird back instead of landing it
	bool dualBounds = false;
	if (!player->isFlying() && !player->getRollMode())
		dualBounds = m_dualMode;

	if (player->isFlying() || player->getRollMode() || m_dualMode) {
		float top = unk_0x138;
		float bottom = unk_0x134;
		if (m_dualMode) {
			top = getMaxPortalY();
			bottom = getMinPortalY();
		}

		float ceiling = top - halfHeight + scaleOffset;
		if (player->getPosition().y > ceiling) {
			if (player->getWasOnSlope() && player->getPosition().y > ceiling + halfHeight) {
				destroyPlayer(player);
				return;
			}
			float diff = top - unk_0x138;
			bool hit;
			if (dualBounds && !player->getGravityFlipped()) {
				if (!player->isSafeFlip(0.2f) && !player->isSafeMode(0.2f)) {
					destroyPlayer(player);
					return;
				}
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
			player->updateCollide(player->getGravityFlipped(), 0);
			if (hit && player->getYVelocity() >= 0)
				player->specialGroundHit();
			player->setWasOnSlope(false);
		}
		else {
			float floor = bottom + halfHeight - scaleOffset;
			if (floor > player->getPosition().y) {
				if (player->getWasOnSlope() && floor - halfHeight > player->getPosition().y) {
					destroyPlayer(player);
					return;
				}
				float diff = bottom - unk_0x134;
				bool hit;
				if (dualBounds && player->getGravityFlipped()) {
					if (!player->isSafeFlip(0.2f) && !player->isSafeMode(0.2f)) {
						destroyPlayer(player);
						return;
					}
					player->setPosition(ccp(player->getPosition().x, floor));
					player->pushDown();
					hit = diff > 0.5f;
				}
				else {
					player->setPosition(ccp(player->getPosition().x, floor));
					hit = diff > 0.5f;
					player->hitGround(player->getGravityFlipped() ? true : hit);
				}
				player->updateCollide(!player->getGravityFlipped(), 0);
				if (hit && player->getYVelocity() <= 0)
					player->specialGroundHit();
				player->setWasOnSlope(false);
			}
		}
	}

	// solid blocks are collected and collided with after the triggers, last first
	CCArray* solids = CCArray::create();
	int section = sectionForPos(player->getPosition());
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
				objRect = obj->getObjectRect(); // 0x1dd94e: result unused
			if (!hit)
				continue;

			switch (obj->getType()) {
			case InvertGravityPortal:
				if (!player->getGravityFlipped())
					playGravityEffect(true);
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				flipGravity(player, true, false);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case NormalGravityPortal:
				if (player->getGravityFlipped())
					playGravityEffect(false);
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				flipGravity(player, false, false);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case ShipPortal:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 5);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case CubePortal:
				playerWillSwitchMode(player, obj);
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				exitFlyMode(player);
				exitBirdMode(player);
				exitRollMode(player);
				exitDartMode(player);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case YellowPad:
			case GravityPad: {
				player->setPortalP(obj->getPosition() + ccp(0, -10));
				obj->activatedByPlayer(player);
				float force = 1.0f;
				if (obj->getType() == GravityPad) {
					if (player->getFlyMode())
						force = 0.35f;
					else if (player->getBirdMode())
						force = 0.4f;
					else if (player->getRollMode())
						force = 0.7f;
					else
						force = 0.65f;
				}
				player->setPortalObject(obj);
				player->propellPlayer(force);
				break;
			}
			case unk11: {
				bool flip = !obj->isFacingDown();
				if (flip == player->getGravityFlipped())
					continue;
				playGravityEffect(flip);
				player->setPortalP(obj->getPosition() + ccp(0, -10));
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
			case unk15:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleFlipped(true, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk16:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleFlipped(false, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk17:
				playerWillSwitchMode(player, obj);
				switchToRollMode(player, obj, false);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unk18:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->togglePlayerScale(false);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unk19:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->togglePlayerScale(true);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unk20:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 20);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unk27:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 27);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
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
			case unk24:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				m_player2->setDisableEffects(true);
				toggleDualMode(obj, true, player, false);
				m_player2->setDisableEffects(false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unk25:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleDualMode(obj, false, player, false);
				obj->playShineEffect();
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

	for (unsigned int i = 0; i < solids->count(); i++) {
		GameObject* obj = (GameObject*)solids->objectAtIndex(solids->count() - 1 - i);
		if (obj->getIsDisabled())
			continue;
		CCRect playerRect = player->getObjectRect();
		CCRect objRect = obj->getObjectRect();
		if (playerRect.intersectsRect(objRect))
			player->collidedWithObject(dt, obj);
	}
	solids->removeAllObjects();

	for (unsigned int i = 0; i < m_hazards->count(); i++) {
		GameObject* hazard = (GameObject*)m_hazards->objectAtIndex(i);
		CCRect playerRect = player->getObjectRect();
		CCRect hazardRect = hazard->getObjectRect();
		player->updateOrientedBox();
		if (!playerRect.intersectsRect(hazardRect))
			continue;
		if (hazard->getRadius() > 0) {
			if (!objectIntersectsCircle(player, hazard))
				continue;
		}
		else if (hazard->getIsOriented()) {
			OBB2D* hazardBox = hazard->getOrientedBox();
			OBB2D* playerBox = player->getOrientedBox();
			if (!hazardBox->overlaps1Way(playerBox) || !playerBox->overlaps1Way(hazardBox))
				continue;
		}
		if (!m_playbackMode) {
			destroyPlayer(player);
			return;
		}
	}
	m_hazards->removeAllObjects();
	player->postCollision();
}

// 0x1ddbf0
void PlayLayer::destroyPlayer(PlayerObject* player)
{
	if (!player)
		player = m_player;
	if (m_player->getIsLocked() || m_playerDead)
		return;

	if (!m_practiceMode && !GameManager::sharedState()->getGameVariable("0014")) {
		shakeCamera(0.15f);
		m_shakeStrength = 1;
	}
	unk_0x13d = true;

	if (!m_showingHint && m_level->getLevelID() == 1 && !m_player->getHasJumped() && m_attempts > 1)
		showHint();
	if (!m_showingHint && m_level->getLevelID() == 3 && !m_player->getHasRingJumped() && m_attempts > 1)
		showHint();

	m_playerDead = true;
	player->playerDestroyed(false);
	if (m_dualMode) {
		PlayerObject* other = getOtherPlayer(player);
		playExitDualEffect(other);
		other->playerDestroyed(true);
	}

	bool newBest = false;
	if (!m_testMode) {
		int percent = (int)(m_player->getPosition().x / m_levelLength * 100);
		newBest = !m_practiceMode && percent > m_level->getNormalPercent();
		m_level->savePercentage(percent, m_practiceMode);
		if (m_level->getLevelType() == (GJLevelType)1)
			GameManager::sharedState()->reportPercentageForLevel(m_level->getLevelID(), percent, m_practiceMode);
	}
	if (!m_practiceMode) {
		m_lastRunPercent = (int)(m_player->getPosition().x / m_levelLength * 100);
		GameSoundManager::sharedManager()->stopBackgroundMusic();
	}

	GameSoundManager::sharedManager()->playEffect("explode_11.ogg", 1, 0, 0.65f);

	if (!GameManager::sharedState()->getGameVariable("0026") && !m_practiceMode) {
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

// 0x1e2a70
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
	unk_0x23c = 0;
	m_uiLayer->enableMenu();
	stopCameraShake();
	m_activeEnterEffect = EnterEffect::unk1;
	stopActionByTag(10);
	stopActionByTag(11);
	m_cameraMovingX = false;
	m_cameraMovingY = false;
	unk_0x128 = 0;
	toggleGlitter(false);
	m_playerDead = false;
	unk_0x1b5 = m_cleanReset;
	clearPickedUpItems();
	m_speedObjects->removeAllObjects();
	m_claimedParticles->removeAllObjects();

	for (unsigned int i = 0; i < m_objects->count(); i++) {
		GameObject* obj = (GameObject*)m_objects->objectAtIndex(i);
		obj->resetObject();
		obj->setEnterEffect(1);
	}

	m_isFlipped = false;
	unk_0x270 = false;
	m_flipValue = 0;
	unk_0x1e8 = 0;
	unk_0x1ec = 1;
	stopActionByTag(14);
	m_cameraPortal = nullptr;
	m_dualModeCamera = nullptr;
	m_audioEffectsLayer->resetAudioVars();
	m_player->resetObject();
	if (m_dualMode)
		m_player2->resetObject();
	animateOutGround(true);

	CC_SAFE_RELEASE_NULL(m_sortedSpawnObjects);
	m_sortedSpawnObjects = CCArray::create();
	m_sortedSpawnObjects->retain();
	for (unsigned int i = 0; i < m_spawnObjects->count(); i++)
		m_sortedSpawnObjects->addObject(m_spawnObjects->objectAtIndex(i));
	qsort(m_sortedSpawnObjects->data->arr, m_sortedSpawnObjects->data->num, sizeof(CCObject*), xComp);

	m_custom01BlendDirty = !m_cleanReset;
	m_custom02BlendDirty = !m_cleanReset;
	m_custom03BlendDirty = !m_cleanReset;
	m_custom04BlendDirty = !m_cleanReset;
	m_customColor01Blend = m_levelSettings->getCustomColor01()->getBlend();
	m_customColor02Blend = m_levelSettings->getCustomColor02()->getBlend();
	m_customColor03Blend = m_levelSettings->getCustomColor03()->getBlend();
	m_customColor04Blend = m_levelSettings->getCustomColor04()->getBlend();
	unk_0x200->stopAllActions();
	unk_0x200->setVisible(false);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_cameraPos.y = m_player->getPosition().y - winSize.height + 90;
	updateCamera(0);

	if (unk_0x13c) {
		for (int s = unk_0x1bc; s <= unk_0x1c0; s++) {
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
	toggleDualMode(nullptr, false, nullptr, false);

	updateColor(m_levelSettings->getBackgroundColor()->getColor(), 0, 0);
	updateColor(m_levelSettings->getGroundColor()->getColor(), 0, 1);
	updateColor(m_levelSettings->getLineColor()->getColor(), 0, 2);
	updateColor(m_levelSettings->getObjectColor()->getColor(), 0, 3);
	updateColor(m_levelSettings->getDLineColor()->getColor(), 0, 8);
	updateColor(m_levelSettings->getCustomColor01()->getColor(), 0, 4);
	updateColor(m_levelSettings->getCustomColor02()->getColor(), 0, 5);
	updateColor(m_levelSettings->getCustomColor03()->getColor(), 0, 6);
	updateColor(m_levelSettings->getCustomColor04()->getColor(), 0, 7);

	loadLastCheckpoint();

	if (m_checkpoints->count() == 0)
		setupLevelStart(m_startPosObject ? m_startPosObject->getSettings() : m_levelSettings);

	m_player->setRealPlayerPos(m_player->getPosition());
	if (m_dualMode)
		m_player2->setRealPlayerPos(m_player2->getPosition());
	updateLevelColors();
	updateCamera(0);
	updateVisibility();
	updateAttempts();
	GameStatsManager::sharedState()->incrementStat("2");
	m_level->setAttempts(m_level->getAttempts() + 1);
	updateProgressbar();

	if (m_practiceMode) {
		FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
	else if (m_player->getPosition().x > 0) {
		if (!FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying())
			GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
		float time = timeForXPos(m_player->getPosition().x, true) + m_levelSettings->getSongOffset();
		FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(time);
		FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
	else {
		bool fadeIn = m_levelSettings->getFadeIn();
		FMODAudioEngine::sharedEngine()->pauseBackgroundMusic();
		if (FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
			FMODAudioEngine::sharedEngine()->rewindBackgroundMusic();
			m_levelSettings->offsetMusic();
			if (fadeIn)
				FMODAudioEngine::sharedEngine()->fadeBackgroundMusic(true, 2.0f);
			FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
		}
		else {
			GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, fadeIn);
			m_levelSettings->offsetMusic();
			if (fadeIn) {
				FMODAudioEngine::sharedEngine()->fadeBackgroundMusic(true, 2.0f);
				FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
			}
		}
	}

	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode)
		tryStartRecord();
	m_cleanReset = false;
	m_isResetting = false;
}

// 0x5fb104 (index objectKey - 200)
static const int s_speedObjectSpeeds[4] = { 1, 0, 2, 3 };

ColorAction* PlayLayer::getActiveBGColorAction() const
{
	return m_activeBGColorAction;
}

ColorAction* PlayLayer::getActiveGColorAction() const
{
	return m_activeGColorAction;
}

ColorAction* PlayLayer::getActiveLineColorAction() const
{
	return m_activeLineColorAction;
}

ColorAction* PlayLayer::getActiveObjColorAction() const
{
	return m_activeObjColorAction;
}

ColorAction* PlayLayer::getActive3DLineColorAction() const
{
	return m_active3DLineColorAction;
}

ColorAction* PlayLayer::getActiveColor01Action() const
{
	return m_activeColor01Action;
}

ColorAction* PlayLayer::getActiveColor02Action() const
{
	return m_activeColor02Action;
}

ColorAction* PlayLayer::getActiveColor03Action() const
{
	return m_activeColor03Action;
}

ColorAction* PlayLayer::getActiveColor04Action() const
{
	return m_activeColor04Action;
}

void PlayLayer::setActiveBGColorAction(ColorAction* action)
{
	if (m_activeBGColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeBGColorAction);
		m_activeBGColorAction = action;
	}
}

void PlayLayer::setActiveGColorAction(ColorAction* action)
{
	if (m_activeGColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeGColorAction);
		m_activeGColorAction = action;
	}
}

void PlayLayer::setActiveLineColorAction(ColorAction* action)
{
	if (m_activeLineColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeLineColorAction);
		m_activeLineColorAction = action;
	}
}

void PlayLayer::setActiveObjColorAction(ColorAction* action)
{
	if (m_activeObjColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeObjColorAction);
		m_activeObjColorAction = action;
	}
}

void PlayLayer::setActive3DLineColorAction(ColorAction* action)
{
	if (m_active3DLineColorAction != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_active3DLineColorAction);
		m_active3DLineColorAction = action;
	}
}

void PlayLayer::setActiveColor01Action(ColorAction* action)
{
	if (m_activeColor01Action != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeColor01Action);
		m_activeColor01Action = action;
	}
}

void PlayLayer::setActiveColor02Action(ColorAction* action)
{
	if (m_activeColor02Action != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeColor02Action);
		m_activeColor02Action = action;
	}
}

void PlayLayer::setActiveColor03Action(ColorAction* action)
{
	if (m_activeColor03Action != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeColor03Action);
		m_activeColor03Action = action;
	}
}

void PlayLayer::setActiveColor04Action(ColorAction* action)
{
	if (m_activeColor04Action != action) {
		CC_SAFE_RETAIN(action);
		CC_SAFE_RELEASE(m_activeColor04Action);
		m_activeColor04Action = action;
	}
}


// 0x1d3d10
void PlayLayer::stopCameraShake()
{
	m_shaking = false;
}

// 0x1d3d20
void PlayLayer::gravityEffectFinished()
{
	unk_0x23c--;
	if (unk_0x23c < 0)
		unk_0x23c = 0;
}

// 0x1d4930
void PlayLayer::onEnterTransitionDidFinish()
{
	AppDelegate::get()->setPaused(false);
	CCLayer::onEnterTransitionDidFinish();
}

// 0x1d4b90
void PlayLayer::flipFinished()
{
	m_player->levelFlipFinished();
	if (m_dualMode)
		m_player2->levelFlipFinished();
}

// 0x1d4bf0
void PlayLayer::circleWaveWillBeRemoved(CCCircleWave* wave)
{
	m_circleWaves->removeObject(wave, true);
}

// 0x1d51c0
void PlayLayer::showRetryLayer()
{
	PlatformToolbox::showCursor();
	m_showingEndLayer = true;
	RetryLevelLayer* layer = RetryLevelLayer::create();
	addChild(layer, 100);
	layer->showLayer(false);
}

// 0x1d5230
void PlayLayer::showEndLayer()
{
	PlatformToolbox::showCursor();
	m_showingEndLayer = true;
	EndLevelLayer* layer = EndLevelLayer::create();
	addChild(layer, 100);
	layer->showLayer(false);
}

// 0x1d4c30
void PlayLayer::spawnCircle()
{
	CCCircleWave* wave = CCCircleWave::create(10, CCDirector::sharedDirector()->getScreenRight(), 0.5f, true);
	wave->setLineWidth(4);
	wave->setColor(m_player->getGlowColor1());
	wave->setPosition(m_endObject->getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->setCircleMode(CircleMode::Outline);
}

// 0x1d5550
void PlayLayer::onExit()
{
	if (!AppDelegate::get()->getPaused()) {
		CCDirector::sharedDirector()->setSmoothFixCheck(false);
		AppDelegate::get()->setPaused(true);
	}
	CCLayer::onExit();
}

// 0x1d7bf0
ccColor3B PlayLayer::transformColor(ccColor3B color, float vAdd, float sSub, float sMin)
{
	RGBA rgba;
	rgba.r = color.r / 255.0f;
	rgba.g = color.g / 255.0f;
	rgba.b = color.b / 255.0f;
	rgba.a = 1;
	HSV hsv = CCControlUtils::HSVfromRGB(rgba);
	hsv.v = MIN(hsv.v + vAdd, 1.0);
	hsv.s = MAX(hsv.s - sSub, (double)sMin);
	RGBA result = CCControlUtils::RGBfromHSV(hsv);
	return ccc3((GLubyte)(result.r * 255.0), (GLubyte)(result.g * 255.0), (GLubyte)(result.b * 255.0));
}

// 0x1d7d90
ccColor3B PlayLayer::getLightBGColor()
{
	return transformColor(m_background->getColor(), 0.2f, 0.2f, 0.01f);
}

// 0x1d7e10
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

// 0x1ceb30
// 1.93 builds the key with fmt::MemoryWriter (objType << file << zOrder << positionType); same text as "%i%s%i%i"
std::string PlayLayer::getParticleKey(int objType, const char* file, int zOrder, tCCPositionType positionType)
{
	return std::string(CCString::createWithFormat("%i%s%i%i", objType, file, zOrder, positionType)->getCString());
}

// 0x1d7f00
std::string PlayLayer::getParticleKey2(std::string key)
{
	return std::string(CCString::createWithFormat("%s%s", key.c_str(), "2")->getCString());
}

// 0x1d8670
bool PlayLayer::hasUniqueCoin(GameObject* obj)
{
	return GameStatsManager::sharedState()->hasUniqueItem(m_level->getCoinKey(obj->getUniqueID()));
}

// 0x1d86d0
int PlayLayer::sectionForPos(CCPoint pos)
{
	float section = floorf(pos.x / 100);
	return section > 0 ? (int)section : 0;
}

// 0x1d9280
void PlayLayer::addToSection(GameObject* obj)
{
	int section = sectionForPos(obj->getPosition());
	while (m_sections->count() < (unsigned int)(section + 1))
		m_sections->addObject(CCArray::create());
	((CCArray*)m_sections->objectAtIndex(section))->addObject(obj);
	obj->setSectionIdx(section);
}

// 0x1d9350
void PlayLayer::removeObjectFromSection(GameObject* obj)
{
	((CCArray*)m_sections->objectAtIndex(obj->getSectionIdx()))->removeObject(obj, true);
}

// 0x1d93b0
void PlayLayer::reorderObjectSection(GameObject* obj)
{
	if (sectionForPos(obj->getRealPosition()) != obj->getSectionIdx()) {
		removeObjectFromSection(obj);
		addToSection(obj);
	}
}

// 0x1d9440
void PlayLayer::registerActiveObject(GameObject* obj)
{
	if (!m_activeObjects->containsObject(obj))
		m_activeObjects->addObject(obj);
}

// 0x1d94a0
void PlayLayer::unregisterActiveObject(GameObject* obj)
{
	m_activeObjects->removeObject(obj, true);
}

// 0x1d94e0
void PlayLayer::registerStateObject(GameObject* obj)
{
	if (!m_stateObjects->containsObject(obj))
		m_stateObjects->addObject(obj);
}

// 0x1d9540
void PlayLayer::unregisterStateObject(GameObject* obj)
{
	m_stateObjects->removeObject(obj, true);
}

// 0x1d9640
void PlayLayer::updateLevelColors()
{
	ccColor3B gColor = m_gColorRef->getColor();
	m_groundBottom->getGroundSprite()->setColor(gColor);
	m_groundTop->getGroundSprite()->setColor(gColor);

	ccColor3B lineColor = m_lineColorRef->getColor();
	m_groundBottom->getLine()->setColor(lineColor);
	m_groundTop->getLine()->setColor(lineColor);
}

// 0x1d9720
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

// 0x1d9970
void PlayLayer::setActiveEnterEffect(EnterEffect effect)
{
	m_activeEnterEffect = effect;
}

// 0x1d9990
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

// 0x1da2b0
ccColor3B PlayLayer::getBGColor()
{
	return m_background->getColor();
}

// 0x1da2f0
ccColor3B PlayLayer::getGColor()
{
	return m_groundBottom->getGroundSprite()->getColor();
}

// 0x1df8d0
void PlayLayer::visit()
{
	// mid-flip, objects are mirrored for this draw only once the flip is past half way
	bool flipped = false;
	if (m_player && isFlipping()) {
		if (unk_0x1ec == 1) {
			if (m_flipValue >= 0.5f) {
				flipObjects();
				flipped = true;
			}
		}
		else if (0.5f >= m_flipValue) {
			flipObjects();
			flipped = true;
		}
	}
	if (unk_0x200->isVisible())
		visitWithColorFlash();
	else
		CCNode::visit();
	if (flipped)
		flipObjects();
}

// 0x1da4c0
ccColor3B PlayLayer::getLineColor()
{
	return m_groundBottom->getLine()->getColor();
}

// 0x1da500
ccColor3B PlayLayer::getObjColor()
{
	return m_objColorRef->getColor();
}

// 0x1da540
ccColor3B PlayLayer::getCustom01Color()
{
	return m_custom01ColorRef->getColor();
}

// 0x1da580
ccColor3B PlayLayer::getCustom02Color()
{
	return m_custom02ColorRef->getColor();
}

// 0x1da5c0
ccColor3B PlayLayer::getCustom03Color()
{
	return m_custom03ColorRef->getColor();
}

// 0x1da600
ccColor3B PlayLayer::getCustom04Color()
{
	return m_custom04ColorRef->getColor();
}

// 0x1da640
ccColor3B PlayLayer::get3DLineColor()
{
	return m_3DLineColorRef->getColor();
}

// 0x1da680
void PlayLayer::cameraMoveX(float value, float duration, float rate)
{
	stopActionByTag(10);
	m_cameraMovingX = true;
	CCAction* action = CCEaseInOut::create(CCActionTween::create(duration, "cTX", m_cameraPos.x, value), rate);
	action->setTag(10);
	runAction(action);
}

// 0x1da700
void PlayLayer::cameraMoveY(float value, float duration, float rate)
{
	if (m_cameraMovingY && value == unk_0x128)
		return;
	unk_0x128 = value;
	stopActionByTag(11);
	m_cameraMovingY = true;
	CCAction* action = CCEaseInOut::create(CCActionTween::create(duration, "cTY", m_cameraPos.y, value), rate);
	action->setTag(11);
	runAction(action);
}

// 0x1da7c0
void PlayLayer::moveCameraToPos(CCPoint pos)
{
	cameraMoveX(pos.x, 1.2f, 1.8f);
	cameraMoveY(pos.y, 1.2f, 1.8f);
}

// 0x1db470
void PlayLayer::updateProgressbar()
{
	float percent = 0.0001f;
	if (m_player->getPosition().x / m_levelLength * 100 > 0.01f)
		percent = m_player->getPosition().x / m_levelLength * 100 / 100;
	float width = percent * unk_0x22c;
	width = width < unk_0x22c ? width : unk_0x22c;
	m_progressFill->setTextureRect(CCRect(0, 0, width, unk_0x230));
}

// 0x1db570
void PlayLayer::toggleProgressbar()
{
	m_progressBar->setVisible(GameManager::sharedState()->getShowProgressBar());
}

// 0x1db5d0
void PlayLayer::pickupItem(GameObject* obj)
{
	m_pickedUpItems->setObject(obj, std::string(CCString::createWithFormat("%i", obj->getUniqueID())->getCString()));
}

// 0x1db6a0
bool PlayLayer::hasItem(int uniqueID)
{
	return m_pickedUpItems->objectForKey(std::string(CCString::createWithFormat("%i", uniqueID)->getCString())) != nullptr;
}

// 0x1db760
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

// 0x1dbd90
void PlayLayer::clearPickedUpItems()
{
	m_pickedUpItems->removeAllObjects();
}

// 0x1dbdc0
float PlayLayer::timeForXPos(float xPos, bool useStartSpeedObjects)
{
	return LevelTools::timeForXPos(xPos, useStartSpeedObjects ? m_startSpeedObjects : m_speedObjects, m_levelSettings->getStartSpeed());
}

// 0x1dd6e0
void PlayLayer::toggleGlitter(bool visible)
{
	if (!GameManager::sharedState()->getPerformanceMode()) {
		if (visible)
			m_glitter->resumeSystem();
		else
			m_glitter->stopSystem();
	}
}

// 0x1e3820
void PlayLayer::delayedResetLevel()
{
	if (m_resetQueued)
		resetLevel();
}

// 0x1de0e0
void PlayLayer::addCircle(CCCircleWave* wave)
{
	m_circleWaves->addObject(wave);
}

// 0x1de110
void PlayLayer::updateEffectPositions()
{
	for (unsigned int i = 0; i < m_circleWaves->count(); i++)
		((CCCircleWave*)m_circleWaves->objectAtIndex(i))->updatePosition(0);
}

// 0x1de360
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
	if (!isFlipping())
		m_flipValue = target == 1 ? 0.00001f : 0.99999f;
	m_player->levelWillFlip();
	if (m_dualMode)
		m_player2->levelWillFlip();
	CCSequence* seq = CCSequence::create(
		CCEaseInOut::create(CCActionTween::create(0.5f, "fTX", m_flipValue, target), 1.2f),
		CCDelayTime::create(0.1f),
		CCCallFunc::create(this, callfunc_selector(PlayLayer::flipFinished)),
		nullptr);
	seq->setTag(14);
	runAction(seq);
}

// 0x1de310
bool PlayLayer::isFlipping()
{
	return m_flipValue != 0 && m_flipValue != 1;
}

// 0x1dfba0
void PlayLayer::setupReplay(std::string replay)
{
	if (m_playbackMode) {
		CC_SAFE_RELEASE(m_replayActions);
		m_replayActions = splitToCCArray(std::string(replay.c_str())); // inlined in 1.93
		m_replayActions->retain();
	}
}

// 0x1dfe50
void PlayLayer::updateReplay(float time)
{
	while (m_playbackMode && m_replayActions && m_replayActions->count()) {
		if (!(time > ((CCString*)m_replayActions->objectAtIndex(0))->floatValue() + 0.0041666667f))
			return;
		bool push = ((CCString*)m_replayActions->objectAtIndex(1))->boolValue();
		if (push)
			m_player->pushButton(PlayerButton::Jump);
		else
			m_player->releaseButton(PlayerButton::Jump);
		if (m_dualMode) {
			if (push)
				m_player2->pushButton(PlayerButton::Jump);
			else
				m_player2->releaseButton(PlayerButton::Jump);
		}
		m_replayActions->removeObjectAtIndex(0, true);
		m_replayActions->removeObjectAtIndex(0, true);
	}
}

// 0x1dff90
CheckpointObject* PlayLayer::getLastCheckpoint()
{
	if (m_checkpoints->count())
		return (CheckpointObject*)m_checkpoints->lastObject();
	return nullptr;
}

// 0x1dffe0
void PlayLayer::checkSpawnObjects()
{
	while (m_sortedSpawnObjects->count()) {
		GameObject* obj = (GameObject*)m_sortedSpawnObjects->objectAtIndex(0);
		if (!(m_player->getPosition().x > obj->getSpawnXPos()))
			return;
		if (!(m_practiceMode && getLastCheckpoint() && getLastCheckpoint()->getPlayerCheck01()->getPlayerPos().x > obj->getSpawnXPos()))
			obj->triggerObject();
		m_sortedSpawnObjects->removeObjectAtIndex(0, true);
	}
}

// 0x1d4970
void PlayLayer::startRecording()
{
	m_shouldRestartAfterStopped = false;
	EveryplayToolbox::startRecording();
	EveryplayToolbox::setMetadataFromLevel(m_level);
}

// 0x1e0560
void PlayLayer::startRecordingDelayed()
{
	stopActionByTag(18);
	CCSequence* seq = CCSequence::create(CCDelayTime::create(2), CCCallFunc::create(this, callfunc_selector(PlayLayer::startRecording)), nullptr);
	seq->setTag(18);
	runAction(seq);
}

// 0x1e05f0
void PlayLayer::stopRecording()
{
	stopActionByTag(18);
	EveryplayToolbox::stopRecording();
}

// 0x1e0620
void PlayLayer::tryStartRecord()
{
	stopActionByTag(18);
	if (EveryplayToolbox::isRecording() || EveryplayToolbox::isPaused()) {
		m_shouldRestartAfterStopped = true;
		stopRecording();
	}
	else {
		startRecording();
	}
}


// 0x1e0690
void PlayLayer::updateAttempts()
{
	if (m_attempts > 0)
		m_attemptLabel->setVisible(true);
	m_attempts++;
	GameManager::sharedState()->setTotalAttempts(GameManager::sharedState()->getTotalAttempts() + 1);
	m_attemptLabel->setString(CCString::createWithFormat("Attempt %i", m_attempts)->getCString());
	if (m_attempts != 1) {
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x + 50, winSize.height * 0.5f + m_cameraPos.y + 85));
	}
}

// 0x1e07f0
void PlayLayer::incrementJumps()
{
	m_didJump = true;
	GameStatsManager::sharedState()->incrementStat("1");
	m_jumps++;
	m_level->setJumps(m_level->getJumps() + 1);
}

// 0x1e0c30
void PlayLayer::onQuit()
{
	CCDirector::sharedDirector()->setSmoothFixCheck(false);
	GameManager::sharedState()->didExitPlayscene();
	PlatformToolbox::showCursor();
	m_uiLayer->disableMenu();
	stopRecording();
	stopAllActions();
	unscheduleAllSelectors();
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	GameManager::sharedState()->returnToLastScene(GameManager::sharedState()->getPlayLayer()->getLevel());
	GameManager::sharedState()->fadeInMusic("menuLoop.mp3");
}

// 0x1e1180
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

// 0x1e1210
void PlayLayer::storeCheckpoint(CheckpointObject* checkpoint)
{
	m_checkpoints->addObject(checkpoint);
	addToSection(checkpoint->getObject());
}

// 0x1e1580
CheckpointObject* PlayLayer::createCheckpoint()
{
	CheckpointObject* checkpoint = CheckpointObject::create();
	PlayerCheckpoint* playerCheckpoint = PlayerCheckpoint::create();
	checkpoint->setPlayerCheck01(playerCheckpoint);
	m_player->saveToCheckpoint(playerCheckpoint);
	if (m_dualMode) {
		PlayerCheckpoint* player2Checkpoint = PlayerCheckpoint::create();
		checkpoint->setPlayerCheck02(player2Checkpoint);
		m_player2->saveToCheckpoint(player2Checkpoint);
	}
	if (m_player->isFlying() || m_player->getRollMode() || m_dualMode) {
		if (m_dualMode && m_dualModeCamera)
			checkpoint->setPortalObject(m_dualModeCamera);
		else if (m_cameraPortal)
			checkpoint->setPortalObject(m_cameraPortal);
	}
	checkpoint->setTimeStamp((double)m_clkTimer);
	checkpoint->setBgColorAction(checkpoint->getColorAction(m_activeBGColorAction, getBGColor()));
	checkpoint->setGColorAction(checkpoint->getColorAction(m_activeGColorAction, getGColor()));
	checkpoint->setLineColorAction(checkpoint->getColorAction(m_activeLineColorAction, getLineColor()));
	checkpoint->setObjColorAction(checkpoint->getColorAction(m_activeObjColorAction, getObjColor()));
	checkpoint->setDLineColorAction(checkpoint->getColorAction(m_active3DLineColorAction, get3DLineColor()));
	checkpoint->setCustomColor01Action(checkpoint->getColorAction(m_activeColor01Action, getCustom01Color()));
	checkpoint->setCustomColor02Action(checkpoint->getColorAction(m_activeColor02Action, getCustom02Color()));
	checkpoint->setCustomColor03Action(checkpoint->getColorAction(m_activeColor03Action, getCustom03Color()));
	checkpoint->setCustomColor04Action(checkpoint->getColorAction(m_activeColor04Action, getCustom04Color()));
	checkpoint->setActiveEnterEffect(m_activeEnterEffect);

	CCPoint cameraPos = GameManager::sharedState()->getPlayLayer()->getCameraPos();
	if (m_player->isFlying() || m_player->getRollMode())
		cameraPos.y = unk_0x130;
	checkpoint->setCameraPos(cameraPos);
	checkpoint->setIsFlipped(m_isFlipped);
	checkpoint->setDualMode(m_dualMode);

	GameObject* obj = GameObject::create("checkpoint_01_001.png");
	obj->setObjectParent(m_batchNode);
	obj->setObjectKey(44);
	obj->customSetup();
	if (GameManager::sharedState()->getPlayLayer()->isFlipping())
		obj->setStartPos(m_player->getRealPlayerPos());
	else
		obj->setStartPos(m_player->getPosition());
	checkpoint->setObject(obj);
	return checkpoint;
}

// 0x1e1ae0
void PlayLayer::markCheckpoint()
{
	if (!m_player->getIsDead()) {
		CheckpointObject* checkpoint = createCheckpoint();
		storeCheckpoint(checkpoint);
		checkpoint->getObject()->activateObject();
	}
}

// 0x1e1b50
void PlayLayer::updateColor(ccColor3B color, float duration, int colorID)
{
	CCSprite* colorRef;
	switch (colorID) {
	case 0:
		setActiveBGColorAction(ColorAction::create(getBGColor(), color, duration, (double)m_clkTimer, false));
		colorRef = m_background;
		break;
	case 1:
		setActiveGColorAction(ColorAction::create(getGColor(), color, duration, (double)m_clkTimer, false));
		colorRef = m_gColorRef;
		break;
	case 2:
		setActiveLineColorAction(ColorAction::create(getLineColor(), color, duration, (double)m_clkTimer, false));
		colorRef = m_lineColorRef;
		break;
	case 3:
		setActiveObjColorAction(ColorAction::create(getObjColor(), color, duration, (double)m_clkTimer, false));
		colorRef = m_objColorRef;
		break;
	case 4:
		setActiveColor01Action(ColorAction::create(getCustom01Color(), color, duration, (double)m_clkTimer, m_customColor01Blend));
		colorRef = m_custom01ColorRef;
		break;
	case 5:
		setActiveColor02Action(ColorAction::create(getCustom02Color(), color, duration, (double)m_clkTimer, m_customColor02Blend));
		colorRef = m_custom02ColorRef;
		break;
	case 6:
		setActiveColor03Action(ColorAction::create(getCustom03Color(), color, duration, (double)m_clkTimer, m_customColor03Blend));
		colorRef = m_custom03ColorRef;
		break;
	case 7:
		setActiveColor04Action(ColorAction::create(getCustom04Color(), color, duration, (double)m_clkTimer, m_customColor04Blend));
		colorRef = m_custom04ColorRef;
		break;
	case 8:
		setActive3DLineColorAction(ColorAction::create(get3DLineColor(), color, duration, (double)m_clkTimer, m_customColor3DBlend));
		colorRef = m_3DLineColorRef;
		break;
	default:
		return;
	}
	colorRef->stopAllActions();
	if (duration > 0)
		colorRef->runAction(CCTintTo::create(duration, color.r, color.g, color.b));
	else
		colorRef->setColor(color);
}

// 0x1da200 (colorID: 3 = Col01, 4 = Col02, 6 = Col03, 7 = Col04, 8 = 3DL; 5 does nothing)
void PlayLayer::updateCustomColorBlend(int colorID, bool blend)
{
	switch (colorID) {
	case 3:
		if (m_customColor01Blend != blend) {
			m_customColor01Blend = blend;
			m_custom01BlendDirty = true;
		}
		break;
	case 4:
		if (m_customColor02Blend != blend) {
			m_customColor02Blend = blend;
			m_custom02BlendDirty = true;
		}
		break;
	case 6:
		if (m_customColor03Blend != blend) {
			m_customColor03Blend = blend;
			m_custom03BlendDirty = true;
		}
		break;
	case 7:
		if (m_customColor04Blend != blend) {
			m_customColor04Blend = blend;
			m_custom04BlendDirty = true;
		}
		break;
	case 8:
		if (m_customColor3DBlend != blend) {
			m_customColor3DBlend = blend;
			m_3DLineBlendDirty = true;
		}
		break;
	}
}

// 0x1e2100
void PlayLayer::loadLastCheckpoint()
{
	if (m_checkpoints->count() == 0)
		return;
	CheckpointObject* checkpoint = (CheckpointObject*)m_checkpoints->lastObject();
	m_cameraPos = checkpoint->getCameraPos();
	if (checkpoint->getIsFlipped())
		toggleFlipped(true, true);
	if (checkpoint->getPortalObject())
		m_cameraPortal = checkpoint->getPortalObject();
	if (checkpoint->getDualMode()) {
		if (checkpoint->getPortalObject())
			m_dualModeCamera = checkpoint->getPortalObject();
		toggleDualMode(nullptr, true, nullptr, true);
	}
	m_player->loadFromCheckpoint(checkpoint->getPlayerCheck01());
	if (m_dualMode) {
		m_player2->loadFromCheckpoint(checkpoint->getPlayerCheck02());
		if (!m_player->isFlying() && !m_player->getRollMode())
			enterDualMode(m_cameraPortal, true);
	}

	updateColor(checkpoint->getBgColorAction()->getFromColor(), 0, 0);
	updateColor(checkpoint->getGColorAction()->getFromColor(), 0, 1);
	updateColor(checkpoint->getLineColorAction()->getFromColor(), 0, 2);
	updateColor(checkpoint->getObjColorAction()->getFromColor(), 0, 3);
	updateColor(checkpoint->getDLineColorAction()->getFromColor(), 0, 8);
	updateColor(checkpoint->getCustomColor01Action()->getFromColor(), 0, 4);
	updateColor(checkpoint->getCustomColor02Action()->getFromColor(), 0, 5);
	updateColor(checkpoint->getCustomColor03Action()->getFromColor(), 0, 6);
	updateColor(checkpoint->getCustomColor04Action()->getFromColor(), 0, 7);

	updateColor(checkpoint->getBgColorAction()->getToColor(), checkpoint->getBgColorAction()->getDuration(), 0);
	updateColor(checkpoint->getGColorAction()->getToColor(), checkpoint->getGColorAction()->getDuration(), 1);
	updateColor(checkpoint->getLineColorAction()->getToColor(), checkpoint->getLineColorAction()->getDuration(), 2);
	updateColor(checkpoint->getObjColorAction()->getToColor(), checkpoint->getObjColorAction()->getDuration(), 3);
	updateColor(checkpoint->getDLineColorAction()->getToColor(), checkpoint->getDLineColorAction()->getDuration(), 8);
	updateColor(checkpoint->getCustomColor01Action()->getToColor(), checkpoint->getCustomColor01Action()->getDuration(), 4);
	updateColor(checkpoint->getCustomColor02Action()->getToColor(), checkpoint->getCustomColor02Action()->getDuration(), 5);
	updateColor(checkpoint->getCustomColor03Action()->getToColor(), checkpoint->getCustomColor03Action()->getDuration(), 6);
	updateColor(checkpoint->getCustomColor04Action()->getToColor(), checkpoint->getCustomColor04Action()->getDuration(), 7);

	setActiveEnterEffect(checkpoint->getActiveEnterEffect());
	updateCustomColorBlend(3, checkpoint->getCustomColor01Action()->getBlend());
	updateCustomColorBlend(4, checkpoint->getCustomColor02Action()->getBlend());
	updateCustomColorBlend(6, checkpoint->getCustomColor03Action()->getBlend());
	updateCustomColorBlend(7, checkpoint->getCustomColor04Action()->getBlend());
	updateCustomColorBlend(8, checkpoint->getDLineColorAction()->getBlend());

	int mode;
	if (m_player->isFlying())
		mode = 5;
	else
		mode = m_player->getRollMode() ? 17 : 6;
	updateDualGround(m_player, mode, true);
}

// 0x1e3600
void PlayLayer::resumeAndRestart()
{
	if (AppDelegate::get()->getPaused()) {
		AppDelegate::get()->setPaused(false);
		onEnter();
		resetLevel();
	}
}

// 0x1e3670
void PlayLayer::togglePracticeMode(bool practice)
{
	if (m_practiceMode == practice)
		return;
	m_practiceMode = practice;
	m_uiLayer->toggleCheckpointsMenu(practice);
	if (practice) {
		FMODAudioEngine::sharedEngine()->pauseBackgroundMusic();
		GameSoundManager::sharedManager()->playBackgroundMusic(std::string("StayInsideMe.mp3"), true, false);
	}
	else {
		while (m_checkpoints->count())
			removeLastCheckpoint();
		GameSoundManager::sharedManager()->stopBackgroundMusic();
		m_cleanReset = true;
		resetLevel();
	}
	if (m_practiceMode)
		stopRecording();
}

// 0x1e3850
void PlayLayer::fullReset()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_clkTimer = 0;
	m_player->setClkTimer(0);
	m_player2->setClkTimer(m_clkTimer);
	m_replayTime = 0;
	m_attempts = 0;
	m_jumps = 0;
	unk_0x13c = true;
	m_cleanReset = true;
	if (m_practiceMode)
		togglePracticeMode(false);
	else
		resetLevel();
	m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x, winSize.height * 0.5f + m_cameraPos.y + 85));
}

// 0x1e39b0
void PlayLayer::startGame()
{
	CCDirector::sharedDirector()->setSmoothFixCheck(true);
	scheduleUpdate();
	m_cleanReset = true;
	m_player->setVisible(true);
	m_player2->setVisible(true);
	resetLevel();
}

// 0x1e3b30
void PlayLayer::addToSpeedObjects(GameObject* obj)
{
	int speed = 0;
	unsigned int idx = obj->getObjectKey() - 200;
	if (idx <= 3)
		speed = s_speedObjectSpeeds[idx];
	float x = obj->getRealPosition().x;
	m_speedObjects->addObject(SpeedObject::create(speed, x - obj->getObjectRect().size.width * 0.5f));
}

// 0x1d6670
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

// 0x1d77c0
void PlayLayer::lightningFlash(CCPoint pos, ccColor3B color)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float startX = randRange(pos.x - 50, pos.x + 100);
	CCPoint startPos = CCPoint(startX, m_cameraPos.y + winSize.height + 50);
	CCPoint strikePoint = pos - startPos;

	if (!GameManager::sharedState()->getPerformanceMode()) {
		// 0x19c340
		CCLightning* lightning = CCLightning::lightningWithStrikePoint(strikePoint);
		lightning->setPosition(startPos);
		lightning->setColor(color);
		lightning->setLineWidth(5.0f);
		lightning->setBlendMode(true);
		lightning->setAutoRemoveOnFinish(true);
		m_gameLayer->addChild(lightning, 0);
	}

	unk_0x200->setVisible(true);
	unk_0x200->runAction(CCSequence::create(CCDelayTime::create(0.08f), CCBlink::create(0.12f, 1), CCHide::create(), NULL));
}

// 0x1d79a0
void PlayLayer::playFlashEffect(float duration, int blinks, float unk)
{
	unk_0x234 = unk;
	unk_0x200->setVisible(true);

	CCHide* hide = CCHide::create();
	CCSequence* seq;
	if (blinks > 1) {
		seq = CCSequence::create(CCBlink::create(duration, blinks - 1), hide, NULL);
	}
	else {
		seq = CCSequence::create(CCDelayTime::create(duration), hide, NULL);
	}
	seq->setTag(15);
	unk_0x200->runAction(seq);
}

// 0x1eb2d0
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

// 0x1eaf20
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
	if (particles->count() < (unsigned int)unk_0x1f0) {
		particle = CCParticleSystemQuad::create(file);
		particle->setTag(zOrder);
		particle->setPositionType(positionType);
		particle->stopSystem();
		particle->setVisible(false);
		particles->addObject(particle);
	}
	return particle;
}

// 0x1d7f70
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
		unk_0x1fc->addObject(particle);
		particle->setVisible(true);
	}
	return particle;
}

// 0x1d81e0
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
	unk_0x1fc->removeObject(particle, true);
	particle->setVisible(false);
	particle->removeFromParentAndCleanup(false);
}

// 0x1d83f0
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

// 0x1d9a50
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
			obj->setRScaleX(obj->getStartScaleX() * mod);
			obj->setRScaleY(obj->getStartScaleY() * mod);
		}
		obj->setPosition(realPos);
	}
	else if (effect == 3) {
		if (!obj->getUseAudioScale()) {
			float scale = (1.0f - mod) * 0.75f + 1.0f;
			obj->setRScaleX(obj->getStartScaleX() * scale);
			obj->setRScaleY(obj->getStartScaleY() * scale);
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
			obj->setRScaleX(obj->getStartScaleX());
			obj->setRScaleY(obj->getStartScaleY());
		}
	}

	if (mod == 1.0f || mod == 0.0f) {
		obj->setEnterEffect(0);
	}
}

// 0x1da0f0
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

// 0x1da330
void PlayLayer::visitWithColorFlash()
{
	ccColor3B bgColor = getBGColor();
	ccColor3B gColor = getGColor();
	ccColor3B bgFlash = transformColor(bgColor, 0.2f, 0.2f, 0.01f);
	ccColor3B gFlash = transformColor(gColor, 0.2f, 0.2f, 0.0f);

	m_background->setColor(bgFlash);
	m_groundBottom->getGroundSprite()->setColor(gFlash);
	m_groundTop->getGroundSprite()->setColor(gFlash);

	CCNode::visit();

	m_background->setColor(bgColor);
	m_groundBottom->getGroundSprite()->setColor(gColor);
	m_groundTop->getGroundSprite()->setColor(gColor);
}

// 0x1db8d0
void PlayLayer::levelComplete()
{
	m_endTriggered = true;

	if (!m_testMode && m_level->getLevelType() == GJLevelType::LocalLevel) {
		m_level->setCapacity001(m_batchNode->getAtlasCapacity());
		m_level->setCapacity002(m_batchNodeAdd->getAtlasCapacity());
		m_level->setCapacity003(m_batchNodeBottom->getAtlasCapacity());
		m_level->setCapacity004(m_batchNodeAddBottom->getAtlasCapacity());
	}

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

// 0x1d71a0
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
	if (m_levelSettings->getFadeOut())
		FMODAudioEngine::sharedEngine()->fadeBackgroundMusic(false, 2);
}

// 0x1d5b60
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

// 0x1d58b0
void PlayLayer::spawnFirework()
{
	ccColor3B color = GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor2());
	ccColor3B color2 = GameManager::sharedState()->colorForIdx(GameManager::sharedState()->getPlayerColor());
	ccColor4F particleColor = ccc4FFromccc3B(color2);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	// binary draws the y random first (0x19ab9b), then x
	float y = CCRANDOM_0_1() * (winSize.height - 50.0f) + 50.0f;
	float x = CCRANDOM_0_1() * (winSize.width - 50.0f) + 50.0f;
	CCPoint pos = CCPoint(x, y);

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

// 0x1d6ec0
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

// 0x1d7110
void PlayLayer::shakeCamera(float duration)
{
	unk_0x13d = false;
	m_shaking = true;
	m_shakeStrength = 3.0f;
	runAction(CCSequence::create(CCDelayTime::create(duration), CCCallFunc::create(this, callfunc_selector(PlayLayer::stopCameraShake)), nullptr));
}

// 0x1e3d30
void PlayLayer::playGravityEffect(bool flipped)
{
	if (GameManager::sharedState()->getPerformanceMode() || unk_0x23c >= unk_0x238) {
		return;
	}
	unk_0x23c++;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	GravityEffectSprite* sprite = (GravityEffectSprite*)unk_0x244->objectAtIndex(unk_0x240);
	sprite->removeFromParentAndCleanup(true);
	if (unk_0x240 < unk_0x238 - 1)
		unk_0x240++;
	else
		unk_0x240 = 0;

	CCPoint topPos = CCPoint(winSize.width * 0.5f, winSize.height + 95);
	CCPoint bottomPos = CCPoint(winSize.width * 0.5f, -95);

	CCPoint startPos;
	CCPoint endPos;
	ccColor3B color;
	if (flipped) {
		startPos = bottomPos;
		endPos = topPos;
		color = ccc3(255, 255, 0);
	}
	else {
		startPos = topPos;
		endPos = bottomPos;
		sprite->setFlipY(true);
		color = ccc3(0, 255, 255);
	}

	addChild(sprite, 0);
	sprite->setPosition(startPos);
	sprite->updateSpritesColor(color);

	CCMoveTo* move = CCMoveTo::create(0.4f, endPos);
	sprite->runAction(CCSequence::create(move, CCCallFunc::create(sprite, callfunc_selector(CCNode::removeMeAndCleanup)), nullptr));

	runAction(CCSequence::create(CCDelayTime::create(0.4f), CCCallFunc::create(this, callfunc_selector(PlayLayer::gravityEffectFinished)), nullptr));
}

// 0x1dda40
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

// 0x1e09b0
void PlayLayer::resume()
{
	if (!AppDelegate::get()->getPaused()) {
		return;
	}

	CCDirector::sharedDirector()->setSmoothFixCheck(true);
	if (!GameManager::sharedState()->getGameVariable("0024"))
		PlatformToolbox::hideCursor();
	AppDelegate::get()->setPaused(false);
	onEnter();
	FMODAudioEngine::sharedEngine()->resumeAllEffects();

	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode) {
		if (EveryplayToolbox::isPaused())
			EveryplayToolbox::resumeRecording();
		else
			tryStartRecord();
	}

	if (m_practiceMode || m_playerDead) {
		FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
		return;
	}

	if (m_player->getPosition().x > 0.0f) {
		if (!FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
			GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
		}
		float time = timeForXPos(m_player->getPosition().x, m_testMode) + m_levelSettings->getSongOffset();
		FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(time);
		FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
}

// 0x1d3d50
void PlayLayer::animateOutGroundFinished()
{
	unk_0x1cc = false;
	m_groundTop->setVisible(false);
}

// 0x1d8720
void PlayLayer::draw()
{
	CCNode::draw();
	// unk_0x120 is only ever set to false, so this debug hitbox drawing is unreachable in the shipped game.
	if (!unk_0x120)
		return;

	int start = sectionForPos(m_player->getPosition()) - 2;
	int end = sectionForPos(m_player->getPosition() + ccp(CCDirector::sharedDirector()->getScreenRight(), 0)) + 2;

	for (int i = start; i <= end; i++)
	{
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* section = static_cast<CCArray*>(m_sections->objectAtIndex(i));
		for (unsigned int j = 0; j < section->count(); j++)
		{
			GameObject* obj = static_cast<GameObject*>(section->objectAtIndex(j));
			if (obj->getRadius() > 0)
			{
				CCPoint pos = obj->getPosition();
				pos = pos + -m_cameraPos;
				ccDrawColor4B(255, 255, 255, 255);
				ccDrawCircle(pos, obj->getRadius(), 0, 20, false, 1.0f, 1.0f);
				continue;
			}
			if (obj->getType() == 7 || obj->getType() == 8)
				continue;

			ccDrawColor4B(255, 255, 255, 255);
			CCRect rect = obj->getObjectRect();
			CCPoint origin = rect.origin;
			CCPoint dest(rect.origin.x + rect.size.width, rect.origin.y + rect.size.height);
			origin = origin + -m_cameraPos;
			dest = dest + -m_cameraPos;
			ccDrawRect(origin, dest);

			if (obj->getIsOriented())
			{
				ccDrawColor4B(255, 255, 0, 255);
				CCPoint p1 = obj->getOrientedBox()->m_corners[0];
				CCPoint p2 = obj->getOrientedBox()->m_corners[1];
				CCPoint p3 = obj->getOrientedBox()->m_corners[2];
				CCPoint p4 = obj->getOrientedBox()->m_corners[3];
				p1 = p1 + -m_cameraPos;
				p2 = p2 + -m_cameraPos;
				p3 = p3 + -m_cameraPos;
				p4 = p4 + -m_cameraPos;
				// the binary never deletes this array (operator delete[] only on the unwind path)
				CCPoint* verts = new CCPoint[4];
				verts[0] = p1;
				verts[1] = p2;
				verts[2] = p3;
				verts[3] = p4;
				ccDrawPoly(verts, 4, true);
			}
		}
	}

	// player 1 only, in the last colour set above
	m_player->updateOrientedBox();
	CCPoint p1 = m_player->getOrientedBox()->m_corners[0];
	CCPoint p2 = m_player->getOrientedBox()->m_corners[1];
	CCPoint p3 = m_player->getOrientedBox()->m_corners[2];
	CCPoint p4 = m_player->getOrientedBox()->m_corners[3];
	p1 = p1 + -m_cameraPos;
	p2 = p2 + -m_cameraPos;
	p3 = p3 + -m_cameraPos;
	p4 = p4 + -m_cameraPos;
	CCPoint* verts = new CCPoint[4];
	verts[0] = p1;
	verts[1] = p2;
	verts[2] = p3;
	verts[3] = p4;
	ccDrawPoly(verts, 4, true);

	ccDrawColor4B(255, 255, 255, 255);
	CCRect rect = m_player->getObjectRect();
	CCPoint origin = rect.origin;
	CCPoint dest(rect.origin.x + rect.size.width, rect.origin.y + rect.size.height);
	origin = origin + -m_cameraPos;
	dest = dest + -m_cameraPos;
	ccDrawRect(origin, dest);
}

// 0x1d4d50
void PlayLayer::showTwoPlayerGuide()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCLabelBMFont* player1Label = CCLabelBMFont::create("Player 1", "bigFont.fnt");
	player1Label->setScale(0.8f);
	addChild(player1Label, 3);
	player1Label->setPosition(ccp(winSize.width * 0.5f - winSize.width * 0.25f, winSize.height * 0.5f));

	CCLabelBMFont* player2Label = CCLabelBMFont::create("Player 2", "bigFont.fnt");
	player2Label->setScale(0.8f);
	addChild(player2Label, 3);
	player2Label->setPosition(ccp(winSize.width * 0.5f + winSize.width * 0.25f, winSize.height * 0.5f));

	if (GameManager::sharedState()->getGameVariable("0010")) {
		CCPoint pos = player1Label->getPosition();
		player1Label->setPosition(player2Label->getPosition());
		player2Label->setPosition(pos);
	}

	CCSprite* line = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	line->setScale(winSize.height * 1.2f / line->getTextureRect().size.width);
	line->setRotation(90);
	addChild(line, 3);
	line->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	line->setBlendFunc({ GL_SRC_ALPHA, GL_ONE });

	player1Label->setOpacity(0);
	player2Label->setOpacity(0);
	line->setOpacity(0);

	for (int i = 1; i <= 3; i++) {
		CCNode* node;
		if (i == 1)
			node = player1Label;
		else if (i == 2)
			node = player2Label;
		else
			node = line;
		node->runAction(CCSequence::create(
			CCFadeTo::create(0.2f, 255),
			CCDelayTime::create(0.8f),
			CCFadeTo::create(0.2f, 0),
			CCCallFunc::create(node, callfunc_selector(CCNode::removeMeAndCleanup)),
			nullptr));
	}
}

// 0x1d7560
void PlayLayer::playEndAnimationToPos(CCPoint pos)
{
	int count = m_dualMode ? 2 : 1;
	for (int i = 0; i < count; i++) {
		PlayerObject* player = i == 0 ? m_player : m_player2;
		player->lockPlayer();
		player->toggleGhostEffect(GhostType::Enabled);
		CCPoint start = player->getPosition();
		CCPoint end = pos + ccp(50, 0);

		ccBezierConfig bezier;
		bezier.controlPoint_1 = ccp(start.x, start.y);
		bezier.controlPoint_2 = ccp(start.x + 40, end.y + 150);
		bezier.endPosition = ccp(end.x, end.y - 20);
		CCActionInterval* move = CCEaseIn::create(CCBezierTo::create(1, bezier), 1.2f);
		if (i == 0)
			player->runAction(CCSequence::create(move, CCCallFunc::create(this, callfunc_selector(PlayLayer::levelComplete)), nullptr));
		else
			player->runAction(move);
		player->runAction(CCEaseIn::create(CCRotateBy::create(1, 360), 1.5f));
	}
}

// 0x1d7a80
void PlayLayer::flipObjects()
{
	m_player->setScaleX(-m_player->getScaleX());
	m_player->setRotation(-m_player->getRotation());
	m_player2->setScaleX(-m_player2->getScaleX());
	m_player2->setRotation(-m_player2->getRotation());
	for (unsigned int i = 0; i < unk_0x1fc->count(); i++) {
		CCNode* node = (CCNode*)unk_0x1fc->objectAtIndex(i);
		node->setScaleX(-node->getScaleX());
	}
}

// 0x1d8600
void PlayLayer::setStartPosObject(StartPosObject* obj)
{
	if (obj != m_startPosObject) {
		CC_SAFE_RETAIN(obj);
		CC_SAFE_RELEASE(m_startPosObject);
		m_startPosObject = obj;
	}
}

// 0x1d9580
void PlayLayer::colorObject(int id, ccColor3B color)
{
	for (unsigned int s = 0; s < m_sections->count(); s++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (obj->getM_ID() == id) {
				obj->setColor(color);
				obj->setIsTintObject(false);
				return;
			}
		}
	}
}

// 0x1d55c0
void PlayLayer::flipGravity(PlayerObject* player, bool flip, bool instant)
{
	if (player->getGravityFlipped() == flip)
		return;
	player->flipGravity(flip, instant);

	if (m_dualMode && !m_levelSettings->getTwoPlayerMode()
		&& m_player->getFlyMode() == m_player2->getFlyMode()
		&& m_player->getRollMode() == m_player2->getRollMode()
		&& m_player->getBirdMode() == m_player2->getBirdMode()) {
		PlayerObject* other = player->getM_ID() != m_player->getM_ID() ? m_player : m_player2;
		other->flipGravity(!flip, instant);
	}
}

// 0x1dbe30
void PlayLayer::spawnPlayer2()
{
	if (!m_player2->getParent()) {
		m_batchNodePlayer->addChild(m_player2, 9);
		m_player2->addAllParticles();
	}
	m_player2->spawnFromPlayer(m_player);
}

// 0x1dbec0
void PlayLayer::removePlayer2()
{
	m_player2->removeFromParentAndCleanup(true);
	m_player2->setOpacity(0);
	m_player2->releaseButton(PlayerButton::Jump);
	m_player2->removeAllParticles();
	m_player2->deactivateStreak();
}

// 0x1dbf40
void PlayLayer::enterDualMode(GameObject* portal, bool instant)
{
	if (portal) {
		m_player->setPortalP(portal->getPosition());
		m_player->setPortalObject(portal);
		m_cameraPortal = portal;
	}
}

// 0x1dbfe0
float PlayLayer::getMinPortalY()
{
	return m_groundBottom->getGroundSprite()->getPosition().y + m_groundBottom->getPosition().y + m_cameraPos.y - 1;
}

// 0x1dc060
float PlayLayer::getMaxPortalY()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	return m_cameraPos.y + winSize.height - (m_groundBottom->getGroundSprite()->getPosition().y - m_groundTop->getPosition().y) + 1;
}

// 0x1dc100
void PlayLayer::playExitDualEffect(PlayerObject* player)
{
	SimplePlayer* icon = SimplePlayer::create(GameManager::sharedState()->getPlayerFrame());
	if (player->getRollMode())
		icon->updatePlayerFrame(GameManager::sharedState()->getPlayerBall(), IconType::Ball);
	else if (player->getFlyMode())
		icon->updatePlayerFrame(GameManager::sharedState()->getPlayerShip(), IconType::Ship);
	else if (player->getBirdMode())
		icon->updatePlayerFrame(GameManager::sharedState()->getPlayerBird(), IconType::UFO);
	else if (player->getDartMode())
		icon->updatePlayerFrame(1, IconType::Dart);
	icon->setScaleX(player->getScaleX());
	icon->setScaleY(player->getScaleY());

	CCPoint pos = player->getPosition();
	float rotation = player->getRotation();
	int dir = 1;
	if (m_isFlipped) {
		rotation = -rotation;
		icon->setScaleX(-icon->getScaleX());
		pos = pos + ccp(150, 0);
		dir = -1;
	}
	addChild(icon, 100);
	icon->setColor(player->getColor());
	icon->setSecondColor(player->getSecondColor());
	icon->updateColors();
	CCPoint iconPos = pos - m_cameraPos;
	icon->setPosition(iconPos);
	icon->setRotation(rotation);

	CCFadeOut* fade = CCFadeOut::create(0.4f);
	CCMoveTo* move = CCMoveTo::create(0.4f, icon->getPosition() + ccp(dir * -124.632f, 0));
	float scaleY = 0 < icon->getScaleY() ? 0.1f : -0.1f;
	float scaleX = 0 < icon->getScaleX() ? 0.1f : -0.1f;
	CCScaleTo* scale = CCScaleTo::create(0.4f, scaleX, scaleY);
	CCRotateBy* rotate = CCRotateBy::create(0.4f, 180);
	CCSequence* seq = CCSequence::create(scale, CCCallFunc::create(icon, callfunc_selector(CCNode::removeMeAndCleanup)), nullptr);
	icon->runAction(fade);
	icon->runAction(move);
	icon->runAction(seq);
	icon->runAction(rotate);

	ccColor3B color = player->getGlowColor1();
	CCCircleWave* wave = CCCircleWave::create(10, 30, 0.4f, false);
	wave->setColor(color);
	wave->setPosition(iconPos);
	addChild(wave, 0);
	wave->setCircleMode(CircleMode::Outline);
	wave->followObject(icon, false);
}

// 0x1dc6b0
float PlayLayer::getGroundHeightForMode(int mode)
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

// 0x1dc6e0
PlayerObject* PlayLayer::getOtherPlayer(PlayerObject* player)
{
	return player->getM_ID() == m_player->getM_ID() ? m_player2 : m_player;
}

// 0x1dc750
void PlayLayer::exitRollMode(PlayerObject* player)
{
	player->toggleRollMode(false);
}

// 0x1dc780
void PlayLayer::animateInGround(bool instant)
{
	bool wasIn = unk_0x16c;
	if (wasIn && unk_0x1cc && unk_0x19c == unk_0x268)
		return;
	unk_0x16c = true;
	unk_0x268 = unk_0x19c;
	m_groundBottom->setVisible(true);
	m_groundTop->setVisible(true);
	m_groundBottom->deactivateGround();
	m_groundTop->deactivateGround();

	if (instant) {
		if (unk_0x134 > 90) {
			m_groundBottom->setPosition(ccp(0, unk_0x19c));
			unk_0x1cc = true;
		}
		else
			unk_0x1cc = false;
		m_groundTop->setPosition(ccp(0, unk_0x1a0));
		m_groundBottom->showGround();
		m_groundTop->showGround();
		return;
	}

	float duration = 0.4f;
	if (!m_dualMode && !wasIn)
		duration = 0.5f;
	float hiddenY = -m_groundBottom->getGroundSprite()->getPosition().y - 1;
	if (hiddenY > m_groundBottom->getPosition().y)
		m_groundBottom->setPosition(ccp(m_groundBottom->getPosition().x, hiddenY));

	if (unk_0x134 > 90 || wasIn) {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(duration, ccp(0, unk_0x19c)), 2);
		bottomMove->setTag(17);
		unk_0x1cc = true;
		m_groundBottom->runAction(bottomMove);
		m_groundTop->runAction(CCEaseInOut::create(CCMoveTo::create(duration, ccp(0, unk_0x1a0)), 2));
		if (wasIn)
			return;
	}
	else {
		stopActionByTag(17);
		unk_0x1cc = false;
		m_groundTop->runAction(CCEaseInOut::create(CCMoveTo::create(duration, ccp(0, unk_0x1a0)), 2));
	}
	m_groundBottom->fadeInGround(duration);
	m_groundTop->fadeInGround(duration);
}

// 0x1dcbc0
void PlayLayer::animateInDualGround(GameObject* portal, float height, bool instant)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float y = 0;
	if (m_dualMode && m_dualModeCamera)
		y = m_dualModeCamera->getStartPos().y;
	else if (m_dualMode && m_startPosObject)
		y = m_startPosObject->getStartPos().y;
	else if (portal)
		y = portal->getStartPos().y;
	else if (m_startPosObject)
		y = m_startPosObject->getStartPos().y;

	float halfHeight = height * 0.5f;
	float floorY = floorf((y - halfHeight + 10) / 30) * 30;
	floorY = floorY > 90 ? floorY : 90;
	unk_0x134 = floorY;
	unk_0x138 = height + floorY - 20;
	unk_0x12c = floorY + halfHeight - 10;
	float groundY = m_groundBottom->getGroundSprite()->getPosition().y;
	unk_0x19c = winSize.height * 0.5f - halfHeight + 10 - groundY + 1;
	unk_0x1a0 = halfHeight + winSize.height * 0.5f - 10 - (winSize.height - groundY) - 1;
	bool wasIn = unk_0x16c;
	animateInGround(instant);

	unk_0x130 = unk_0x12c - winSize.height * 0.5f;
	float duration = 0.4f;
	if (!m_dualMode && !wasIn)
		duration = 0.5f;
	if (instant) {
		m_cameraMovingY = true;
		m_cameraPos.y = unk_0x130;
	}
	else {
		cameraMoveY(unk_0x130, duration, 1.4f);
	}
}

// 0x1dceb0
void PlayLayer::animateOutGround(bool instant)
{
	unk_0x16c = false;
	float groundY = m_groundBottom->getGroundSprite()->getPosition().y;
	CCPoint bottomPos = ccp(0, -groundY - 1);
	CCPoint topPos = ccp(0, 1 + groundY);
	m_groundBottom->deactivateGround();
	m_groundTop->deactivateGround();
	unk_0x134 = 90;

	if (instant) {
		animateOutGroundFinished();
		m_groundBottom->setPosition(bottomPos);
		m_groundTop->setPosition(topPos);
		unk_0x1cc = false;
		return;
	}

	float duration = m_dualMode ? 0.32f : 0.4f;
	if (bottomPos.equals(m_groundBottom->getPosition())) {
		unk_0x1cc = false;
	}
	else {
		unk_0x1cc = true;
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(duration, bottomPos), 1.5f);
		bottomMove->setTag(17);
		m_groundBottom->runAction(bottomMove);
	}
	CCActionInterval* topMove = CCEaseInOut::create(CCMoveTo::create(duration, topPos), 1.5f);
	CCSequence* seq = CCSequence::create(CCDelayTime::create(duration), CCCallFunc::create(this, callfunc_selector(PlayLayer::animateOutGroundFinished)), nullptr);
	m_groundTop->runAction(topMove);
	m_groundTop->runAction(seq);
	m_groundBottom->fadeOutGround(duration);
	m_groundTop->fadeOutGround(duration);
}

// 0x1dd140
void PlayLayer::updateDualGround(PlayerObject* player, int mode, bool instant)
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
	if (height == 290 && !m_dualMode) {
		stopActionByTag(11);
		m_cameraMovingY = false;
		animateOutGround(instant);
	}
	else {
		animateInDualGround(portal, height, instant);
	}
}

// 0x1dd310
void PlayLayer::playerWillSwitchMode(PlayerObject* player, GameObject* portal)
{
	if (!portal)
		return;
	m_cameraPortal = portal;
	updateDualGround(player, portal->getType(), false);
	if (!m_dualMode && !m_levelSettings->getTwoPlayerMode())
		return;

	PlayerObject* other = getOtherPlayer(player);
	// Win32 port: the binary leaves flip uninitialised for any other portal type (0x1d390a); it starts false here
	bool flip = false;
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

// 0x1dd460
void PlayLayer::toggleDualMode(GameObject* portal, bool dual, PlayerObject* player, bool instant)
{
	if (m_dualMode == dual)
		return;
	m_dualMode = dual;
	m_player->setDualMode(dual);
	m_player2->setDualMode(m_dualMode);

	if (m_dualMode) {
		m_player2->resetObject();
		spawnPlayer2();
		if (m_levelSettings->getTwoPlayerMode())
			m_player2->releaseButton(PlayerButton::Jump);
		if (!instant) {
			m_player->spawnDualCircle();
			m_player2->spawnDualCircle();
		}
		if (portal)
			m_dualModeCamera = portal;
		playerWillSwitchMode(player, portal);
		return;
	}

	if (player) {
		playExitDualEffect(player->getM_ID() == m_player2->getM_ID() ? m_player : m_player2);
		if (player->getM_ID() == m_player2->getM_ID())
			m_player->copyAttributes(m_player2);
	}
	removePlayer2();
	m_player->spawnPortalCircle(ccc3(0, 255, 100), 50);
	m_dualModeCamera = nullptr;
	int mode;
	if (m_player->isFlying())
		mode = 5;
	else
		mode = m_player->getRollMode() ? 17 : 6;
	updateDualGround(m_player, mode, false);
}

// 0x1dd750
void PlayLayer::switchToFlyMode(PlayerObject* player, GameObject* portal, bool instant, int mode)
{
	exitRollMode(player);
	GameObject* camera = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : portal;
	if (camera) {
		player->setPortalP(camera->getPosition());
		player->setPortalObject(camera);
		m_cameraPortal = camera;
	}
	// mode is the portal's object ID: 5 ship, 20 bird, anything else dart
	if (mode == 5)
		player->toggleFlyMode(true);
	else if (mode == 20)
		player->toggleBirdMode(true);
	else
		player->toggleDartMode(true);
	toggleGlitter(true);
}

// 0x1dd870
void PlayLayer::exitAirMode()
{
	toggleGlitter(false);
}

// 0x1dd8e0
void PlayLayer::exitBirdMode(PlayerObject* player)
{
	player->toggleBirdMode(false);
	exitAirMode();
}

// 0x1dd8a0
void PlayLayer::exitDartMode(PlayerObject* player)
{
	player->toggleDartMode(false);
	exitAirMode();
}

// 0x1dd920
void PlayLayer::exitFlyMode(PlayerObject* player)
{
	player->toggleFlyMode(false);
	exitAirMode();
}

// 0x1dd960
void PlayLayer::switchToRollMode(PlayerObject* player, GameObject* portal, bool instant)
{
	exitFlyMode(player);
	exitBirdMode(player);
	GameObject* camera = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : portal;
	if (camera) {
		player->setPortalP(camera->getPosition());
		player->setPortalObject(camera);
		m_cameraPortal = camera;
	}
	player->toggleRollMode(true);
}

// 0x1de170
void PlayLayer::pushButton(int button, bool player1)
{
	if (GameManager::sharedState()->getGameVariable("0010"))
		player1 = !player1;
	if (player1 || !m_levelSettings->getTwoPlayerMode())
		m_player->pushButton((PlayerButton)button);
	if (m_dualMode && (!player1 || !m_levelSettings->getTwoPlayerMode()))
		m_player2->pushButton((PlayerButton)button);
}

// 0x1de240
void PlayLayer::releaseButton(int button, bool player1)
{
	if (GameManager::sharedState()->getGameVariable("0010"))
		player1 = !player1;
	if (player1 || !m_levelSettings->getTwoPlayerMode())
		m_player->releaseButton((PlayerButton)button);
	if (m_dualMode && (!player1 || !m_levelSettings->getTwoPlayerMode()))
		m_player2->releaseButton((PlayerButton)button);
}

// 0x1df9c0
void PlayLayer::recordAction(bool pressed, PlayerObject* player)
{
	if (!m_recordActions)
		return;
	if (player->getM_ID() == 1) {
		if (pressed)
			unk_0x249 = true;
		else
			unk_0x24a = true;
	}
	else {
		if (pressed)
			unk_0x24b = true;
		else
			unk_0x24c = true;
	}
}

// 0x1dfa50
void PlayLayer::saveRecordAction(bool pressed, PlayerObject* player)
{
	if (!m_recordActions)
		return;
	bool player1 = player->getM_ID() == 1;
	if (m_levelSettings->getTwoPlayerMode())
		m_recordString += CCString::createWithFormat("%0.2f;%i;%i;", m_replayTime, (int)pressed, (int)player1)->getCString();
	else
		m_recordString += CCString::createWithFormat("%0.2f;%i;", m_replayTime, (int)pressed)->getCString();
	if (player1) {
		if (pressed)
			unk_0x249 = false;
		else
			unk_0x24a = false;
	}
	else {
		if (pressed)
			unk_0x24b = false;
		else
			unk_0x24c = false;
	}
}

// 0x1e0100
void PlayLayer::updateTimeMod(float timeMod)
{
	m_player->updateTimeMod(timeMod);
	if (m_dualMode)
		m_player2->updateTimeMod(timeMod);
}

// 0x1e0170
void PlayLayer::setupLevelStart(LevelSettingsObject* settings)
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
	m_player->stopRotation(false);
	m_player2->stopRotation(false);
}

// 0x1e04f0
void PlayLayer::toggleGhostEffect(int state)
{
	m_player->toggleGhostEffect((GhostType)state);
	if (m_dualMode)
		m_player2->toggleGhostEffect((GhostType)state);
}

// 0x1e0870
void PlayLayer::pauseGame(bool unk)
{
	if (m_endTriggered || m_showingEndLayer || AppDelegate::get()->getPaused())
		return;
	CCDirector::sharedDirector()->setSmoothFixCheck(false);
	PlatformToolbox::showCursor();
	m_player->releaseButton(PlayerButton::Jump);
	FMODAudioEngine::sharedEngine()->pauseAllEffects();
	if (m_practiceMode)
		FMODAudioEngine::sharedEngine()->pauseBackgroundMusic();
	else
		GameSoundManager::sharedManager()->stopBackgroundMusic();
	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode)
		EveryplayToolbox::pauseRecording();
	PauseLayer* pauseLayer = PauseLayer::create(unk);
	getParent()->addChild(pauseLayer, 10);
	onExit();
}

// 0x1e0cf0
void PlayLayer::removeAllObjects()
{
	unk_0x120 = false;
	m_uiLayer->disableMenu();
	m_player->deactivateObject();
	m_player->deactivateParticle();
	m_player->deactivateStreak();
	m_player->toggleGhostEffect(GhostType::Disabled);
	if (m_dualMode) {
		m_player2->deactivateObject();
		m_player2->deactivateParticle();
		m_player2->deactivateStreak();
		m_player2->toggleGhostEffect(GhostType::Disabled);
	}
	for (unsigned int s = 0; s < m_sections->count(); s++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			// called twice in the binary: the first call on a still-visible object only re-arms it
			obj->deactivateObject();
			obj->deactivateObject();
			obj->cleanup();
		}
	}
	m_batchNode->removeAllChildren();
	m_batchNodeBottom->removeAllChildren();
	m_batchNodeAdd->removeAllChildren();
	m_sections->removeAllObjects();
}
