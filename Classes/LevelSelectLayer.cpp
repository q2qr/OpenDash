// Partially decompiled by ProjectReversio: https://github.com/ProjectReversio/GeometryDash/blob/master/GeometryDash/Classes/LevelSelectLayer.cpp
#include "LevelSelectLayer.h"

#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "MenuLayer.h"
#include "GameManager.h"
#include <cmath>
#include "BoomScrollLayer.h"
#include "GameLevelManager.h"
#include "LevelPage.h"
#include "LevelTools.h"
#include "SongsLayer.h"
#include "ExtendedLayer.h"
USING_NS_CC;

LevelSelectLayer::LevelSelectLayer()
{
    m_windowWidth = 0.0f;
    m_background = NULL;
    m_ground = NULL;
    m_scrollLayer = NULL;
    unk_0x120 = 0;
}

CCScene* LevelSelectLayer::scene(int page)
{
    // 'scene' is an autorelease object
    CCScene* scene = CCScene::create();
    
    AppDelegate* pApp = AppDelegate::get();
    pApp->setScenePointer(scene);
    
    // 'layer' is an autorelease object
    LevelSelectLayer* layer = LevelSelectLayer::create(page);
    
    // add layer as a child to scene
    scene->addChild(layer);
    
    // return the scene
    return scene;
}

LevelSelectLayer* LevelSelectLayer::create(int page)
{
    LevelSelectLayer* pRet = new LevelSelectLayer();
    if (pRet && pRet->init(page))
    {
        pRet->autorelease();
        return pRet;
    }
    else
    {
        delete pRet;
        pRet = NULL;
        return NULL;
    }
}

