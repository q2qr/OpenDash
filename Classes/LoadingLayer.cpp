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
#include <stdio.h>
USING_NS_CC;

CCScene* LoadingLayer::scene()
{
    // 'scene' is an autorelease object
    CCScene *scene = CCScene::create();
    
    // 'layer' is an autorelease object
    LoadingLayer *layer = LoadingLayer::node();
    
    // add layer as a child to scene
    // the only line in this function that isn't accurate
    scene->addChild(layer);
    
    // return the scene
    return scene;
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
}

LoadingLayer::~LoadingLayer() {
    removeAllChildrenWithCleanup(true);
}

bool LoadingLayer::init() {

    if (!CCLayer::init())
        return false;
    
	srand(time(0));

    GameSoundManager::sharedManager()->setup();
	GameManager::sharedState()->setup();
	LocalLevelManager::sharedState()->setup();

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

    m_textArea = TextArea::create(getLoadingString(), 440.0f, 0, ccp(0.5f, 0.5f), "goldFont.fnt", 28.0f);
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

	if (GameManager::sharedState()->getGameCenterEnabled())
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
        case 2:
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
            pTextureCache->addImage("slidergroove2.png");
            pTextureCache->addImage("sliderBar2.png");
            CCTexture2D::setDefaultAlphaPixelFormat(oldFormat);
            break;
        }
        case 3:
            pTextureCache->addImage("gravityLine_001.png");
            break;
        case 4:
            CCLabelBMFont::create(" ", "chatFont.fnt");
            TextArea::create("temp", 200.0f, 0, ccp(0.0f, 1.0f), "chatFont.fnt");
            pTextureCache->addImage("goldFont.png");
            pTextureCache->addImage("bigFont.png");
            CCLabelBMFont::create(" ", "goldFont.fnt");
            CCLabelBMFont::create(" ", "bigFont.fnt");
            break;
        case 5:
            CCContentManager::sharedManager()->addDict("glassDestroy01.plist", false);
            CCContentManager::sharedManager()->addDict("coinPickupEffect.plist", false);
            CCContentManager::sharedManager()->addDict("explodeEffect.plist", false);
            AchievementManager::sharedState();
            break;
        case 7:
            // the binary calls this and discards the result
            GameManager::sharedState()->getRecordGameplay();
            break;
        case 12:
        {
            CCCircleWave* wave = CCCircleWave::create(10.0f, 5.0f, 0.3f, true);
            this->addChild(wave);
            wave->setPosition(ccp(-100.0f, -100.0f));
            break;
        }
        case 13:
            CCDirector::sharedDirector()->setSceneDelegate(AppDelegate::get());
            AppDelegate::get()->loadingIsFinished();
            GameManager::sharedState()->fadeInMusic("menuLoop.mp3");
            GameManager::sharedState()->syncPlatformAchievements();
            loadingFinished();
            return;
        default: // 6, 8-11 and anything past 13 only advance the step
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
    CCScene *pScene = MenuLayer::scene();
    CCDirector::sharedDirector()->replaceScene(pScene);
    return;
}

const char* LoadingLayer::getLoadingString() {

	switch (rand() % 10) {
    case 1: return "Listen to the music to help time your jumps";
    case 2: return "Back for more are ya?";
    case 3: return "Use practice mode to learn the layout of a level";
    case 4: return "Build your own levels using the level editor";
    case 5: return "Go online to play other players levels!";
	case 6: return "If at first you don\'t succeed, try, try again...";
    case 7: return "Can you beat them all?";
	case 8: return "Customize your character\'s icon and color!";
    case 9: return "You can download all songs from the level select page!";
    default: return "Unlock new icons and colors by completing achievements!";    
    }
}

