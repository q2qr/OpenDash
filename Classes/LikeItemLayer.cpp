#include "LikeItemLayer.h"
#include "GameLevelManager.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x2350c0)
LikeItemLayer::LikeItemLayer()
{
	m_itemType = LikeItemType::Unknown;
	m_itemID = 0;
	m_accountID = 0;
	m_delegate = nullptr;
}

// 0x234a80
LikeItemLayer::~LikeItemLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x2350c0
LikeItemLayer* LikeItemLayer::create(LikeItemType type, int itemID, int accountID)
{
	LikeItemLayer* pRet = new LikeItemLayer();
	if (pRet && pRet->init(type, itemID, accountID))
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

// 0x234b40
bool LikeItemLayer::init(LikeItemType type, int itemID, int accountID)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);

	m_itemType = type;
	m_itemID = itemID;
	m_accountID = accountID;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(200, 115));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCSprite* closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
	closeSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(closeSpr, nullptr, this, menu_selector(LikeItemLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 100.0f + 5.0f, winSize.height * 0.5f + 57.5f - 5.0f)));

	CCSprite* likeSpr = CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png");
	likeSpr->setScale(1.2f);
	CCMenuItemSpriteExtra* likeBtn = CCMenuItemSpriteExtra::create(likeSpr, nullptr, this, menu_selector(LikeItemLayer::onLike));
	m_buttonMenu->addChild(likeBtn);

	CCSprite* dislikeSpr = CCSprite::createWithSpriteFrameName("GJ_dislikeBtn_001.png");
	dislikeSpr->setScale(1.2f);
	CCMenuItemSpriteExtra* dislikeBtn = CCMenuItemSpriteExtra::create(dislikeSpr, nullptr, this, menu_selector(LikeItemLayer::onDislike));
	m_buttonMenu->addChild(dislikeBtn);

	likeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 43.0f, winSize.height * 0.5f - 15.0f)));
	dislikeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 43.0f, winSize.height * 0.5f - 15.0f)));

	CCLabelBMFont* title = CCLabelBMFont::create("Vote", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 57.5f - 20.0f));
	m_internalLayer->addChild(title);

	return true;
}

// 0x2349f0
void LikeItemLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x234a40
void LikeItemLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x2352d0
void LikeItemLayer::onLike(CCObject* sender)
{
	triggerLike(true);
}

// 0x2352a0
void LikeItemLayer::onDislike(CCObject* sender)
{
	triggerLike(false);
}

// 0x2351f0
void LikeItemLayer::triggerLike(bool like)
{
	GameLevelManager::sharedState()->likeItem(m_itemType, m_itemID, like, m_accountID);
	if (m_delegate)
		m_delegate->likedItem(m_itemType, m_itemID, like);
	onClose(nullptr);
}
