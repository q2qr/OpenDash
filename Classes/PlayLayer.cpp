#include "PlayLayer.h"
#include "ColorAction.h"
#include "ColorActionSprite.h"
#include "EffectGameObject.h"
#include "GJEffectManager.h"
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
#include "TeleportPortalObject.h"
#include "GroupCommandObject.h"
#include "CCMoveCNode.h"
#include "PulseEffectAction.h"
#include "CCLightFlash.h"
#include "GameToolbox.h"
#include "AnimatedGameObject.h"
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

// 0x22b0e0
PlayLayer::PlayLayer()
{
	unk_0x180 = false;
	unk_0x181 = false;
	unk_0x184 = 0;
	unk_0x188 = false;
	unk_0x194 = 0;
	unk_0x198 = 0;
	unk_0x19c = 0;
	unk_0x1a0 = 0;
	unk_0x1a4 = false;
	unk_0x1a5 = false;
	unk_0x1a8 = 0;
	unk_0x1b0 = 0;
	m_startPosObject = nullptr;
	m_endObject = nullptr;
	m_checkpoints = nullptr;
	// m_speedObjects / m_startSpeedObjects (0x1c0 / 0x1c4) are not initialized by the binary
	unk_0x1c8 = nullptr;
	m_activeEnterEffect = EnterEffect::unk1;
	m_background = nullptr;
	unk_0x1d4 = 0;
	unk_0x1d8 = false;
	m_sections = nullptr;
	m_hazards = nullptr;
	m_activeObjects = nullptr;
	// unk_0x1e8 is not initialized by the binary
	m_spawnObjects = nullptr;
	m_sortedSpawnObjects = nullptr;
	unk_0x1f4 = nullptr;
	m_objects = nullptr;
	// unk_0x1fc / m_groupDict (0x1fc / 0x200) are not initialized by the binary
	m_stateObjects = nullptr;
	m_glitter = nullptr;
	m_pickedUpItems = nullptr;
	m_circleWaves = nullptr;
	m_audioEffectsLayer = nullptr;
	unk_0x218 = 0;
	unk_0x21c = 0;
	m_groundBottom = nullptr;
	m_groundTop = nullptr;
	m_resetTriggered = false;
	unk_0x231 = false;
	m_cameraMovingX = false;
	m_cameraMovingY = false;
	unk_0x234 = false;
	unk_0x238 = 0;
	unk_0x23c = 0;
	unk_0x240 = 0;
	unk_0x244 = 0;
	unk_0x248 = false;
	unk_0x24c = 0;
	m_levelLength = 0;
	unk_0x254 = 0;
	m_attemptLabel = nullptr;
	m_shaking = false;
	m_shakeStrength = 0;
	m_showingHint = false;
	unk_0x26c = 0;
	unk_0x270 = 0;
	unk_0x274 = 0;
	m_particles = nullptr;
	m_claimedParticles = nullptr;
	// unk_0x280 is not initialized by the binary
	unk_0x284 = nullptr;
	m_progressBar = nullptr;
	m_progressFill = nullptr;
	unk_0x290 = 0;
	unk_0x294 = 0;
	unk_0x298 = 0;
	unk_0x29c = 0;
	unk_0x2a0 = 0;
	unk_0x2a4 = 0;
	unk_0x2a8 = nullptr;
	m_recordActions = false;
	unk_0x2ad = false;
	unk_0x2ae = false;
	unk_0x2af = false;
	unk_0x2b0 = false;
	m_replayActions = nullptr;
	m_replayTime = 0.0;
	unk_0x2c4 = 0;
	unk_0x2c8 = 0;
	m_resetFlipObjects = false;
	m_meteringEnabled = false;
	// m_colorManager (0x2ec) is not initialized by the binary
	m_playbackMode = false;
	m_forcePlaybackControl = false;
	m_cameraPortal = nullptr;
	m_dualModeCamera = nullptr;
	m_isFlipped = false;
	m_flipValue = 0;
	// m_dualMode (0x304) is not initialized by the binary
	m_uiLayer = nullptr;
	m_level = nullptr;
	m_testMode = false;
	m_practiceMode = false;
	m_isResetting = false;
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
	m_shouldRestartAfterStopped = false;
	unk_0x354 = 0;
	unk_0x35c = 0;
	unk_0x364 = 0;
	unk_0x36c = false;
	unk_0x370 = 0;
	unk_0x374 = 0;
}

// 0x22b700
PlayLayer::~PlayLayer()
{
	PlatformToolbox::showCursor();
	CC_SAFE_RELEASE(m_bigActionContainer);
	CC_SAFE_RELEASE(m_sections);
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_hazards);
	CC_SAFE_RELEASE(unk_0x1c8);
	CC_SAFE_RELEASE(m_activeObjects);
	CC_SAFE_RELEASE(m_objects);
	CC_SAFE_RELEASE(m_sortedSpawnObjects);
	CC_SAFE_RELEASE(m_spawnObjects);
	CC_SAFE_RELEASE(m_checkpoints);
	CC_SAFE_RELEASE(m_stateObjects);
	CC_SAFE_RELEASE(m_levelSettings);
	CC_SAFE_RELEASE(unk_0x2a8);
	CC_SAFE_RELEASE(m_player2);
	CC_SAFE_RELEASE(m_groupDict);
	CC_SAFE_RELEASE(unk_0x1e8);
	CC_SAFE_RELEASE(unk_0x1fc);
	CC_SAFE_RELEASE(unk_0x1f4);
	CC_SAFE_RELEASE(m_startPosObject);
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
	CC_SAFE_RELEASE(m_colorManager);
	CC_SAFE_RELEASE(unk_0x2d0);
	CC_SAFE_RELEASE(m_circleWaves);
	CC_SAFE_RELEASE(m_speedObjects);
	CC_SAFE_RELEASE(m_startSpeedObjects);
	CC_SAFE_RELEASE(unk_0x280);
	GameManager::sharedState()->setPlayLayer(nullptr);
	GameSoundManager::sharedManager()->disableMetering();
}

// 0x233df0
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

// 0x233e90
CCScene* PlayLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	PlayLayer* layer = PlayLayer::create(level);
	scene->addChild(layer);
	scene->setObjType(CCObjectType::PlayLayer);
	return scene;
}

// 0x2324c0
bool PlayLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	if (!GameManager::sharedState()->getGameVariable("0024"))
		PlatformToolbox::hideCursor();
	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio(-500);
	unk_0x188 = false;
	GameManager::sharedState()->setDidPlayGame(true);
	if (GameManager::sharedState()->getRecordGameplay())
		stopRecording();
	m_testMode = false;

	s_screenRight = CCDirector::sharedDirector()->getScreenRight();
	s_screenLeft = CCDirector::sharedDirector()->getScreenLeft();
	s_screenTop = CCDirector::sharedDirector()->getScreenTop();
	s_screenBottom = CCDirector::sharedDirector()->getScreenBottom();
	s_screenRightHalf = CCDirector::sharedDirector()->getScreenRight() * 0.5f;

	m_recordActions = level->getLevelType() == (GJLevelType)2;
	m_playbackMode = false;
	m_activeEnterEffect = EnterEffect::unk1;
	m_startPos = ccp(0, 105);
	unk_0x254 = 0;
	m_replayTime = 0.0;
	m_clkTimer = 0;
	m_attempts = 0;
	m_jumps = 0;
	m_endTriggered = false;
	m_isResetting = true;
	m_dualMode = false;

	unk_0x29c = 4;
	if (AppDelegate::get()->getIsLowMemoryDevice() || AppDelegate::get()->getEnableFPSTricks())
		unk_0x29c = 2;
	unk_0x274 = 20;
	if (AppDelegate::get()->getIsLowMemoryDevice() || AppDelegate::get()->getEnableFPSTricks())
		unk_0x274 = 10;

	unk_0x2a8 = CCArray::create();
	unk_0x2a8->retain();
	for (int i = 0; i < unk_0x29c; i++)
		unk_0x2a8->addObject(GravityEffectSprite::create());

	GameManager::sharedState()->setEditMode(false);
	GameManager::sharedState()->setPlayLayer(this);
	GameManager::sharedState()->setWasHigh(false);

	m_level = level;
	m_level->retain();

	unk_0x1e8 = CCArray::create();
	unk_0x1e8->retain();
	unk_0x1f4 = CCArray::createWithCapacity(100);
	unk_0x1f4->retain();
	m_groupDict = CCDictionary::create();
	m_groupDict->retain();

	m_colorManager = GJEffectManager::create();
	m_colorManager->retain();
	addChild(m_colorManager);
	m_colorManager->setVisible(false);
	m_colorManager->setSpawnDelegate(this);

	unk_0x2d0 = CCDictionary::create();
	unk_0x2d0->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_particles = CCDictionary::create();
	m_particles->retain();
	m_claimedParticles = CCDictionary::create();
	m_claimedParticles->retain();
	unk_0x280 = CCArray::create();
	unk_0x280->retain();

	unk_0x18c = CCDrawNode::create();
	addChild(unk_0x18c, 10);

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
	m_hazards = CCArray::createWithCapacity(100);
	m_hazards->retain();
	unk_0x1c8 = CCArray::createWithCapacity(100);
	unk_0x1c8->retain();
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
	unk_0x1fc = CCArray::create();
	unk_0x1fc->retain();

	unk_0x284 = CCNode::create();
	addChild(unk_0x284);
	unk_0x284->setVisible(false);

	setupLayers();
	updateLayerCapacity(m_level->getCapacityString()); // TODO(GJGameLevel::getCapacityString): needed here (vtable 0x3d4)

	unk_0x240 = (int)(roundf(CCRANDOM_0_1() * 2) + 1);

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

	std::string levelString = ZipUtils::decompressString(m_level->getLevelString(), false, 11);
	bool loaded = true;
	if (m_level->getLevelType() == (GJLevelType)1) {
		loaded = LevelTools::verifyLevelIntegrity(levelString, m_level->getLevelID());
		if (!loaded) {
			CCLabelBMFont* failed = CCLabelBMFont::create("Load Failed!", "bigFont.fnt");
			addChild(failed, 100);
			failed->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
		}
	}
	createObjectsFromSetup(levelString);
	sortGroups();
	createTextLayers();

	if (!m_levelSettings) {
		m_levelSettings = LevelSettingsObject::create();
		m_levelSettings->setLevel(m_level);
		m_levelSettings->retain();
	}

	ColorAction* p1Color = m_levelSettings->getColorManager()->getColorAction(1005);
	p1Color->setDuration(0);
	p1Color->setFromColor(m_player->getGlowColor1()); // TODO: the binary writes ColorAction+0xf4 directly (m_fromColor is protected)
	p1Color->setBlend(true);
	ColorAction* p2Color = m_levelSettings->getColorManager()->getColorAction(1006);
	p2Color->setDuration(0);
	p2Color->setFromColor(m_player->getGlowColor2()); // TODO: the binary writes ColorAction+0xf4 directly (m_fromColor is protected)
	p2Color->setBlend(true);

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
	unk_0x1d4 = bgRect.size.width * m_background->getScale();
	bgRect.size.width *= 2;
	m_background->setTextureRect(bgRect);

	m_groundBottom = GJGroundLayer::create(m_levelSettings->getGIdx(), m_levelSettings->getGLineIdx());
	addChild(m_groundBottom, 4);
	m_groundTop = GJGroundLayer::create(m_levelSettings->getGIdx(), m_levelSettings->getGLineIdx());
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
	if (songID || m_level->getAudioTrack() > 19) {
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
	m_attemptLabel = CCLabelBMFont::create("Attempt 1", GameManager::sharedState()->getFontFile(GameManager::sharedState()->getLoadedFontIdx()));
	m_gameLayer->addChild(m_attemptLabel, 10);

	float startDelay = 1.0f;
	if (m_levelSettings->getTwoPlayerMode() && !m_testMode && m_level->getLevelType() != (GJLevelType)2) {
		m_attemptLabel->setVisible(false);
		runAction(CCSequence::create(CCDelayTime::create(0.5f), CCCallFunc::create(this, callfunc_selector(PlayLayer::showTwoPlayerGuide)), nullptr));
		startDelay = 2.0f;
	}

	m_cleanReset = true;
	unk_0x231 = true;
	m_isResetting = true;
	updateCamera(0);

	m_progressBar = CCSprite::create("slidergroove2.png");
	addChild(m_progressBar, 10);
	m_progressFill = CCSprite::create("sliderBar2.png");
	unk_0x294 = 8;
	unk_0x290 = m_progressBar->getTextureRect().size.width - 4;
	ccTexParams fillParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_progressFill->getTexture()->setTexParameters(&fillParams);
	m_progressFill->setColor(m_player->getGlowColor1());
	m_progressBar->addChild(m_progressFill, -1);
	m_progressFill->setAnchorPoint(ccp(0, 0));
	m_progressFill->setPosition(ccp(2, 4));
	m_progressBar->setPosition(ccp(winSize.width * 0.5f, winSize.height - 8));

	m_percentLabel = CCLabelBMFont::create("100%", "bigFont.fnt");
	m_percentLabel->setScale(0.5f);
	addChild(m_percentLabel, 15);
	m_percentLabel->setPosition(ccp(winSize.width * 0.5f + 110, winSize.height - 8));
	m_percentLabel->setAnchorPoint(ccp(0, 0.5f));
	updateProgressbar();
	toggleProgressbar();

	if (m_testMode) {
		m_player->setVisible(true);
		m_player2->setVisible(true);
	} else {
		m_player->setVisible(false);
		m_player2->setVisible(false);
	}

	loadDefaultColors();
	updateLevelColors();
	animateOutGround(true);
	setupLevelStart(m_startPosObject ? m_startPosObject->getSettings() : m_levelSettings);

	unk_0x1a4 = true;
	updateVisibility();
	updateCamera(0);
	toggleGlitter(false);
	m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x, winSize.height * 0.5f + m_cameraPos.y + 85));

	m_cleanReset = true;
	resetLevel();
	unk_0x180 = false;
	CCCallFunc* start = loaded ? CCCallFunc::create(this, callfunc_selector(PlayLayer::startGame)) : CCCallFunc::create(this, callfunc_selector(PlayLayer::onQuit));
	runAction(CCSequence::create(CCDelayTime::create(startDelay), start, nullptr));
	scheduleUpdate();
	return true;
}

