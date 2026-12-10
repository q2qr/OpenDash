#include "ShareLevelSettingsLayer.h"
#include "GJGameLevel.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;
USING_NS_CC_EXT;

// The level's password value: 0 = no copy, 1 = free copy, -1 = password wanted but not entered yet,
// otherwise 10000 + the entered 4-digit password.

// 0x2f0370
ShareLevelSettingsLayer::~ShareLevelSettingsLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x269700 (members 0x1a8-0x1b8 are not initialised by create; init sets them)
ShareLevelSettingsLayer* ShareLevelSettingsLayer::create(GJGameLevel* level)
{
	ShareLevelSettingsLayer* pRet = new ShareLevelSettingsLayer();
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

// 0x268bf0
bool ShareLevelSettingsLayer::init(GJGameLevel* level)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_level = level;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 220));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Settings", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 110.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(ShareLevelSettingsLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 180.0f + 5.0f, winSize.height * 0.5f + 110.0f - 5.0f)));

	m_passwordLabel = CCLabelBMFont::create("", "goldFont.fnt");
	m_internalLayer->addChild(m_passwordLabel);
	m_passwordLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 110.0f + 80.0f));
	m_passwordLabel->setScale(0.6f);

	// allow copy
	CCSprite* copyOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* copyOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	copyOn->setScale(0.8f);
	copyOff->setScale(0.8f);
	CCPoint copyPos = ccp(winSize.width * 0.5f - 140.0f, winSize.height * 0.5f + 45.0f);
	CCMenuItemToggler* copyToggler = CCMenuItemToggler::create(copyOn, copyOff, this, menu_selector(ShareLevelSettingsLayer::onCopyable));
	copyToggler->toggle(m_level->getPassword() == 0);
	m_buttonMenu->addChild(copyToggler);
	copyToggler->setPosition(m_buttonMenu->convertToNodeSpace(copyPos));
	copyToggler->setSizeMult(1.5f);

	CCLabelBMFont* copyLabel = CCLabelBMFont::create("Allow Copy", "bigFont.fnt");
	m_internalLayer->addChild(copyLabel);
	copyLabel->setAnchorPoint(ccp(0, 0.5f));
	copyLabel->setPosition(copyPos + ccp(copyOn->getContentSize().width * 0.5f * 0.8f + 8.0f, 0));
	if (copyLabel->getContentSize().width > 120.0f)
		copyLabel->setScale(120.0f / copyLabel->getContentSize().width);
	copyLabel->setScale(copyLabel->getScale() > 0.5f ? 0.5f : copyLabel->getScale());

	// requires password
	CCSprite* passOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* passOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	passOn->setScale(0.8f);
	passOff->setScale(0.8f);
	CCPoint passPos = ccp(winSize.width * 0.5f + 40.0f, copyPos.y);
	m_passwordToggler = CCMenuItemToggler::create(passOff, passOn, this, menu_selector(ShareLevelSettingsLayer::onPassword));
	m_passwordToggler->toggle(m_level->getPassword() != 0 && m_level->getPassword() != 1);
	m_buttonMenu->addChild(m_passwordToggler);
	m_passwordToggler->setPosition(m_buttonMenu->convertToNodeSpace(passPos));
	m_passwordToggler->setSizeMult(1.5f);

	m_passwordTitle = CCLabelBMFont::create("Requires\nPassword", "bigFont.fnt");
	m_internalLayer->addChild(m_passwordTitle);
	m_passwordTitle->setAnchorPoint(ccp(0, 0.5f));
	m_passwordTitle->setPosition(passPos + ccp(passOn->getContentSize().width * 0.5f * 0.8f + 8.0f, 0));
	if (m_passwordTitle->getContentSize().width > 120.0f)
		m_passwordTitle->setScale(120.0f / m_passwordTitle->getContentSize().width);
	m_passwordTitle->setScale(m_passwordTitle->getScale() > 0.5f ? 0.5f : m_passwordTitle->getScale());

	m_editPasswordBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Enter Password", 200, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 30.0f), nullptr, this, menu_selector(ShareLevelSettingsLayer::onEditPassword));
	m_buttonMenu->addChild(m_editPasswordBtn);
	m_editPasswordBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 110.0f + 35.0f)));

	updateSettingsState();
	return true;
}

// 0x268710
void ShareLevelSettingsLayer::updateSettingsState()
{
	bool hasCopy = m_level->getPassword() != 0;
	if (!hasCopy)
		m_passwordToggler->toggle(false);
	m_passwordToggler->setEnabled(hasCopy);

	ccColor3B color = hasCopy ? ccc3(255, 255, 255) : ccc3(166, 166, 166);
	static_cast<CCSprite*>(m_passwordToggler->getNormalButton()->getNormalImage())->setColor(color);
	static_cast<CCSprite*>(m_passwordToggler->getSelectedButton()->getNormalImage())->setColor(color);
	m_passwordTitle->setColor(color);

	m_editPasswordBtn->setVisible(m_level->getPassword() != 0 && m_level->getPassword() != 1);

	const char* text;
	if (m_level->getPassword() == -1)
	{
		text = "Tap to Enter a Password";
	}
	else if (m_level->getPassword() == 0 || m_level->getPassword() == 1)
	{
		text = "";
	}
	else
	{
		// the stored value is 10000 + password; drop the leading "1"
		std::string pass = CCString::createWithFormat("%i", m_level->getPassword())->getCString();
		pass = pass.substr(1);
		text = CCString::createWithFormat("Password: %s", pass.c_str())->getCString();
	}
	m_passwordLabel->setString(text);
}

// 0x268a20
void ShareLevelSettingsLayer::numberInputClosed(NumberInputLayer* layer)
{
	m_level->setPassword(atoi(layer->getNumberString().c_str()) + 10000);
	updateSettingsState();
}

// 0x268af0
void ShareLevelSettingsLayer::onPassword(CCObject* sender)
{
	if (m_level->getPassword() == 1)
		m_level->setPassword(-1);
	else
		m_level->setPassword(1);
	updateSettingsState();
}

// 0x268b70
void ShareLevelSettingsLayer::onCopyable(CCObject* sender)
{
	if (m_level->getPassword() == 0)
		m_level->setPassword(1);
	else
		m_level->setPassword(0);
	updateSettingsState();
}

// 0x266af0
void ShareLevelSettingsLayer::onEditPassword(CCObject* sender)
{
	NumberInputLayer* layer = NumberInputLayer::create();
	layer->setMaxNumbers(6);
	layer->setDelegate(this);
	layer->show();
}

// 0x266a40
void ShareLevelSettingsLayer::onClose(CCObject* sender)
{
	if (m_level->getPassword() == -1)
		m_level->setPassword(1);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x266ac0
void ShareLevelSettingsLayer::keyBackClicked()
{
	onClose(nullptr);
}
