#include "LevelSettingsLayer.h"
#include "GameManager.h"
#include "GJGameLevel.h"
#include "LevelTools.h"
#include "ButtonSprite.h"
#include "MusicDownloadManager.h"
#include "SongInfoObject.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x232cd0)
LevelSettingsLayer::LevelSettingsLayer()
{
	m_initialAudioTrack = 0;
	m_initialStartSpeed = 0;
	m_bgColorSprite = nullptr;
	m_gColorSprite = nullptr;
	m_lineColorSprite = nullptr;
	m_objColorSprite = nullptr;
	m_3dlColorSprite = nullptr;
	m_col1ColorSprite = nullptr;
	m_col2ColorSprite = nullptr;
	m_col3ColorSprite = nullptr;
	m_col4ColorSprite = nullptr;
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

// 0x222e80
LevelSettingsLayer::~LevelSettingsLayer()
{
	CC_SAFE_RELEASE(m_settingsObject);
	CC_SAFE_RELEASE(m_modeToggles);
	CC_SAFE_RELEASE(m_speedButtons);
	CC_SAFE_RELEASE(m_normalSongNodes);
	CC_SAFE_RELEASE(m_customSongNodes);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
}

// 0x232ce0
LevelSettingsLayer* LevelSettingsLayer::create(LevelSettingsObject* settings)
{
	LevelSettingsLayer* pRet = new LevelSettingsLayer();
	if (pRet->init(settings)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x22f640
bool LevelSettingsLayer::init(LevelSettingsObject* settings)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio();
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

	CCScale9Sprite* bg = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(150);
	bg->setContentSize(CCSize(450, 300));
	m_internalLayer->addChild(bg, -2);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	float limitOffset = 30.0f;
	if (!settings->getIsLimited()) {
		// 1.93: level colours as SettingsColorObjects, including colour 1-4 and 3DL
		CCLabelBMFont* colorTitle = CCLabelBMFont::create("Select Color:", "goldFont.fnt");
		colorTitle->setScale(0.8f);
		m_internalLayer->addChild(colorTitle);
		colorTitle->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f));

		const char* names[9] = { "BG:", "G:", "L:", "Obj:", "Col1:", "Col2:", "Col3:", "Col4:", "3DL:" };
		CCLabelBMFont* labels[9];
		for (int i = 0; i < 9; i++) {
			labels[i] = CCLabelBMFont::create(names[i], "bigFont.fnt");
			labels[i]->setScale(0.3f);
			m_internalLayer->addChild(labels[i]);
		}
		// x offsets: BG, G, L, Obj, 3DL, Col1-4 from left to right
		const float labelX[9] = { -136.0f, -102.0f, -68.0f, -34.0f, 34.0f, 68.0f, 102.0f, 136.0f, 0.0f };
		float colorY = colorTitle->getPosition().y - limitOffset;
		for (int i = 0; i < 9; i++)
			labels[i]->setPosition(ccp(winSize.width * 0.5f + labelX[i], colorY));

		SettingsColorObject* colors[9] = { m_settingsObject->getBackgroundColor(), m_settingsObject->getGroundColor(),
			m_settingsObject->getLineColor(), m_settingsObject->getObjectColor(), m_settingsObject->getCustomColor01(),
			m_settingsObject->getCustomColor02(), m_settingsObject->getCustomColor03(), m_settingsObject->getCustomColor04(),
			m_settingsObject->getDLineColor() };
		SEL_MenuHandler selectors[9] = { menu_selector(LevelSettingsLayer::onBG), menu_selector(LevelSettingsLayer::onG),
			menu_selector(LevelSettingsLayer::onLine), menu_selector(LevelSettingsLayer::onObj), menu_selector(LevelSettingsLayer::onCol1),
			menu_selector(LevelSettingsLayer::onCol2), menu_selector(LevelSettingsLayer::onCol3), menu_selector(LevelSettingsLayer::onCol4),
			menu_selector(LevelSettingsLayer::on3DLine) };
		CCSprite** sprites[9] = { &m_bgColorSprite, &m_gColorSprite, &m_lineColorSprite, &m_objColorSprite, &m_col1ColorSprite,
			&m_col2ColorSprite, &m_col3ColorSprite, &m_col4ColorSprite, &m_3dlColorSprite };
		CCMenuItemSpriteExtra* buttons[9];
		for (int i = 0; i < 9; i++) {
			*sprites[i] = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
			(*sprites[i])->setScale(0.8f);
			(*sprites[i])->setColor(colors[i]->getColor());
			buttons[i] = CCMenuItemSpriteExtra::create(*sprites[i], nullptr, this, selectors[i]);
			m_buttonMenu->addChild(buttons[i]);
		}
		for (int i = 0; i < 9; i++)
			buttons[i]->setPosition(m_buttonMenu->convertToNodeSpace(labels[i]->getPosition() + ccp(0, -22)));
	}

	// start mode
	m_modeToggles = CCArray::create();
	m_modeToggles->retain();

	CCLabelBMFont* modeLabel = CCLabelBMFont::create("Select Mode:", "goldFont.fnt");
	modeLabel->setScale(0.8f);
	m_internalLayer->addChild(modeLabel);
	modeLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f));

	const char* modeOn[5] = { "gj_iconBtn_on_001.png", "gj_shipBtn_on_001.png", "gj_ballBtn_on_001.png", "gj_birdBtn_on_001.png", "gj_dartBtn_on_001.png" };
	const char* modeOff[5] = { "gj_iconBtn_off_001.png", "gj_shipBtn_off_001.png", "gj_ballBtn_off_001.png", "gj_birdBtn_off_001.png", "gj_dartBtn_off_001.png" };
	CCMenuItemToggler* modeToggles[5];
	for (int i = 0; i < 5; i++) {
		CCSprite* onSprite = CCSprite::createWithSpriteFrameName(modeOn[i]);
		CCSprite* offSprite = CCSprite::createWithSpriteFrameName(modeOff[i]);
		modeToggles[i] = CCMenuItemToggler::create(offSprite, onSprite, this, menu_selector(LevelSettingsLayer::onSelectMode));
		modeToggles[i]->setSizeMult(1.2f);
		m_buttonMenu->addChild(modeToggles[i]);
		modeToggles[i]->setTag(i);
		m_modeToggles->addObject(modeToggles[i]);
	}
	for (int i = 0; i < 5; i++)
		modeToggles[i]->setPosition(m_buttonMenu->convertToNodeSpace(modeLabel->getPosition() + ccp(-90.0f + 45.0f * i, -35)));
	onSelectMode(nullptr);

	// background / ground art
	float leftX = winSize.width * 0.5f - 185.0f;
	float artX = winSize.width * 0.5f + 185.0f;
	if (!settings->getIsLimited()) {
		CCLabelBMFont* bgArtLabel = CCLabelBMFont::create("BG:", "goldFont.fnt");
		bgArtLabel->setScale(0.6f);
		m_internalLayer->addChild(bgArtLabel);
		bgArtLabel->setPosition(ccp(artX, winSize.height * 0.5f + 100.0f + limitOffset));
		m_bgArtSprite = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("bgIcon_%02d_001.png", GameManager::sharedState()->getLoadedBGIdx())->getCString());
		CCMenuItemSpriteExtra* bgArtBtn = CCMenuItemSpriteExtra::create(m_bgArtSprite, nullptr, this, menu_selector(LevelSettingsLayer::onBGArt));
		m_buttonMenu->addChild(bgArtBtn);
		bgArtBtn->setPosition(m_buttonMenu->convertToNodeSpace(bgArtLabel->getPosition() + ccp(0, -35)));

		CCLabelBMFont* gArtLabel = CCLabelBMFont::create("G:", "goldFont.fnt");
		gArtLabel->setScale(0.6f);
		m_internalLayer->addChild(gArtLabel);
		gArtLabel->setPosition(ccp(artX, winSize.height * 0.5f + 55.0f));
		m_gArtSprite = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("gIcon_%02d_001.png", GameManager::sharedState()->getLoadedGIdx())->getCString());
		CCMenuItemSpriteExtra* gArtBtn = CCMenuItemSpriteExtra::create(m_gArtSprite, nullptr, this, menu_selector(LevelSettingsLayer::onGArt));
		m_buttonMenu->addChild(gArtBtn);
		gArtBtn->setPosition(m_buttonMenu->convertToNodeSpace(gArtLabel->getPosition() + ccp(0, -35)));
	}

	// mini mode
	CCLabelBMFont* miniLabel = CCLabelBMFont::create("Mini:", "goldFont.fnt");
	miniLabel->setScale(0.6f);
	m_internalLayer->addChild(miniLabel);
	miniLabel->setPosition(ccp(artX, winSize.height * 0.5f - limitOffset));
	createToggleButton("", menu_selector(LevelSettingsLayer::onMiniMode), !m_settingsObject->getStartMiniMode(), m_buttonMenu, miniLabel->getPosition() + ccp(0, -30));

	// dual mode
	CCLabelBMFont* dualLabel = CCLabelBMFont::create("Dual:", "goldFont.fnt");
	dualLabel->setScale(0.6f);
	m_internalLayer->addChild(dualLabel);
	dualLabel->setPosition(miniLabel->getPosition() + ccp(0, -60));
	createToggleButton("", menu_selector(LevelSettingsLayer::onDualMode), !m_settingsObject->getStartDualMode(), m_buttonMenu, dualLabel->getPosition() + ccp(0, -30));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), nullptr, this, menu_selector(LevelSettingsLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	okBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 137.0f)));
	m_controlTouchID = -1;

	if (!settings->getIsLimited()) {
		// 2-player mode
		CCLabelBMFont* twoPlayerLabel = CCLabelBMFont::create("2-Player", "goldFont.fnt");
		twoPlayerLabel->setScale(0.45f);
		m_internalLayer->addChild(twoPlayerLabel);
		twoPlayerLabel->setPosition(ccp(leftX, winSize.height * 0.5f - 90.0f + 14.0f));
		CCLabelBMFont* twoPlayerModeLabel = CCLabelBMFont::create("Mode:", "goldFont.fnt");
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
		CCLabelBMFont* songLabel = CCLabelBMFont::create("Select Song:", "goldFont.fnt");
		m_internalLayer->addChild(songLabel);
		songLabel->setScale(0.8f);
		songLabel->setPosition(ccp(winSize.width * 0.5f - 65.0f, winSize.height * 0.5f - 18.0f));

		CCScale9Sprite* songBG = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
		songBG->setOpacity(255);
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

		m_selectCustomSongBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Select Custom song", 140, 0, 0.8f, false, font, "GJ_button_04.png", 30.0f), nullptr, this, menu_selector(LevelSettingsLayer::onOpenCustomSong));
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
		CCLabelBMFont* flipLabel = CCLabelBMFont::create("Flip Gravity", "goldFont.fnt");
		flipLabel->setScale(0.6f);
		m_internalLayer->addChild(flipLabel);
		flipLabel->setPosition(ccp(leftX + 10.0f, winSize.height * 0.5f - 90.0f));
		createToggleButton("", menu_selector(LevelSettingsLayer::onGravityFlipped), !m_settingsObject->getGravityFlipped(), m_buttonMenu, flipLabel->getPosition() + ccp(0, -30));
	}

	// start speed
	m_speedButtons = CCArray::create();
	m_speedButtons->retain();

	CCLabelBMFont* speedLabel = CCLabelBMFont::create("Speed:", "goldFont.fnt");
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