bool LevelSelectLayer::init(int page)
{
	if (!CCLayer::init())
		return false;

	this->setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_background = CCSprite::create("GJ_gradientBG.png");
	m_background->setAnchorPoint(CCPoint(0.0f, 0.0f));
	this->addChild(m_background, -2);
	m_background->setScaleX((winSize.width + 10.0f) / m_background->getTextureRect().size.width);
	m_background->setScaleY((winSize.height + 10.0f) / m_background->getTextureRect().size.height);
	m_background->setPosition(CCPoint(-5.0f, -5.0f));
	m_background->setColor(ccc3(40, 125, 255));

	// ground
	CCLayer* groundLayer = CCLayer::create();
	this->addChild(groundLayer, 0);

	m_ground = CCSprite::create(GameManager::sharedState()->getGTexture(GameManager::sharedState()->getLoadedGIdx()));
	ccTexParams texParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_ground->getTexture()->setTexParameters(&texParams);
	groundLayer->addChild(m_ground, 2);
	m_ground->setAnchorPoint(ccp(0.0f, 1.0f));
	m_ground->setScale(CCDirector::sharedDirector()->getScreenScaleFactorMax());
	m_ground->setColor(ccc3(0, 102, 255));

	CCRect groundRect = m_ground->getTextureRect();
	int cols = ceilf(winSize.width / groundRect.size.width) + 1.0;
	groundRect.size.width = groundRect.size.width * cols;
	m_ground->setTextureRect(groundRect);

	float refYPos = (winSize.height * 0.5f) - 110.0f;
	if (refYPos > groundRect.size.height)
		refYPos = groundRect.size.height;

	m_ground->setPosition(ccp(0.0f, refYPos));

	CCSprite* lineSprite = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	groundLayer->addChild(lineSprite, 3);
	lineSprite->setPosition(CCPoint(winSize.width * 0.5f, refYPos));
	ccBlendFunc lineBlendFunc = { GL_SRC_ALPHA, GL_ONE };
	lineSprite->setBlendFunc(lineBlendFunc);
	lineSprite->setOpacity(200);

	CCSprite* leftShadow = CCSprite::createWithSpriteFrameName("groundSquareShadow_001.png");
    leftShadow->setAnchorPoint(ccp(0.0f, 1.0f));
	leftShadow->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, refYPos));
    groundLayer->addChild(leftShadow, 3);
    
    CCSprite* rightShadow = CCSprite::createWithSpriteFrameName("groundSquareShadow_001.png");
    rightShadow->setAnchorPoint(ccp(1.0f, 1.0f));
	rightShadow->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, refYPos));
    groundLayer->addChild(rightShadow, 3);
    rightShadow->setFlipX(true);
	
    leftShadow->setOpacity(100);
    rightShadow->setOpacity(100);

	leftShadow->setScaleX(0.7f);
	rightShadow->setScaleX(0.7f);
    
	ccBlendFunc shadowBlendFunc = { GL_DST_COLOR, GL_ONE_MINUS_SRC_ALPHA };
	leftShadow->setBlendFunc(shadowBlendFunc);
	rightShadow->setBlendFunc(shadowBlendFunc);

    CCSprite* topBar = CCSprite::createWithSpriteFrameName("GJ_topBar_001.png");
    topBar->setAnchorPoint(CCPoint(0.5f, 1.0f));
	topBar->setPosition(CCPoint(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenTop() + 1.0f));
    this->addChild(topBar, 1);
    
    CCSprite* sideArtLeft = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
    sideArtLeft->setAnchorPoint(CCPoint(0.0f, 0.0f));
	sideArtLeft->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
    this->addChild(sideArtLeft, 1);
    
    CCSprite* sideArtRight = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
    sideArtRight->setAnchorPoint(CCPoint(1.0f, 0.0f));
	sideArtRight->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	int i = 1;
    sideArtRight->setFlipX(true);
    this->addChild(sideArtRight, 1);

    CCArray* pages = CCArray::create();
	do {
		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(i);
		i++;
		pages->addObject(LevelPage::create(level));
    } while (i != 17); // 1.8: 16 main levels
    
    // coming soon!
    CCLayer* csLayer = CCLayer::create();
    CCLabelBMFont* csLabel = CCLabelBMFont::create("Coming Soon!", "bigFont.fnt");
    csLabel->setPosition(ccp(winSize.width * 0.5f, (winSize.height * 0.5f) + 50.0f));
    csLayer->addChild(csLabel);
    pages->addObject(csLayer);
    
	m_scrollLayer = BoomScrollLayer::create(pages, 0, pages->count() > 3);
	this->addChild(m_scrollLayer);
	m_scrollLayer->setPagesIndicatorPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 15.0f));
	m_windowWidth = winSize.width;
	m_scrollLayer->getInternalLayer()->setDelegate(this);

	if (page == 0) {
		this->scrollLayerMoved(CCPointZero);
	}
	else {
		if (page == 16)
			m_scrollLayer->instantMoveToPage(15);
		m_scrollLayer->instantMoveToPage(page);
	}

    CCLabelBMFont* downloadTxt = CCLabelBMFont::create("Download the soundtracks", "bigFont.fnt");
    downloadTxt->setScale(0.5f);
    CCMenuItemSpriteExtra* downloadExtra = CCMenuItemSpriteExtra::create(downloadTxt, NULL, this, menu_selector(LevelSelectLayer::onDownload));
    downloadExtra->setSizeMult(2.0f);
    
    CCMenu* downloadMenu = CCMenu::create(downloadExtra, NULL);
    this->addChild(downloadMenu);
	downloadMenu->setPosition(CCPoint(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 35.0f));
    
    CCMenu* arrowsMenu = CCMenu::create();
    this->addChild(arrowsMenu, 5);
    
    CCSprite* leftBtnSprite = CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
    leftBtnSprite->setFlipX(true);
    CCMenuItemSpriteExtra* leftBtn = CCMenuItemSpriteExtra::create(leftBtnSprite, NULL, this, menu_selector(LevelSelectLayer::onPrev));
    arrowsMenu->addChild(leftBtn);
    leftBtn->setSizeMult(2.0f);
	leftBtn->setPosition(arrowsMenu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 25.0f, winSize.height * 0.5f)));
    
    CCSprite* rightBtnSprite = CCSprite::createWithSpriteFrameName("navArrowBtn_001.png");
    CCMenuItemSpriteExtra* rightBtn = CCMenuItemSpriteExtra::create(rightBtnSprite, NULL, this, menu_selector(LevelSelectLayer::onNext));
    arrowsMenu->addChild(rightBtn);
    rightBtn->setSizeMult(2.0f);
	rightBtn->setPosition(arrowsMenu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenRight() - 25.0f, winSize.height * 0.5f)));
    
    CCSprite* backBtnSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
    CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(backBtnSprite, NULL, this, menu_selector(LevelSelectLayer::onBack));
    backBtn->setSizeMult(2.0f);
    CCMenu* backMenu = CCMenu::create(backBtn, NULL);
    this->addChild(backMenu, 1);
	backMenu->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 25.0f, CCDirector::sharedDirector()->getScreenTop() - 22.0f));

    CCMenu* infoMenu = CCMenu::create();
    this->addChild(infoMenu);
    
    CCSprite* infoBtnSprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
    CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(infoBtnSprite, NULL, this, menu_selector(LevelSelectLayer::onInfo));
    infoBtn->setSizeMult(2.0f);
    infoMenu->addChild(infoBtn);
	infoMenu->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenRight() - 20.0f, CCDirector::sharedDirector()->getScreenTop() - 20.0f));

    return true;
}

