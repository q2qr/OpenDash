#include "LevelConfigLayer.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the 1.3 binary (0x188574: memset of the 0x1d8-byte object)
LevelConfigLayer::LevelConfigLayer()
{
	m_starsLabel = nullptr;
	m_levelID = 0;
	m_stars = 0;
}

// 1.3 0x187f64: nothing beyond the base destructor
LevelConfigLayer::~LevelConfigLayer()
{
}

// 1.3 0x188574
LevelConfigLayer* LevelConfigLayer::create(int levelID)
{
	LevelConfigLayer* pRet = new LevelConfigLayer();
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

// 1.3 0x188068
bool LevelConfigLayer::init(int levelID)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	m_levelID = levelID;
	m_stars = 0;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 180));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Set Stars", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCArray* buttons = CCArray::create();

	CCMenuItemSpriteExtra* cancelBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(LevelConfigLayer::onClose));
	m_buttonMenu->addChild(cancelBtn);
	buttons->addObject(cancelBtn);

	CCMenuItemSpriteExtra* submitBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Submit"), nullptr, this, menu_selector(LevelConfigLayer::onSetStars));
	m_buttonMenu->addChild(submitBtn);
	buttons->addObject(submitBtn);

	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f)));

	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f);

	m_starsLabel = CCLabelBMFont::create("0", "bigFont.fnt");
	m_internalLayer->addChild(m_starsLabel);
	m_starsLabel->setPosition(center);

	// both arrows use onUp in the 1.3 binary (onDown is never referenced)
	CCMenuItemSpriteExtra* leftBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"), nullptr, this, menu_selector(LevelConfigLayer::onUp));
	m_buttonMenu->addChild(leftBtn);
	leftBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(center.x - 100.0f, center.y)));
	leftBtn->setRotation(-90.0f);
	leftBtn->setSizeMult(4.0f);

	CCMenuItemSpriteExtra* rightBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"), nullptr, this, menu_selector(LevelConfigLayer::onUp));
	m_buttonMenu->addChild(rightBtn);
	rightBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(center.x + 100.0f, center.y)));
	rightBtn->setRotation(90.0f);
	rightBtn->setSizeMult(4.0f);

	updateStars();
	return true;
}

// 1.3 0x187e08
void LevelConfigLayer::onClose(CCObject*)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 1.3 0x187e30
void LevelConfigLayer::keyBackClicked()
{
	onClose();
}

// 1.3 0x187e38
void LevelConfigLayer::onSetStars(CCObject*)
{
	if (m_stars == 0)
		return;
	CCLog("Set Stars!");
	GameLevelManager::sharedState()->setLevelStars(m_levelID, m_stars);
	onClose();
}

// 1.3 0x187e6c
void LevelConfigLayer::updateStars()
{
	m_starsLabel->setString(CCString::createWithFormat("%i", m_stars)->getCString());
}

// 1.3 0x187e9c
void LevelConfigLayer::onDown(CCObject*)
{
	m_stars = m_stars - 1 < 0 ? 0 : m_stars - 1;
	updateStars();
}

// 1.3 0x187eb4
void LevelConfigLayer::onUp(CCObject*)
{
	m_stars = m_stars + 1;
	updateStars();
}