// 0x232f60 (1.93: 18 official tracks; picking one clears the custom song)
void LevelSettingsLayer::selectSong(int song)
{
	if (song > 17)
		song = 17;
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

// 0x233060
void LevelSettingsLayer::audioNext(CCObject* sender)
{
	int track = m_settingsObject->getLevel()->getAudioTrack();
	if (track != 17)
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

// 0x2226d0
void LevelSettingsLayer::onSelectSpeed(CCObject* sender)
{
	if (sender)
		m_settingsObject->setStartSpeed(static_cast<CCNode*>(sender)->getTag());

	int speed = m_settingsObject->getStartSpeed();
	for (unsigned int i = 0; i < m_speedButtons->count(); i++)
	{
		CCMenuItemSpriteExtra* btn = static_cast<CCMenuItemSpriteExtra*>(m_speedButtons->objectAtIndex(i));
		CCSprite* sprite = static_cast<CCSprite*>(btn->getNormalImage());
		if (speed == btn->getTag())
			sprite->setColor(ccc3(255, 255, 255));
		else
			sprite->setColor(ccc3(125, 125, 125));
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

// 0x22f150 (tag: 0 BG, 1 G, 2 L, 3 Obj, 4-7 colour 1-4, 8 3DL)
void LevelSettingsLayer::showPicker(int tag, SettingsColorObject* color)
{
	ColorSelectPopup* popup = ColorSelectPopup::create(tag, color->getCustom(), color->getBlend());
	popup->setDelegate(this);
	popup->selectColor(color->getColor());
	popup->setTag(tag);
	popup->show();
}

// 0x22f4b0
void LevelSettingsLayer::onBG(CCObject* sender)
{
	showPicker(0, m_settingsObject->getBackgroundColor());
}

// 0x22f460
void LevelSettingsLayer::onG(CCObject* sender)
{
	showPicker(1, m_settingsObject->getGroundColor());
}

// 0x22f410
void LevelSettingsLayer::onLine(CCObject* sender)
{
	showPicker(2, m_settingsObject->getLineColor());
}

// 0x22f3c0
void LevelSettingsLayer::onObj(CCObject* sender)
{
	showPicker(3, m_settingsObject->getObjectColor());
}

// 0x22f370
void LevelSettingsLayer::onCol1(CCObject* sender)
{
	showPicker(4, m_settingsObject->getCustomColor01());
}

// 0x22f320
void LevelSettingsLayer::onCol2(CCObject* sender)
{
	showPicker(5, m_settingsObject->getCustomColor02());
}

// 0x22f2d0
void LevelSettingsLayer::onCol3(CCObject* sender)
{
	showPicker(6, m_settingsObject->getCustomColor03());
}

// 0x22f280
void LevelSettingsLayer::onCol4(CCObject* sender)
{
	showPicker(7, m_settingsObject->getCustomColor04());
}

// 0x22f230
void LevelSettingsLayer::on3DLine(CCObject* sender)
{
	showPicker(8, m_settingsObject->getDLineColor());
}

// 0x223350
void LevelSettingsLayer::colorSelectClosed(ColorSelectPopup* popup)
{
	SettingsColorObject* color;
	CCSprite* sprite;
	switch (popup->getTag()) {
	case 0: color = m_settingsObject->getBackgroundColor(); sprite = m_bgColorSprite; break;
	case 1: color = m_settingsObject->getGroundColor(); sprite = m_gColorSprite; break;
	case 2: color = m_settingsObject->getLineColor(); sprite = m_lineColorSprite; break;
	case 3: color = m_settingsObject->getObjectColor(); sprite = m_objColorSprite; break;
	case 4: color = m_settingsObject->getCustomColor01(); sprite = m_col1ColorSprite; break;
	case 5: color = m_settingsObject->getCustomColor02(); sprite = m_col2ColorSprite; break;
	case 6: color = m_settingsObject->getCustomColor03(); sprite = m_col3ColorSprite; break;
	case 7: color = m_settingsObject->getCustomColor04(); sprite = m_col4ColorSprite; break;
	case 8: color = m_settingsObject->getDLineColor(); sprite = m_3dlColorSprite; break;
	default: return;
	}
	if (!color)
		return;
	ccColor3B value = popup->getColorValue();
	color->setColor(value);
	color->setCustom(popup->getCustom());
	color->setBlend(popup->getCustom2() == 1);
	sprite->setColor(value);
}

// 0x233950
void LevelSettingsLayer::onBGArt(CCObject* sender)
{
	SelectArtLayer* layer = SelectArtLayer::create(kSelectArtTypeBackground);
	layer->setDelegate(this);
	layer->show();
}

// 0x2338f0
void LevelSettingsLayer::onGArt(CCObject* sender)
{
	SelectArtLayer* layer = SelectArtLayer::create(kSelectArtTypeGround);
	layer->setDelegate(this);
	layer->show();
}

// 0x2241c0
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
		m_settingsObject->setGIdx(layer->getSelected());
		GameManager::sharedState()->loadGround(layer->getSelected());
		m_gArtSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("gIcon_%02d_001.png", layer->getSelected())->getCString()));
	}
}

// 0x2222d0 (1.93: also notifies when the song changed; never for limited settings)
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
