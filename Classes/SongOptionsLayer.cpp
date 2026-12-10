#include "SongOptionsLayer.h"
#include "LevelSettingsObject.h"
#include "GJGameLevel.h"
#include "GameToolbox.h"
#include "GameSoundManager.h"
#include "FMODAudioEngine.h"
#include "RT_COCOS/CCTextInputNode.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined in create (0x2f1450)
SongOptionsLayer::SongOptionsLayer()
{
}

// 0x2ee9a0
SongOptionsLayer::~SongOptionsLayer()
{
	CC_SAFE_RELEASE(m_levelSettings);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x2f1450
SongOptionsLayer* SongOptionsLayer::create(LevelSettingsObject* levelSettings)
{
	SongOptionsLayer* ret = new SongOptionsLayer();
	if (ret->init(levelSettings)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x2f0730
bool SongOptionsLayer::init(LevelSettingsObject* levelSettings)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_levelSettings = levelSettings;
	CC_SAFE_RETAIN(m_levelSettings);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 220));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Settings", "bigFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 110 - 20));
	m_internalLayer->addChild(title);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCPoint fadeInPos = CCPoint(winSize.width * 0.5f - 140, winSize.height * 0.5f - 40);
	CCPoint fadeOutPos = CCPoint(winSize.width * 0.5f + 30, fadeInPos.y);
	GameToolbox::createToggleButton("Fade in", menu_selector(SongOptionsLayer::onFadeIn), m_levelSettings->getFadeIn(), m_buttonMenu, fadeInPos, this, m_internalLayer, 0.8f, 0.6f, 150.0f, CCPoint(8, 0), "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Fade out", menu_selector(SongOptionsLayer::onFadeOut), m_levelSettings->getFadeOut(), m_buttonMenu, fadeOutPos + CCPoint(0, 0), this, m_internalLayer, 0.8f, 0.6f, 150.0f, CCPoint(8, 0), "bigFont.fnt", false, 0);

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(SongOptionsLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 180 + 5, winSize.height * 0.5f + 110 - 5)));

	CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"), nullptr, this, menu_selector(SongOptionsLayer::onInfo));
	infoBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 180 - 17, winSize.height * 0.5f + 110 - 17)));

	// start offset box
	CCPoint offsetPos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 25);
	CCLabelBMFont* offsetLabel = CCLabelBMFont::create("Start Offset", "bigFont.fnt");
	offsetLabel->setScale(0.4f);
	offsetLabel->setPosition(offsetPos + CCPoint(0, 25));
	m_internalLayer->addChild(offsetLabel);

	CCScale9Sprite* inputBg = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	inputBg->setOpacity(100);
	inputBg->setContentSize(CCSize(100, 30));
	m_internalLayer->addChild(inputBg, -1);
	inputBg->setPosition(offsetPos);

	m_offsetInput = CCTextInputNode::create(100, 50, "Seconds", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_offsetInput, 20);
	m_offsetInput->setPosition(offsetPos);
	m_offsetInput->setMaxLabelScale(0.7f);
	m_offsetInput->setMaxLabelWidth(200);
	m_offsetInput->getTextField()->setVisible(false);
	m_offsetInput->setCharLimit(4);
	m_offsetInput->setAllowedChars("0123456789.");
	m_offsetInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_offsetInput->setLabelPlaceholderScale(0.5f);
	if (m_levelSettings->getSongOffset() > 0)
		m_offsetInput->setString(CCString::createWithFormat("%0.1f", m_levelSettings->getSongOffset())->getCString());

	m_playbackBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_playMusicBtn_001.png"), nullptr, this, menu_selector(SongOptionsLayer::onPlayback));
	m_buttonMenu->addChild(m_playbackBtn);
	m_playbackBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 100, offsetPos.y)));
	return true;
}

// 0x2ee770
void SongOptionsLayer::onFadeIn(CCObject* sender)
{
	m_levelSettings->setFadeIn(!m_levelSettings->getFadeIn());
}

// 0x2ee7c0
void SongOptionsLayer::onFadeOut(CCObject* sender)
{
	m_levelSettings->setFadeOut(!m_levelSettings->getFadeOut());
}

// 0x2ee810
void SongOptionsLayer::onInfo(CCObject* sender)
{
	FLAlertLayer::create(nullptr, "Options",
		"<cl>Fade in:</c> Song starts with a fade in.\n<cy>Fade out:</c> Song fades out at the end of the level.\n<cg>Offset:</c> Change the start time of the song.",
		"OK", nullptr, 300.0f)->show();
}

// 0x2f1660; plays the level song from the entered offset
void SongOptionsLayer::onPlayback(CCObject* sender)
{
	if (FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
		GameSoundManager::sharedManager()->stopBackgroundMusic();
	} else {
		GameSoundManager::sharedManager()->playBackgroundMusic(m_levelSettings->getLevel()->getAudioFileName(), false, false);
		float offset = strtod(m_offsetInput->getString().c_str(), nullptr);
		FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(offset);
	}
	updatePlaybackBtn();
}

// 0x2f15d0
void SongOptionsLayer::updatePlaybackBtn()
{
	CCSprite* sprite = static_cast<CCSprite*>(m_playbackBtn->getNormalImage());
	bool playing = FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying();
	sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(playing ? "GJ_stopMusicBtn_001.png" : "GJ_playMusicBtn_001.png"));
}

// 0x2ef100
void SongOptionsLayer::onClose(CCObject* sender)
{
	m_offsetInput->onClickTrackNode(false);
	float oldOffset = m_levelSettings->getSongOffset();
	m_levelSettings->setSongOffset(strtod(m_offsetInput->getString().c_str(), nullptr));
	if (oldOffset != m_levelSettings->getSongOffset())
		m_levelSettings->setSongChanged(true);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x2ef290
void SongOptionsLayer::keyBackClicked()
{
	onClose(nullptr);
}
