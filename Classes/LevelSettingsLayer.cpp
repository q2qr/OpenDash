#include "LevelSettingsLayer.h"
#include "GameManager.h"
#include "GJGameLevel.h"
#include "LevelTools.h"
#include "ButtonSprite.h"
#include "MusicDownloadManager.h"
#include "SongInfoObject.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "GJColorSetupLayer.h"
#include "SelectFontLayer.h"
#include "GJEffectManager.h"
#include "ColorAction.h"
#include "GJBaseGameLayer.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x2b00b0)
LevelSettingsLayer::LevelSettingsLayer()
{
	m_initialAudioTrack = 0;
	m_initialStartSpeed = 0;
	m_bgColorSprite = nullptr;
	m_gColorSprite = nullptr;
	m_g2ColorSprite = nullptr;
	m_lineColorSprite = nullptr;
	m_objColorSprite = nullptr;
	m_3dlColorSprite = nullptr;
	m_moreColorSprite = nullptr;
	m_bgArtSprite = nullptr;
	m_gArtSprite = nullptr;
	m_settingsObject = nullptr;
	m_audioLabel = nullptr;
	m_modeToggles = nullptr;
	m_speedButtons = nullptr;
	m_delegate = nullptr;
	m_editorLayer = nullptr;
	m_normalSongNodes = nullptr;
	m_customSongNodes = nullptr;
	m_normalSongBtn = nullptr;
	m_customSongBtn = nullptr;
	m_selectCustomSongBtn = nullptr;
	m_changeSongBtn = nullptr;
	m_songWidget = nullptr;
}

