#include "MyLevelsLayer.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "GameManager.h"
#include "GameLevelManager.h"
#include "LocalLevelManager.h"
#include "CustomListView.h"
#include "GJListLayer.h"
#include "TextArea.h"
#include "CreatorLayer.h"
#include "EditLevelLayer.h"
USING_NS_CC;

MyLevelsLayer::~MyLevelsLayer()
{
	CCLog("My levels released!");
}

CCScene* MyLevelsLayer::scene()
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(MyLevelsLayer::create());
	return scene;
}

bool MyLevelsLayer::init()
{
	if (!CCLayer::init())
		return false;

	setKeypadEnabled(true);
	GameManager::sharedState()->setReturnToSearch(false);
	GameManager::sharedState()->setLastScene(LastGameScene::EditorLevels);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* bg = CCSprite::create("GJ_gradientBG.png");
	bg->setAnchorPoint(ccp(0, 0));
	addChild(bg, -2);
	bg->setScaleX((winSize.width + 10.0f) / bg->getTextureRect().size.width);
	bg->setScaleY((winSize.height + 10.0f) / bg->getTextureRect().size.height);
	bg->setPosition(ccp(-5, -5));
	bg->setColor(ccc3(0, 102, 255));

	setupLevelBrowser();

	CCMenu* newMenu = CCMenu::create();
	addChild(newMenu);
	CCSprite* newSpr = CCSprite::createWithSpriteFrameName("GJ_newBtn_001.png");
	newMenu->addChild(CCMenuItemSpriteExtra::create(newSpr, nullptr, this, menu_selector(MyLevelsLayer::onNew)));
	// the binary positions the menu twice; the second position wins
	newMenu->setPosition(ccp(winSize.width * 0.5f, (winSize.height - 220.0f) * 0.5f - 4.0f));
	float offset = newSpr->getTextureRect().size.width * 0.5f + 4.0f;
	newMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() - offset, CCDirector::sharedDirector()->getScreenTop() - offset));

	CCSprite* sideArtL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtL->setAnchorPoint(ccp(0, 0));
	sideArtL->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	addChild(sideArtL, 1);

	CCSprite* sideArtR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtR->setAnchorPoint(ccp(1.0f, 0));
	sideArtR->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	sideArtR->setFlipX(true);
	addChild(sideArtR, 1);

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(MyLevelsLayer::onBack));
	backBtn->setSizeMult(2.0f);
	CCMenu* backMenu = CCMenu::create(backBtn, nullptr);
	addChild(backMenu, 1);
	backMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));

	return true;
}

void MyLevelsLayer::setupLevelBrowser()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCArray* levels = LocalLevelManager::sharedState()->getLocalLevels();
	CustomListView* listView = CustomListView::create(levels, 220.0f, 356.0f, 0, kBoomListTypeLevel);
	GJListLayer* list = GJListLayer::create(listView, "My Levels", ccc4(191, 114, 62, 255), 356.0f, 220.0f);
	addChild(list);
	list->setPosition(ccp((winSize.width - 356.0f) * 0.5f, (winSize.height - 220.0f) * 0.5f - 10.0f + 5.0f));

	if (levels->count() == 0)
	{
		TextArea* text = TextArea::create("Tap <cg>New</c> to create a <cl>level</c>!", 600.0f, 0, ccp(0.5f, 1.0f), "bigFont.fnt");
		text->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 10.0f));
		text->setScale(0.6f);
		addChild(text);
	}
}

void MyLevelsLayer::keyBackClicked()
{
	onBack(nullptr);
}

void MyLevelsLayer::onBack(CCObject*)
{
	setKeypadEnabled(false);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, CreatorLayer::scene()));
}

void MyLevelsLayer::onNew(CCObject*)
{
	GameManager::sharedState()->setLastScene(LastGameScene::EditorLevels);
	GJGameLevel* level = GameLevelManager::sharedState()->createNewLevel();
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(level)));
}
