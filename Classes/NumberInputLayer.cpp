#include "NumberInputLayer.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x24ce80)
NumberInputLayer::NumberInputLayer()
{
	m_doneButton = nullptr;
	m_minNumbers = 4;
	m_maxNumbers = 4;
	m_delegate = nullptr;
}

// 0x24cd50: only destroys m_numberString
NumberInputLayer::~NumberInputLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x24ce80
NumberInputLayer* NumberInputLayer::create()
{
	NumberInputLayer* pRet = new NumberInputLayer();
	if (pRet && pRet->init())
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

// 0x24d130
bool NumberInputLayer::init()
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(270, 270));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Enter Password", "goldFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 135.0f - 16.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.6f);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(NumberInputLayer::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 135.0f + 10.0f, winSize.height * 0.5f + 135.0f - 10.0f)));

	// 3x4 keypad: 1-9, then "<" (tag 10), "0" (tag 0), "OK" (tag 12)
	float top = winSize.height * 0.5f + 50.0f;
	for (int i = 1; i <= 12; i++)
	{
		const char* text;
		int tag;
		if (i <= 9)
		{
			text = CCString::createWithFormat("%i", i)->getCString();
			tag = i;
		}
		else if (i == 10)
		{
			text = "<";
			tag = 10;
		}
		else if (i == 11)
		{
			text = "0";
			tag = 0;
		}
		else
		{
			text = "OK";
			tag = 12;
		}

		CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(ButtonSprite::create(text, 30, 30, 1.0f, true, "bigFont.fnt", "GJ_button_01.png", 40.0f), nullptr, this, menu_selector(NumberInputLayer::onNumber));
		btn->setTag(tag);
		m_buttonMenu->addChild(btn);

		float y;
		if (i > 9)
			y = top - 150.0f;
		else if (i > 6)
			y = top - 100.0f;
		else if (i > 3)
			y = top - 50.0f;
		else
			y = top;

		float x = winSize.width * 0.5f;
		if (i % 3 == 0)
			x += 60.0f;
		else if (i % 3 == 1)
			x -= 60.0f;

		if (i == 12)
			m_doneButton = btn;
		btn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(x, y)));
	}

	m_numberLabel = CCLabelBMFont::create("", "bigFont.fnt");
	m_numberLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 95.0f));
	m_internalLayer->addChild(m_numberLabel);
	m_numberLabel->setScale(0.8f);

	updateNumberState();
	return true;
}

// 0x24cbf0
void NumberInputLayer::onClose(CCObject* sender)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x24cc70
void NumberInputLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x24cca0
void NumberInputLayer::registerWithTouchDispatcher()
{
	int prio = -501;
	if (CCDirector::sharedDirector()->getTouchDispatcher()->getForcePrio())
		prio = CCDirector::sharedDirector()->getTouchDispatcher()->getTargetPrio() - 1;
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, prio, true);
}

// 0x24cfc0
void NumberInputLayer::updateNumberState()
{
	int length = (int)m_numberString.length();
	ccColor3B color;
	bool enabled;
	if (length < m_minNumbers || length > m_maxNumbers)
	{
		color = ccc3(166, 166, 166);
		enabled = false;
	}
	else
	{
		color = ccc3(255, 255, 255);
		enabled = true;
	}
	static_cast<ButtonSprite*>(m_doneButton->getNormalImage())->setColor(color);
	m_doneButton->setEnabled(enabled);
	m_numberLabel->setString(m_numberString.c_str());
}

// 0x24d0a0
void NumberInputLayer::inputNumber(int number)
{
	if ((unsigned int)m_maxNumbers > m_numberString.length())
	{
		m_numberString += CCString::createWithFormat("%i", number)->getCString();
		updateNumberState();
	}
}

// 0x24d870
void NumberInputLayer::deleteLast()
{
	if (m_numberString.length() == 0)
		return;
	m_numberString = m_numberString.substr(0, m_numberString.length() - 1);
	updateNumberState();
}

// 0x24d940
void NumberInputLayer::onDone(CCObject* sender)
{
	if (m_delegate)
		m_delegate->numberInputClosed(this);
	onClose(nullptr);
}

// 0x24d990
void NumberInputLayer::onNumber(CCObject* sender)
{
	int tag = static_cast<CCNode*>(sender)->getTag();
	if (tag == 10)
		deleteLast();
	else if (tag == 12)
		onDone(nullptr);
	else
		inputNumber(tag);
}
