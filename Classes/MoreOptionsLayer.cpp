#include "MoreOptionsLayer.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

MoreOptionsLayer* MoreOptionsLayer::create()
{
	MoreOptionsLayer* pRet = new MoreOptionsLayer();
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool MoreOptionsLayer::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setContentSize(CCSize(360.0f, 220.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Settings", "bigFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 110.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCPoint pos(winSize.width * 0.5f - 140.0f, winSize.height * 0.5f + 45.0f);

	GameToolbox::createToggleButton("Flip 2-Player Controls", menu_selector(MoreOptionsLayer::onToggleFlip2PlayerControls),
		GameManager::sharedState()->getGameVariable("0010"), m_buttonMenu, pos, this, m_internalLayer, 0.8f, 1.0f, 150.0f, CCPoint(8.0f, 0.0f));
	GameToolbox::createToggleButton("Always Limit Controls", menu_selector(MoreOptionsLayer::onToggleLock2PlayerControls),
		GameManager::sharedState()->getGameVariable("0011"), m_buttonMenu, pos + CCPoint(0.0f, -30.0f), this, m_internalLayer, 0.8f, 1.0f, 150.0f, CCPoint(8.0f, 0.0f));
	GameToolbox::createToggleButton("Increased Max Undo/Redo", menu_selector(MoreOptionsLayer::onToggleMaxUndo),
		GameManager::sharedState()->getGameVariable("0013"), m_buttonMenu, pos + CCPoint(0.0f, -60.0f), this, m_internalLayer, 0.8f, 1.0f, 150.0f, CCPoint(8.0f, 0.0f));

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), NULL, this, menu_selector(MoreOptionsLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 180.0f + 5.0f, winSize.height * 0.5f + 110.0f - 5.0f)));

	return true;
}

void MoreOptionsLayer::keyBackClicked()
{
	onClose(NULL);
}

void MoreOptionsLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void MoreOptionsLayer::onToggleFlip2PlayerControls(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0010");
}

void MoreOptionsLayer::onToggleLock2PlayerControls(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0011");
}

void MoreOptionsLayer::onToggleMaxUndo(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0013");
}
