#include "MoreSearchLayer.h"
#include "GameLevelManager.h"
#include "LevelTools.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;
USING_NS_CC_EXT;

MoreSearchLayer* MoreSearchLayer::create()
{
	MoreSearchLayer* pRet = new MoreSearchLayer();
	if (pRet && pRet->init())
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

bool MoreSearchLayer::init()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio(-2147483646);

	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(440, 290));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(MoreSearchLayer::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu = CCMenu::create(closeBtn, nullptr);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f - 220.0f + 10.0f, winSize.height * 0.5f + 145.0f - 10.0f));
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCLabelBMFont* title = CCLabelBMFont::create("Advanced Options", "bigFont.fnt");
	m_internalLayer->addChild(title, 20);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 145.0f - 20.0f));


	createToggleButton("Uncompleted", menu_selector(MoreSearchLayer::onUncompleted), !GameLevelManager::sharedState()->getBoolForKey("uncompleted_filter"), m_buttonMenu, CCPoint(winSize.width * 0.5f - 140.0f, winSize.height * 0.5f + 70.0f));
	createToggleButton("Featured", menu_selector(MoreSearchLayer::onFeatured), !GameLevelManager::sharedState()->getBoolForKey("featured_filter"), m_buttonMenu, CCPoint(winSize.width * 0.5f + 60.0f, winSize.height * 0.5f + 70.0f));
	createToggleButton("Original", menu_selector(MoreSearchLayer::onOriginal), !GameLevelManager::sharedState()->getBoolForKey("original_filter"), m_buttonMenu, CCPoint(winSize.width * 0.5f - 140.0f, winSize.height * 0.5f + 20.0f));
	createToggleButton("2-Player", menu_selector(MoreSearchLayer::onTwoPlayer), !GameLevelManager::sharedState()->getBoolForKey("twoP_filter"), m_buttonMenu, CCPoint(winSize.width * 0.5f + 60.0f, winSize.height * 0.5f + 20.0f));
	createToggleButton("Song", menu_selector(MoreSearchLayer::onSongFilter), GameLevelManager::sharedState()->getIntForKey("song_filter") == 0, m_buttonMenu, CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 50.0f));

	CCLabelBMFont* selectLabel = CCLabelBMFont::create("Select Song:", "goldFont.fnt");
	m_internalLayer->addChild(selectLabel);
	selectLabel->setScale(0.5f);
	selectLabel->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f));

	m_audioLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_audioLabel);
	m_audioLabel->setPosition(selectLabel->getPosition() + CCPoint(0.0f, -20.0f));
	m_audioLabel->setScale(0.6f);
	float labelY = m_audioLabel->getPosition().y;

	CCSprite* leftSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	leftSpr->setScale(1.2f);
	m_leftBtn = CCMenuItemSpriteExtra::create(leftSpr, nullptr, this, menu_selector(MoreSearchLayer::audioPrevious));
	m_buttonMenu->addChild(m_leftBtn);
	m_leftBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 120.0f, labelY)));
	m_leftBtn->setSizeMult(2.0f);

	CCSprite* rightSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	rightSpr->setScale(1.2f);
	m_rightBtn = CCMenuItemSpriteExtra::create(rightSpr, nullptr, this, menu_selector(MoreSearchLayer::audioNext));
	m_buttonMenu->addChild(m_rightBtn);
	m_rightBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 120.0f, labelY)));
	m_rightBtn->setSizeMult(2.0f);

	updateAudioLabel();

	return true;
}

void MoreSearchLayer::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position)
{
	CCSprite* onSpr = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSpr = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSpr->setScale(0.8f);
	offSpr->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSpr, offSpr, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(position));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(label);
	label->setAnchorPoint(CCPoint(0.0f, 0.5f));
	label->setPosition(position + CCPoint(onSpr->getContentSize().width * 0.5f * 0.8f + 8.0f, 0.0f));

	if (label->getContentSize().width > 120.0f)
		label->setScale(120.0f / label->getContentSize().width);
	label->setScale(MIN(label->getScale(), 0.5f));
}

void MoreSearchLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	removeFromParentAndCleanup(true);
}

void MoreSearchLayer::keyBackClicked()
{
	onClose(nullptr);
}

void MoreSearchLayer::onFeatured(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("featured_filter"), "featured_filter");
}

void MoreSearchLayer::onOriginal(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("original_filter"), "original_filter");
}

void MoreSearchLayer::onTwoPlayer(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("twoP_filter"), "twoP_filter");
}

void MoreSearchLayer::onUncompleted(CCObject* sender)
{
	GameLevelManager::sharedState()->setBoolForKey(!GameLevelManager::sharedState()->getBoolForKey("uncompleted_filter"), "uncompleted_filter");
}

void MoreSearchLayer::onSongFilter(CCObject* sender)
{
	if (GameLevelManager::sharedState()->getIntForKey("song_filter"))
		GameLevelManager::sharedState()->setIntForKey(0, "song_filter");
	else
		GameLevelManager::sharedState()->setIntForKey(1, "song_filter");
	updateAudioLabel();
}

void MoreSearchLayer::selectSong(int song)
{
	song = MIN(song, 16);
	GameLevelManager::sharedState()->setIntForKey(song > 0 ? song : 1, "song_filter");
	updateAudioLabel();
}

void MoreSearchLayer::audioPrevious(CCObject* sender)
{
	int song = GameLevelManager::sharedState()->getIntForKey("song_filter");
	if (song != 1)
		selectSong(song - 1);
}

void MoreSearchLayer::audioNext(CCObject* sender)
{
	int song = GameLevelManager::sharedState()->getIntForKey("song_filter");
	if (song != 16)
		selectSong(song + 1);
}

void MoreSearchLayer::updateAudioLabel()
{
	int song = GameLevelManager::sharedState()->getIntForKey("song_filter");
	bool enabled = song != 0;

	CCString* str;
	if (enabled)
		str = CCString::createWithFormat("%02d: %s", song, LevelTools::getAudioTitle(song - 1));
	else
		str = CCString::createWithFormat("%02d: %s", 1, LevelTools::getAudioTitle(0));
	m_audioLabel->setString(str->getCString());
	m_audioLabel->setScale(MIN(0.8f, 200.0f / m_audioLabel->getContentSize().width));

	ccColor3B color = enabled ? ccc3(255, 255, 255) : ccc3(166, 166, 166);
	m_audioLabel->setColor(color);

	m_rightBtn->setEnabled(enabled);
	m_leftBtn->setEnabled(enabled);
	static_cast<CCSprite*>(m_rightBtn->getNormalImage())->setColor(color);
	static_cast<CCSprite*>(m_leftBtn->getNormalImage())->setColor(color);
}