// 0x295890
LevelSettingsLayer::~LevelSettingsLayer()
{
	CC_SAFE_RELEASE(m_settingsObject);
	CC_SAFE_RELEASE(m_modeToggles);
	CC_SAFE_RELEASE(m_speedButtons);
	CC_SAFE_RELEASE(m_normalSongNodes);
	CC_SAFE_RELEASE(m_customSongNodes);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x2b00b0
LevelSettingsLayer* LevelSettingsLayer::create(LevelSettingsObject* settings, LevelEditorLayer* editorLayer)
{
	LevelSettingsLayer* pRet = new LevelSettingsLayer();
	if (pRet->init(settings, editorLayer)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x2acc40
bool LevelSettingsLayer::init(LevelSettingsObject* settings, LevelEditorLayer* editorLayer)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_showInstant = true;
	m_editorLayer = editorLayer;
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_settingsObject = settings;
	settings->retain();
	if (!m_settingsObject->getIsLimited())
		m_initialAudioTrack = m_settingsObject->getLevel()->getAudioTrack();
	m_initialStartSpeed = m_settingsObject->getStartSpeed();

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(455, 305));
	m_internalLayer->addChild(bg, -2);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	const char* goldFont = "goldFont.fnt";
	if (!settings->getIsLimited()) {
		// level colors: BG, G, G2, Line, Obj, 3DL and "More" (all color channels)
		CCLabelBMFont* colorTitle = CCLabelBMFont::create("Select Color:", goldFont);
		colorTitle->setScale(0.8f);
		m_internalLayer->addChild(colorTitle);
		colorTitle->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 135.0f));

		const char* font = "bigFont.fnt";
		CCLabelBMFont* bgLabel = CCLabelBMFont::create("BG:", font);
		bgLabel->setScale(0.4f);
		m_internalLayer->addChild(bgLabel);
		CCLabelBMFont* gLabel = CCLabelBMFont::create("G:", font);
		gLabel->setScale(0.4f);
		m_internalLayer->addChild(gLabel);
		CCLabelBMFont* g2Label = CCLabelBMFont::create("G2:", font);
		g2Label->setScale(0.4f);
		m_internalLayer->addChild(g2Label);
		CCLabelBMFont* dlLabel = CCLabelBMFont::create("3DL:", font);
		dlLabel->setScale(0.4f);
		m_internalLayer->addChild(dlLabel);
		CCLabelBMFont* lineLabel = CCLabelBMFont::create("Line:", font);
		lineLabel->setScale(0.4f);
		m_internalLayer->addChild(lineLabel);
		CCLabelBMFont* objLabel = CCLabelBMFont::create("Obj:", font);
		objLabel->setScale(0.4f);
		m_internalLayer->addChild(objLabel);
		CCLabelBMFont* moreLabel = CCLabelBMFont::create("More:", font);
		moreLabel->setScale(0.4f);
		m_internalLayer->addChild(moreLabel);

		float colorY = colorTitle->getPosition().y - 20.0f;
		bgLabel->setPosition(ccp(winSize.width * 0.5f - 135.0f, colorY));
		gLabel->setPosition(ccp(winSize.width * 0.5f - 90.0f, colorY));
		g2Label->setPosition(ccp(winSize.width * 0.5f - 45.0f, colorY));
		lineLabel->setPosition(ccp(winSize.width * 0.5f, colorY));
		objLabel->setPosition(ccp(winSize.width * 0.5f + 45.0f, colorY));
		dlLabel->setPosition(ccp(winSize.width * 0.5f + 90.0f, colorY));
		moreLabel->setPosition(ccp(winSize.width * 0.5f + 135.0f, colorY));

		m_bgColorSprite = ColorChannelSprite::create();
		m_bgColorSprite->setScale(0.8f);
		CCMenuItemSpriteExtra* bgBtn = CCMenuItemSpriteExtra::create(m_bgColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onBG));
		m_buttonMenu->addChild(bgBtn);
		m_bgColorSprite->setTag(1000);

		m_gColorSprite = ColorChannelSprite::create();
		m_gColorSprite->setScale(0.8f);
		CCMenuItemSpriteExtra* gBtn = CCMenuItemSpriteExtra::create(m_gColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onG));
		m_buttonMenu->addChild(gBtn);
		m_gColorSprite->setTag(1001);

		m_g2ColorSprite = ColorChannelSprite::create();
		m_g2ColorSprite->setScale(0.8f);
		CCMenuItemSpriteExtra* g2Btn = CCMenuItemSpriteExtra::create(m_g2ColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onG2));
		m_buttonMenu->addChild(g2Btn);
		m_g2ColorSprite->setTag(1009);

		m_lineColorSprite = ColorChannelSprite::create();
		m_lineColorSprite->setScale(0.8f);
		CCMenuItemSpriteExtra* lineBtn = CCMenuItemSpriteExtra::create(m_lineColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onLine));
		m_buttonMenu->addChild(lineBtn);
		m_lineColorSprite->setTag(1002);

		m_objColorSprite = ColorChannelSprite::create();
		m_objColorSprite->setScale(0.8f);
		CCMenuItemSpriteExtra* objBtn = CCMenuItemSpriteExtra::create(m_objColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onObj));
		m_buttonMenu->addChild(objBtn);
		m_objColorSprite->setTag(1004);

		m_moreColorSprite = CCSprite::createWithSpriteFrameName("GJ_colorBtn_001.png");
		m_moreColorSprite->setScale(0.8f);
		m_moreColorSprite->setColor(ccc3(166, 166, 166));
		CCLabelBMFont* plusLabel = CCLabelBMFont::create("+", font);
		m_moreColorSprite->addChild(plusLabel, 1);
		plusLabel->setPosition(ccp(m_moreColorSprite->getContentSize().width * 0.5f + 1.0f, m_moreColorSprite->getContentSize().height * 0.5f + 2.0f));
		CCMenuItemSpriteExtra* moreBtn = CCMenuItemSpriteExtra::create(m_moreColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onCol));
		m_buttonMenu->addChild(moreBtn);

		m_3dlColorSprite = ColorChannelSprite::create();
		m_3dlColorSprite->setScale(0.8f);
		CCMenuItemSpriteExtra* dlBtn = CCMenuItemSpriteExtra::create(m_3dlColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::on3DLine));
		m_buttonMenu->addChild(dlBtn);
		m_3dlColorSprite->setTag(1003);

		bgBtn->setPosition(m_buttonMenu->convertToNodeSpace(bgLabel->getPosition() + ccp(0, -22)));
		gBtn->setPosition(m_buttonMenu->convertToNodeSpace(gLabel->getPosition() + ccp(0, -22)));
		g2Btn->setPosition(m_buttonMenu->convertToNodeSpace(g2Label->getPosition() + ccp(0, -22)));
		lineBtn->setPosition(m_buttonMenu->convertToNodeSpace(lineLabel->getPosition() + ccp(0, -22)));
		objBtn->setPosition(m_buttonMenu->convertToNodeSpace(objLabel->getPosition() + ccp(0, -22)));
		moreBtn->setPosition(m_buttonMenu->convertToNodeSpace(moreLabel->getPosition() + ccp(0, -22)));
		dlBtn->setPosition(m_buttonMenu->convertToNodeSpace(dlLabel->getPosition() + ccp(0, -22)));
		updateColorSprites();
	}

	// start mode
	m_modeToggles = CCArray::create();
	m_modeToggles->retain();

	CCLabelBMFont* modeLabel = CCLabelBMFont::create("Select Mode:", goldFont);
	modeLabel->setScale(0.8f);
	m_internalLayer->addChild(modeLabel);
	modeLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 60.0f));

	const char* modeOn[6] = { "gj_iconBtn_on_001.png", "gj_shipBtn_on_001.png", "gj_ballBtn_on_001.png", "gj_birdBtn_on_001.png", "gj_dartBtn_on_001.png", "gj_robotBtn_on_001.png" };
	const char* modeOff[6] = { "gj_iconBtn_off_001.png", "gj_shipBtn_off_001.png", "gj_ballBtn_off_001.png", "gj_birdBtn_off_001.png", "gj_dartBtn_off_001.png", "gj_robotBtn_off_001.png" };
	CCMenuItemToggler* modeToggles[6];
	for (int i = 0; i < 6; i++) {
		CCSprite* onSprite = CCSprite::createWithSpriteFrameName(modeOn[i]);
		CCSprite* offSprite = CCSprite::createWithSpriteFrameName(modeOff[i]);
		modeToggles[i] = CCMenuItemToggler::create(offSprite, onSprite, this, menu_selector(LevelSettingsLayer::onSelectMode));
		modeToggles[i]->setSizeMult(1.2f);
		m_buttonMenu->addChild(modeToggles[i]);
		modeToggles[i]->setTag(i);
		m_modeToggles->addObject(modeToggles[i]);
	}
	for (int i = 0; i < 6; i++)
		modeToggles[i]->setPosition(m_buttonMenu->convertToNodeSpace(modeLabel->getPosition() + ccp(-112.5f + 45.0f * i, -30)));
	onSelectMode(nullptr);

	// background / ground art
	float artX = winSize.width * 0.5f + 185.0f;
	if (!settings->getIsLimited()) {
		CCLabelBMFont* bgArtLabel = CCLabelBMFont::create("BG:", goldFont);
		bgArtLabel->setScale(0.6f);
		m_internalLayer->addChild(bgArtLabel);
		bgArtLabel->setPosition(ccp(artX, winSize.height * 0.5f + 100.0f + 35.0f));
		m_bgArtSprite = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("bgIcon_%02d_001.png", GameManager::sharedState()->getLoadedBGIdx())->getCString());
		CCMenuItemSpriteExtra* bgArtBtn = CCMenuItemSpriteExtra::create(m_bgArtSprite, nullptr, this, menu_selector(LevelSettingsLayer::onBGArt));
		m_buttonMenu->addChild(bgArtBtn);
		bgArtBtn->setPosition(m_buttonMenu->convertToNodeSpace(bgArtLabel->getPosition() + ccp(0, -32)));

		CCLabelBMFont* gArtLabel = CCLabelBMFont::create("G:", goldFont);
		gArtLabel->setScale(0.6f);
		m_internalLayer->addChild(gArtLabel);
		gArtLabel->setPosition(ccp(artX, winSize.height * 0.5f + 70.0f));
		m_gArtSprite = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("gIcon_%02d_001.png", GameManager::sharedState()->getLoadedGIdx())->getCString());
		CCMenuItemSpriteExtra* gArtBtn = CCMenuItemSpriteExtra::create(m_gArtSprite, nullptr, this, menu_selector(LevelSettingsLayer::onGArt));
		m_buttonMenu->addChild(gArtBtn);
		gArtBtn->setPosition(m_buttonMenu->convertToNodeSpace(gArtLabel->getPosition() + ccp(0, -32)));
	}

	// mini mode
	CCLabelBMFont* miniLabel = CCLabelBMFont::create("Mini:", goldFont);
	miniLabel->setScale(0.6f);
	m_internalLayer->addChild(miniLabel);
	miniLabel->setPosition(ccp(artX, winSize.height * 0.5f));
	createToggleButton("", menu_selector(LevelSettingsLayer::onMiniMode), !m_settingsObject->getStartMiniMode(), m_buttonMenu, miniLabel->getPosition() + ccp(0, -25));

	// dual mode
	CCLabelBMFont* dualLabel = CCLabelBMFont::create("Dual:", goldFont);
	dualLabel->setScale(0.6f);
	m_internalLayer->addChild(dualLabel);
	dualLabel->setPosition(miniLabel->getPosition() + ccp(0, -50));
	createToggleButton("", menu_selector(LevelSettingsLayer::onDualMode), !m_settingsObject->getStartDualMode(), m_buttonMenu, dualLabel->getPosition() + ccp(0, -25));

	if (!settings->getIsLimited()) {
		CCMenuItemSpriteExtra* fontBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Font", 30, 0, 0.8f, true, goldFont, "GJ_button_04.png", 28.0f), nullptr, this, menu_selector(LevelSettingsLayer::onSelectFont));
		m_buttonMenu->addChild(fontBtn);
		fontBtn->setPosition(m_buttonMenu->convertToNodeSpace(dualLabel->getPosition() + ccp(0, -70)));
	}

	float leftX = winSize.width * 0.5f - 185.0f;
	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK", 40, 0, 0.8f, true, goldFont, "GJ_button_01.png", 30.0f), nullptr, this, menu_selector(LevelSettingsLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	okBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 130.0f)));
	m_controlTouchID = -1;

	if (!settings->getIsLimited()) {
		// 2-player mode
		CCLabelBMFont* twoPlayerLabel = CCLabelBMFont::create("2-Player", goldFont);
		twoPlayerLabel->setScale(0.45f);
		m_internalLayer->addChild(twoPlayerLabel);
		twoPlayerLabel->setPosition(ccp(leftX, winSize.height * 0.5f - 90.0f + 14.0f));
		CCLabelBMFont* twoPlayerModeLabel = CCLabelBMFont::create("Mode:", goldFont);
		twoPlayerModeLabel->setScale(0.45f);
		m_internalLayer->addChild(twoPlayerModeLabel);
		twoPlayerModeLabel->setPosition(twoPlayerLabel->getPosition() + ccp(0, -14));
		createToggleButton("", menu_selector(LevelSettingsLayer::onTwoPlayerMode), !m_settingsObject->getTwoPlayerMode(), m_buttonMenu, twoPlayerModeLabel->getPosition() + ccp(0, -30));
		CCSprite* infoSprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
		infoSprite->setScale(0.6f);
		CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(infoSprite, nullptr, this, menu_selector(LevelSettingsLayer::onTwoPlayerModeInfo));
		infoBtn->setSizeMult(2.0f);
		m_buttonMenu->addChild(infoBtn);
		infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(twoPlayerLabel->getPosition() + ccp(0, 15)));

		// song: normal (official track) or custom (newgrounds song)
		CCLabelBMFont* songLabel = CCLabelBMFont::create("Select Song:", goldFont);
		m_internalLayer->addChild(songLabel);
		songLabel->setScale(0.8f);
		songLabel->setPosition(ccp(winSize.width * 0.5f - 65.0f, winSize.height * 0.5f - 9.0f));

		CCScale9Sprite* songBG = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
		songBG->setOpacity(75);
		songBG->setContentSize(CCSize(300, 90));
		m_internalLayer->addChild(songBG, -1);
		songBG->setPosition(ccp(winSize.width * 0.5f, songLabel->getPosition().y - 58.0f));
		m_normalSongNodes = CCArray::create();
		m_normalSongNodes->retain();
		m_customSongNodes = CCArray::create();
		m_customSongNodes->retain();

		const char* font = "bigFont.fnt";
		m_audioLabel = CCLabelBMFont::create(" ", font);
		m_internalLayer->addChild(m_audioLabel);
		m_audioLabel->setPosition(songBG->getPosition());
		m_normalSongNodes->addObject(m_audioLabel);
		updateAudioLabel();

		float audioY = m_audioLabel->getPosition().y;
		CCSprite* leftSprite = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
		leftSprite->setScale(1.2f);
		CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(leftSprite, nullptr, this, menu_selector(LevelSettingsLayer::audioPrevious));
		m_buttonMenu->addChild(prevBtn);
		m_normalSongNodes->addObject(prevBtn);
		prevBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 120.0f, audioY)));
		prevBtn->setSizeMult(2.0f);

		CCSprite* rightSprite = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
		rightSprite->setScale(1.2f);
		CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(rightSprite, nullptr, this, menu_selector(LevelSettingsLayer::audioNext));
		m_buttonMenu->addChild(nextBtn);
		m_normalSongNodes->addObject(nextBtn);
		nextBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 120.0f, audioY)));
		nextBtn->setSizeMult(2.0f);

		m_normalSongBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Normal", 40, 0, 0.4f, false, font, "GJ_button_01.png", 20.0f), nullptr, this, menu_selector(LevelSettingsLayer::onSongMode));
		m_normalSongBtn->setSizeMult(1.1f);
		m_buttonMenu->addChild(m_normalSongBtn);
		m_normalSongBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 40.0f, songLabel->getPosition().y - 1.0f)));
		m_normalSongBtn->setTag(1);

		m_customSongBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Custom", 40, 0, 0.4f, false, font, "GJ_button_01.png", 20.0f), nullptr, this, menu_selector(LevelSettingsLayer::onSongMode));
		m_customSongBtn->setSizeMult(1.1f);
		m_buttonMenu->addChild(m_customSongBtn);
		m_customSongBtn->setPosition(m_normalSongBtn->getPosition() + ccp(62, 0));
		m_customSongBtn->setTag(2);

		m_selectCustomSongBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Select Custom song", 140, 0, 0.8f, true, font, "GJ_button_04.png", 30.0f), nullptr, this, menu_selector(LevelSettingsLayer::onOpenCustomSong));
		m_buttonMenu->addChild(m_selectCustomSongBtn);
		m_selectCustomSongBtn->setPosition(m_buttonMenu->convertToNodeSpace(songBG->getPosition()));
		m_customSongNodes->addObject(m_selectCustomSongBtn);

		m_changeSongBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_changeSongBtn_001.png"), nullptr, this, menu_selector(LevelSettingsLayer::onOpenCustomSong));
		m_buttonMenu->addChild(m_changeSongBtn);
		m_changeSongBtn->setPosition(m_buttonMenu->convertToNodeSpace(songBG->getPosition() + ccp(127, -20)));
		m_customSongNodes->addObject(m_changeSongBtn);

		int songID = m_settingsObject->getLevel()->getSongID();
		SongInfoObject* songInfo = songID ? MusicDownloadManager::sharedState()->getSongInfoObject(songID) : nullptr;
		m_songWidget = CustomSongWidget::create(songInfo, m_settingsObject, false, true, false, false, true);
		m_internalLayer->addChild(m_songWidget);
		m_songWidget->setPosition(songBG->getPosition());

		if (m_settingsObject->getLevel()->getSongID())
			onSongMode(m_customSongBtn);
		else
			onSongMode(m_normalSongBtn);
	}
	else {
		CCLabelBMFont* flipLabel = CCLabelBMFont::create("Flip Gravity", goldFont);
		flipLabel->setScale(0.6f);
		m_internalLayer->addChild(flipLabel);
		flipLabel->setPosition(ccp(leftX + 10.0f, winSize.height * 0.5f - 90.0f));
		createToggleButton("", menu_selector(LevelSettingsLayer::onGravityFlipped), !m_settingsObject->getGravityFlipped(), m_buttonMenu, flipLabel->getPosition() + ccp(0, -30));
	}

	// start speed
	m_speedButtons = CCArray::create();
	m_speedButtons->retain();

	CCLabelBMFont* speedLabel = CCLabelBMFont::create("Speed:", goldFont);
	m_internalLayer->addChild(speedLabel);
	speedLabel->setScale(0.8f);
	speedLabel->setPosition(ccp(leftX, winSize.height * 0.5f + 130.0f));

	const char* speedFrames[4] = { "boost_01_001.png", "boost_02_001.png", "boost_03_001.png", "boost_04_001.png" };
	const int speedTags[4] = { 1, 0, 2, 3 };
	CCMenuItemSpriteExtra* speedBtns[4];
	for (int i = 0; i < 4; i++) {
		CCSprite* speedSprite = CCSprite::createWithSpriteFrameName(speedFrames[i]);
		speedSprite->setScale(0.5f);
		speedBtns[i] = CCMenuItemSpriteExtra::create(speedSprite, nullptr, this, menu_selector(LevelSettingsLayer::onSelectSpeed));
		speedBtns[i]->setTag(speedTags[i]);
		speedBtns[i]->setSizeMult(1.5f);
		m_buttonMenu->addChild(speedBtns[i]);
		m_speedButtons->addObject(speedBtns[i]);
	}
	speedBtns[0]->setPosition(m_buttonMenu->convertToNodeSpace(speedLabel->getPosition() + ccp(-3, -30)));
	for (int i = 1; i < 4; i++)
		speedBtns[i]->setPosition(speedBtns[i - 1]->getPosition() + ccp(0, -40));
	onSelectSpeed(nullptr);
	return true;
}

