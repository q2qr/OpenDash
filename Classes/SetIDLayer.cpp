#include "SetIDLayer.h"
#include "GameObject.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x24bbd0)
SetIDLayer::SetIDLayer()
{
	m_idLabel = nullptr;
	m_object = nullptr;
}

// 0x2e5090: nothing beyond the base destructor
SetIDLayer::~SetIDLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x2e5820
SetIDLayer* SetIDLayer::create(GameObject* object)
{
	SetIDLayer* pRet = new SetIDLayer();
	if (pRet && pRet->init(object))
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

// 0x2e52e0
bool SetIDLayer::init(GameObject* object)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_object = object;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 180));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Set ID", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), nullptr, this, menu_selector(SetIDLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f));

	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f);

	m_idLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_idLabel);
	m_idLabel->setPosition(center);

	CCMenuItemSpriteExtra* downBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"), nullptr, this, menu_selector(SetIDLayer::onDown));
	m_buttonMenu->addChild(downBtn);
	downBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(center.x - 100.0f, center.y)));
	downBtn->setRotation(-90.0f);
	downBtn->setSizeMult(4.0f);

	CCMenuItemSpriteExtra* upBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"), nullptr, this, menu_selector(SetIDLayer::onUp));
	m_buttonMenu->addChild(upBtn);
	upBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(center.x + 100.0f, center.y)));
	upBtn->setRotation(90.0f);
	upBtn->setSizeMult(4.0f);

	updateID();
	return true;
}

// 0x2e5000
void SetIDLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x2e5050
void SetIDLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x2e5170
void SetIDLayer::updateID()
{
	m_idLabel->setString(CCString::createWithFormat("%i", m_object->getUniqueID())->getCString());
}

// 0x2e51f0
void SetIDLayer::onDown(CCObject* sender)
{
	m_object->setUniqueID(m_object->getUniqueID() > 1 ? m_object->getUniqueID() - 1 : 0);
	updateID();
}

// 0x2e5270
void SetIDLayer::onUp(CCObject* sender)
{
	m_object->setUniqueID(m_object->getUniqueID() + 1);
	updateID();
}
