#include "SelectArtLayer.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x1d9370)
SelectArtLayer::SelectArtLayer()
{
	m_artSprites = nullptr;
	m_selected = 0;
	m_type = kSelectArtTypeBackground;
	m_delegate = nullptr;
}

// 0x222d50
SelectArtLayer::~SelectArtLayer()
{
	CC_SAFE_RELEASE(m_artSprites);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
}

// 0x233780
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

// 0x233230
bool SelectArtLayer::init(SelectArtType type)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio();
	m_type = type;
	const char* title;
	if (type == kSelectArtTypeBackground)
	{
		m_selected = GameManager::sharedState()->getLoadedBGIdx();
		title = "Select Background";
	}
	else
	{
		m_selected = GameManager::sharedState()->getLoadedGIdx();
		title = "Select Ground";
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

	for (int i = 1; i != 8; i++)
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
	}

	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f)));

	m_controlTouchID = -1;
	buttons->removeAllObjects();

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), nullptr, this, menu_selector(SelectArtLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	okBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f)));

	selectArt(nullptr);
	return true;
}

// 0x222400
void SelectArtLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
	if (m_delegate)
		m_delegate->selectArtClosed(this);
}

// 0x222460
void SelectArtLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x222620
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