// 0x223690
void LevelSettingsLayer::registerWithTouchDispatcher()
{
	CCTouchDispatcher* dispatcher = CCDirector::sharedDirector()->getTouchDispatcher();
	dispatcher->addTargetedDelegate(this, dispatcher->getTargetPrio() - 1, true);
}

// 0x22f500
void LevelSettingsLayer::updateAudioLabel()
{
	int track = m_settingsObject->getLevel()->getAudioTrack();
	m_audioLabel->setString(CCString::createWithFormat("%02d: %s", track + 1, LevelTools::getAudioTitle(track).c_str())->getCString());
	float scale = 0.8f;
	if (0.8f > 200.0f / m_audioLabel->getContentSize().width)
		scale = 200.0f / m_audioLabel->getContentSize().width;
	m_audioLabel->setScale(scale);
}

// 0x2b0340 (2.011: 20 official tracks; picking one clears the custom song)
void LevelSettingsLayer::selectSong(int song)
{
	if (song > 19)
		song = 19;
	if (song < 0)
		song = 0;
	m_settingsObject->getLevel()->setAudioTrack(song);
	m_settingsObject->getLevel()->setSongID(0);
	updateAudioLabel();
}

// 0x233000
void LevelSettingsLayer::audioPrevious(CCObject* sender)
{
	int track = m_settingsObject->getLevel()->getAudioTrack();
	if (track != 0)
		selectSong(track - 1);
}

