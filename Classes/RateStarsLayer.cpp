#include "RateStarsLayer.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary
RateStarsLayer::RateStarsLayer()
{
	m_uploadFinished = false;
	m_moderator = false;
	m_featured = false;
	m_submitBtn = nullptr;
	m_starButtons = nullptr;
	m_difficultySprite = nullptr;
	m_levelID = 0;
	m_starsRate = 0;
	m_coins = false;
	m_featuredSprite = nullptr;
	m_uploadPopup = nullptr;
	m_delegate = nullptr;
}

RateStarsLayer::~RateStarsLayer()
{
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_starButtons);
}

RateStarsLayer* RateStarsLayer::create(int levelID, bool moderator)
{
	RateStarsLayer* pRet = new RateStarsLayer();
	if (pRet && pRet->init(levelID, moderator))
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

bool RateStarsLayer::init(int levelID, bool moderator)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	m_starsRate = -1;
	m_moderator = moderator;
	m_levelID = levelID;
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(380, 180));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create(m_moderator ? "Mod: Suggest Stars" : "Rate Stars", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_starButtons = CCArray::create();
	m_starButtons->retain();

	CCArray* topRow = CCArray::create();
	CCArray* bottomRow = CCArray::create();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	if (m_moderator)
	{
		m_featuredSprite = CCSprite::createWithSpriteFrameName("GJ_featuredCoin_001.png");
		m_featuredSprite->setScale(1.2f);
		CCMenuItemSpriteExtra* featureBtn = CCMenuItemSpriteExtra::create(m_featuredSprite, nullptr, this, menu_selector(RateStarsLayer::onToggleFeature));
		m_buttonMenu->addChild(featureBtn);
		featureBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 30.0f, winSize.height * 0.5f) + ccp(172.0f, 2.0f)));
		m_featured = false;
		m_featuredSprite->setOpacity(50);
	}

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

	GameToolbox::alignItemsHorisontally(topRow, 18.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 30.0f, winSize.height * 0.5f + 23.0f + 3.0f)));
	GameToolbox::alignItemsHorisontally(bottomRow, 18.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 30.0f, winSize.height * 0.5f - 23.0f + 3.0f)));

	m_difficultySprite = CCSprite::createWithSpriteFrameName("difficulty_00_btn_001.png");
	m_internalLayer->addChild(m_difficultySprite, 11);
	m_difficultySprite->setPosition(ccp(winSize.width * 0.5f - 30.0f, winSize.height * 0.5f) + ccp(172.0f, 2.0f));
	m_difficultySprite->setScale(1.2f);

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

void RateStarsLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
	if (m_delegate)
		m_delegate->rateLevelClosed();
}

void RateStarsLayer::keyBackClicked()
{
	onClose(nullptr);
}

void RateStarsLayer::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	m_uploadPopup = nullptr;
	if (m_uploadFinished)
		onClose(nullptr);
}

void RateStarsLayer::uploadActionFinished(int id, int type)
{
	if (m_levelID != id)
		return;
	m_uploadFinished = true;
	if (m_uploadPopup)
		m_uploadPopup->showSuccessMessage("Rating submitted!");
}

void RateStarsLayer::uploadActionFailed(int id, int type)
{
	if (m_levelID != id || !m_uploadPopup)
		return;
	m_uploadPopup->showFailMessage("Failed. Please try again later.");
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}

void RateStarsLayer::onRate(CCObject* sender)
{
	if (m_starsRate == -1)
		return;

	if (!m_moderator)
	{
		GameLevelManager::sharedState()->rateStars(m_levelID, m_starsRate);
		onClose(nullptr);
		return;
	}

	if (!GameLevelManager::sharedState()->suggestLevelStars(m_levelID, m_starsRate, m_featured))
		return;

	GameLevelManager::sharedState()->setUActionDelegate(this);
	if (m_uploadPopup)
		m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = UploadActionPopup::create(this, "Sending rating...");
	m_uploadPopup->show();
}

void RateStarsLayer::onToggleCoins(CCObject* sender)
{
	m_coins = !m_coins;
	m_featuredSprite->setColor(m_coins ? ccc3(255, 255, 255) : ccc3(50, 50, 50));
}

void RateStarsLayer::onToggleFeature(CCObject* sender)
{
	m_featured = !m_featured;
	m_featuredSprite->setOpacity(m_featured ? 255 : 50);
}

void RateStarsLayer::selectRating(CCObject* sender)
{
	if (sender)
		m_starsRate = static_cast<CCNode*>(sender)->getTag();
	else
		m_starsRate = -1;

	for (unsigned int i = 0; i < m_starButtons->count(); i++)
	{
		CCMenuItemSpriteExtra* btn = static_cast<CCMenuItemSpriteExtra*>(m_starButtons->objectAtIndex(i));
		ButtonSprite* spr = static_cast<ButtonSprite*>(btn->getNormalImage());
		if (m_starsRate == btn->getTag())
			spr->updateBGImage("GJ_button_01.png");
		else
			spr->updateBGImage("GJ_button_04.png");
	}

	ButtonSprite* submitSpr = static_cast<ButtonSprite*>(m_submitBtn->getNormalImage());
	if (m_starsRate != -1)
		submitSpr->setColor(ccc3(255, 255, 255));
	else
		submitSpr->setColor(ccc3(166, 166, 166));

	const char* frame;
	if (m_starsRate == 1)
		frame = "difficulty_auto_btn_001.png";
	else
	{
		int difficulty;
		if (m_starsRate < 1)
			difficulty = 0;
		else if (m_starsRate == 2)
			difficulty = 1;
		else if (m_starsRate == 3)
			difficulty = 2;
		else if (m_starsRate <= 5)
			difficulty = 3;
		else if (m_starsRate <= 7)
			difficulty = 4;
		else if (m_starsRate <= 9)
			difficulty = 5;
		else if (m_starsRate == 10)
			difficulty = 6;
		else
			difficulty = 0;
		frame = CCString::createWithFormat("difficulty_%02d_btn_001.png", difficulty)->getCString();
	}
	m_difficultySprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frame));
}
