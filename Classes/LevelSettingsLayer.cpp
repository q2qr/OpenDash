#include "LevelSettingsLayer.h"
#include "LevelTools.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x1534b0)
LevelSettingsLayer::LevelSettingsLayer()
{
	m_initialAudioTrack = 0;
	m_bgColorSprite = nullptr;
	m_gColorSprite = nullptr;
	m_settingsObject = nullptr;
	m_audioLabel = nullptr;
	m_delegate = nullptr;
}

// 0x150708
LevelSettingsLayer::~LevelSettingsLayer()
{
	CC_SAFE_RELEASE(m_settingsObject);
}

// 0x1534b0
LevelSettingsLayer* LevelSettingsLayer::create(LevelSettingsObject* settings)
{
	LevelSettingsLayer* pRet = new LevelSettingsLayer();
	if (pRet && pRet->init(settings))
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

// 0x152bcc
bool LevelSettingsLayer::init(LevelSettingsObject* settings)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_settingsObject = settings;
	settings->retain();
	m_initialAudioTrack = m_settingsObject->getAudioTrack();

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(150);
	bg->setContentSize(CCSize(300, 300));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Select Color:", "goldFont.fnt");
	m_internalLayer->addChild(title);
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 110));

	CCLabelBMFont* bgLabel = CCLabelBMFont::create("BG:", "bigFont.fnt");
	bgLabel->setScale(0.7f);
	m_internalLayer->addChild(bgLabel);

	CCLabelBMFont* gLabel = CCLabelBMFont::create("Ground:", "bigFont.fnt");
	gLabel->setScale(0.4f);
	m_internalLayer->addChild(gLabel);

	bgLabel->setPosition(ccp(winSize.width * 0.5f - 70, winSize.height * 0.5f + 60));
	gLabel->setPosition(ccp(winSize.width * 0.5f + 70, winSize.height * 0.5f + 60));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	m_bgColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	m_bgColorSprite->setColor(m_settingsObject->getStartBGColor());
	CCMenuItemSpriteExtra* bgBtn = CCMenuItemSpriteExtra::create(m_bgColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onBG));
	m_buttonMenu->addChild(bgBtn);

	m_gColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
	m_gColorSprite->setColor(m_settingsObject->getStartGColor());
	CCMenuItemSpriteExtra* gBtn = CCMenuItemSpriteExtra::create(m_gColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onG));
	m_buttonMenu->addChild(gBtn);

	bgBtn->setPosition(m_buttonMenu->convertToNodeSpace(bgLabel->getPosition() + ccp(0, -50)));
	gBtn->setPosition(m_buttonMenu->convertToNodeSpace(gLabel->getPosition() + ccp(0, -50)));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), nullptr, this, menu_selector(LevelSettingsLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	okBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 120)));

	m_controlTouchID = -1;

	CCLabelBMFont* songTitle = CCLabelBMFont::create("Select Song:", "goldFont.fnt");
	m_internalLayer->addChild(songTitle);
	songTitle->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 40));

	m_audioLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_audioLabel);
	m_audioLabel->setPosition(songTitle->getPosition() + ccp(0, -40));
	updateAudioLabel();

	float audioY = m_audioLabel->getPosition().y;

	CCSprite* leftSpr = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
	leftSpr->setScale(1.2f);
	CCMenuItemSpriteExtra* leftBtn = CCMenuItemSpriteExtra::create(leftSpr, nullptr, this, menu_selector(LevelSettingsLayer::audioPrevious));
	m_buttonMenu->addChild(leftBtn);
	leftBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 120, audioY)));
	leftBtn->setSizeMult(2);

	CCSprite* rightSpr = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
	rightSpr->setScale(1.2f);
	CCMenuItemSpriteExtra* rightBtn = CCMenuItemSpriteExtra::create(rightSpr, nullptr, this, menu_selector(LevelSettingsLayer::audioNext));
	m_buttonMenu->addChild(rightBtn);
	rightBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 120, audioY)));
	rightBtn->setSizeMult(2);

	return true;
}

// 0x150358
void LevelSettingsLayer::updateAudioLabel()
{
	int track = m_settingsObject->getAudioTrack();
	m_audioLabel->setString(CCString::createWithFormat("%02d: %s", track + 1, LevelTools::getAudioTitle(track))->getCString());

	float scale = 0.8f;
	if (0.8f > 200.0f / m_audioLabel->getContentSize().width)
		scale = 200.0f / m_audioLabel->getContentSize().width;
	m_audioLabel->setScale(scale);
}

// 0x15042c
void LevelSettingsLayer::selectSong(int song)
{
	if (song > 9)
		song = 9;
	if (song < 0)
		song = 0;
	m_settingsObject->setAudioTrack(song);
	updateAudioLabel();
}

// 0x150454
void LevelSettingsLayer::audioPrevious(CCObject*)
{
	int track = m_settingsObject->getAudioTrack();
	if (track != 0)
		selectSong(track - 1);
}

// 0x150478
void LevelSettingsLayer::audioNext(CCObject*)
{
	int track = m_settingsObject->getAudioTrack();
	if (track != 9)
		selectSong(track + 1);
}

// 0x1504b0
void LevelSettingsLayer::colorPickerClosed(ColorPickerPopup* popup)
{
	switch (popup->getTag())
	{
	case 0:
		m_settingsObject->setStartBGColor(popup->getColorValue());
		m_bgColorSprite->setColor(popup->getColorValue());
		break;
	case 1:
		m_settingsObject->setStartGColor(popup->getColorValue());
		m_gColorSprite->setColor(popup->getColorValue());
		break;
	}
}

// 0x150628
void LevelSettingsLayer::onBG(CCObject*)
{
	ColorPickerPopup* popup = ColorPickerPopup::create();
	popup->setDelegate(this);
	popup->selectColor(m_settingsObject->getStartBGColor());
	popup->setTag(0);
	popup->show();
}

// 0x1505b8
void LevelSettingsLayer::onG(CCObject*)
{
	ColorPickerPopup* popup = ColorPickerPopup::create();
	popup->setDelegate(this);
	popup->selectColor(m_settingsObject->getStartGColor());
	popup->setTag(1);
	popup->show();
}

// 0x150698
void LevelSettingsLayer::onClose(CCObject*)
{
	if (m_settingsObject->getAudioTrack() != m_initialAudioTrack && m_delegate)
		m_delegate->levelSettingsUpdated();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x1506ec
void LevelSettingsLayer::keyBackClicked()
{
	onClose();
}