// 0x2b0440
void LevelSettingsLayer::audioNext(CCObject* sender)
{
	int track = m_settingsObject->getLevel()->getAudioTrack();
	if (track != 19)
		selectSong(track + 1);
}

// 0x223010 (tag 1: normal song, tag 2: custom song)
void LevelSettingsLayer::onSongMode(CCObject* sender)
{
	bool custom = static_cast<CCNode*>(sender)->getTag() == 2;
	GJGameLevel* level = m_settingsObject->getLevel();
	if ((level->getSongID() == 0) == custom)
		m_settingsObject->setSongChanged(true);

	if (custom) {
		static_cast<ButtonSprite*>(m_normalSongBtn->getNormalImage())->updateBGImage("GJ_button_04.png");
		static_cast<ButtonSprite*>(m_customSongBtn->getNormalImage())->updateBGImage("GJ_button_01.png");
	}
	else {
		level->setSongID(0);
		static_cast<ButtonSprite*>(m_normalSongBtn->getNormalImage())->updateBGImage("GJ_button_01.png");
		static_cast<ButtonSprite*>(m_customSongBtn->getNormalImage())->updateBGImage("GJ_button_04.png");
	}

	for (unsigned int i = 0; i < m_normalSongNodes->count(); i++)
		static_cast<CCNode*>(m_normalSongNodes->objectAtIndex(i))->setVisible(!custom);
	for (unsigned int i = 0; i < m_customSongNodes->count(); i++)
		static_cast<CCNode*>(m_customSongNodes->objectAtIndex(i))->setVisible(custom);

	int songID = level->getSongID();
	m_songWidget->updateSongObject(SongInfoObject::create(songID));
	if (custom && songID) {
		m_songWidget->setVisible(true);
		m_selectCustomSongBtn->setVisible(false);
		m_changeSongBtn->setVisible(true);
	}
	else if (custom) {
		m_songWidget->setVisible(false);
		m_selectCustomSongBtn->setVisible(true);
		m_changeSongBtn->setVisible(false);
	}
	else {
		m_songWidget->setVisible(false);
		m_selectCustomSongBtn->setVisible(false);
		m_changeSongBtn->setVisible(false);
	}
}

