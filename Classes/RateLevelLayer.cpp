#include "RateLevelLayer.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x21fe40)
RateLevelLayer::RateLevelLayer()
{
	m_submitBtn = nullptr;
	m_difficultySprites = nullptr;
	m_levelID = 0;
	m_selectedRating = 0;
	m_delegate = nullptr;
}

// 0x21f5e0
RateLevelLayer::~RateLevelLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
	CC_SAFE_RELEASE(m_difficultySprites);
}

// 0x21fe40
RateLevelLayer* RateLevelLayer::create(int levelID)
{
	RateLevelLayer* pRet = new RateLevelLayer();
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

// 0x21f900
bool RateLevelLayer::init(int levelID)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio();

	m_levelID = levelID;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 180));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Rate Difficulty", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_difficultySprites = CCArray::create();
	m_difficultySprites->retain();

	CCArray* buttons = CCArray::create();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	for (int i = 0; i < 7; i++)
	{
		// the binary builds the formatted name for every i (also i == 0) and then replaces it for i == 0
		const char* frameName = CCString::createWithFormat("difficulty_%02d_btn_001.png", i)->getCString();
		if (i == 0)
			frameName = "difficulty_auto_btn_001.png";

		CCSprite* spr = CCSprite::createWithSpriteFrameName(frameName);
		m_difficultySprites->addObject(spr);
		spr->setScale(1.0f);

		CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, menu_selector(RateLevelLayer::selectRating));
		btn->setTag(i);
		m_buttonMenu->addChild(btn);
		buttons->addObject(btn);
	}

	GameToolbox::alignItemsHorisontally(buttons, 16.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f)));

	m_controlTouchID = -1;
	buttons->removeAllObjects();

	CCMenuItemSpriteExtra* cancelBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(RateLevelLayer::onClose));
	m_buttonMenu->addChild(cancelBtn);
	buttons->addObject(cancelBtn);

	m_submitBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Submit"), nullptr, this, menu_selector(RateLevelLayer::onRate));
	m_buttonMenu->addChild(m_submitBtn);
	buttons->addObject(m_submitBtn);

	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f)));

	selectRating(nullptr);

	return true;
}

// 0x21f540
void RateLevelLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
	if (m_delegate)
		m_delegate->rateLevelClosed();
}

// 0x21f5a0
void RateLevelLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x21f760
void RateLevelLayer::onRate(CCObject* sender)
{
	if (m_selectedRating == -1)
		return;
	GameLevelManager::sharedState()->rateLevel(m_levelID, m_selectedRating);
	onClose(nullptr);
}

// 0x21f7d0
void RateLevelLayer::selectRating(CCObject* sender)
{
	if (sender)
		m_selectedRating = static_cast<CCNode*>(sender)->getTag();
	else
		m_selectedRating = -1;

	for (unsigned int i = 0; i < m_difficultySprites->count(); i++)
	{
		CCSprite* spr = static_cast<CCSprite*>(m_difficultySprites->objectAtIndex(i));
		if (m_selectedRating == (int)i)
			spr->setColor(ccWHITE);
		else
			spr->setColor(ccc3(125, 125, 125));
	}

	ButtonSprite* submitSpr = static_cast<ButtonSprite*>(m_submitBtn->getNormalImage());
	if (m_selectedRating != -1)
		submitSpr->setColor(ccc3(255, 255, 255));
	else
		submitSpr->setColor(ccc3(166, 166, 166));
}
