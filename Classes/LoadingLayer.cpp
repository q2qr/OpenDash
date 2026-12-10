// Decompiled by ProjectReversio: https://github.com/ProjectReversio/GeometryDash/blob/master/GeometryDash/Classes/LoadingLayer.cpp
#include "LoadingLayer.h"
#include "AppDelegate.h"
#include "GameManager.h"
#include "GameSoundManager.h"
#include "MenuLayer.h"
#include "LevelTools.h"
#include "TextArea.h"
#include "PlatformToolbox.h"
#include "LocalLevelManager.h"
#include "AchievementManager.h"
#include "CCCircleWave.h"
#include "ObjectToolbox.h"
#include "EveryplayToolbox.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "GameLevelManager.h"
#include "ObjectManager.h"
#include "CCAnimateFrameCache.h"
#include <stdio.h>
USING_NS_CC;

CCScene* LoadingLayer::scene(bool fromRefresh)
{
    CCScene *scene = CCScene::create();
    scene->addChild(LoadingLayer::create(fromRefresh));
    return scene;
}

LoadingLayer* LoadingLayer::create(bool fromRefresh)
{
    LoadingLayer* ret = new LoadingLayer();
    if (ret->init(fromRefresh)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return NULL;
}

LoadingLayer::LoadingLayer() {
    unk_0x10c = false;
    unk_0x10d = false;
    m_loadStep = 0;
    m_caption = NULL;
    m_textArea = NULL;
    m_sliderBar = NULL;
	m_sliderGrooveXPos = 0.0f;
	m_sliderGrooveHeight = 0.0f;
	m_fromRefresh = false;
}

LoadingLayer::~LoadingLayer() {
    removeAllChildrenWithCleanup(true);
}

bool LoadingLayer::init(bool fromRefresh) {

    if (!CCLayer::init())
        return false;

	m_fromRefresh = fromRefresh;

	// binary: srand48(tv_sec * tv_usec)
	struct timeval tv;
	gettimeofday(&tv, NULL);
	srand(tv.tv_sec * tv.tv_usec);

	// 1.93 no longer sets up GameManager / LocalLevelManager here (GameManager::init does it)
	if (!m_fromRefresh) {
		GameSoundManager::sharedManager()->setup();
		GameManager::sharedState()->updateMusic();
	}

	// 2.011
	if (GameManager::sharedState()->getFetchNewLevelsQueued()) {
		GameManager::sharedState()->setFetchNewLevelsQueued(false);
		GameLevelManager::sharedState()->getLevelSaveData();
	}

	CCTextureCache::sharedTextureCache()->addImage("GJ_LaunchSheet.png");
	CCSpriteFrameCache::sharedSpriteFrameCache()->addSpriteFramesWithFile("GJ_LaunchSheet.plist");

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* bgSprite = CCSprite::create(GameManager::sharedState()->getBGTexture(1));
    this->addChild(bgSprite);
    
    bgSprite->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	bgSprite->setScale(AppDelegate::get()->bgScale());

	// i dont even come CLOSE to understanding what rob was smoking when he wrote this
	ccColor3B color1 = ccc3(0, 102, 255);
	bgSprite->setColor(ccc3(40, 125, 255));
	bgSprite->setColor(color1);

    CCSprite* gjLogo = CCSprite::createWithSpriteFrameName("GJ_logo_001.png");
    this->addChild(gjLogo);
    gjLogo->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

    CCSprite* robTopLogo = CCSprite::createWithSpriteFrameName("RobTopLogoBig_001.png");
    this->addChild(robTopLogo);
    robTopLogo->setPosition(gjLogo->getPosition() + ccp(0.0f, 80.0f));
    
	m_loadStep = 0;
	unk_0x10d = 1;

    // Loading Text
    m_caption = CCLabelBMFont::create(getLoadingString(), "goldFont.fnt");
    this->addChild(m_caption);
    m_caption->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 70.0f));
    m_caption->setScale(0.7f);
    m_caption->setVisible(false);

    m_textArea = TextArea::create(getLoadingString(), "goldFont.fnt", 1.0f, 440.0f, ccp(0.5f, 0.5f), 28.0f, false);
    this->addChild(m_textArea);
    m_textArea->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 100.0f));
    m_textArea->setScale(0.7f);
    
    if (300.0f < m_caption->getContentSize().width)
        m_caption->setScale(300.0f / m_caption->getContentSize().width);

	// ah yes, ternary operations
	m_caption->setScale(m_caption->getScale() < 0.7f ? m_caption->getScale() : 0.7f);

    CCSprite* sliderGroove = CCSprite::create("slidergroove.png");
    this->addChild(sliderGroove, 3);
    
    m_sliderBar = CCSprite::create("sliderBar.png");
	m_sliderGrooveHeight = 8.0f;
	m_sliderGrooveXPos = sliderGroove->getTextureRect().size.width - 4.0f;
    
    ccTexParams params = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_sliderBar->getTexture()->setTexParameters(&params);
    
    sliderGroove->addChild(m_sliderBar, -1);
    m_sliderBar->setAnchorPoint(CCPoint(0.0f, 0.0f));
    m_sliderBar->setPosition(CCPoint(2.0f, 4.0f));
    
    sliderGroove->setPosition(CCPoint(m_caption->getPosition().x, m_textArea->getPosition().y + 40.0f));
    
    this->updateProgress(0);
    
	CCSequence* sequence = CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(LoadingLayer::loadAssets)), NULL);
	CCDirector::sharedDirector()->getActionManager()->addAction(sequence, this, false);

	if (!m_fromRefresh && GameManager::sharedState()->getGameVariable("0034"))
        PlatformToolbox::activateGameCenter();

    return true;
}