// 0x2331b0 (gv "0016": the custom song terms were accepted)
void LevelSettingsLayer::onOpenCustomSong(CCObject* sender)
{
	if (GameManager::sharedState()->getGameVariable("0016"))
		showCustomSongSelect();
	else
		MusicDownloadManager::sharedState()->showTOS(this);
}

// 0x2330c0
void LevelSettingsLayer::showCustomSongSelect()
{
	CustomSongLayer* layer = CustomSongLayer::create(m_settingsObject);
	layer->setDelegate(this);
	layer->show();
}

// 0x223310
void LevelSettingsLayer::customSongLayerClosed()
{
	onSongMode(m_customSongBtn);
}

// 0x233130 (the terms alert from MusicDownloadManager::showTOS has tag 1)
void LevelSettingsLayer::FLAlert_Clicked(FLAlertLayer* alert, bool btn2)
{
	if (alert->getTag() != 1 || !btn2)
		return;
	GameManager::sharedState()->setGameVariable("0016", true);
	showCustomSongSelect();
}

// 0x2235b0
void LevelSettingsLayer::onSelectMode(CCObject* sender)
{
	if (sender)
		m_settingsObject->setStartMode(static_cast<CCNode*>(sender)->getTag());

	int mode = m_settingsObject->getStartMode();
	for (unsigned int i = 0; i < m_modeToggles->count(); i++)
	{
		CCMenuItemToggler* toggler = static_cast<CCMenuItemToggler*>(m_modeToggles->objectAtIndex(i));
		toggler->toggle(mode == toggler->getTag());
		toggler->setEnabled(mode != toggler->getTag());
	}
}

