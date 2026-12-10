#include "SavedLevelsLayer.h"
#include "CreatorLayer.h"
#include "AppDelegate.h"
#include "GameManager.h"
#include "GameLevelManager.h"
#include "CustomListView.h"
#include "GJListLayer.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

bool SavedLevelsLayer::init()
{
	if (!CCLayer::init())
		return false;

	GameManager::sharedState()->setReturnToSearch(false);
	GameManager::sharedState()->setLastScene(LastGameScene::unk5);
	this->setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	
	CCSprite* bgSprite = CCSprite::create("GJ_gradientBG.png");
	bgSprite->setAnchorPoint(ccp(0.0f, 0.0f));
	this->addChild(bgSprite, -2);

	bgSprite->setScaleX((winSize.width + 10.0f) / bgSprite->getTextureRect().size.width);
	bgSprite->setScaleY((winSize.height + 10.0f) / bgSprite->getTextureRect().size.height);
	bgSprite->setPosition(ccp(-5, -5));
	bgSprite->setColor(ccc3(0, 102, 255));

	CCSprite* cornerArtL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	cornerArtL->setAnchorPoint(ccp(0, 0));
	cornerArtL->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1, CCDirector::sharedDirector()->getScreenBottom() - 1));
	this->addChild(cornerArtL, 1);

	CCSprite* cornerArtR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	cornerArtR->setAnchorPoint(ccp(1, 0));
	cornerArtR->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1, CCDirector::sharedDirector()->getScreenBottom() - 1));
	cornerArtR->setFlipX(true);
	this->addChild(cornerArtR, 1);

	this->setupLevelBrowser();

	CCSprite* backSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(backSpr, nullptr, this, menu_selector(SavedLevelsLayer::onBack));
	backBtn->setSizeMult(2.0f);
	CCMenu* backMenu = CCMenu::create(backBtn, 0);
	this->addChild(backMenu, 1);
	backMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24, CCDirector::sharedDirector()->getScreenTop() - 23));

	return true;
}

CCScene* SavedLevelsLayer::scene()
{
	// 0x1e9260
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(SavedLevelsLayer::create());
	return scene;
}

void SavedLevelsLayer::keyBackClicked()
{
	// 0x1e90c0
	onBack(nullptr);
}

void SavedLevelsLayer::onBack(cocos2d::CCObject* sender)
{
	// 0x1e9040
	setKeypadEnabled(false);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, CreatorLayer::scene()));
}

void SavedLevelsLayer::setupLevelBrowser()
{
	// 0x1e92c0
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCArray* levels = GameLevelManager::sharedState()->getSavedLevels();

	CustomListView* listView = CustomListView::create(levels, 220.0f, 356.0f, 0, kBoomListTypeLevel);
	GJListLayer* listLayer = GJListLayer::create(listView, "Saved Levels", ccc4(191, 114, 62, 255), 356.0f, 220.0f);
	addChild(listLayer);
	listLayer->setPosition(ccp((winSize.width - 356.0f) * 0.5f, (winSize.height - 220.0f) * 0.5f - 10.0f + 5.0f));

	if (levels->count() == 0)
	{
		TextArea* text = TextArea::create(" ", "bigFont.fnt", 1.0f, 600.0f, ccp(0.5f, 1.0f), 20.0f, false);
		text->setLineSpace(40.0f);
		text->setString("You have not <cg>downloaded</c> any <cl>levels</c> yet!");
		text->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 10.0f));
		text->setScale(0.6f);
		addChild(text);
	}
}