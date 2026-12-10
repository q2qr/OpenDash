#include "UploadActionPopup.h"
#include "TextArea.h"
#include "LoadingCircle.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x3f41e0)
UploadActionPopup::UploadActionPopup()
{
	m_delegate = nullptr;
	m_textArea = nullptr;
	m_loadingCircle = nullptr;
	m_closeBtn = nullptr;
}

// 0x3ebb90
UploadActionPopup::~UploadActionPopup()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x3f41e0
UploadActionPopup* UploadActionPopup::create(UploadPopupDelegate* delegate, std::string text)
{
	UploadActionPopup* pRet = new UploadActionPopup();
	if (pRet && pRet->init(delegate, text)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x3f3cc0
bool UploadActionPopup::init(UploadPopupDelegate* delegate, std::string text)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_delegate = delegate;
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

	m_textArea = TextArea::create(text, "chatFont.fnt", 1.0f, 400.0f, ccp(0.5f, 1.0f), 20.0f, false);
	m_internalLayer->addChild(m_textArea);
	m_textArea->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 20.0f));
	m_textArea->setScale(0.8f);

	m_controlTouchID = -1;

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(false);
	m_loadingCircle->setScale(0.7f);
	m_loadingCircle->show();
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 14.0f));

	CCSprite* closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
	closeSpr->setScale(0.8f);
	m_closeBtn = CCMenuItemSpriteExtra::create(closeSpr, nullptr, this, menu_selector(UploadActionPopup::onClose));
	m_closeBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(m_closeBtn);
	m_closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 100.0f + 5.0f, winSize.height * 0.5f + 50.0f - 5.0f)));
	return true;
}

// 0x3f4930
void UploadActionPopup::showSuccessMessage(std::string text)
{
	CCSprite* icon = CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png");
	icon->setScale(1.5f);
	icon->setPosition(m_loadingCircle->getCircle()->getPosition());
	m_internalLayer->addChild(icon);
	m_loadingCircle->fadeAndRemove();
	m_textArea->setString(text);
}

// 0x3f4ee0
void UploadActionPopup::showFailMessage(std::string text)
{
	CCSprite* icon = CCSprite::createWithSpriteFrameName("exMark_001.png");
	icon->setPosition(m_loadingCircle->getCircle()->getPosition());
	m_internalLayer->addChild(icon);
	m_loadingCircle->fadeAndRemove();
	m_textArea->setString(text);
}

// 0x3f5400
void UploadActionPopup::onClose(CCObject* sender)
{
	if (m_delegate) {
		m_delegate->onClosePopup(this);
		return;
	}
	closePopup();
}

// 0x3f5450
void UploadActionPopup::keyBackClicked()
{
	onClose(nullptr);
}

// 0x3f52c0
void UploadActionPopup::closePopup()
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}