// 0x295410
void LevelSettingsLayer::onSelectSpeed(CCObject* sender)
{
	if (sender)
		m_settingsObject->setStartSpeed(static_cast<CCNode*>(sender)->getTag());

	int speed = m_settingsObject->getStartSpeed();
	for (unsigned int i = 0; i < m_speedButtons->count(); i++)
	{
		CCMenuItemSpriteExtra* btn = static_cast<CCMenuItemSpriteExtra*>(m_speedButtons->objectAtIndex(i));
		CCSprite* sprite = static_cast<CCSprite*>(btn->getNormalImage());
		sprite->setColor(speed == btn->getTag() ? ccc3(255, 255, 255) : ccc3(0, 0, 0));
		sprite->setOpacity(speed == btn->getTag() ? 255 : 85);
	}
}

// 0x2221d0
void LevelSettingsLayer::onMiniMode(CCObject* sender)
{
	m_settingsObject->setStartMiniMode(!m_settingsObject->getStartMiniMode());
}

// 0x222210
void LevelSettingsLayer::onDualMode(CCObject* sender)
{
	m_settingsObject->setStartDualMode(!m_settingsObject->getStartDualMode());
}

// 0x222250
void LevelSettingsLayer::onTwoPlayerMode(CCObject* sender)
{
	m_settingsObject->setTwoPlayerMode(!m_settingsObject->getTwoPlayerMode());
}

