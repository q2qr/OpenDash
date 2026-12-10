#include "SelectArtLayer.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x2b0fd0)
SelectArtLayer::SelectArtLayer()
{
	m_artSprites = nullptr;
	m_customButtons = nullptr;
	m_selected = 0;
	m_selectedCustom = 1;
	m_type = kSelectArtTypeBackground;
	m_delegate = nullptr;
}

// 0x295750
SelectArtLayer::~SelectArtLayer()
{
	CC_SAFE_RELEASE(m_artSprites);
	CC_SAFE_RELEASE(m_customButtons);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x2b0fd0
SelectArtLayer* SelectArtLayer::create(SelectArtType type)
{
	SelectArtLayer* pRet = new SelectArtLayer();
	if (pRet && pRet->init(type))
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

// 0x2b0610
bool SelectArtLayer::init(SelectArtType type)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_type = type;
	const char* title;
	int count;
	if (type != kSelectArtTypeBackground)
	{
		m_selected = GameManager::sharedState()->getLoadedGIdx();
		count = 11;
		title = "Select Ground";
	}
	else
	{
		m_selected = GameManager::sharedState()->getLoadedBGIdx();
		count = 13;
		title = "Select Background";
	}

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 180));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* titleLabel = CCLabelBMFont::create(title, "bigFont.fnt");
	titleLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(titleLabel);
	titleLabel->setScale(0.9f);

	m_artSprites = CCArray::create();
	m_artSprites->retain();

	CCArray* buttons = CCArray::create();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCPoint start = m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 22.5f + 5.0f));

	for (int i = 1; i <= count; i++)
	{
		const char* frame;
		if (m_type != kSelectArtTypeBackground)
			frame = CCString::createWithFormat("gIcon_%02d_001.png", i)->getCString();
		else
			frame = CCString::createWithFormat("bgIcon_%02d_001.png", i)->getCString();

		CCSprite* sprite = CCSprite::createWithSpriteFrameName(frame);
		m_artSprites->addObject(sprite);
		sprite->setScale(0.8f);

		CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(sprite, nullptr, this, menu_selector(SelectArtLayer::selectArt));
		btn->setTag(i);
		m_buttonMenu->addChild(btn);
		buttons->addObject(btn);

		// 7 per row, 45 apart
		int row = (i - 1) / 7;
		float y = floorf((float)row) * -45.0f;
		btn->setPosition(start + ccp((float)((i - 1) - row * 7) * 45.0f - 157.5f + 22.5f, y));
	}

	m_controlTouchID = -1;
	buttons->removeAllObjects();

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.0f),
		nullptr, this, menu_selector(SelectArtLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	okBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f)));

	selectArt(nullptr);

	if (m_type == kSelectArtTypeGround)
	{
		m_customButtons = CCArray::create();
		m_customButtons->retain();

		CCLabelBMFont* lineLabel = CCLabelBMFont::create("Line", "goldFont.fnt");
		lineLabel->setScale(0.7f);
		m_internalLayer->addChild(lineLabel);
		lineLabel->setPosition(ccp(winSize.width * 0.5f + 130.0f, winSize.height * 0.5f - 45.0f));

		ButtonSprite* spr1 = ButtonSprite::create("1", 20, 0, 0.4f, true, "bigFont.fnt", "GJ_button_04.png", 20.0f);
		CCMenuItemSpriteExtra* btn1 = CCMenuItemSpriteExtra::create(spr1, nullptr, this, menu_selector(SelectArtLayer::onSelectCustom));
		btn1->setTag(1);
		m_buttonMenu->addChild(btn1);
		m_customButtons->addObject(spr1);
		btn1->setPosition(m_buttonMenu->convertToNodeSpace(lineLabel->getPosition() + ccp(-23.0f, -25.0f)));

		ButtonSprite* spr2 = ButtonSprite::create("2", 20, 0, 0.4f, true, "bigFont.fnt", "GJ_button_04.png", 20.0f);
		CCMenuItemSpriteExtra* btn2 = CCMenuItemSpriteExtra::create(spr2, nullptr, this, menu_selector(SelectArtLayer::onSelectCustom));
		btn2->setTag(2);
		m_buttonMenu->addChild(btn2);
		m_customButtons->addObject(spr2);
		btn2->setPosition(m_buttonMenu->convertToNodeSpace(lineLabel->getPosition() + ccp(23.0f, -25.0f)));
	}
	return true;
}

// 0x295290
void SelectArtLayer::onSelectCustom(CCObject* sender)
{
	int custom = sender ? static_cast<CCNode*>(sender)->getTag() : m_selectedCustom;
	if (custom < 1)
		custom = 1;
	if (custom > 2)
		custom = 2;
	m_selectedCustom = custom;
	for (unsigned int i = 0; i < m_customButtons->count(); i++)
	{
		ButtonSprite* spr = static_cast<ButtonSprite*>(m_customButtons->objectAtIndex(i));
		spr->updateBGImage(m_selectedCustom == (int)(i + 1) ? "GJ_button_02.png" : "GJ_button_04.png");
	}
}

// 0x2b11d0
void SelectArtLayer::updateSelectedCustom(int custom)
{
	if (!m_customButtons)
		return;
	m_selectedCustom = custom;
	onSelectCustom(nullptr);
}

// 0x2951d0
void SelectArtLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
	if (m_delegate)
		m_delegate->selectArtClosed(this);
}

// 0x295230
void SelectArtLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x295360
void SelectArtLayer::selectArt(CCObject* sender)
{
	if (sender)
		m_selected = static_cast<CCNode*>(sender)->getTag();

	for (unsigned int i = 0; i < m_artSprites->count(); i++)
	{
		CCSprite* sprite = static_cast<CCSprite*>(m_artSprites->objectAtIndex(i));
		if (m_selected == (int)(i + 1))
			sprite->setColor(ccWHITE);
		else
			sprite->setColor(ccc3(125, 125, 125));
	}
}
