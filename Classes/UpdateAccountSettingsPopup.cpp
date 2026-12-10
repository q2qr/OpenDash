#include "UpdateAccountSettingsPopup.h"
#include "GJAccountSettingsLayer.h"
#include "GJAccountManager.h"
#include "TextArea.h"
#include "LoadingCircle.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x3f3990); m_settingsLayer is not set here
UpdateAccountSettingsPopup::UpdateAccountSettingsPopup()
{
	m_updated = false;
	m_textArea = nullptr;
	m_loadingCircle = nullptr;
	m_closeBtn = nullptr;
}

// 0x3ec5b0
UpdateAccountSettingsPopup::~UpdateAccountSettingsPopup()
{
	if (GJAccountManager::sharedState()->getSettingsDelegate() == this)
		GJAccountManager::sharedState()->setSettingsDelegate(nullptr);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x3f3990
UpdateAccountSettingsPopup* UpdateAccountSettingsPopup::create(GJAccountSettingsLayer* layer, int messageSetting, int friendRequestSetting, std::string youtube)
{
	UpdateAccountSettingsPopup* pRet = new UpdateAccountSettingsPopup();
	if (pRet && pRet->init(layer, messageSetting, friendRequestSetting, youtube)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x3f33c0
bool UpdateAccountSettingsPopup::init(GJAccountSettingsLayer* layer, int messageSetting, int friendRequestSetting, std::string youtube)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_settingsLayer = layer;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square02.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setContentSize(CCSize(200.0f, 100.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	m_textArea = TextArea::create("Updating...", "chatFont.fnt", 1.0f, 400.0f, ccp(0.5f, 1.0f), 20.0f, false);
	m_internalLayer->addChild(m_textArea);
	m_textArea->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 20.0f));
	m_textArea->setScale(0.8f);

	m_controlTouchID = -1;

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->show();
	m_loadingCircle->setScale(0.7f);
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 10.0f));

	GJAccountManager::sharedState()->setSettingsDelegate(this);
	bool started = GJAccountManager::sharedState()->updateAccountSettings(messageSetting, friendRequestSetting, youtube);

	CCSprite* closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
	closeSpr->setScale(0.6f);
	m_closeBtn = CCMenuItemSpriteExtra::create(closeSpr, nullptr, this, menu_selector(UpdateAccountSettingsPopup::onClose));
	m_closeBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(m_closeBtn);
	m_closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 100.0f + 5.0f, winSize.height * 0.5f + 50.0f - 5.0f)));

	if (!started)
		updateSettingsFailed();
	return true;
}

// 0x3f3300
void UpdateAccountSettingsPopup::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
	if (m_updated && m_settingsLayer) {
		m_settingsLayer->updateScoreValues();
		m_settingsLayer->onClose(nullptr);
	}
}

// 0x3f3390
void UpdateAccountSettingsPopup::keyBackClicked()
{
	onClose(nullptr);
}

// 0x3ed5f0
void UpdateAccountSettingsPopup::updateSettingsFinished()
{
	m_updated = true;
	CCSprite* icon = CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png");
	icon->setScale(1.5f);
	icon->setPosition(m_loadingCircle->getCircle()->getPosition());
	m_internalLayer->addChild(icon);
	m_loadingCircle->fadeAndRemove();
	m_textArea->setString("Account settings updated!");
}

// 0x3ed4d0
void UpdateAccountSettingsPopup::updateSettingsFailed()
{
	CCSprite* icon = CCSprite::createWithSpriteFrameName("exMark_001.png");
	icon->setPosition(m_loadingCircle->getCircle()->getPosition());
	m_internalLayer->addChild(icon);
	m_loadingCircle->fadeAndRemove();
	m_textArea->setString("Update Failed.");
}