// 0x222290
void LevelSettingsLayer::onGravityFlipped(CCObject* sender)
{
	m_settingsObject->setGravityFlipped(!m_settingsObject->getGravityFlipped());
}

// 0x223c10
void LevelSettingsLayer::onTwoPlayerModeInfo(CCObject* sender)
{
	FLAlertLayer::create(nullptr, "2-Player Mode", CCString::createWithFormat("Players are controlled separately.\n<cl>Player 1:</c> Left side\n<cg>Player 2:</c> Right side\n<cy>(You can change the controls in the options menu)</c>")->getCString(), "OK", nullptr, 300.0f)->show();
}

// 0x2ac6b0 (tag: 0 BG, 1 G, 2 G2, 3 Line, 4 Obj, 5 3DL; the popup's tag is not set in 2.011)
void LevelSettingsLayer::showPicker(int tag, ColorAction* action)
{
	ColorSelectPopup* popup = ColorSelectPopup::create(action);
	popup->setDelegate(this);
	popup->show();
}

// 0x2ac8f0
void LevelSettingsLayer::onBG(CCObject* sender)
{
	showPicker(0, m_settingsObject->getColorManager()->getColorAction(1000));
}

// 0x2ac890
void LevelSettingsLayer::onG(CCObject* sender)
{
	showPicker(1, m_settingsObject->getColorManager()->getColorAction(1001));
}

// 0x2ac830
void LevelSettingsLayer::onG2(CCObject* sender)
{
	showPicker(2, m_settingsObject->getColorManager()->getColorAction(1009));
}

// 0x2ac7d0
void LevelSettingsLayer::onLine(CCObject* sender)
{
	showPicker(3, m_settingsObject->getColorManager()->getColorAction(1002));
}

// 0x2ac770
void LevelSettingsLayer::onObj(CCObject* sender)
{
	showPicker(4, m_settingsObject->getColorManager()->getColorAction(1004));
}

// 0x2ac710
void LevelSettingsLayer::on3DLine(CCObject* sender)
{
	showPicker(5, m_settingsObject->getColorManager()->getColorAction(1003));
}

// 0x295da0 ("More:": every color channel)
void LevelSettingsLayer::onCol(CCObject* sender)
{
	GJColorSetupLayer::create(m_settingsObject)->show();
}

// 0x295a30
void LevelSettingsLayer::onSelectFont(CCObject* sender)
{
	SelectFontLayer::create(m_editorLayer)->show();
}

// 0x2acad0
void LevelSettingsLayer::colorSelectClosed(ColorSelectPopup* popup)
{
	updateColorSprites();
}