// 0x22a5c0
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
		m_levelSettings->getColorManager()->updateColors(m_player->getGlowColor1(), m_player->getGlowColor2());
		GameManager::sharedState()->loadFont(m_levelSettings->getFontIdx());

		CCArray* coins = CCArray::create();
		for (unsigned int i = 1; i < objectStrings.size(); i++) {
			GameObject* obj = GameObject::objectFromString(objectStrings[i]);
			if (!obj)
				continue;
			if (obj->getType() == SecretCoin && levelType != (GJLevelType)1)
				continue;
			if (obj->getType() == unkKey1329) {
				if (coins->count() > 2)
					continue;
				coins->addObject(obj);
			}
			addObject(obj);
		}

		if (coins->count()) {
			qsort(coins->data->arr, coins->data->num, sizeof(CCObject*), xCompRealPos);
			for (unsigned int i = 0; i < coins->count() && i != 3;) {
				GameObject* coin = (GameObject*)coins->objectAtIndex(i);
				i++;
				coin->setUniqueID(i);
				coin->setupCoinArt();
			}
		}
	}

	m_levelLength = unk_0x254 + 340;
	if (!(m_levelLength > CCDirector::sharedDirector()->getScreenRight() + 300))
		m_levelLength = CCDirector::sharedDirector()->getScreenRight() + 300;

	m_endObject = EndPortalObject::create();
	m_endObject->setStartPos(ccp(m_levelLength, 225));
	m_endObject->setObjectZ(11);
	addToSection(m_endObject);
	m_objects->addObject(m_endObject);
	m_endObject->updateColors(m_player->getGlowColor1());
	m_endObject->setVisible(false);
	m_spawnObjects->addObject(m_endObject);
	m_endObject->calculateSpawnXPos();
	qsort(m_startSpeedObjects->data->arr, m_startSpeedObjects->data->num, sizeof(CCObject*), xCompSpeed);
}

// 0x21ac90
int xCompSpeed(void const* a, void const* b)
{
	return (int)(*(SpeedObject**)a)->getXPos() - (int)(*(SpeedObject**)b)->getXPos();
}

// 0x227190
void PlayLayer::addObject(GameObject* obj)
{
	if (!obj)
		return;

	if (obj->getType() == Slope) {
		obj->determineSlopeDirection();
	}
	else if (obj->getType() != Decoration && obj->canRotateFree()) {
		if ((int)obj->getRotation() % 90 != 0 && !(obj->getRadius() > 0))
			obj->calculateOrientedBox();
	}
	obj->setVisible(false);
	if (obj->getStartPos().x > unk_0x254)
		unk_0x254 = obj->getStartPos().x;

	if (obj->getType() != unkTrigger || obj->getTouchTriggered())
		addToSection(obj);
	m_objects->addObject(obj);
	addToGroup(obj);

	obj->getActiveColorForMode(obj->getSavedMainColorMode(), true);
	if (obj->hasSecondaryColor())
		obj->getActiveColorForMode(obj->getSavedSecondaryColorMode(), false);

	if (obj->getIsTriggerSaved() && !obj->getTouchTriggered() && !obj->getSpawnedByTrigger()) {
		m_spawnObjects->addObject(obj);
		obj->calculateSpawnXPos();
	}

	if (obj->getObjectKey() == 747) {
		TeleportPortalObject* portal = (TeleportPortalObject*)obj;
		CCPoint pos = obj->getPosition();
		pos.y = obj->getPosition().y + portal->getPortalTargetY();
		pos.x = pos.x + portal->getTeleportXOff(m_batchNode);
		TeleportPortalObject* target = TeleportPortalObject::create("portal_16_front_001.png");
		portal->setTargetPortal(target);
		target->setObjectKey(749);
		target->customSetup();
		target->setStartPos(pos);
		target->setAddToBatch2(true);
		target->setCustomObjectZ(obj->getCustomObjectZ());
		target->setObjectZ(obj->getObjectZ());
		target->setFlipX(!obj->isFlipX());
		target->setStartFlipX(!obj->isFlipX());
		target->setRotation(obj->getRotation());
		target->setStartRotation(obj->getRotation());
		target->copyGroups(obj);
		target->updateCustomScale(obj->getCustomScale());
		addObject(target);
	}

	switch (obj->getObjectKey()) {
	case 10: case 11: case 12: case 13: case 45: case 46: case 47: case 99: case 101: case 111:
	case 286: case 287: case 660: case 745: case 747: case 749: {
		const char* backFrame;
		switch (obj->getObjectKey()) {
		case 11: backFrame = "portal_02_back_001.png"; break;
		case 12: backFrame = "portal_03_back_001.png"; break;
		case 13: backFrame = "portal_04_back_001.png"; break;
		case 45: backFrame = "portal_05_back_001.png"; break;
		case 46: backFrame = "portal_06_back_001.png"; break;
		case 47: backFrame = "portal_07_back_001.png"; break;
		case 99: backFrame = "portal_08_back_001.png"; break;
		case 101: backFrame = "portal_09_back_001.png"; break;
		case 111: backFrame = "portal_10_back_001.png"; break;
		case 286: backFrame = "portal_11_back_001.png"; break;
		case 287: backFrame = "portal_12_back_001.png"; break;
		case 660: backFrame = "portal_13_back_001.png"; break;
		case 745: backFrame = "portal_14_back_001.png"; break;
		case 747: backFrame = "portal_15_back_001.png"; break;
		case 749: backFrame = "portal_16_back_001.png"; break;
		default: backFrame = "portal_01_back_001.png"; break;
		}
		GameObject* back = GameObject::createWithFrame(backFrame);
		back->setObjectKey(38);
		back->customSetup();
		back->setStartPos(obj->getPosition());
		back->setAddToBatch2(true);
		back->setObjectZ(obj->getObjectZOrder() - 100);
		back->setFlipX(obj->isFlipX());
		back->setFlipY(obj->isFlipY());
		back->setRotation(obj->getRotation());
		back->setStartRotation(obj->getRotation());
		back->setStartFlipX(obj->getStartFlipX());
		back->setStartFlipY(obj->getStartFlipY());
		back->updateCustomScale(obj->getCustomScale());
		addToSection(back);
		m_objects->addObject(back);
		back->copyGroups(obj);
		addToGroup(back);
		obj->setAddToBatch2(true);
		obj->setObjectZ(12);
		break;
	}
	case 15: case 16: case 17: {
		// binary calls GameObject::getBallFrame(int) without an object (static in the binary)
		GameObject* ball = GameObject::createWithFrame(obj->getBallFrame(unk_0x240));
		ball->setObjectKey(37);
		ball->customSetup();
		if (obj->getSavedMainColorMode() != 1004)
			ball->setMainColorMode(obj->getSavedMainColorMode());
		obj->setDefaultMainColorMode(0);
		obj->saveActiveColors();
		ball->saveActiveColors();
		CCPoint world = obj->convertToWorldSpace(ccp(0.5f * obj->getTextureRect().size.width, obj->getTextureRect().size.height + 10));
		ball->setStartPos(m_batchNodeAdd->convertToNodeSpace(world));
		ball->setScale(0.1f);
		addToSection(ball);
		m_objects->addObject(ball);
		ball->setVisible(false);
		ball->copyGroups(obj);
		addToGroup(ball);
		break;
	}
	case 31:
		if (obj->getPosition().x > m_startPos.x) {
			m_startPos = obj->getPosition();
			setStartPosObject((StartPosObject*)obj);
			m_testMode = true;
		}
		break;
	case 200: case 201: case 202: case 203:
		if (obj->getEditorSelected()) {
			static const int speeds[] = { 1, 0, 2, 3 }; // table at 0x811690
			int speed = speeds[obj->getObjectKey() - 200];
			m_startSpeedObjects->addObject(SpeedObject::create(speed, obj->getRealPosition().x - obj->getObjectRect().size.width * 0.5f));
		}
		break;
	case 29: case 30: case 105: case 744: case 899: case 900: case 915: {
		EffectGameObject* effect = (EffectGameObject*)obj;
		if (effect->getCopyPlayerColor1())
			effect->setTintColor(m_player->getGlowColor1());
		else if (effect->getCopyPlayerColor2())
			effect->setTintColor(m_player->getGlowColor2());
		break;
	}
	}
}

// 0x22ff80
void PlayLayer::update(float dt)
{
	m_clkTimer += dt;
	if (!unk_0x180) {
		updateVisibility();
		return;
	}
	float step = dt * 60;

	if (m_level->getLevelType() != GJLevelType::MainLevel) {
		double time = getTempMilliTime();
		if (unk_0x36c) {
			if (time - unk_0x354 > unk_0x370)
				onQuit();
		}
		else if (unk_0x354 <= 0) {
			if (time != unk_0x364 && unk_0x364 > 0)
				unk_0x354 = time;
		}
		else {
			double elapsed = time - unk_0x354;
			unk_0x35c += CCDirector::sharedDirector()->getActualDeltaTime();
			if (0 > elapsed || elapsed > 100) {
				unk_0x354 = 0;
				unk_0x35c = 0;
			}
			else if (elapsed >= 5) {
				if (elapsed > unk_0x35c * 1.15)
					unk_0x374++;
				else
					unk_0x374--;
				if (unk_0x374 < 0)
					unk_0x374 = 0;
				else if (unk_0x374 > 1) {
					unk_0x36c = true;
					unk_0x354 = time;
					unk_0x370 = CCRANDOM_0_1() * 5; // binary: lrand48() * 4.65661e-10f * 5 (Android CCRANDOM_0_1)
				}
				if (!unk_0x36c) {
					unk_0x354 = 0;
					unk_0x35c = 0;
				}
			}
		}
		unk_0x364 = time;
	}

	m_colorManager->updateEffects(dt);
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
	float rounded = roundf(4 * step);
	if (rounded > 4)
		steps = (int)rounded;

	m_player->setLastP(m_player->getPosition());
	if (m_dualMode)
		m_player2->setLastP(m_player2->getPosition());

	float stepDelta = step / steps;
	float timeDelta = dt / steps;
	for (int i = 0; i < steps; i++) {
		if (unk_0x24c != 0)
			updateTimeMod(unk_0x24c, true);
		if (!m_resetTriggered) {
			m_replayTime += timeDelta;
			if (unk_0x2ad)
				saveRecordAction(true, m_player);
			else if (unk_0x2ae)
				saveRecordAction(false, m_player);
			if (unk_0x2af)
				saveRecordAction(true, m_player2);
			else if (unk_0x2b0)
				saveRecordAction(false, m_player2);
			updateReplay((float)m_replayTime);
		}

		bool dualMode = m_dualMode;
		float yMove = m_player->getPosition().y - m_player->getLastPosition().y;
		float lastYVel = m_player->getLastYVel();
		if (!m_resetTriggered) {
			if (fabsf(yMove - lastYVel) > stepDelta * 16)
				yMove = 0;
			m_colorManager->setPlayerXVelocity(m_player->getTimeMod() * m_player->getPlayerXVelocity() * stepDelta);
		}
		else
			m_colorManager->setPlayerXVelocity(0);
		if (m_resetTriggered)
			yMove = 0;
		m_colorManager->setPlayerYVelocity(yMove);
		m_colorManager->prepareMoveActions(timeDelta);
		processMoveActionsStep();

		if (!m_resetTriggered) {
			m_player->update(stepDelta);
			checkCollisions(m_player, stepDelta);
			if (dualMode && m_dualMode) {
				m_player2->update(stepDelta);
				checkCollisions(m_player2, stepDelta);
			}
			checkSpawnObjects();
			m_player->updateCheckpointTest();
		}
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
			if (unk_0x270 == -1)
				flip = 1 - flip;
			flipPos = m_player->getPosition() + ccp(flip * 150, 0);
			flipping = true;
			if (m_dualMode)
				flipPos2 = m_player2->getPosition() + ccp(flip * 150, 0);
		}
	}

	updateCamera(step);
	updateVisibility();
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

// 0x220230
void PlayLayer::updateCamera(float dt)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float xOffset = 75 - winSize.width * 0.5f;
	CCPoint camPos = m_cameraPos;
	float targetY = camPos.y;
	CCPoint playerPos = m_player->getPosition();
	float rate;

	if (m_player->isFlying() || m_player->getRollMode() || m_dualMode) {
		targetY = unk_0x194 - winSize.height * 0.5f;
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

	if (unk_0x184 > 0) {
		unk_0x184 -= dt / 60;
		rate = 30;
	}
	rate = rate / dt;
	float newY = camPos.y + (targetY - camPos.y) / rate;
	camPos.y = newY;
	if ((m_cleanReset && m_testMode) || unk_0x181) {
		if (unk_0x181) {
			unk_0x181 = false;
			unk_0x184 = 0;
		}
		newY = targetY;
	}
	newY = newY > 0 ? newY : 0;
	float maxY = 2040 - winSize.height;
	newY = newY < maxY ? newY : maxY;
	camPos.y = newY;
	camPos = ccp(xOffset + m_player->getPosition().x, newY);

	if (unk_0x231 && !m_testMode)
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
		if (unk_0x1a5) {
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
		if (unk_0x270 != -1)
			m_resetFlipObjects = true;
		unk_0x270 = -1;
		m_attemptLabel->setScaleX(-1);
	}
	else if (m_flipValue == 0) {
		if (unk_0x270 != 1)
			m_resetFlipObjects = true;
		unk_0x270 = 1;
		m_attemptLabel->setScaleX(1);
	}

	m_gameLayer->getCamera()->setCenterXYZ(pos.x, pos.y, 0);
	float eyeZ = m_gameLayer->getCamera()->getZEye() * unk_0x270;
	m_gameLayer->getCamera()->setEyeXYZ(pos.x, pos.y, eyeZ);

	float flipMod;
	if (0.5f < m_flipValue)
		flipMod = (m_flipValue - 0.5f) * -2;
	else
		flipMod = 1 - (m_flipValue + m_flipValue);

	float offset;
	if (unk_0x26c == 0)
		offset = 0;
	else
		offset = xOffset - pos.x - unk_0x26c;

	CCPoint bgPos = ccp(m_background->getPosition().x + 0.1f * offset * flipMod, -pos.y * 0.1f);
	float bgWidth = unk_0x1d4;
	if (-bgWidth > bgPos.x) {
		do bgPos.x += bgWidth; while (-bgWidth > bgPos.x);
	}
	if (bgPos.x > 0) {
		do bgPos.x -= bgWidth; while (bgPos.x > 0);
	}
	m_background->setPosition(bgPos);

	CCPoint groundPos = ccp(m_groundBottom->getGroundSprite3()->getPosition().x + offset * flipMod, m_groundBottom->getGroundSprite3()->getPosition().y);
	// the binary wraps bgPos.x a second time here (no effect, bgPos is not used again)
	bgWidth = unk_0x1d4;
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
	m_groundBottom->updateGroundPos(groundPos);
	m_groundTop->updateGroundPos(groundPos);

	unk_0x244 = 1 - pos.y;
	if (!unk_0x1d8 && !unk_0x248) {
		m_groundBottom->setPosition(ccp(0, unk_0x244));
	}
	else if ((unk_0x244 > m_groundBottom->getPosition().y || !unk_0x248) && !(90 < unk_0x19c)) {
		if (unk_0x248) {
			unk_0x248 = false;
			m_groundBottom->stopActionByTag(17);
		}
		m_groundBottom->setPosition(ccp(0, unk_0x244));
	}

	m_glitter->setPosition(ccp(winSize.width * 0.5f + pos.x, winSize.height * 0.5f + pos.y));
	unk_0x26c = xOffset - pos.x;
}

