#include "RateStarsLayer.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x24e530)
RateStarsLayer::RateStarsLayer()
{
	m_submitBtn = nullptr;
	m_starButtons = nullptr;
	m_levelID = 0;
	m_starsRate = 0;
	m_delegate = nullptr;
}

// 0x24db70
RateStarsLayer::~RateStarsLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
	CC_SAFE_RELEASE(m_starButtons);
}

// 0x24e530
RateStarsLayer* RateStarsLayer::create(int levelID)
{
	RateStarsLayer* pRet = new RateStarsLayer();
	if (pRet && pRet->init(levelID))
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

// 0x24df90
bool RateStarsLayer::init(int levelID)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	m_starsRate = -1;
	m_levelID = levelID;
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio();
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 180));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Rate Stars", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_starButtons = CCArray::create();
	m_starButtons->retain();

	CCArray* topRow = CCArray::create();
	CCArray* bottomRow = CCArray::create();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	for (int i = 1; i <= 10; i++)
	{
		CCMenuItemSpriteExtra* btn = getStarsButton(i, menu_selector(RateStarsLayer::selectRating), m_buttonMenu, 1.0f);
		m_starButtons->addObject(btn);
		btn->setTag(i);
		if (i <= 5)
			topRow->addObject(btn);
		else
			bottomRow->addObject(btn);
	}

	GameToolbox::alignItemsHorisontally(topRow, 18.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 23.0f + 3.0f)));
	GameToolbox::alignItemsHorisontally(bottomRow, 18.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 23.0f + 3.0f)));

	m_controlTouchID = -1;
	topRow->removeAllObjects();

	CCMenuItemSpriteExtra* cancelBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(RateStarsLayer::onClose));
	m_buttonMenu->addChild(cancelBtn);
	topRow->addObject(cancelBtn);

	m_submitBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Submit"), nullptr, this, menu_selector(RateStarsLayer::onRate));
	m_buttonMenu->addChild(m_submitBtn);
	topRow->addObject(m_submitBtn);

	GameToolbox::alignItemsHorisontally(topRow, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f)));

	selectRating(nullptr);

	return true;
}

// 0x24de90
CCMenuItemSpriteExtra* RateStarsLayer::getStarsButton(int stars, SEL_MenuHandler selector, CCMenu* menu, float scale)
{
	ButtonSprite* spr = ButtonSprite::create(CCString::createWithFormat("%i", stars)->getCString(), 20, 0, 0.5f, true, "bigFont.fnt", "GJ_button_01.png", 30.0f);
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, selector);
	btn->setScale(scale);
	btn->setOriginalScale(scale);
	if (menu)
		menu->addChild(btn);
	return btn;
}

// 0x24dad0
void RateStarsLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
	if (m_delegate)
		m_delegate->rateLevelClosed();
}

// 0x24db30
void RateStarsLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x24dcf0
void RateStarsLayer::onRate(CCObject* sender)
{
	if (m_starsRate == -1)
		return;
	GameLevelManager::sharedState()->rateStars(m_levelID, m_starsRate);
	onClose(nullptr);
}

// 0x24dd60
void RateStarsLayer::selectRating(CCObject* sender)
{
	if (sender)
		m_starsRate = static_cast<CCNode*>(sender)->getTag();
	else
		m_starsRate = -1;

	for (unsigned int i = 0; i < m_starButtons->count(); i++)
	{
		ButtonSprite* spr = static_cast<ButtonSprite*>(static_cast<CCMenuItemSpriteExtra*>(m_starButtons->objectAtIndex(i))->getNormalImage());
		if (m_starsRate == static_cast<CCNode*>(m_starButtons->objectAtIndex(i))->getTag())
			spr->updateBGImage("GJ_button_01.png");
		else
			spr->updateBGImage("GJ_button_04.png");
	}

	ButtonSprite* submitSpr = static_cast<ButtonSprite*>(m_submitBtn->getNormalImage());
	if (m_starsRate != -1)
		submitSpr->setColor(ccc3(255, 255, 255));
	else
		submitSpr->setColor(ccc3(166, 166, 166));
}