// 0x2aca20 (the binary updates the BG sprite twice)
void LevelSettingsLayer::updateColorSprites()
{
	updateColorSprite(m_bgColorSprite);
	updateColorSprite(m_bgColorSprite);
	updateColorSprite(m_gColorSprite);
	updateColorSprite(m_g2ColorSprite);
	updateColorSprite(m_lineColorSprite);
	updateColorSprite(m_objColorSprite);
	updateColorSprite(m_3dlColorSprite);
}

// 0x2ac950 (the sprite's tag is its color index; reads the editor's level settings, not m_settingsObject)
void LevelSettingsLayer::updateColorSprite(ColorChannelSprite* sprite)
{
	if (!m_editorLayer)
		return;
	int colorIdx = sprite->getTag();
	if (m_editorLayer->getLevelSettings()->getColorManager()->colorExists(colorIdx))
		sprite->updateValues(m_editorLayer->getLevelSettings()->getColorManager()->getColorAction(colorIdx));
	else
		sprite->setColor(ccc3(255, 255, 255));
}

// 0x2b1170
void LevelSettingsLayer::onBGArt(CCObject* sender)
{
	SelectArtLayer* layer = SelectArtLayer::create(kSelectArtTypeBackground);
	layer->setDelegate(this);
	layer->show();
}

// 0x2b1210
void LevelSettingsLayer::onGArt(CCObject* sender)
{
	SelectArtLayer* layer = SelectArtLayer::create(kSelectArtTypeGround);
	// TODO(SelectArtLayer::updateSelectedCustom): needed here
	layer->updateSelectedCustom(m_settingsObject->getGLineIdx());
	layer->setDelegate(this);
	layer->show();
}

// 0x2976c0
void LevelSettingsLayer::selectArtClosed(SelectArtLayer* layer)
{
	if (layer->getType() == kSelectArtTypeBackground)
	{
		if (m_editorLayer)
			m_editorLayer->removeBackground();
		m_settingsObject->setBGIdx(layer->getSelected());
		GameManager::sharedState()->loadBackground(layer->getSelected());
		m_bgArtSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("bgIcon_%02d_001.png", layer->getSelected())->getCString()));
		if (m_editorLayer)
			m_editorLayer->createBackground();
	}
	else
	{
		if (m_editorLayer)
			m_editorLayer->removeGroundLayer();
		m_settingsObject->setGIdx(layer->getSelected());
		// TODO(SelectArtLayer::getSelectedCustom): needed here
		m_settingsObject->setGLineIdx(layer->getSelectedCustom());
		GameManager::sharedState()->loadGround(layer->getSelected());
		m_gArtSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("gIcon_%02d_001.png", layer->getSelected())->getCString()));
		if (m_editorLayer)
			m_editorLayer->createGroundLayer();
	}
}

// 0x2950a0 (also notifies when the song changed; never for limited settings)
void LevelSettingsLayer::onClose(CCObject* sender)
{
	if (!m_settingsObject->getIsLimited()) {
		// the binary compares the start speed against 0 (not against m_initialStartSpeed)
		if (m_settingsObject->getLevel()->getAudioTrack() != m_initialAudioTrack || m_settingsObject->getStartSpeed()
			|| m_initialStartSpeed || m_settingsObject->getSongChanged()) {
			m_settingsObject->setSongChanged(false);
			if (m_delegate)
				m_delegate->levelSettingsUpdated();
		}
	}
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x2223d0
void LevelSettingsLayer::keyBackClicked()
{
	onClose(nullptr);
}


// createToggleButton: unchanged
// 0x22ee90
void LevelSettingsLayer::createToggleButton(std::string label, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint pos)
{
	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSprite->setScale(0.8f);
	offSprite->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSprite, offSprite, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(pos));
	toggler->setSizeMult(1.5f);

	if (label.length() == 0)
		return;

	CCLabelBMFont* labelNode = CCLabelBMFont::create(label.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(labelNode);
	labelNode->setAnchorPoint(ccp(0, 0.5f));
	labelNode->setPosition(pos + ccp(onSprite->getContentSize().width * 0.5f * 0.8f + 6.0f, 0));

	if (labelNode->getContentSize().width > 110.0f)
		labelNode->setScale(110.0f / labelNode->getContentSize().width);
	labelNode->setScale(labelNode->getScale() > 0.5f ? 0.5f : labelNode->getScale());
	// the binary sets 0.35 right after the clamp above
	labelNode->setScale(0.35f);
}