void LoadingLayer::loadAssets() {
    CCTextureCache* pTextureCache = CCTextureCache::sharedTextureCache();
    CCSpriteFrameCache* pSpriteFrameCache = CCSpriteFrameCache::sharedSpriteFrameCache();

    switch (m_loadStep <= 0 ? 0 : m_loadStep) // binary's first branch is m_loadStep <= 0 (jle)
    {
        case 0:
            pTextureCache->addImage("GJ_GameSheet.png");
            pSpriteFrameCache->addSpriteFramesWithFile("GJ_GameSheet.plist");
            break;
        case 1:
            pTextureCache->addImage("GJ_GameSheet02.png");
            pSpriteFrameCache->addSpriteFramesWithFile("GJ_GameSheet02.plist");
            break;
        case 2: // 2.011
            pTextureCache->addImage("GJ_GameSheet03.png");
            pSpriteFrameCache->addSpriteFramesWithFile("GJ_GameSheet03.plist");
            break;
        case 3: // 2.011
            pTextureCache->addImage("GJ_GameSheetGlow.png");
            pSpriteFrameCache->addSpriteFramesWithFile("GJ_GameSheetGlow.plist");
            break;
        case 4: // 2.011
            pTextureCache->addImage("FireSheet_01.png");
            pSpriteFrameCache->addSpriteFramesWithFile("FireSheet_01.plist");
            break;
        case 5:
        {
            // low-memory devices load the colour picker sheet before switching to RGBA8888, others after
            if (AppDelegate::get()->getIsLowMemoryDevice()) {
                pTextureCache->addImage("CCControlColourPickerSpriteSheet.png");
                pSpriteFrameCache->addSpriteFramesWithFile("CCControlColourPickerSpriteSheet.plist");
            }
            CCTexture2DPixelFormat oldFormat = CCTexture2D::defaultAlphaPixelFormat();
            CCTexture2D::setDefaultAlphaPixelFormat(kCCTexture2DPixelFormat_RGBA8888);
            if (!AppDelegate::get()->getIsLowMemoryDevice()) {
                pTextureCache->addImage("CCControlColourPickerSpriteSheet.png");
                pSpriteFrameCache->addSpriteFramesWithFile("CCControlColourPickerSpriteSheet.plist");
            }
            pTextureCache->addImage("GJ_gradientBG.png");
            pTextureCache->addImage("edit_barBG_001.png");
            pTextureCache->addImage("GJ_button_01.png");
            pTextureCache->addImage("GJ_square01.png");
            pTextureCache->addImage("GJ_square02.png");
            pTextureCache->addImage("slidergroove2.png");
            pTextureCache->addImage("sliderBar2.png");
            CCTexture2D::setDefaultAlphaPixelFormat(oldFormat);
            break;
        }
        case 6:
            pTextureCache->addImage("gravityLine_001.png");
            break;
        case 7:
            CCLabelBMFont::create(" ", "chatFont.fnt");
            TextArea::create("temp", "chatFont.fnt", 1.0f, 200.0f, ccp(0.0f, 1.0f), 20.0f, false);
            pTextureCache->addImage("goldFont.png");
            pTextureCache->addImage("bigFont.png");
            CCLabelBMFont::create(" ", "goldFont.fnt");
            CCLabelBMFont::create(" ", "bigFont.fnt");
            break;
        case 8:
            ObjectManager::instance()->setup(); // 2.011
            CCAnimateFrameCache::sharedSpriteFrameCache()->addSpriteFramesWithFile("Robot_AnimDesc.plist"); // 2.011
            CCContentManager::sharedManager()->addDict("glassDestroy01.plist", false);
            CCContentManager::sharedManager()->addDict("coinPickupEffect.plist", false);
            CCContentManager::sharedManager()->addDict("explodeEffect.plist", false);
            AchievementManager::sharedState();
            ObjectToolbox::sharedState();
            break;
        case 10:
            if (GameManager::sharedState()->getRecordGameplay() && !m_fromRefresh) {
                GameManager::sharedState()->setDidSetupEveryplay(true);
                EveryplayToolbox::firstSetup();
            }
            break;
        case 11:
            CCTextInputNode::create(200.0f, 50.0f, "Temp", "Thonburi", 24, "bigFont.fnt");
            break;
        case 12:
        {
            if (m_fromRefresh)
                break;
            CCCircleWave* wave = CCCircleWave::create(10.0f, 5.0f, 0.3f, true);
            this->addChild(wave);
            wave->setPosition(ccp(-100.0f, -100.0f));
            break;
        }
        case 13:
            CCDirector::sharedDirector()->setSceneDelegate(AppDelegate::get());
            AppDelegate::get()->loadingIsFinished();
            if (!m_fromRefresh) {
                GameManager::sharedState()->fadeInMusic("menuLoop.mp3");
                GameManager::sharedState()->syncPlatformAchievements();
            }
            loadingFinished();
            return;
        default: // 9 and anything past 13 only advance the step
            break;
    }
    unk_0x10d = true;
    m_loadStep++;
    updateProgress(m_loadStep * 7);
    CCCallFunc* callFunc = CCCallFunc::create(this, callfunc_selector(LoadingLayer::loadAssets));
    CCSequence* sequence = CCSequence::create(CCDelayTime::create(0.01f), callFunc, NULL);
    CCDirector::sharedDirector()->getActionManager()->addAction(sequence, this, false);
}

