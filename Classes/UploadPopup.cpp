#include "UploadPopup.h"
#include "EditLevelLayer.h"
#include "MyLevelsLayer.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "LoadingCircle.h"
#include "TextArea.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x1f8770)
UploadPopup::UploadPopup()
{
	m_level = nullptr;
	m_textArea = nullptr;
	m_loadingCircle = nullptr;
	m_backBtn = nullptr;
}

// 0x267160
UploadPopup::~UploadPopup()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_level);
	if (GameLevelManager::sharedState()->getUpDelegate() && GameLevelManager::sharedState()->getUpDelegate() == this)
		GameLevelManager::sharedState()->setUpDelegate(nullptr);
}

// 0x268530
UploadPopup* UploadPopup::create(GJGameLevel* level)
{
	UploadPopup* pRet = new UploadPopup();
	if (pRet && pRet->init(level))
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

// 0x267ef0
bool UploadPopup::init(GJGameLevel* level)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_level = level;
	m_level->retain();
	setTouchEnabled(true);
	setKeypadEnabled(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio(-501);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("square04_001.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setColor(ccc3(0, 0, 0));
	bg->setContentSize(CCSize(420, 300));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "goldFont.fnt");
	m_internalLayer->addChild(nameLabel);
	nameLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 150.0f - 25.0f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	m_textArea = TextArea::create("Please wait, uploading level...", "chatFont.fnt", 1.0f, 400.0f, ccp(0.5f, 1.0f), 20.0f, false);
	m_internalLayer->addChild(m_textArea);
	m_textArea->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 30.0f));

	m_controlTouchID = -1;

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->show();
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 20.0f));

	if (m_level->getIsUploaded())
	{
		// NOTE: the binary calls this before m_backBtn exists, and levelUploadFinished uses m_backBtn.
		// EditLevelLayer::onShare never opens the share popup for an uploaded level.
		levelUploadFinished(m_level);
		m_textArea->setString("Level already uploaded");
	}
	else
	{
		GameLevelManager::sharedState()->setUpDelegate(this);
		GameLevelManager::sharedState()->uploadLevel(m_level);
	}

	m_backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(UploadPopup::onBack));
	m_buttonMenu->addChild(m_backBtn);
	m_backBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + 40.0f, CCDirector::sharedDirector()->getScreenTop() - 40.0f)));

	return true;
}

// 0x266bd0
void UploadPopup::show()
{
	CCNode* parent = m_targetScene;
	if (!parent)
		parent = CCDirector::sharedDirector()->getRunningScene();
	if (m_zOrderPriority == 0)
		m_zOrderPriority = 105;
	parent->addChild(this, m_zOrderPriority);
	setVisible(true);
}

// 0x266a30: empty in the binary
void UploadPopup::keyBackClicked()
{
}

// 0x266b60
void UploadPopup::onClose(CCObject* sender)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x266d40
void UploadPopup::onBack(CCObject* sender)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, MyLevelsLayer::scene()));
}

// 0x266f90
void UploadPopup::levelUploadFinished(GJGameLevel* level)
{
	CCSprite* icon = CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png");
	icon->setScale(1.5f);
	icon->setPosition(m_loadingCircle->getCircle()->getPosition());
	m_internalLayer->addChild(icon);
	m_loadingCircle->fadeAndRemove();
	m_textArea->setString("Upload Complete");

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Back"), nullptr, this, menu_selector(UploadPopup::onReturnToLevel));
	m_buttonMenu->addChild(backBtn);
	backBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 150.0f + 25.0f)));

	m_backBtn->setVisible(false);
	m_backBtn->setEnabled(false);
}

// 0x266dd0
void UploadPopup::levelUploadFailed(GJGameLevel* level)
{
	CCSprite* icon = CCSprite::createWithSpriteFrameName("exMark_001.png");
	icon->setPosition(m_loadingCircle->getCircle()->getPosition());
	m_internalLayer->addChild(icon);
	m_loadingCircle->fadeAndRemove();
	m_textArea->setString("Upload Failed. Please try again later.");

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Close"), nullptr, this, menu_selector(UploadPopup::onClose));
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 150.0f + 25.0f)));

	m_backBtn->setVisible(false);
	m_backBtn->setEnabled(false);
}

// 0x2673d0
void UploadPopup::onReturnToLevel(CCObject* sender)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(m_level)));
	if (!GameManager::sharedState()->getPlayerUserID() && !GameManager::sharedState()->getPlayerScoreValid())
	{
		GameLevelManager::sharedState()->updateUserScore();
	}
}
