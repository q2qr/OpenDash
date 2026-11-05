#include "LevelFeatureLayer.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

LevelFeatureLayer::LevelFeatureLayer()
{
	m_starsLabel = nullptr;
	m_levelID = 0;
	m_stars = 0;
}

LevelFeatureLayer* LevelFeatureLayer::create(int levelID)
{
	LevelFeatureLayer* pRet = new LevelFeatureLayer();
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

bool LevelFeatureLayer::init(int levelID)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	m_stars = 600;
	m_levelID = levelID;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 180));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Set Featured", "bigFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCArray* buttons = CCArray::create();

	CCMenuItemSpriteExtra* cancelBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(LevelFeatureLayer::onClose));
	m_buttonMenu->addChild(cancelBtn);
	buttons->addObject(cancelBtn);

	CCMenuItemSpriteExtra* submitBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Submit"), nullptr, this, menu_selector(LevelFeatureLayer::onSetFeatured));
	m_buttonMenu->addChild(submitBtn);
	buttons->addObject(submitBtn);

	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f)));

	CCPoint center = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f);

	m_starsLabel = CCLabelBMFont::create("0", "bigFont.fnt");
	m_internalLayer->addChild(m_starsLabel);
	m_starsLabel->setPosition(center);

	CCMenuItemSpriteExtra* downBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"), nullptr, this, menu_selector(LevelFeatureLayer::onDown));
	m_buttonMenu->addChild(downBtn);
	downBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(center.x - 100.0f, center.y)));
	downBtn->setRotation(-90.0f);
	downBtn->setSizeMult(1.5f);

	CCMenuItemSpriteExtra* upBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png"), nullptr, this, menu_selector(LevelFeatureLayer::onUp));
	m_buttonMenu->addChild(upBtn);
	upBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(center.x + 100.0f, center.y)));
	upBtn->setRotation(90.0f);
	upBtn->setSizeMult(1.5f);

	CCMenuItemSpriteExtra* down2Btn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(LevelFeatureLayer::onDown2));
	m_buttonMenu->addChild(down2Btn);
	down2Btn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(center.x - 150.0f, center.y)));
	down2Btn->setRotation(-90.0f);
	down2Btn->setSizeMult(1.5f);

	CCMenuItemSpriteExtra* up2Btn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(LevelFeatureLayer::onUp2));
	m_buttonMenu->addChild(up2Btn);
	up2Btn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(center.x + 150.0f, center.y)));
	up2Btn->setRotation(90.0f);
	up2Btn->setSizeMult(1.5f);

	updateStars();

	CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_deleteBtn_001.png"), nullptr, this, menu_selector(LevelFeatureLayer::onRemoveValues));
	deleteBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(deleteBtn);
	deleteBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 180.0f, winSize.height * 0.5f + 90.0f)));

	return true;
}

void LevelFeatureLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void LevelFeatureLayer::keyBackClicked()
{
	onClose(nullptr);
}

void LevelFeatureLayer::onRemoveValues(CCObject* sender)
{
	GameLevelManager::sharedState()->setLevelFeatured(m_levelID, -1);
	onClose(nullptr);
}

void LevelFeatureLayer::onSetFeatured(CCObject* sender)
{
	if (m_stars)
	{
		GameLevelManager::sharedState()->setLevelFeatured(m_levelID, m_stars);
		onClose(nullptr);
	}
}

void LevelFeatureLayer::updateStars()
{
	m_starsLabel->setString(CCString::createWithFormat("%i", m_stars)->getCString());
}

void LevelFeatureLayer::onDown(CCObject* sender)
{
	m_stars -= 1;
	if (m_stars < 0)
		m_stars = 0;
	updateStars();
}

void LevelFeatureLayer::onUp(CCObject* sender)
{
	m_stars += 1;
	updateStars();
}

void LevelFeatureLayer::onDown2(CCObject* sender)
{
	m_stars -= 10;
	if (m_stars < 0)
		m_stars = 0;
	updateStars();
}

void LevelFeatureLayer::onUp2(CCObject* sender)
{
	m_stars += 10;
	updateStars();
}