void LoadingLayer::updateProgress(int progress)
{
	float width = (progress / 100.0f) * m_sliderGrooveXPos;
	width = MIN(width, m_sliderGrooveXPos);

	m_sliderBar->setTextureRect(CCRect(0.0f, 0.0f, width, m_sliderGrooveHeight));
}

void LoadingLayer::loadingFinished() {
    CCScene *pScene = MenuLayer::scene(m_fromRefresh);
    CCDirector::sharedDirector()->replaceScene(pScene);
    return;
}

const char* LoadingLayer::getLoadingString() {
	if (m_fromRefresh)
		return "Loading resources";

	// binary: lrand48() % 60 (2.011 jump table @0x218670)
	switch (rand() % 60) {
	case 1: return "Listen to the music to help time your jumps";
	case 2: return "Back for more are ya?";
	case 3: return "Use practice mode to learn the layout of a level";
	case 4: return "If at first you don't succeed, try, try again...";
	case 5: return "Customize your character's icon and color!";
	case 6: return "You can download all songs from the level select page!";
	case 7: return "Spikes are not your friends, don't forget to jump";
	case 8: return "Build your own levels using the level editor";
	case 9: return "Go online to play other players levels!";
	case 10: return "Can you beat them all?";
	case 11: return "Here be dragons...";
	case 12: return "Pro tip: Don't crash";
	case 13: return "Hold down to keep jumping";
	case 14: return "The spikes whisper to me...";
	case 15: return "Looking for pixels";
	case 16: return "Loading awesome soundtracks...";
	case 17: return "What if the spikes are the good guys?";
	case 18: return "Pro tip: Jump";
	case 19: return "Does anyone even read this?";
	case 20: return "Collecting scrap metal";
	case 21: return "Waiting for planets to align";
	case 22: return "Starting the flux capacitor";
	case 23: return "Wandering around aimlessly";
	case 24: return "Where did I put that coin...";
	case 25: return "Loading the progressbar";
	case 26: return "Calculating chance of success";
	case 27: return "Hiding secrets";
	case 28: return "Drawing pretty pictures";
	case 29: return "Programmer is sleeping, please wait";
	case 30: return "RobTop is Love, RobTop is Life";
	case 31: return "Play, Crash, Rage, Quit, Repeat";
	case 32: return "Only one button required to crash";
	case 33: return "Such wow, very amaze.";
	case 34: return "Fus Ro DASH!";
	case 35: return "Loading Rage Cannon";
	case 36: return "Counting to 1337";
	case 37: return "It's all in the timing";
	case 38: return "Fake spikes are fake";
	case 39: return "Spikes... OF DOOM!";
	case 40: return "Why don't you go outside?";
	case 41: return "Loading will be finished... soon";
	case 42: return "This seems like a good\nplace to hide a secret...";
	case 43: return "The Vault Keeper's name is 'Spooky'...";
	case 44: return "Hope the big guy doesn't wake up...";
	case 45: return "Shhhh! You're gonna wake the big one!";
	case 46: return "I have been expecting you.";
	case 47: return "A wild RubRub appeared!";
	case 48: return "So many secrets...";
	case 49: return "Hiding rocket launcher";
	case 50: return "It's Over 9000!";
	case 51: return "Programming amazing AI";
	case 52: return "Hiding secret vault";
	case 53: return "Spooky doesn't get out much";
	case 54: return "RubRub was here";
	case 55: return "Warp Speed";
	case 56: return "So, what's up?";
	case 57: return "Hold on, reading the manual";
	case 58: return "I don't know how this works...";
	case 59: return "Why u have to be mad?";
	default: return "Unlock new icons and colors by completing achievements!";
	}
}