void LevelSelectLayer::onDownload(CCObject* sender)
{
	SongsLayer* layer = SongsLayer::create();
	getParent()->addChild(layer, 100);
	layer->showLayer(false);
}

void LevelSelectLayer::onBack(CCObject* sender)
{
	this->setKeypadEnabled(false);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, MenuLayer::scene()));
}

void LevelSelectLayer::keyBackClicked()
{
	onBack(nullptr);
}

void LevelSelectLayer::onInfo(CCObject* sender)
{
	int pageNum = m_scrollLayer->getRelativePageForNum(m_scrollLayer->getCurrentScreen());
	if (pageNum != m_scrollLayer->getTotalPages() + -1)
		((LevelPage*)m_scrollLayer->getPage(pageNum))->onInfo(nullptr);
}

void LevelSelectLayer::onPrev(CCObject* sender)
{
    m_scrollLayer->quickUpdate();
    
    int currentPage = m_scrollLayer->getCurrentScreen();
    m_scrollLayer->moveToPage(currentPage - 1);
}

void LevelSelectLayer::onNext(CCObject* sender)
{
    m_scrollLayer->quickUpdate();
    
    int currentPage = m_scrollLayer->getCurrentScreen();
    m_scrollLayer->moveToPage(currentPage + 1);
}

ccColor3B LevelSelectLayer::colorForPage(int page)
{
	if (page > 8)
		return colorForPage(page % 9);

	switch (page) {
	default:
	case 0: return GameManager::sharedState()->colorForIdx(5);
	case 1: return GameManager::sharedState()->colorForIdx(7);
	case 2: return GameManager::sharedState()->colorForIdx(8);
	case 3: return GameManager::sharedState()->colorForIdx(9);
	case 4: return GameManager::sharedState()->colorForIdx(10);
	case 5: return GameManager::sharedState()->colorForIdx(11);
	case 6: return GameManager::sharedState()->colorForIdx(1);
	case 7: return GameManager::sharedState()->colorForIdx(3);
	case 8: return GameManager::sharedState()->colorForIdx(4);
	}
}

ccColor3B LevelSelectLayer::getColorValue(int page1, int page2, float progress)
{
	float t = progress / 0.6666667f - 0.2f;
	if (t >= 1.0f)
		t = 1.0f;
	t = MAX(t, 0.0f);

	ccColor3B col1 = colorForPage(page1);
	ccColor3B col2 = colorForPage(page2);

	ccColor3B ret;
	ret.r = (int)(col1.r * (1.0f - t) + col2.r * t);
	ret.g = (int)(col1.g * (1.0f - t) + col2.g * t);
	ret.b = (int)(col1.b * (1.0f - t) + col2.b * t);
	return ret;
}

void LevelSelectLayer::scrollLayerMoved(CCPoint pos)
{
	float pageFloat = -pos.x / m_windowWidth;
	while (pageFloat < 0.0f)
		pageFloat += 17.0f;

	int page = (int)floor(pageFloat);
	int page1 = page % 17;
	int page2 = page1 + 1;
	if (page2 == 17)
		page2 = 0;

	ccColor3B col = getColorValue(page1, page2, pageFloat - page);
	m_background->setColor(col);
	m_ground->setColor(ccc3(col.r * 0.8f, col.g * 0.8f, col.b * 0.8f));
}