// 0x22e9f0
// the binary reads/writes GameObject::m_shouldHide, m_hasSyncedAnimation, m_fadeInPosOffset directly; they are
// protected here, so their CC_SYNTHESIZE accessors are used
void PlayLayer::updateVisibility()
{
	m_colorManager->setClkTimer(m_clkTimer);
	m_colorManager->processColors();
	m_colorManager->calculateLightBGColor(m_colorManager->activeColorForIndex(1005));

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
	float viewMaxX = viewRect.getMaxX();
	float viewMinX = viewRect.getMinX();
	float viewMaxY = viewRect.getMaxY();
	float viewMinY = viewRect.getMinY();

	ccColor3B bgFlashColor = GameToolbox::transformColor(m_background->getColor(), 0, -0.3f, 0.4f);
	ccColor3B lightBG = m_colorManager->activeColorForIndex(1007);
	ccColor3B bgColor = m_colorManager->activeColorForIndex(1000);
	ccColor3B glowColor = GameToolbox::transformColor(bgColor, 0, -0.2f, 0.2f);
	bool darkBG = 150 > (float)(bgColor.r + bgColor.g + bgColor.b);

	float halfOffset = winSize.width * 0.5f - 75;
	float rightStart = halfOffset + 110;
	float rightRange = CCDirector::sharedDirector()->getScreenRight() - rightStart - 90;
	float leftRange = halfOffset - 30;
	bool playerDead = m_player->getIsDead();

	CCObject* it;
	for (int s = unk_0x238; s <= unk_0x23c; s++) {
		if (s < 0 || s >= (int)m_sections->count())
			continue;
		CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
		CCARRAY_FOREACH(section, it)
			((GameObject*)it)->setShouldHide(true);
	}

	for (int s = startSection; s <= endSection; s++) {
		if (s < 0 || s >= (int)m_sections->count())
			continue;
		bool edgeSection = s <= startSection + 1 || s >= endSection - 1;
		CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
		CCARRAY_FOREACH(section, it) {
			GameObject* obj = (GameObject*)it;
			if (obj->m_groupDisabled) {
				obj->setShouldHide(true);
				continue;
			}
			if (edgeSection || !obj->m_isActive) {
				const CCRect& rect = obj->getObjectTextureRect();
				if ((rect.getMinX() > viewMaxX || viewMinX > rect.getMaxX() || rect.getMinY() > viewMaxY || viewMinY > rect.getMaxY())
					&& !obj->getIgnoreScreenCheck()) {
					obj->setShouldHide(true);
					continue;
				}
			}
			obj->setShouldHide(false);
			unk_0x1f4->addObject(obj);
		}
	}

	if (!unk_0x1a4) {
		for (int s = unk_0x238; s <= unk_0x23c; s++) {
			if (s < 0 || s >= (int)m_sections->count())
				continue;
			CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
			CCARRAY_FOREACH(section, it)
				((GameObject*)it)->deactivateObject(false);
		}
	}

	CCARRAY_FOREACH(unk_0x1e8, it) {
		GameObject* obj = (GameObject*)it;
		if (startSection > obj->getSectionIdx() || endSection < obj->getSectionIdx())
			obj->deactivateObject(true);
	}
	unk_0x1e8->removeAllObjects();

	float rightHalf = m_cameraPos.x + s_screenRightHalf;
	size_t blendChanges = unk_0x2d4.size();
	CCARRAY_FOREACH(unk_0x1f4, it) {
		GameObject* obj = (GameObject*)it;
		obj->updateMainColor();
		obj->updateSecondaryColor();
		if (obj->m_isActive && blendChanges != 0) {
			bool mainChanged = unk_0x2d4[(short)obj->getSavedMainColorMode()];
			bool secondaryChanged = false;
			if (obj->hasSecondaryColor())
				secondaryChanged = unk_0x2d4[(short)obj->getSavedSecondaryColorMode()];
			if (mainChanged || secondaryChanged) {
				obj->addMainSpriteToParent(false);
				obj->addColorSpriteToParent(false);
			}
		}
		obj->activateObject();
		if (obj->getHasSyncedAnimation())
			obj->updateSyncedAnimation(m_clkTimer);

		CCPoint realPos = obj->getRealPosition();
		if (realPos.x > rightHalf)
			realPos.x -= obj->getFadeInPosOffset();
		else
			realPos.x += obj->getFadeInPosOffset();
		float mod = getRelativeMod(realPos, 1 / 70.0f, 1 / 70.0f, 0);

		if (obj->getIsAnimated())
			((AnimatedGameObject*)obj)->updateChildSpriteColor(bgFlashColor);
		if (obj->getObjectKey() == 143)
			obj->setGlowColor(glowColor);
		if (obj->getDontTransform())
			continue;

		if (obj->getUseAudioScale()) {
			if (obj->getCustomAudioScale()) {
				float range = obj->getMaxAudioScale() - obj->getMinAudioScale();
				obj->setRScale(obj->getMinAudioScale() + (audioScale - 0.1f) * range);
			}
			else {
				obj->setRScale(audioScale);
			}
		}

		if (obj->ignoreFade()
			|| (obj->getDontFade() && !(obj->getDontFadeTinted() && obj->getAddedToBlend())
				&& (obj->getEnterEffect() == 0 || obj->getEnterEffect() == 1) && m_activeEnterEffect == EnterEffect::unk1))
			obj->setOpacity(255);
		else
			obj->setOpacity((GLubyte)(int)(mod * 255));

		if (obj->getGlowUseBGColor()) {
			if (obj->getUseSpecialLight())
				obj->setGlowColor(lightBG);
			else
				obj->setGlowColor(glowColor);
		}

		if (obj->getInvisibleMode()) {
			float mod2 = getRelativeMod(realPos, 0.02f, 1 / 70.0f, 0);
			if (playerDead) {
				obj->setGlowColor(glowColor);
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
				if (ratio > 0.8f)
					obj->setGlowColor(GJEffectManager::getMixedColor(glowColor, darkBG ? lightBG : ccWHITE, (1 - (ratio - 0.8f) / 0.2f) * 0.3f + 0.7f));
				else
					obj->setGlowColor(glowColor);
			}
		}

		if (!obj->getDontApplyEffect())
			applyEnterEffect(obj);

		if (flipping) {
			float flip = m_flipValue;
			if (unk_0x270 == -1)
				flip = 1 - flip;
			CCPoint objPos = obj->getPosition();
			obj->setPosition(ccp(((s_screenRight + s_screenLeft) - (objPos.x - m_cameraPos.x) * 2) * flip + objPos.x, objPos.y));

			float rotation = fabsf(obj->getRotation());
			bool sideways = rotation == 90 || rotation == 270;
			if (obj->getUseAudioScale())
				continue;
			if (unk_0x270 == 1) {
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
		else if (m_resetFlipObjects) {
			obj->setFlipX(obj->getStartFlipX());
			obj->setFlipY(obj->getStartFlipY());
			obj->setRotation(obj->getStartRotation());
			obj->setPosition(obj->getPosition());
		}
	}
	unk_0x1f4->removeAllObjects();

	unk_0x238 = startSection;
	unk_0x23c = endSection;
	unk_0x1a4 = false;
	m_resetFlipObjects = false;
	unk_0x2d0->removeAllObjects();
	unk_0x2d4.clear();
}

// 0x2281f0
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
	if (checkTop && player->getPosition().y > scaleOffset + 2190) {
		destroyPlayer(player);
		return;
	}

	// dual mode bounds push the cube/bird back instead of landing it
	bool dualBounds = false;
	if (!player->isFlying() && !player->getRollMode())
		dualBounds = m_dualMode;

	if (player->isFlying() || player->getRollMode() || m_dualMode) {
		float top = unk_0x1a0;
		if (m_dualMode)
			top = getMaxPortalY();
		float bottom = unk_0x19c;
		if (m_dualMode)
			bottom = getMinPortalY();

		float halfHeight = groundHeight * 0.5f;
		float ceiling = top - halfHeight + scaleOffset;
		if (player->getPosition().y > ceiling) {
			if (player->getWasOnSlope() && player->getPosition().y > halfHeight + ceiling) {
				destroyPlayer(player);
				return;
			}
			float diff = top - unk_0x1a0;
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
				float diff = bottom - unk_0x19c;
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

	// the binary keeps a reference to the player's cached rect (getObjectRect() returns CCRect& in 2.011)
	// and caches its edges; it re-reads them at the same points as below
	CCRect playerRect = player->getObjectRect();
	float playerMaxX = playerRect.getMaxX();
	float playerMinX = playerRect.getMinX();
	float playerMaxY = playerRect.getMaxY();
	float playerMinY = playerRect.getMinY();

	// solid blocks (unk_0x1c8) and hazards are collected and collided with after the triggers
	int section = sectionForPos(player->getPosition().x);
	for (int s = section - 1; s <= section + 1; s++) {
		if (s < 0 || (unsigned int)s >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(s);
		CCObject* pObj;
		CCARRAY_FOREACH(objects, pObj) {
			GameObject* obj = (GameObject*)pObj;
			if (obj->getType() == Decoration || obj->m_groupDisabled || obj->m_isSleeping)
				continue;
			if (obj->getType() == Hazard) {
				m_hazards->addObject(obj);
				continue;
			}
			if (obj->getType() == unkKey143 || obj->getType() == None) {
				unk_0x1c8->addObject(obj);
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
				objRect = obj->getObjectRect(); // 0x2292e3: result unused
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
				willSwitchToMode(0, player);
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
			case unkKey67: {
				bool flip = !obj->isFacingDown();
				if (flip == player->getGravityFlipped())
					break;
				playGravityEffect(flip);
				player->setPortalP(obj->getPosition() + ccp(0, -10));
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
			case unkKey45:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleFlipped(true, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unkKey46:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleFlipped(false, false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unkKey47:
				playerWillSwitchMode(player, obj);
				switchToRollMode(player, obj, false);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unkKey99:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->togglePlayerScale(false);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unkKey101:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->togglePlayerScale(true);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unkKey111:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 19);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unkKey660:
				playerWillSwitchMode(player, obj);
				switchToFlyMode(player, obj, false, 26);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unkKey745:
				playerWillSwitchMode(player, obj);
				switchToRobotMode(player, obj, false);
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				break;
			case unkTrigger:
				if (!obj->getTouchTriggered())
					break;
				if ((obj->getObjectKey() == 1006 || obj->getObjectKey() == 901 || obj->getObjectKey() == 1268)
					&& m_colorManager->hasBeenTriggered(obj->getM_ID())) {
					obj->triggerActivated();
					break;
				}
				m_colorManager->storeTriggeredID(obj->getM_ID());
				obj->triggerObject();
				obj->triggerActivated();
				break;
			case SecretCoin:
			case unkKey1329:
				if (m_practiceMode)
					break;
				obj->triggerObject();
				obj->triggerActivated();
				obj->destroyObject();
				if (!hasUniqueCoin(obj))
					pickupItem(obj);
				break;
			case unkKey286:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				m_player2->setDisableEffects(true);
				toggleDualMode(obj, true, player, false);
				m_player2->setDisableEffects(false);
				obj->playShineEffect();
				obj->triggerActivated();
				break;
			case unkKey287:
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				toggleDualMode(obj, false, player, false);
				obj->playShineEffect();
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
				TeleportPortalObject* portal = static_cast<TeleportPortalObject*>(obj);
				player->setPortalP(obj->getPosition());
				player->setPortalObject(obj);
				player->setPosition(ccp(player->getPosition().x, obj->getRealPosition().y + portal->getPortalTargetY()));
				playerRect = player->getObjectRect();
				playerMaxX = playerRect.getMaxX();
				playerMinX = playerRect.getMinX();
				playerMaxY = playerRect.getMaxY();
				playerMinY = playerRect.getMinY();
				obj->playShineEffect();
				obj->activatedByPlayer(player);
				player->spawnPortalCircle(ccc3(0, 255, 255), 50.0f);
				if (portal->getTargetPortal()) {
					player->setPortalP(portal->getTargetPortal()->getPosition());
					player->setPortalObject(portal->getTargetPortal());
					portal->getTargetPortal()->playShineEffect();
					player->spawnPortalCircle(ccc3(255, 200, 0), 50.0f);
					player->resetStreak();
					if (player->getDartMode())
						player->placeStreakPoint();
					lightningFlash(obj->getPosition(), portal->getTargetPortal()->getPosition(), player->getGlowColor1(), 4.0f, 0.2f, 100);
				}
				if (portal->getSmoothEase())
					unk_0x184 = 0.5f;
				CCSize winSize = CCDirector::sharedDirector()->getWinSize();
				float margin = portal->getSmoothEase() ? 300.0f : 120.0f;
				if (player->getPosition().y > m_cameraPos.y + winSize.height + margin
					|| m_cameraPos.y - margin > player->getPosition().y) {
					player->playerTeleported();
					unk_0x181 = true;
				}
				break;
			}
			case unkKey1275:
				obj->triggerObject();
				obj->triggerActivated();
				obj->destroyObject();
				break;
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
	for (int i = (int)unk_0x1c8->count() - 1; i >= 0; i--) {
		GameObject* obj = (GameObject*)unk_0x1c8->objectAtIndex(i);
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
	unk_0x1c8->removeAllObjects();

	playerRect = player->getObjectRect();
	playerMaxX = playerRect.getMaxX();
	playerMinX = playerRect.getMinX();
	playerMaxY = playerRect.getMaxY();
	playerMinY = playerRect.getMinY();
	player->updateOrientedBox();
	for (unsigned int i = 0; i < m_hazards->count(); i++) {
		GameObject* hazard = (GameObject*)m_hazards->objectAtIndex(i);
		if (hazard->getGroupDisabled())
			continue;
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
		if (!m_playbackMode) {
			destroyPlayer(player);
			return;
		}
	}
	m_hazards->removeAllObjects();
	player->postCollision(dt);
}

// 0x224100
void PlayLayer::destroyPlayer(PlayerObject* player)
{
	if (m_playbackMode)
		return;
	if (!player)
		player = m_player;
	if (m_player->getIsLocked() || m_resetTriggered)
		return;

	if (!m_practiceMode && !GameManager::sharedState()->getGameVariable("0014")) {
		shakeCamera(0.15f);
		m_shakeStrength = 1;
	}
	unk_0x1a5 = true;

	if (!m_showingHint && m_level->getLevelID() == 1 && !m_player->getHasJumped() && m_attempts > 1)
		showHint();
	if (!m_showingHint && m_level->getLevelID() == 3 && !m_player->getHasRingJumped() && m_attempts > 1)
		showHint();

	m_resetTriggered = true;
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

// 0x231960
void PlayLayer::resetLevel()
{
	m_colorManager->resetEffects();
	m_isResetting = true;
	m_replayTime = 0.0;
	unk_0x181 = false;
	unk_0x184 = 0;
	unk_0x24c = 0;
	m_resetQueued = false;
	m_showingEndLayer = false;
	m_endTriggered = false;
	m_didAwardStars = false;
	m_didJump = false;
	m_recordString = "";
	unk_0x2a0 = 0;
	m_uiLayer->enableMenu();
	stopCameraShake();
	m_activeEnterEffect = EnterEffect::unk1;
	stopActionByTag(10);
	stopActionByTag(11);
	m_cameraMovingX = false;
	m_cameraMovingY = false;
	unk_0x190 = 0;
	toggleGlitter(false);
	m_resetTriggered = false;
	unk_0x231 = m_cleanReset;
	clearPickedUpItems();
	m_speedObjects->removeAllObjects();
	m_claimedParticles->removeAllObjects();

	for (unsigned int i = 0; i < m_objects->count(); i++) {
		GameObject* obj = (GameObject*)m_objects->objectAtIndex(i);
		CCPoint oldPos = obj->getRealPosition();
		obj->resetObject();
		obj->setEnterEffect(1);
		int oldSection = obj->getSectionIdx();
		reorderObjectSection(obj);
		int newSection = obj->getSectionIdx();
		if (oldSection != newSection && (newSection > unk_0x23c || newSection < unk_0x238)
			&& oldSection >= unk_0x238 && oldSection <= unk_0x23c)
			obj->deactivateObject(true);
		CCPoint newPos = obj->getRealPosition();
		if (oldPos.x != newPos.x || oldPos.y != newPos.y) {
			obj->unk_0x260 = true;
			obj->setObjectRectDirty(true);
			obj->setOrientedRectDirty(true);
		}
	}

	m_isFlipped = false;
	m_resetFlipObjects = false;
	m_flipValue = 0;
	unk_0x26c = 0;
	unk_0x270 = 1;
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

	unk_0x284->stopAllActions();
	unk_0x284->setVisible(false);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_cameraPos.y = m_player->getPosition().y - winSize.height + 90;
	updateCamera(0);

	if (unk_0x1a4) {
		for (int s = unk_0x238; s <= unk_0x23c; s++) {
			if (s < 0 || s >= (int)m_sections->count())
				continue;
			CCArray* section = (CCArray*)m_sections->objectAtIndex(s);
			for (unsigned int i = 0; i < section->count(); i++)
				((GameObject*)section->objectAtIndex(i))->deactivateObject(true);
		}
	}
	updateVisibility();
	toggleDualMode(nullptr, false, nullptr, false);
	loadDefaultColors();
	loadLastCheckpoint();

	if (m_checkpoints->count() == 0)
		setupLevelStart(m_startPosObject ? m_startPosObject->getSettings() : m_levelSettings);

	m_player->setRealPlayerPos(m_player->getPosition());
	if (m_dualMode)
		m_player2->setRealPlayerPos(m_player2->getPosition());
	m_player->setLastPosition(m_player->getPosition());
	if (m_dualMode)
		m_player2->setLastPosition(m_player2->getPosition());

	if (m_checkpoints->count() == 0 && m_startPosObject)
		preloadActions();
	updateLevelColors();
	updateCamera(0);
	updateVisibility();
	updateAttempts();
	GameStatsManager::sharedState()->incrementStat("2");
	m_level->setAttempts(m_level->getAttempts() + 1);
	updateProgressbar();

	if (unk_0x180)
		startMusic();

	if (GameManager::sharedState()->getRecordGameplay() && !m_practiceMode && !m_testMode)
		tryStartRecord();
	m_cleanReset = false;
	m_isResetting = false;
}

// 0x5fb104 (index objectKey - 200)
static const int s_speedObjectSpeeds[4] = { 1, 0, 2, 3 };


// 0x21ad40
void PlayLayer::stopCameraShake()
{
	m_shaking = false;
}

// 0x21ad50
void PlayLayer::gravityEffectFinished()
{
	unk_0x2a0--;
	if (unk_0x2a0 < 0)
		unk_0x2a0 = 0;
}

// 0x21b0a0
void PlayLayer::onEnterTransitionDidFinish()
{
	AppDelegate::get()->setPaused(false);
	CCLayer::onEnterTransitionDidFinish();
}

// 0x21b350
void PlayLayer::flipFinished()
{
	m_player->levelFlipFinished();
	if (m_dualMode)
		m_player2->levelFlipFinished();
}

// 0x21b3b0
void PlayLayer::circleWaveWillBeRemoved(CCCircleWave* wave)
{
	m_circleWaves->removeObject(wave, true);
}

// 0x21b9b0
void PlayLayer::showRetryLayer()
{
	PlatformToolbox::showCursor();
	m_showingEndLayer = true;
	RetryLevelLayer* layer = RetryLevelLayer::create();
	addChild(layer, 100);
	layer->showLayer(false);
}

// 0x21ba20
void PlayLayer::showEndLayer()
{
	PlatformToolbox::showCursor();
	m_showingEndLayer = true;
	EndLevelLayer* layer = EndLevelLayer::create();
	addChild(layer, 100);
	layer->showLayer(false);
}

// 0x21b3f0
void PlayLayer::spawnCircle()
{
	CCCircleWave* wave = CCCircleWave::create(10, CCDirector::sharedDirector()->getScreenRight(), 0.5f, true);
	wave->setLineWidth(4);
	wave->setColor(m_player->getGlowColor1());
	wave->setPosition(m_endObject->getPosition());
	m_gameLayer->addChild(wave, 0);
	wave->setCircleMode(CircleMode::Outline);
}

// 0x21bd40
void PlayLayer::onExit()
{
	if (!AppDelegate::get()->getPaused()) {
		CCDirector::sharedDirector()->setSmoothFixCheck(false);
		AppDelegate::get()->setPaused(true);
	}
	CCLayer::onExit();
}

// 0x233ef0
// 1.93 builds the key with fmt::MemoryWriter (objType << file << zOrder << positionType); same text as "%i%s%i%i"
std::string PlayLayer::getParticleKey(int objType, const char* file, int zOrder, tCCPositionType positionType)
{
	return std::string(CCString::createWithFormat("%i%s%i%i", objType, file, zOrder, positionType)->getCString());
}

// 0x21dd80
std::string PlayLayer::getParticleKey2(std::string key)
{
	return std::string(CCString::createWithFormat("%s%s", key.c_str(), "2")->getCString());
}

// 0x1d8670
// 0x21e520
bool PlayLayer::hasUniqueCoin(GameObject* obj)
{
	if (m_level->getLevelType() == GJLevelType::LocalLevel) {
		if (obj->getType() != unkKey1329)
			return false;
		if (obj->getUniqueID() == 1)
			return m_level->getCoin1Verified() != 0;
		if (obj->getUniqueID() == 2)
			return m_level->getCoin2Verified() != 0;
		if (obj->getUniqueID() == 3)
			return m_level->getCoin3Verified() != 0;
		return false;
	}
	const char* key = m_level->getCoinKey(obj->getUniqueID());
	if (m_level->getLevelType() == GJLevelType::MainLevel)
		return GameStatsManager::sharedState()->hasUniqueItem(key);
	if (GameStatsManager::sharedState()->hasUserCoin(key))
		return true;
	return GameStatsManager::sharedState()->hasPendingUserCoin(key);
}

// 0x21e690
int PlayLayer::sectionForPos(float xPos)
{
	int section = (int)(xPos / 100);
	return section < 0 ? 0 : section;
}

// 0x21e6c0
void PlayLayer::addToSection(GameObject* obj)
{
	int section = sectionForPos(obj->getStartPos().x + obj->m_tempOffsetX);
	while (m_sections->count() < (unsigned int)(section + 1))
		m_sections->addObject(CCArray::create());
	((CCArray*)m_sections->objectAtIndex(section))->addObject(obj);
	obj->setSectionIdx(section);
}

// 0x21e780
void PlayLayer::removeObjectFromSection(GameObject* obj)
{
	((CCArray*)m_sections->objectAtIndex(obj->getSectionIdx()))->fastRemoveObject(obj);
}

// 0x21e7e0
void PlayLayer::reorderObjectSection(GameObject* obj)
{
	if (sectionForPos(obj->getStartPos().x + obj->m_tempOffsetX) != obj->m_sectionIdx) {
		removeObjectFromSection(obj);
		addToSection(obj);
	}
}

// 0x21e8c0
void PlayLayer::registerActiveObject(GameObject* obj)
{
	if (!m_activeObjects->containsObject(obj))
		m_activeObjects->addObject(obj);
}

// 0x21e920
void PlayLayer::unregisterActiveObject(GameObject* obj)
{
	m_activeObjects->removeObject(obj, true);
}

// 0x21eef0
void PlayLayer::registerStateObject(GameObject* obj)
{
	if (!m_stateObjects->containsObject(obj))
		m_stateObjects->addObject(obj);
}

// 0x21ef50
void PlayLayer::unregisterStateObject(GameObject* obj)
{
	m_stateObjects->removeObject(obj, true);
}

// 0x21f340
void PlayLayer::updateLevelColors()
{
	m_background->setColor(m_colorManager->activeColorForIndex(1000));

	ccColor3B gColor = m_colorManager->activeColorForIndex(1001);
	m_groundBottom->updateGround01Color(gColor);
	m_groundTop->updateGround01Color(gColor);
	if (m_groundBottom->getGroundSprite4()) {
		ccColor3B g2Color = m_colorManager->activeColorForIndex(1009);
		m_groundBottom->updateGround02Color(g2Color);
		m_groundTop->updateGround02Color(g2Color);
	}

	ccColor3B lineColor = m_colorManager->activeColorForIndex(1002);
	float lineOpacity = m_colorManager->activeOpacityForIndex(1002);
	m_groundBottom->getLine()->setColor(lineColor);
	m_groundTop->getLine()->setColor(lineColor);
	GLubyte opacity = (GLubyte)(int)(lineOpacity * 255);
	m_groundBottom->getLine()->setOpacity(opacity);
	m_groundTop->getLine()->setOpacity(opacity);
}

// 0x21f560
bool PlayLayer::objectIntersectsCircle(GameObject* obj1, GameObject* obj2)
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

// 0x21f7b0
void PlayLayer::setActiveEnterEffect(EnterEffect effect)
{
	m_activeEnterEffect = effect;
}

// 0x21f7d0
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
	float result = (half - dist) * mod;
	if (0 > result)
		return 0;
	return MIN(1.0f, result);
}

// 0x224aa0
void PlayLayer::visit()
{
	// mid-flip, objects are mirrored for this draw only once the flip is past half way
	bool flipped = false;
	if (m_player && isFlipping()) {
		if (unk_0x270 == 1) {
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
	if (unk_0x284->isVisible())
		visitWithColorFlash();
	else
		CCNode::visit();
	if (flipped)
		flipObjects();
}

// 0x220070
void PlayLayer::cameraMoveX(float value, float duration, float rate)
{
	stopActionByTag(10);
	m_cameraMovingX = true;
	CCAction* action = CCEaseInOut::create(CCActionTween::create(duration, "cTX", m_cameraPos.x, value), rate);
	action->setTag(10);
	runAction(action);
}

// 0x2200f0
void PlayLayer::cameraMoveY(float value, float duration, float rate)
{
	if (m_cameraMovingY && value == unk_0x190)
		return;
	unk_0x190 = value;
	stopActionByTag(11);
	m_cameraMovingY = true;
	CCAction* action = CCEaseInOut::create(CCActionTween::create(duration, "cTY", m_cameraPos.y, value), rate);
	action->setTag(11);
	runAction(action);
}

// 0x2201b0
void PlayLayer::moveCameraToPos(CCPoint pos)
{
	cameraMoveX(pos.x, 1.2f, 1.8f);
	cameraMoveY(pos.y, 1.2f, 1.8f);
}

// 0x220f50
void PlayLayer::updateProgressbar()
{
	float percent = 0.0001f;
	if (m_player->getPosition().x / m_levelLength * 100 > 0.01f)
		percent = m_player->getPosition().x / m_levelLength * 100 / 100;
	float width = percent * unk_0x290;
	width = width < unk_0x290 ? width : unk_0x290;
	m_progressFill->setTextureRect(CCRect(0, 0, width, unk_0x294));
	if (m_percentLabel->isVisible()) {
		int value = (int)(m_player->getPosition().x / m_levelLength * 100);
		value = value > 99 ? 100 : (value < 0 ? 0 : value);
		m_percentLabel->setString(CCString::createWithFormat("%i%%", value)->getCString());
	}
}

// 0x2210e0
void PlayLayer::toggleProgressbar()
{
	bool show = GameManager::sharedState()->getShowProgressBar();
	m_progressBar->setVisible(show);
	m_percentLabel->setVisible(show && GameManager::sharedState()->getGameVariable("0040"));
	updateProgressbar();
}

// 0x2211a0
void PlayLayer::pickupItem(GameObject* obj)
{
	m_pickedUpItems->setObject(obj, std::string(CCString::createWithFormat("%i", obj->getUniqueID())->getCString()));
}

// 0x221270
bool PlayLayer::hasItem(int uniqueID)
{
	return m_pickedUpItems->objectForKey(std::string(CCString::createWithFormat("%i", uniqueID)->getCString())) != nullptr;
}

// 0x221330
void PlayLayer::processItems()
{
	CCArray* keys = m_pickedUpItems->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		CCString* key = (CCString*)keys->objectAtIndex(i);
		GameObject* obj = (GameObject*)m_pickedUpItems->objectForKey(std::string(key->getCString()));
		if (obj->getType() == SecretCoin) {
			const char* coinKey = m_level->getCoinKey(obj->getUniqueID());
			if (!GameStatsManager::sharedState()->hasUniqueItem(coinKey)) {
				GameStatsManager::sharedState()->storeUniqueItem(coinKey);
				GameStatsManager::sharedState()->incrementStat("8");
			}
		}
		else if (obj->getType() == unkKey1329) {
			const char* coinKey = m_level->getCoinKey(obj->getUniqueID());
			if (m_level->getCoinsVerified()) {
				if (!GameStatsManager::sharedState()->hasUserCoin(coinKey)) {
					GameStatsManager::sharedState()->storeUserCoin(coinKey);
					GameStatsManager::sharedState()->incrementStat("12");
				}
			}
			else if (!GameStatsManager::sharedState()->hasPendingUserCoin(coinKey)) {
				GameStatsManager::sharedState()->storePendingUserCoin(coinKey);
			}
		}
	}
}

// 0x221c20
void PlayLayer::clearPickedUpItems()
{
	m_pickedUpItems->removeAllObjects();
}

// 0x221c50
float PlayLayer::timeForXPos2(float xPos, bool useStartSpeedObjects)
{
	return LevelTools::timeForXPos(xPos, useStartSpeedObjects ? m_startSpeedObjects : m_speedObjects, m_levelSettings->getStartSpeed());
}

// 0x221cc0
float PlayLayer::timeForXPos(float xPos)
{
	return timeForXPos2(xPos, true);
}

// 0x223a50
void PlayLayer::toggleGlitter(bool visible)
{
	if (!GameManager::sharedState()->getPerformanceMode()) {
		if (visible)
			m_glitter->resumeSystem();
		else
			m_glitter->stopSystem();
	}
}

// 0x232330
void PlayLayer::delayedResetLevel()
{
	if (m_resetQueued)
		resetLevel();
}

// 0x224600
void PlayLayer::addCircle(CCCircleWave* wave)
{
	m_circleWaves->addObject(wave);
}

// 0x224630
void PlayLayer::updateEffectPositions()
{
	for (unsigned int i = 0; i < m_circleWaves->count(); i++)
		((CCCircleWave*)m_circleWaves->objectAtIndex(i))->updatePosition(0);
}

// 0x224880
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

// 0x224830
bool PlayLayer::isFlipping()
{
	return m_flipValue != 0 && m_flipValue != 1;
}

// 0x224d70
void PlayLayer::setupReplay(std::string replay)
{
	if (m_playbackMode) {
		CC_SAFE_RELEASE(m_replayActions);
		m_replayActions = splitToCCArray(std::string(replay.c_str())); // inlined in 1.93
		m_replayActions->retain();
	}
}

// 0x225020
void PlayLayer::updateReplay(float time)
{
	if (!m_playbackMode)
		return;
	while (m_replayActions && m_replayActions->count()) {
		if (!(time > ((CCString*)m_replayActions->objectAtIndex(0))->floatValue() + 0.0041666667f))
			return;
		bool push = ((CCString*)m_replayActions->objectAtIndex(1))->boolValue();
		if (!m_forcePlaybackControl) {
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
		}
		m_replayActions->removeObjectAtIndex(0, true);
		m_replayActions->removeObjectAtIndex(0, true);
	}
}

// 0x225510
CheckpointObject* PlayLayer::getLastCheckpoint()
{
	if (m_checkpoints->count())
		return (CheckpointObject*)m_checkpoints->lastObject();
	return nullptr;
}

// 0x21ffc0
void PlayLayer::checkSpawnObjects()
{
	while (m_sortedSpawnObjects->count()) {
		GameObject* obj = (GameObject*)m_sortedSpawnObjects->objectAtIndex(0);
		if (!(m_player->getPosition().x > obj->getSpawnXPos()))
			return;
		if (!obj->m_groupDisabled)
			obj->triggerObject();
		m_sortedSpawnObjects->removeObjectAtIndex(0, true);
	}
}

// 0x21b130
void PlayLayer::startRecording()
{
	m_shouldRestartAfterStopped = false;
	EveryplayToolbox::startRecording();
	EveryplayToolbox::setMetadataFromLevel(m_level);
}

// 0x225da0
void PlayLayer::startRecordingDelayed()
{
	stopActionByTag(18);
	CCSequence* seq = CCSequence::create(CCDelayTime::create(2), CCCallFunc::create(this, callfunc_selector(PlayLayer::startRecording)), nullptr);
	seq->setTag(18);
	runAction(seq);
}

// 0x225e30
void PlayLayer::stopRecording()
{
	stopActionByTag(18);
	EveryplayToolbox::stopRecording();
}

// 0x225f20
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


// 0x225f90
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

// 0x2260f0
void PlayLayer::incrementJumps()
{
	m_didJump = true;
	GameStatsManager::sharedState()->incrementStat("1");
	m_jumps++;
	m_level->setJumps(m_level->getJumps() + 1);
}

// 0x225e60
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

// 0x226ce0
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

// 0x226d70
void PlayLayer::storeCheckpoint(CheckpointObject* checkpoint)
{
	m_checkpoints->addObject(checkpoint);
	addToSection(checkpoint->getObject());
}

// 0x2269a0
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
	checkpoint->setColorManagerState(m_colorManager->getCurrentStateString());
	checkpoint->setActiveEnterEffect(m_activeEnterEffect);

	CCPoint cameraPos = GameManager::sharedState()->getPlayLayer()->getCameraPos();
	if (m_player->isFlying() || m_player->getRollMode())
		cameraPos.y = unk_0x198;
	checkpoint->setCameraPos(cameraPos);
	checkpoint->setIsFlipped(m_isFlipped);
	checkpoint->setDualMode(m_dualMode);

	GameObject* obj = GameObject::createWithFrame("checkpoint_01_001.png");
	obj->setObjectKey(44);
	obj->customSetup();
	if (GameManager::sharedState()->getPlayLayer()->isFlipping())
		obj->setStartPos(m_player->getRealPlayerPos());
	else
		obj->setStartPos(m_player->getPosition());
	checkpoint->setObject(obj);
	return checkpoint;
}

// 0x226dd0
void PlayLayer::markCheckpoint()
{
	if (!m_player->getIsDead()) {
		CheckpointObject* checkpoint = createCheckpoint();
		storeCheckpoint(checkpoint);
		checkpoint->getObject()->activateObject();
	}
}

// 0x225170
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

	m_colorManager->loadState(checkpoint->getColorManagerState());
	processLoadedMoveActions();
	CCArray* disabledGroups = m_colorManager->getAllDisabledGroups();
	m_colorManager->resetToggledGroups();
	for (unsigned int i = 0; i < disabledGroups->count(); i++)
		toggleGroup(((CCInteger*)disabledGroups->objectAtIndex(i))->getValue(), false);

	while (m_sortedSpawnObjects->count()
		&& m_player->getPosition().x > ((GameObject*)m_sortedSpawnObjects->objectAtIndex(0))->getSpawnXPos())
		m_sortedSpawnObjects->removeObjectAtIndex(0, true);

	setActiveEnterEffect(checkpoint->getActiveEnterEffect());

	int mode;
	if (m_player->isFlying())
		mode = 5;
	else
		mode = m_player->getRollMode() ? 16 : 6;
	updateDualGround(m_player, mode, true);
}

// 0x232110
void PlayLayer::resumeAndRestart()
{
	if (AppDelegate::get()->getPaused()) {
		AppDelegate::get()->setPaused(false);
		onEnter();
		resetLevel();
	}
}

// 0x232180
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

// 0x232360
void PlayLayer::fullReset()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_clkTimer = 0;
	m_player->setClkTimer(0);
	m_player2->setClkTimer(m_clkTimer);
	m_replayTime = 0;
	m_attempts = 0;
	m_jumps = 0;
	unk_0x1a4 = true;
	m_cleanReset = true;
	if (m_practiceMode)
		togglePracticeMode(false);
	else
		resetLevel();
	m_attemptLabel->setPosition(ccp(winSize.width * 0.5f + m_cameraPos.x, winSize.height * 0.5f + m_cameraPos.y + 85));
}

// 0x225820
void PlayLayer::startGame()
{
	CCDirector::sharedDirector()->setSmoothFixCheck(true);
	unk_0x180 = true;
	m_player->setVisible(true);
	m_player2->setVisible(true);
	startMusic();
}

// 0x2270d0
void PlayLayer::addToSpeedObjects(GameObject* obj)
{
	int speed = 0;
	unsigned int idx = obj->getObjectKey() - 200;
	if (idx <= 3)
		speed = s_speedObjectSpeeds[idx];
	float x = obj->getRealPosition().x;
	m_speedObjects->addObject(SpeedObject::create(speed, x - obj->getObjectRect().size.width * 0.5f));
}

// 0x21ca10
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

// 0x21d8c0
void PlayLayer::lightningFlash(CCPoint pos, ccColor3B color)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float startY = m_cameraPos.y + winSize.height + 50;
	CCPoint startPos = CCPoint(randRange(pos.x - 50, pos.x + 100), startY);
	lightningFlash(startPos, pos, color, 5.0f, 0.5f, 0);
}

// 0x21d9e0
void PlayLayer::playFlashEffect(float duration, int blinks, float unk)
{
	unk_0x298 = unk;
	unk_0x284->setVisible(true);

	CCHide* hide = CCHide::create();
	CCSequence* seq;
	if (blinks > 1) {
		seq = CCSequence::create(CCBlink::create(duration, blinks - 1), hide, NULL);
	}
	else {
		seq = CCSequence::create(CCDelayTime::create(duration), hide, NULL);
	}
	seq->setTag(15);
	unk_0x284->runAction(seq);
}

// 0x234960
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

// 0x2345b0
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
	if (particles->count() < (unsigned int)unk_0x274) {
		particle = CCParticleSystemQuad::create(file);
		particle->setTag(zOrder);
		particle->setPositionType(positionType);
		particle->stopSystem();
		particle->setVisible(false);
		particles->addObject(particle);
	}
	return particle;
}

// 0x21ddf0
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
		unk_0x280->addObject(particle);
		particle->setVisible(true);
	}
	return particle;
}

// 0x21e060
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
	unk_0x280->removeObject(particle, true);
	particle->setVisible(false);
	particle->removeFromParentAndCleanup(false);
}

// 0x21e270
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

// 0x21f890
void PlayLayer::applyEnterEffect(GameObject* obj)
{
	CCPoint realPos = obj->getRealPosition();
	float mod = getRelativeMod(realPos, 0.017f, 0.017f, 0);
	bool done = mod == 1.0f;

	if (obj->getEnterEffect() == 0) {
		if (done) {
			CCPoint pos = obj->getPosition();
			if (realPos.x != pos.x || realPos.y != pos.y)
				obj->setPosition(realPos);
			return;
		}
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
	else if (done) {
		obj->setEnterEffect(0);
	}

	switch (obj->getEnterEffect()) {
	case 2:
		if (!obj->getUseAudioScale()) {
			obj->setRScaleX(obj->getStartScaleX() * mod);
			obj->setRScaleY(obj->getStartScaleY() * mod);
		}
		obj->setPosition(realPos);
		break;
	case 3:
		if (!obj->getUseAudioScale()) {
			float scale = (1.0f - mod) * 0.75f + 1.0f;
			obj->setRScaleX(obj->getStartScaleX() * scale);
			obj->setRScaleY(obj->getStartScaleY() * scale);
		}
		obj->setPosition(realPos);
		break;
	default:
		switch (obj->getEnterEffect()) {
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
		break;
	}

	if (mod == 0.0f)
		obj->setEnterEffect(0);
}

// 0x21dbd0
void PlayLayer::visitWithColorFlash()
{
	ccColor3B bgColor = m_colorManager->activeColorForIndex(1000);
	ccColor3B gColor = m_colorManager->activeColorForIndex(1001);
	ccColor3B bgFlash = GameToolbox::transformColor(bgColor, 0.0f, -0.2f, 0.2f);
	ccColor3B gFlash = gColor;
	if (gColor.r != 0 || gColor.g != 0 || gColor.b != 0)
		gFlash = GameToolbox::transformColor(gColor, 0.0f, -0.2f, 0.2f);

	m_background->setColor(bgFlash);
	m_groundBottom->updateGround01Color(gFlash);
	m_groundTop->updateGround01Color(gFlash);

	CCNode::visit();

	m_background->setColor(bgColor);
	m_groundBottom->updateGround01Color(gColor);
	m_groundTop->updateGround01Color(gColor);
}

// 0x1db8d0
// 0x221550
void PlayLayer::levelComplete()
{
	m_endTriggered = true;

	if (!m_testMode && m_level->getLevelType() == GJLevelType::LocalLevel) {
		m_level->setCapacityString(getCapacityString());
	}

	if (!m_testMode && !m_practiceMode) {
		CCArray* keys = m_pickedUpItems->allKeys();
		for (unsigned int i = 0; i < keys->count(); i++) {
			CCString* key = (CCString*)keys->objectAtIndex(i);
			GameObject* obj = (GameObject*)m_pickedUpItems->objectForKey(std::string(key->getCString()));
			if (obj->getType() != unkKey1329)
				continue;
			switch (obj->getUniqueID()) {
			case 1:
				m_level->setCoin1Verified(1);
				break;
			case 2:
				m_level->setCoin2Verified(1);
				break;
			case 3:
				m_level->setCoin3Verified(1);
				break;
			}
		}
		if (m_level->areCoinsVerified()) {
			m_level->setIsVerified(true);
			if (m_recordActions) {
				m_level->setRecordString(ZipUtils::compressString(m_recordString, false, 11));
			}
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
			GameStatsManager::sharedState()->checkCoinAchievement(m_level);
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

// 0x21d070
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

// 0x21c270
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

// 0x21bfc0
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

// 0x21cd90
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

// 0x21cfe0
void PlayLayer::shakeCamera(float duration)
{
	unk_0x1a5 = false;
	m_shaking = true;
	m_shakeStrength = 3.0f;
	runAction(CCSequence::create(CCDelayTime::create(duration), CCCallFunc::create(this, callfunc_selector(PlayLayer::stopCameraShake)), nullptr));
}

// 0x227f00
void PlayLayer::playGravityEffect(bool flipped)
{
	if (GameManager::sharedState()->getPerformanceMode() || unk_0x2a0 >= unk_0x29c) {
		return;
	}
	unk_0x2a0++;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	GravityEffectSprite* sprite = (GravityEffectSprite*)unk_0x2a8->objectAtIndex(unk_0x2a4);
	sprite->removeFromParentAndCleanup(true);
	if (unk_0x2a4 < unk_0x29c - 1)
		unk_0x2a4++;
	else
		unk_0x2a4 = 0;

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

// 0x223f50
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

// 0x2262d0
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

	if (m_practiceMode || m_resetTriggered) {
		FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
		return;
	}

	if (m_player->getPosition().x > 0.0f) {
		if (!FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
			GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
		}
		float time = timeForXPos2(m_player->getPosition().x, m_testMode) + m_levelSettings->getSongOffset();
		FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(time);
		FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
	}
}

// 0x21ad80
void PlayLayer::animateOutGroundFinished()
{
	unk_0x248 = false;
	m_groundTop->setVisible(false);
}

// 0x21ae20
void PlayLayer::draw()
{
	CCNode::draw();
}

// 0x21b540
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

// 0x21d430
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

// 0x21dac0
void PlayLayer::flipObjects()
{
	m_player->setScaleX(-m_player->getScaleX());
	m_player->setRotation(-m_player->getRotation());
	m_player2->setScaleX(-m_player2->getScaleX());
	m_player2->setRotation(-m_player2->getRotation());
}

// 0x21e4b0
void PlayLayer::setStartPosObject(StartPosObject* obj)
{
	if (obj != m_startPosObject) {
		CC_SAFE_RETAIN(obj);
		CC_SAFE_RELEASE(m_startPosObject);
		m_startPosObject = obj;
	}
}

// 0x21ef90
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

// 0x21bda0
void PlayLayer::flipGravity(PlayerObject* player, bool flip, bool instant)
{
	if (player->getGravityFlipped() == flip)
		return;
	player->flipGravity(flip, instant);

	if (m_dualMode && !m_levelSettings->getTwoPlayerMode()
		&& m_player->getFlyMode() == m_player2->getFlyMode()
		&& m_player->getRollMode() == m_player2->getRollMode()
		&& m_player->getBirdMode() == m_player2->getBirdMode()
		&& m_player->getRobotMode() == m_player2->getRobotMode()) {
		PlayerObject* other = player->getM_ID() != m_player->getM_ID() ? m_player : m_player2;
		other->flipGravity(!flip, instant);
	}
}

// 0x222130
void PlayLayer::spawnPlayer2()
{
	if (!m_player2->getParent()) {
		m_batchNodePlayer->addChild(m_player2, 9);
		m_player2->addAllParticles();
	}
	m_player2->spawnFromPlayer(m_player);
}

// 0x2221c0
void PlayLayer::removePlayer2()
{
	m_player2->removeFromParentAndCleanup(true);
	m_player2->setOpacity(0);
	m_player2->releaseButton(PlayerButton::Jump);
	m_player2->removeAllParticles();
	m_player2->deactivateStreak();
}

// 0x222240
void PlayLayer::enterDualMode(GameObject* portal, bool instant)
{
	if (portal) {
		m_player->setPortalP(portal->getPosition());
		m_player->setPortalObject(portal);
		m_cameraPortal = portal;
	}
}

// 0x2222e0
float PlayLayer::getMinPortalY()
{
	return m_groundBottom->getGroundY() + m_groundBottom->getPosition().y + m_cameraPos.y - 1;
}

// 0x222360
float PlayLayer::getMaxPortalY()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	return m_cameraPos.y + winSize.height - (m_groundBottom->getGroundY() - m_groundTop->getPosition().y) + 1;
}

// 0x2223f0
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
		icon->updatePlayerFrame(GameManager::sharedState()->getPlayerDart(), IconType::Dart); // TODO(GameManager::getPlayerDart): needed here (vtable 0x2b8)
	else if (player->getRobotMode())
		icon->updatePlayerFrame(GameManager::sharedState()->getPlayerRobot(), IconType::Robot);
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

// 0x2229f0
float PlayLayer::getGroundHeightForMode(int mode)
{
	switch (mode) {
	case ShipPortal:
		return 320;
	case unkKey47:
		return 260;
	case unkKey111:
		return 320;
	case unkKey660:
		return 320;
	default:
		return 290;
	}
}

// 0x222a20
PlayerObject* PlayLayer::getOtherPlayer(PlayerObject* player)
{
	return player->getM_ID() == m_player->getM_ID() ? m_player2 : m_player;
}

// 0x222ac0
void PlayLayer::exitRollMode(PlayerObject* player)
{
	player->toggleRollMode(false);
}

// 0x222af0
void PlayLayer::animateInGround(bool instant)
{
	bool wasIn = unk_0x1d8;
	if (wasIn && unk_0x248 && unk_0x218 == unk_0x2c4)
		return;
	unk_0x1d8 = true;
	unk_0x2c4 = unk_0x218;
	m_groundBottom->setVisible(true);
	m_groundTop->setVisible(true);
	m_groundBottom->deactivateGround();
	m_groundTop->deactivateGround();

	if (instant) {
		if (unk_0x19c > 90) {
			m_groundBottom->setPosition(ccp(0, unk_0x218));
			unk_0x248 = true;
		}
		else
			unk_0x248 = false;
		m_groundTop->setPosition(ccp(0, unk_0x21c));
		m_groundBottom->showGround();
		m_groundTop->showGround();
		return;
	}

	float duration = 0.4f;
	if (!m_dualMode && !wasIn)
		duration = 0.5f;
	float hiddenY = -m_groundBottom->getGroundY() - 1;
	if (hiddenY > m_groundBottom->getPosition().y)
		m_groundBottom->setPosition(ccp(m_groundBottom->getPosition().x, hiddenY));

	if (unk_0x19c > 90 || wasIn) {
		CCActionInterval* bottomMove = CCEaseInOut::create(CCMoveTo::create(duration, ccp(0, unk_0x218)), 2);
		bottomMove->setTag(17);
		unk_0x248 = true;
		m_groundBottom->runAction(bottomMove);
		m_groundTop->runAction(CCEaseInOut::create(CCMoveTo::create(duration, ccp(0, unk_0x21c)), 2));
		if (wasIn)
			return;
	}
	else {
		stopActionByTag(17);
		unk_0x248 = false;
		m_groundTop->runAction(CCEaseInOut::create(CCMoveTo::create(duration, ccp(0, unk_0x21c)), 2));
	}
	m_groundBottom->fadeInGround(duration);
	m_groundTop->fadeInGround(duration);
}

// 0x222f20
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
	unk_0x19c = floorY;
	unk_0x1a0 = height + floorY - 20;
	unk_0x194 = floorY + halfHeight - 10;
	float groundY = m_groundBottom->getGroundY();
	unk_0x218 = winSize.height * 0.5f - halfHeight + 10 - groundY + 1;
	unk_0x21c = halfHeight + winSize.height * 0.5f - 10 - (winSize.height - groundY) - 1;
	bool wasIn = unk_0x1d8;
	animateInGround(instant);

	unk_0x198 = unk_0x194 - winSize.height * 0.5f;
	float duration = 0.4f;
	if (!m_dualMode && !wasIn)
		duration = 0.5f;
	if (instant) {
		m_cameraMovingY = true;
		m_cameraPos.y = unk_0x198;
	}
	else {
		cameraMoveY(unk_0x198, duration, 1.4f);
	}
}

// 0x223200
void PlayLayer::animateOutGround(bool instant)
{
	unk_0x1d8 = false;
	float groundY = m_groundBottom->getGroundY();
	CCPoint bottomPos = ccp(0, -groundY - 1);
	CCPoint topPos = ccp(0, 1 + groundY);
	m_groundBottom->deactivateGround();
	m_groundTop->deactivateGround();
	unk_0x19c = 90;

	if (instant) {
		animateOutGroundFinished();
		m_groundBottom->setPosition(bottomPos);
		m_groundTop->setPosition(topPos);
		unk_0x248 = false;
		return;
	}

	float duration = m_dualMode ? 0.32f : 0.4f;
	if (bottomPos.equals(m_groundBottom->getPosition())) {
		unk_0x248 = false;
	}
	else {
		unk_0x248 = true;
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

// 0x223480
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
			otherHeight = getGroundHeightForMode(ShipPortal);
		else if (other->getRollMode())
			otherHeight = getGroundHeightForMode(unkKey47);
		else
			otherHeight = getGroundHeightForMode(CubePortal);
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

// 0x223650
void PlayLayer::playerWillSwitchMode(PlayerObject* player, GameObject* portal)
{
	if (!portal)
		return;
	m_cameraPortal = portal;
	updateDualGround(player, portal->getType(), false);
	if (!m_dualMode && !m_levelSettings->getTwoPlayerMode())
		return;

	PlayerObject* other = getOtherPlayer(player);
	bool flip;
	switch (portal->getType()) {
	case CubePortal:
		if (other->isFlying() || other->getRollMode() || other->getRobotMode())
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
	case unkKey745:
		flip = other->getRobotMode();
		break;
	default:
		return;
	}
	if (flip)
		player->flipGravity(!other->getGravityFlipped(), true);
}

// 0x2237b0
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
		mode = ShipPortal;
	else
		mode = m_player->getRollMode() ? unkKey47 : CubePortal;
	updateDualGround(m_player, mode, false);
	if (m_player->getDartMode())
		m_player->resetStreak();
}

// 0x223ac0
void PlayLayer::switchToFlyMode(PlayerObject* player, GameObject* portal, bool instant, int mode)
{
	exitRollMode(player);
	exitRobotMode(player);
	GameObject* camera = (m_dualMode && m_dualModeCamera) ? m_dualModeCamera : portal;
	if (camera) {
		player->setPortalP(camera->getPosition());
		player->setPortalObject(camera);
		m_cameraPortal = camera;
	}
	// mode: 5 ship, 19 bird, anything else dart
	if (mode == 5)
		player->toggleFlyMode(true);
	else if (mode == 19)
		player->toggleBirdMode(true);
	else
		player->toggleDartMode(true);
	toggleGlitter(true);
}

// 0x223bf0
void PlayLayer::exitAirMode()
{
	toggleGlitter(false);
}

// 0x223c60
void PlayLayer::exitBirdMode(PlayerObject* player)
{
	player->toggleBirdMode(false);
	exitAirMode();
}

// 0x223c20
void PlayLayer::exitDartMode(PlayerObject* player)
{
	player->toggleDartMode(false);
	exitAirMode();
}

// 0x223ca0
void PlayLayer::exitFlyMode(PlayerObject* player)
{
	player->toggleFlyMode(false);
	exitAirMode();
}

// 0x223db0
void PlayLayer::switchToRollMode(PlayerObject* player, GameObject* portal, bool instant)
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

// 0x224690
void PlayLayer::pushButton(int button, bool player1)
{
	if (GameManager::sharedState()->getGameVariable("0010"))
		player1 = !player1;
	if (player1 || !m_levelSettings->getTwoPlayerMode())
		m_player->pushButton((PlayerButton)button);
	if (m_dualMode && (!player1 || !m_levelSettings->getTwoPlayerMode()))
		m_player2->pushButton((PlayerButton)button);
}

// 0x224760
void PlayLayer::releaseButton(int button, bool player1)
{
	if (GameManager::sharedState()->getGameVariable("0010"))
		player1 = !player1;
	if (player1 || !m_levelSettings->getTwoPlayerMode())
		m_player->releaseButton((PlayerButton)button);
	if (m_dualMode && (!player1 || !m_levelSettings->getTwoPlayerMode()))
		m_player2->releaseButton((PlayerButton)button);
}

// 0x224b90
void PlayLayer::recordAction(bool pressed, PlayerObject* player)
{
	if (!m_recordActions)
		return;
	if (player->getM_ID() == 1) {
		if (pressed)
			unk_0x2ad = true;
		else
			unk_0x2ae = true;
	}
	else {
		if (pressed)
			unk_0x2af = true;
		else
			unk_0x2b0 = true;
	}
}

// 0x224c20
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
			unk_0x2ad = false;
		else
			unk_0x2ae = false;
	}
	else {
		if (pressed)
			unk_0x2af = false;
		else
			unk_0x2b0 = false;
	}
}

// 0x2258b0
void PlayLayer::updateTimeMod(float timeMod, bool unk)
{
	if (!unk) {
		unk_0x24c = timeMod;
		return;
	}
	unk_0x24c = 0;
	m_player->updateTimeMod(timeMod);
	if (m_dualMode)
		m_player2->updateTimeMod(timeMod);
}

// 0x225940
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
	m_player->stopRotation(false);
	m_player2->stopRotation(false);
}

// 0x225d30
void PlayLayer::toggleGhostEffect(int state)
{
	m_player->toggleGhostEffect((GhostType)state);
	if (m_dualMode)
		m_player2->toggleGhostEffect((GhostType)state);
}

// 0x226170
void PlayLayer::pauseGame(bool unk)
{
	if (m_endTriggered || m_showingEndLayer || AppDelegate::get()->getPaused())
		return;
	unk_0x354 = 0;
	unk_0x35c = 0;
	unk_0x364 = 0;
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

// 0x226550
void PlayLayer::removeAllObjects()
{
	unk_0x188 = false;
	m_uiLayer->disableMenu();
	m_player->deactivateObject(true);
	m_player->deactivateParticle();
	m_player->deactivateStreak();
	m_player->toggleGhostEffect(GhostType::Disabled);
	if (m_dualMode) {
		m_player2->deactivateObject(true);
		m_player2->deactivateParticle();
		m_player2->deactivateStreak();
		m_player2->toggleGhostEffect(GhostType::Disabled);
	}
	for (unsigned int s = 0; s < m_sections->count(); s++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(s);
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			obj->deactivateObject(true);
			obj->cleanup();
		}
	}
	m_batchNode->removeAllChildren();
	m_batchNodeBottom->removeAllChildren();
	m_batchNodeAdd->removeAllChildren();
	m_sections->removeAllObjects();
}

// 0x21a620
bool PlayLayer::getResetTriggered() const
{
	return m_resetTriggered;
}

// 0x21f050
double PlayLayer::getTempMilliTime()
{
	time_t t;
	time(&t);
	return (double)t;
}

// 0x21acf0
int xCompRealPos(void const* a, void const* b)
{
	return (int)(*(GameObject**)a)->getPosition().x - (int)(*(GameObject**)b)->getPosition().x;
}

// 0x21e480
bool PlayLayer::shouldBlend(int colorID)
{
	return m_colorManager->shouldBlend(colorID);
}

// 0x21e960
CCArray* PlayLayer::getGroup(int groupID)
{
	CCArray* group = (CCArray*)m_groupDict->objectForKey(groupID);
	if (!group) {
		group = CCArray::create();
		m_groupDict->setObject(group, groupID);
	}
	return group;
}

// 0x21eb90
void PlayLayer::addToGroup(GameObject* obj)
{
	if (obj->getGroupCount() <= 0)
		return;
	for (int i = 0; i < obj->getGroupCount(); i++) {
		CCArray* group = getGroup(obj->getGroupID(i));
		if (!group->containsObject(obj))
			group->addObject(obj);
	}
}

// 0x21eb10
void PlayLayer::removeFromGroup(GameObject* obj)
{
	if (obj->getGroupCount() <= 0)
		return;
	for (int i = 0; i < obj->getGroupCount(); i++)
		getGroup(obj->getGroupID(i))->removeObject(obj, true);
}

// 0x21ec20
void PlayLayer::sortGroups()
{
	CCDictionary* groups = CCDictionary::create();
	CCObject* object;
	CCARRAY_FOREACH(m_objects, object) {
		GameObject* obj = (GameObject*)object;
		if (obj->getObjectKey() == 1268)
			groups->setObject(obj, ((EffectGameObject*)obj)->getTargetID());
	}
	CCDictElement* element;
	CCDICT_FOREACH(groups, element) {
		CCArray* group = getGroup(((EffectGameObject*)element->getObject())->getTargetID());
		if (group->count() > 1)
			qsort(group->data->arr, group->data->num, sizeof(CCObject*), xCompRealPos);
	}
}

// 0x21ed50
void PlayLayer::toggleGroup(int groupID, bool enable)
{
	if (GameManager::sharedState()->getPlayLayer()->getColorManager()->isGroupEnabled(groupID) == enable)
		return;
	CCArray* group = getGroup(groupID);
	if (enable) {
		for (unsigned int i = 0; i < group->count(); i++)
			((GameObject*)group->objectAtIndex(i))->groupWasEnabled();
	} else {
		for (unsigned int i = 0; i < group->count(); i++)
			((GameObject*)group->objectAtIndex(i))->groupWasDisabled();
	}
	GameManager::sharedState()->getPlayLayer()->getColorManager()->toggleGroup(groupID, enable);
}

// 0x21ee50
void PlayLayer::spawnGroup(int groupID, float delay)
{
	if (delay > 0) {
		GameManager::sharedState()->getPlayLayer()->getColorManager()->spawnGroup(groupID, delay);
		return;
	}
	spawnGroup(groupID);
}

// 0x21e9f0
void PlayLayer::spawnGroup(int groupID)
{
	CCArray* group = getGroup(groupID);
	for (unsigned int i = 0; i < group->count(); i++) {
		GameObject* obj = (GameObject*)group->objectAtIndex(i);
		if (obj->m_groupDisabled)
			continue;
		if (obj->hasBeenActivated())
			continue;
		if (!obj->getSpawnedByTrigger())
			continue;
		switch (obj->getObjectKey()) {
		case 29:
		case 30:
		case 105:
		case 744:
		case 899:
		case 900:
		case 901:
		case 915:
		case 1006:
		case 1007:
		case 1049:
		case 1268:
			obj->triggerActivated();
			obj->triggerObject();
			break;
		}
	}
}

// 0x222a90
void PlayLayer::exitRobotMode(PlayerObject* player)
{
	player->toggleRobotMode(false);
}

// 0x223ce0
// mode values are the portal object types (GameObjectType); 5 ship, 16 ball, 19 bird, 26 dart, 27 robot
void PlayLayer::willSwitchToMode(int mode, PlayerObject* player)
{
	if (mode == 5) {
		exitRollMode(player);
		exitBirdMode(player);
		exitDartMode(player);
		exitRobotMode(player);
		return;
	}
	exitFlyMode(player);
	if (mode == 16) {
		exitBirdMode(player);
		exitDartMode(player);
		exitRobotMode(player);
		return;
	}
	exitRollMode(player);
	if (mode == 19) {
		exitDartMode(player);
		exitRobotMode(player);
		return;
	}
	exitBirdMode(player);
	if (mode == 26) {
		exitRobotMode(player);
		return;
	}
	exitDartMode(player);
	if (mode == 27)
		return;
	exitRobotMode(player);
}

// 0x225560
void PlayLayer::startMusic()
{
	if (!m_practiceMode) {
		if (m_player->getPosition().x > 0) {
			if (!FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying())
				GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
			float time = timeForXPos2(m_player->getPosition().x, true) + m_levelSettings->getSongOffset();
			FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(time);
			FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
			return;
		}
		bool fadeIn = m_levelSettings->getFadeIn();
		if (fadeIn)
			FMODAudioEngine::sharedEngine()->pauseBackgroundMusic();
		if (!FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
			GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, fadeIn);
			m_levelSettings->offsetMusic();
			if (!fadeIn)
				return;
			FMODAudioEngine::sharedEngine()->fadeBackgroundMusic(true, 2);
			FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
			return;
		}
		FMODAudioEngine::sharedEngine()->rewindBackgroundMusic();
		m_levelSettings->offsetMusic();
		if (fadeIn)
			FMODAudioEngine::sharedEngine()->fadeBackgroundMusic(true, 2);
	}
	FMODAudioEngine::sharedEngine()->resumeBackgroundMusic();
}

// 0x231070
ColorAction* PlayLayer::updateColor(ccColor3B color, float duration, int colorID, bool blending, float opacity, ccHSVValue hsv, int copyColorID, bool copyOpacity)
{
	ColorActionSprite* sprite = m_colorManager->getColorSprite(colorID);
	ColorAction* action = m_colorManager->getColorAction(colorID);
	bool oldBlending = action->getBlend();
	action->setFromColor(sprite->getColor());
	action->setToColor(color);
	action->setDuration(duration);
	action->setBlend(blending);
	action->setFromOpacity(sprite->getOpacity() / 255.0f);
	action->setToOpacity(opacity);
	action->setHSVValue(hsv);
	action->setInheritColorIndex(copyColorID);
	action->setCopyOpacity(copyOpacity);
	action->resetAction();
	action->step(0);

	if (oldBlending != blending) {
		unk_0x2d0->setObject(CCNode::create(), colorID);
		unk_0x2d4[(short)colorID] = true;
	}
	if (colorID == 1002) {
		m_groundBottom->updateLineBlend(blending);
		m_groundTop->updateLineBlend(blending);
	}
	if (duration <= 0) {
		ColorActionSprite* target = m_colorManager->getColorSprite(action->getIndex());
		if (!action->getInheritColorIndex()) {
			target->setColor(color);
			target->setOpacity((GLubyte)(int)(255 * opacity));
		}
	}
	return action;
}

// 0x231600
void PlayLayer::loadDefaultColors()
{
	CCDictionary* blending = CCDictionary::create();
	CCArray* actions = m_colorManager->getAllColorActions();
	for (unsigned int i = 0; i < actions->count(); i++) {
		ColorAction* action = (ColorAction*)actions->objectAtIndex(i);
		if (action->getBlend())
			blending->setObject(CCNode::create(), action->getIndex());
	}

	m_colorManager->reset();
	CCArray* defaults = m_levelSettings->getColorManager()->getAllColorActions();
	for (unsigned int i = 0; i < defaults->count(); i++) {
		ColorAction* action = (ColorAction*)defaults->objectAtIndex(i);
		updateColor(action->getFromColor(), 0, action->getIndex(), action->getBlend(), action->getFromOpacity(),
			action->getHSVValue(), action->getInheritColorIndex(), action->getCopyOpacity());
	}

	actions = m_colorManager->getAllColorActions();
	for (unsigned int i = 0; i < actions->count(); i++) {
		ColorAction* action = (ColorAction*)actions->objectAtIndex(i);
		if (action->getBlend() != (blending->objectForKey(action->getIndex()) != nullptr)) {
			unk_0x2d0->setObject(CCNode::create(), action->getIndex());
			unk_0x2d4[(short)action->getIndex()] = true;
		}
	}

	m_colorManager->updateEffects(0);
	m_colorManager->calculateBaseActiveColors();
	m_colorManager->processInheritedColors();
}

// 0x223e80
void PlayLayer::switchToRobotMode(PlayerObject* player, GameObject* portal, bool instant)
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

// 0x2313a0
void PlayLayer::calculateColorValues(EffectGameObject* obj, EffectGameObject* next, int colorID, float time, ColorActionSprite* sprite, GJEffectManager* manager)
{
	float startTime = timeForXPos(obj->getPosition().x);
	ColorAction* action = updateColor(obj->getTintColor(), obj->getEffectDuration(), colorID, obj->getCustomColorBlend(),
		obj->getTargetOpacity(), obj->getHSVValue(), obj->getCopyColorIdx(), obj->getCopyOpacity());
	if (next) {
		float nextTime = timeForXPos(next->getPosition().x);
		time = nextTime < time ? nextTime : time;
	}
	float elapsed = time - startTime;
	action->step(0);
	action->step(elapsed);
	if (obj->getCopyColorIdx() > 0 && obj->getCopyOpacity()) {
		ColorActionSprite* source = manager->getColorSprite(action->getInheritColorIndex());
		sprite->setOpacity((GLubyte)(int)(source->getOpacity() * action->getCurrentOpacity()));
	}
}

// 0x21d690
void PlayLayer::lightningFlash(CCPoint from, CCPoint to, ccColor3B color, float lineWidth, float duration, int displacement)
{
	CCPoint strikePoint = to - from;
	if (!GameManager::sharedState()->getPerformanceMode()) {
		CCLightning* lightning = CCLightning::lightningWithStrikePoint(CCPointZero, strikePoint, duration);
		lightning->setPosition(from);
		lightning->setColor(color);
		lightning->setLineWidth(lineWidth);
		lightning->setBlendMode(true);
		lightning->setAutoRemoveOnFinish(true);
		if (displacement)
			lightning->setDisplacement(displacement);
		m_gameLayer->addChild(lightning, 0);
	}

	unk_0x284->setVisible(true);
	if (displacement)
		unk_0x284->runAction(CCSequence::create(CCDelayTime::create(0.08f), CCHide::create(), NULL));
	else
		unk_0x284->runAction(CCSequence::create(CCDelayTime::create(0.08f), CCBlink::create(0.12f, 1), CCHide::create(), NULL));
}

// 0x21f090
void PlayLayer::processLoadedMoveActions()
{
	CCDictionary* offsets = m_colorManager->getLoadedMoveOffset();
	CCDictElement* element;
	CCDICT_FOREACH(offsets, element) {
		CCNode* offset = (CCNode*)element->getObject();
		CCArray* group = getGroup(offset->getTag());
		for (unsigned int i = 0; i < group->count(); i++) {
			GameObject* obj = (GameObject*)group->objectAtIndex(i);
			if (!obj->getDidUpdateLastPosition()) {
				obj->setDidUpdateLastPosition(true);
				unk_0x1fc->addObject(obj);
			}
			obj->addToTempOffset(offset->getPosition().x, offset->getPosition().y);
			obj->setObjectRectDirty(true);
			obj->unk_0x260 = true;
			obj->setOrientedRectDirty(true);
			int oldSection = obj->getSectionIdx();
			reorderObjectSection(obj);
			int newSection = obj->getSectionIdx();
			if (newSection != oldSection && (newSection > unk_0x23c || newSection < unk_0x238)
				&& oldSection >= unk_0x238 && oldSection <= unk_0x23c) {
				if (!unk_0x1e8->containsObject(obj))
					unk_0x1e8->addObject(obj);
				obj->setShouldHide(true);
			}
		}
	}

	int count = unk_0x1fc->count();
	for (int i = 0; i < count; i++) {
		GameObject* obj = (GameObject*)unk_0x1fc->objectAtIndex(i);
		obj->setDidUpdateLastPosition(false);
		obj->setLastPosition(obj->getRealPosition());
	}
	unk_0x1fc->removeAllObjects();
}

// 0x221d00
void PlayLayer::preloadMoveActions()
{
	CCArray* moveTriggers = CCArray::create();
	for (unsigned int i = 0; i < m_objects->count(); i++) {
		GameObject* obj = (GameObject*)m_objects->objectAtIndex(i);
		if (obj->getObjectKey() == 901 && !obj->getTouchTriggered())
			moveTriggers->addObject(obj);
	}
	qsort(moveTriggers->data->arr, moveTriggers->data->num, sizeof(CCObject*), xComp);

	float playerTime = timeForXPos2(m_player->getPosition().x, true);
	for (unsigned int i = 0; i < moveTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)moveTriggers->objectAtIndex(i);
		if (!(m_player->getPosition().x > obj->getSpawnXPos()))
			break;
		if (m_sortedSpawnObjects)
			m_sortedSpawnObjects->removeObject(obj, true);
		float objX = obj->getPosition().x;
		float objTime = timeForXPos2(objX, true);
		float elapsed = playerTime - objTime;
		if (elapsed > obj->getEffectDuration())
			elapsed = obj->getEffectDuration();

		GroupCommandObject* command = m_colorManager->createMoveCommand(obj->getMoveCommandPos(), obj->getTargetID(), obj->getEffectDuration(),
			obj->getMoveCommandEasing(), obj->getMoveLockX(), obj->getMoveLockY());
		if (!command)
			continue;
		command->step(0);
		command->step(elapsed);
		if (command->getLockX()) {
			float x = LevelTools::xPosForTime(elapsed + objTime, m_startSpeedObjects, m_levelSettings->getStartSpeed()) - objX;
			command->setTotalValue(ccp(x, 0));
			command->setDeltaValue(ccp(x, command->getDeltaValue().y));
		}
	}

	processLoadedMoveActions();
	int count = unk_0x1fc->count();
	for (int i = 0; i < count; i++) {
		GameObject* obj = (GameObject*)unk_0x1fc->objectAtIndex(i);
		obj->setLastPosition(obj->getRealPosition());
	}
	unk_0x1fc->removeAllObjects();
}

// 0x22bd70
void PlayLayer::processMoveActionsStep()
{
	CCDictionary* moves = m_colorManager->getDeltaMoveActionsDict();
	unk_0x348.clear();
	if (!moves)
		return;
	CCDictElement* element;
	CCDICT_FOREACH(moves, element) {
		CCMoveCNode* node = (CCMoveCNode*)element->getObject();
		CCArray* group = getGroup(node->getTag());
		CCObjectType objType = node->getObjType();
		float dx = node->m_moveOffsetX;
		float dy = node->m_moveOffsetY;
		CCObject* object;
		CCARRAY_FOREACH(group, object) {
			GameObject* obj = (GameObject*)object;
			if (obj->getType() != Decoration) {
				if (!obj->m_didUpdateLastPosition) {
					obj->m_didUpdateLastPosition = true;
					obj->m_lastPosition = ccp(obj->getStartPos().x + obj->m_tempOffsetX, obj->getStartPos().y + obj->m_tempOffsetY);
					unk_0x348.push_back(obj);
					obj->setObjectRectDirty(true);
					obj->setOrientedRectDirty(true);
				}
				if (objType == CCObjectType::GameObject) // TODO: 13 is what GJEffectManager marks player-following move nodes with
					obj->m_updateLastPos = true;
			}
			if (dy != 0)
				obj->m_tempOffsetY += dy;
			obj->unk_0x260 = true;
			if (dx == 0)
				continue;
			if (!obj->unk_0x200)
				obj->m_tempOffsetX += dx;
			int oldSection = obj->m_sectionIdx;
			if (oldSection == sectionForPos(obj->getStartPos().x + obj->m_tempOffsetX))
				continue;
			reorderObjectSection(obj);
			int newSection = obj->m_sectionIdx;
			if (newSection != oldSection && (newSection > unk_0x23c || newSection < unk_0x238)
				&& oldSection >= unk_0x238 && oldSection <= unk_0x23c) {
				if (!unk_0x1e8->containsObject(obj))
					unk_0x1e8->addObject(obj);
				obj->setShouldHide(true);
			}
		}
	}

	for (std::vector<GameObject*>::iterator it = unk_0x348.begin(); it != unk_0x348.end(); ++it) {
		GameObject* obj = *it;
		obj->m_didUpdateLastPosition = false;
		if (obj->m_updateLastPos) {
			obj->m_updateLastPos = false;
			obj->m_lastPosition = ccp(obj->getStartPos().x + obj->m_tempOffsetX, obj->getStartPos().y + obj->m_tempOffsetY);
		}
	}
}

// 0x22c4e0
void PlayLayer::preloadActions()
{
	float playerX = m_player->getPosition().x;
	float playerTime = timeForXPos2(playerX, true);
	CCArray* toggleTriggers = CCArray::create();
	CCArray* alphaTriggers = CCArray::create();
	CCArray* pulseTriggers = CCArray::create();
	CCArray* moveTriggers = CCArray::create();
	CCArray* colorTriggers = CCArray::create();
	CCArray* spawnTriggers = CCArray::create();
	CCArray* preloaded = CCArray::create();

	for (unsigned int i = 0; i < m_sortedSpawnObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_sortedSpawnObjects->objectAtIndex(i);
		if (!(playerX >= obj->getSpawnXPos()))
			break;
		switch (obj->getObjectKey()) {
		case 29: case 30: case 105: case 744: case 899: case 900: case 915:
			colorTriggers->addObject(obj);
			break;
		case 901:
			moveTriggers->addObject(obj);
			break;
		case 1006:
			pulseTriggers->addObject(obj);
			break;
		case 1007:
			alphaTriggers->addObject(obj);
			break;
		case 1049:
			toggleTriggers->addObject(obj);
			break;
		case 1268:
			spawnTriggers->addObject(obj);
			break;
		default:
			continue;
		}
		preloaded->addObject(obj);
	}
	for (unsigned int i = 0; i < preloaded->count(); i++)
		m_sortedSpawnObjects->removeObject(preloaded->objectAtIndex(i), true);

	if (toggleTriggers->count() > 1)
		qsort(toggleTriggers->data->arr, toggleTriggers->data->num, sizeof(CCObject*), xComp);
	if (alphaTriggers->count() > 1)
		qsort(alphaTriggers->data->arr, alphaTriggers->data->num, sizeof(CCObject*), xComp);
	if (pulseTriggers->count() > 1)
		qsort(pulseTriggers->data->arr, pulseTriggers->data->num, sizeof(CCObject*), xComp);
	if (moveTriggers->count() > 1)
		qsort(moveTriggers->data->arr, moveTriggers->data->num, sizeof(CCObject*), xComp);
	if (colorTriggers->count() > 1)
		qsort(colorTriggers->data->arr, colorTriggers->data->num, sizeof(CCObject*), xComp);
	if (spawnTriggers->count() > 1)
		qsort(spawnTriggers->data->arr, spawnTriggers->data->num, sizeof(CCObject*), xComp);

	// toggle triggers
	generateToggleData(toggleTriggers);
	for (unsigned int i = 0; i < toggleTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)toggleTriggers->objectAtIndex(i);
		if (isGroupDisabledForObject(obj))
			continue;
		toggleGroup(obj->getTargetID(), obj->getEnableGroup());
	}

	// move triggers
	for (unsigned int i = 0; i < moveTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)moveTriggers->objectAtIndex(i);
		if (isGroupDisabledForObject(obj))
			continue;
		float objX = obj->getPosition().x;
		float objTime = timeForXPos2(objX, true);
		float elapsed = playerTime - objTime;
		if (elapsed > obj->getEffectDuration())
			elapsed = obj->getEffectDuration();
		GroupCommandObject* command = m_colorManager->createMoveCommand(obj->getMoveCommandPos(), obj->getTargetID(), obj->getEffectDuration(),
			obj->getMoveCommandEasing(), obj->getMoveLockX(), obj->getMoveLockY());
		if (!command)
			continue;
		command->step(0);
		command->step(elapsed);
		if (command->getLockX()) {
			float x = LevelTools::xPosForTime(elapsed + objTime, m_startSpeedObjects, m_levelSettings->getStartSpeed()) - objX;
			command->setTotalValue(ccp(x, 0));
			command->setDeltaValue(ccp(x, command->getDeltaValue().y));
		}
	}
	processLoadedMoveActions();
	int count = unk_0x1fc->count();
	for (int i = 0; i < count; i++) {
		GameObject* obj = (GameObject*)unk_0x1fc->objectAtIndex(i);
		obj->setLastPosition(obj->getRealPosition());
	}
	unk_0x1fc->removeAllObjects();

	// color triggers: chain them per color channel
	CCDictionary* colorDict = CCDictionary::create();
	CCArray* colorObjects = CCArray::create();
	for (unsigned int i = 0; i < colorTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)colorTriggers->objectAtIndex(i);
		if (isGroupDisabledForObject(obj))
			continue;
		int colorID = obj->getColorIndex();
		obj->setNextObject(nullptr);
		EffectGameObject* prev = (EffectGameObject*)colorDict->objectForKey(colorID);
		if (prev)
			prev->setNextObject(obj);
		colorDict->setObject(obj, colorID);
		colorObjects->addObject(obj);
	}
	colorDict->removeAllObjects();

	CCArray* copyColorObjects = CCArray::create();
	for (unsigned int i = 0; i < colorObjects->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)colorObjects->objectAtIndex(i);
		int colorID = obj->getColorIndex();
		ColorActionSprite* sprite = m_colorManager->getColorSprite(colorID);
		GJEffectManager* manager = m_colorManager;
		float startTime = timeForXPos(obj->getPosition().x);
		float duration = obj->getEffectDuration();
		ccColor3B toColor = obj->getTintColor();
		ccColor3B fromColor = sprite->getColor();
		float fromOpacity = sprite->getOpacity();
		float toOpacity = obj->getTargetOpacity() * 255;
		if (obj->getCopyPlayerColor1())
			toColor = m_player->getGlowColor1();
		else if (obj->getCopyPlayerColor2())
			toColor = m_player->getGlowColor2();

		float endTime;
		if (obj->getNextObject()) {
			endTime = MIN(timeForXPos(obj->getNextObject()->getPosition().x), playerTime);
		}
		else {
			if (obj->getCopyColorIdx() != 0)
				copyColorObjects->addObject(obj);
			endTime = playerTime;
		}

		int inheritIdx = 0;
		if (!colorDict->objectForKey(colorID) && manager->colorExists(colorID)) {
			ColorAction* action = manager->getColorAction(colorID);
			if (action->getInheritColorIndex() != 0) {
				inheritIdx = action->getInheritColorIndex();
				fromColor = manager->activeColorForIndex(action->getInheritColorIndex());
				if (action->getCopyOpacity())
					fromOpacity = manager->activeOpacityForIndex(action->getInheritColorIndex()) * 255;
			}
		}

		bool transform = true;
		if (obj->getCopyColorIdx() != 0) {
			if (!colorDict->objectForKey(obj->getCopyColorIdx())) {
				toColor = manager->activeColorForIndex(obj->getCopyColorIdx());
				if (obj->getCopyOpacity())
					toOpacity = manager->activeOpacityForIndex(obj->getCopyColorIdx()) * obj->getTargetOpacity() * 255;
			}
			else {
				EffectGameObject* source = (EffectGameObject*)colorDict->objectForKey(obj->getCopyColorIdx());
				if (source->getEffectDuration() <= 0) {
					toColor = source->getToColor();
					if (obj->getCopyOpacity())
						toOpacity = source->getToOpacity();
				}
				else {
					float ratio = MIN((endTime - source->getStartTime()) / source->getEffectDuration(), 1.0f);
					toColor = GameToolbox::multipliedColorValue(source->getFromColor(), source->getToColor(), ratio);
					if (obj->getCopyOpacity())
						toOpacity = (1.0f - ratio) * source->getFromOpacity() + source->getToOpacity() * ratio;
				}
			}
		}
		else {
			transform = false;
			EffectGameObject* prev = (EffectGameObject*)colorDict->objectForKey(colorID);
			if (prev)
				inheritIdx = prev->getCopyColorIdx();
			if (inheritIdx != 0) {
				ccColor3B inheritColor;
				float inheritOpacity;
				if (!colorDict->objectForKey(inheritIdx)) {
					inheritColor = manager->activeColorForIndex(inheritIdx);
					inheritOpacity = manager->activeOpacityForIndex(inheritIdx);
				}
				else {
					EffectGameObject* source = (EffectGameObject*)colorDict->objectForKey(inheritIdx);
					if (source->getEffectDuration() <= 0) {
						inheritColor = source->getToColor();
						inheritOpacity = source->getToOpacity();
					}
					else {
						float ratio = MIN((startTime - source->getStartTime()) / source->getEffectDuration(), 1.0f);
						inheritColor = GameToolbox::multipliedColorValue(source->getFromColor(), source->getToColor(), ratio);
						inheritOpacity = (1.0f - ratio) * source->getFromOpacity() + source->getToOpacity() * ratio;
					}
				}
				if (!prev) {
					fromColor = inheritColor;
				}
				else {
					bool copyOpacity = prev->getCopyOpacity();
					if (prev->getEffectDuration() <= 0) {
						fromColor = inheritColor;
						if (copyOpacity)
							fromOpacity = inheritOpacity;
					}
					else {
						float ratio = MIN((startTime - prev->getStartTime()) / prev->getEffectDuration(), 1.0f);
						fromColor = GameToolbox::multipliedColorValue(prev->getFromColor(), inheritColor, ratio);
						if (copyOpacity)
							fromOpacity = (1.0f - ratio) * prev->getFromOpacity() + inheritOpacity * ratio;
					}
				}
			}
		}
		if (transform)
			toColor = GameToolbox::transformColor(toColor, obj->getHSVValue());

		ColorAction* action = m_colorManager->getColorAction(colorID);
		bool oldBlend = action->getBlend();
		bool blend = obj->getCustomColorBlend();
		action->setFromColor(fromColor);
		action->setToColor(toColor);
		action->setDuration(duration);
		action->setBlend(blend);
		action->setFromOpacity(fromOpacity / 255);
		action->setToOpacity(toOpacity / 255);
		action->setHSVValue(obj->getHSVValue());
		action->setInheritColorIndex(obj->getCopyColorIdx());
		action->setCopyOpacity(obj->getCopyOpacity());
		action->resetAction();
		if (oldBlend != blend) {
			unk_0x2d4[(short)colorID] = true;
			unk_0x2d0->setObject(CCNode::create(), colorID);
		}
		if (colorID == 1002) {
			m_groundBottom->updateLineBlend(blend);
			m_groundTop->updateLineBlend(blend);
		}
		float elapsed = endTime - startTime;
		action->step(0);
		action->step(elapsed);
		float ratio = MIN(elapsed / duration, 1.0f);
		ccColor3B color = GameToolbox::multipliedColorValue(fromColor, toColor, ratio);
		sprite->setColor(color);
		sprite->setActiveColor(color);
		sprite->setOpacity((GLubyte)(int)((1.0f - ratio) * fromOpacity + ratio * toOpacity));
		colorDict->setObject(obj, obj->getColorIndex());
		obj->setFromColor(fromColor);
		obj->setToColor(toColor);
		obj->setFromOpacity(fromOpacity);
		obj->setToOpacity(toOpacity);
		obj->setStartTime(startTime);
		obj->setNextObject(nullptr);
	}

	// last color triggers that copy another channel: redo them on the final colors
	for (unsigned int i = 0; i < copyColorObjects->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)copyColorObjects->objectAtIndex(i);
		int colorID = obj->getColorIndex();
		ColorActionSprite* sprite = m_colorManager->getColorSprite(colorID);
		GJEffectManager* manager = m_colorManager;
		float startTime = obj->getStartTime();
		float duration = obj->getEffectDuration();
		ccColor3B copyColor = manager->activeColorForIndex(obj->getCopyColorIdx());
		ccColor3B fromColor = obj->getFromColor();
		float fromOpacity = obj->getFromOpacity();
		float toOpacity = obj->getTargetOpacity() * 255;
		ccColor3B toColor = GameToolbox::transformColor(copyColor, obj->getHSVValue());

		ColorAction* action = m_colorManager->getColorAction(colorID);
		bool oldBlend = action->getBlend();
		bool blend = obj->getCustomColorBlend();
		action->setFromColor(fromColor);
		action->setToColor(toColor);
		action->setDuration(duration);
		action->setBlend(blend);
		action->setFromOpacity(fromOpacity / 255);
		action->setToOpacity(toOpacity / 255);
		action->setHSVValue(obj->getHSVValue());
		action->setInheritColorIndex(obj->getCopyColorIdx());
		action->setCopyOpacity(obj->getCopyOpacity());
		action->resetAction();
		if (oldBlend != blend) {
			unk_0x2d4[(short)colorID] = true;
			unk_0x2d0->setObject(CCNode::create(), colorID);
		}
		if (colorID == 1002) {
			m_groundBottom->updateLineBlend(blend);
			m_groundTop->updateLineBlend(blend);
		}
		float elapsed = playerTime - startTime;
		action->step(0);
		action->step(elapsed);
		ccColor3B color = action->getCurrentColor();
		sprite->setColor(color);
		sprite->setActiveColor(color);
		sprite->setOpacity((GLubyte)(int)(action->getCurrentOpacity() * 255));
		colorDict->setObject(obj, obj->getColorIndex());
		obj->setFromColor(fromColor);
		obj->setToColor(toColor);
		obj->setFromOpacity(fromOpacity);
		obj->setToOpacity(toOpacity);
		obj->setStartTime(startTime);
		obj->setNextObject(nullptr);
	}

	// pulse triggers
	for (unsigned int i = 0; i < pulseTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)pulseTriggers->objectAtIndex(i);
		if (isGroupDisabledForObject(obj))
			continue;
		float elapsed = playerTime - timeForXPos(obj->getPosition().x);
		if (PulseEffectAction::valueForDelta(elapsed, obj->getFadeInTime(), obj->getHoldTime(), obj->getFadeOutTime()) > 0) {
			PulseEffectAction* action = m_colorManager->runPulseEffect(obj->getTargetID(), obj->getPulseTargetType() == 1,
				obj->getFadeInTime(), obj->getHoldTime(), obj->getFadeOutTime(),
				obj->getPulseMode() == 0 ? kPulseEffectTypeColor : kPulseEffectTypeHSV, obj->getTintColor(), obj->getHSVValue(),
				obj->getCopyColorIdx(), obj->getGroupMainOnly(), obj->getGroupSecondaryOnly());
			action->step(elapsed);
		}
	}

	m_colorManager->updateEffects(0);
	m_colorManager->processColors();

	// alpha triggers
	CCDictionary* opacityDict = CCDictionary::create();
	for (unsigned int i = 0; i < alphaTriggers->count(); i++) {
		EffectGameObject* obj = (EffectGameObject*)alphaTriggers->objectAtIndex(i);
		if (isGroupDisabledForObject(obj))
			continue;
		processOpacityObject(obj, opacityDict, playerTime, m_colorManager);
	}
	CCArray* keys = opacityDict->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		int key = ((CCInteger*)keys->objectAtIndex(i))->getValue();
		calculateOpacityValues((EffectGameObject*)opacityDict->objectForKey(key), nullptr, playerTime, m_colorManager);
	}
}
