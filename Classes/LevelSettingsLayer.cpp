#include "LevelSettingsLayer.h"
#include "GameManager.h"
#include "LevelTools.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x1d8ba0); m_bgArtSprite/m_gArtSprite are left uninitialized there
LevelSettingsLayer::LevelSettingsLayer()
{
	m_initialAudioTrack = 0;
	m_initialStartSpeed = 0;
	m_bgColorSprite = nullptr;
	m_gColorSprite = nullptr;
	m_lineColorSprite = nullptr;
	m_objColorSprite = nullptr;
	m_tintObjColorSprite = nullptr;
	m_settingsObject = nullptr;
	m_audioLabel = nullptr;
	m_modeToggles = nullptr;
	m_speedButtons = nullptr;
	m_delegate = nullptr;
	m_editorLayer = nullptr;
}

// 0x1ceb00
LevelSettingsLayer::~LevelSettingsLayer()
{
	CC_SAFE_RELEASE(m_settingsObject);
	CC_SAFE_RELEASE(m_modeToggles);
	CC_SAFE_RELEASE(m_speedButtons);
}

// 0x1d8ba0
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

// 0x1d6b70
bool LevelSettingsLayer::init(LevelSettingsObject* settings)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_settingsObject = settings;
	settings->retain();
	m_initialAudioTrack = m_settingsObject->getAudioTrack();
	m_initialStartSpeed = m_settingsObject->getStartSpeed();

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(150);
	bg->setContentSize(CCSize(450, 300));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	// colors (not for limited settings, e.g. start positions)
	if (!settings->getIsLimited())
	{
		CCLabelBMFont* colorTitle = CCLabelBMFont::create("Select Color:", "goldFont.fnt");
		colorTitle->setScale(0.8f);
		m_internalLayer->addChild(colorTitle);
		colorTitle->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f));

		CCLabelBMFont* bgLabel = CCLabelBMFont::create("BG:", "bigFont.fnt");
		bgLabel->setScale(0.5f);
		m_internalLayer->addChild(bgLabel);
		CCLabelBMFont* gLabel = CCLabelBMFont::create("G:", "bigFont.fnt");
		gLabel->setScale(0.5f);
		m_internalLayer->addChild(gLabel);
		CCLabelBMFont* lineLabel = CCLabelBMFont::create("L:", "bigFont.fnt");
		lineLabel->setScale(0.5f);
		m_internalLayer->addChild(lineLabel);
		CCLabelBMFont* objLabel = CCLabelBMFont::create("Obj:", "bigFont.fnt");
		objLabel->setScale(0.5f);
		m_internalLayer->addChild(objLabel);
		CCLabelBMFont* tintObjLabel = CCLabelBMFont::create("Obj2:", "bigFont.fnt");
		tintObjLabel->setScale(0.5f);
		m_internalLayer->addChild(tintObjLabel);

		float colorY = colorTitle->getPosition().y - 30.0f;
		bgLabel->setPosition(ccp(winSize.width * 0.5f - 100.0f, colorY));
		gLabel->setPosition(ccp(winSize.width * 0.5f - 50.0f, colorY));
		lineLabel->setPosition(ccp(winSize.width * 0.5f, colorY));
		objLabel->setPosition(ccp(winSize.width * 0.5f + 50.0f, colorY));
		tintObjLabel->setPosition(ccp(winSize.width * 0.5f + 100.0f, colorY));

		m_bgColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
		m_bgColorSprite->setColor(m_settingsObject->getStartBGColor());
		CCMenuItemSpriteExtra* bgBtn = CCMenuItemSpriteExtra::create(m_bgColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onBG));
		m_buttonMenu->addChild(bgBtn);

		m_gColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
		m_gColorSprite->setColor(m_settingsObject->getStartGColor());
		CCMenuItemSpriteExtra* gBtn = CCMenuItemSpriteExtra::create(m_gColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onG));
		m_buttonMenu->addChild(gBtn);

		m_lineColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
		m_lineColorSprite->setColor(m_settingsObject->getStartLineColor());
		CCMenuItemSpriteExtra* lineBtn = CCMenuItemSpriteExtra::create(m_lineColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onLine));
		m_buttonMenu->addChild(lineBtn);

		m_objColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
		m_objColorSprite->setColor(m_settingsObject->getStartObjColor());
		CCMenuItemSpriteExtra* objBtn = CCMenuItemSpriteExtra::create(m_objColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onObj));
		m_buttonMenu->addChild(objBtn);

		m_tintObjColorSprite = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
		m_tintObjColorSprite->setColor(m_settingsObject->getStartTintObjColor());
		CCMenuItemSpriteExtra* tintObjBtn = CCMenuItemSpriteExtra::create(m_tintObjColorSprite, nullptr, this, menu_selector(LevelSettingsLayer::onTObj));
		m_buttonMenu->addChild(tintObjBtn);

		bgBtn->setPosition(m_buttonMenu->convertToNodeSpace(bgLabel->getPosition() + ccp(0, -40)));
		gBtn->setPosition(m_buttonMenu->convertToNodeSpace(gLabel->getPosition() + ccp(0, -40)));
		lineBtn->setPosition(m_buttonMenu->convertToNodeSpace(lineLabel->getPosition() + ccp(0, -40)));
		objBtn->setPosition(m_buttonMenu->convertToNodeSpace(objLabel->getPosition() + ccp(0, -40)));
		tintObjBtn->setPosition(m_buttonMenu->convertToNodeSpace(tintObjLabel->getPosition() + ccp(0, -40)));
	}

	// start mode
	m_modeToggles = CCArray::create();
	m_modeToggles->retain();

	CCLabelBMFont* modeLabel = CCLabelBMFont::create("Select Mode:", "goldFont.fnt");
	modeLabel->setScale(0.8f);
	m_internalLayer->addChild(modeLabel);
	modeLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 20.0f));

	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("gj_iconBtn_on_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("gj_iconBtn_off_001.png");
	CCMenuItemToggler* cubeToggle = CCMenuItemToggler::create(offSprite, onSprite, this, menu_selector(LevelSettingsLayer::onSelectMode));
	cubeToggle->setSizeMult(1.2f);
	m_buttonMenu->addChild(cubeToggle);
	cubeToggle->setTag(0);
	m_modeToggles->addObject(cubeToggle);

	onSprite = CCSprite::createWithSpriteFrameName("gj_shipBtn_on_001.png");
	offSprite = CCSprite::createWithSpriteFrameName("gj_shipBtn_off_001.png");
	CCMenuItemToggler* shipToggle = CCMenuItemToggler::create(offSprite, onSprite, this, menu_selector(LevelSettingsLayer::onSelectMode));
	shipToggle->setSizeMult(1.2f);
	m_buttonMenu->addChild(shipToggle);
	shipToggle->setTag(1);
	m_modeToggles->addObject(shipToggle);

	onSprite = CCSprite::createWithSpriteFrameName("gj_ballBtn_on_001.png");
	offSprite = CCSprite::createWithSpriteFrameName("gj_ballBtn_off_001.png");
	CCMenuItemToggler* ballToggle = CCMenuItemToggler::create(offSprite, onSprite, this, menu_selector(LevelSettingsLayer::onSelectMode));
	ballToggle->setSizeMult(1.2f);
	m_buttonMenu->addChild(ballToggle);
	ballToggle->setTag(2);
	m_modeToggles->addObject(ballToggle);

	onSprite = CCSprite::createWithSpriteFrameName("gj_birdBtn_on_001.png");
	offSprite = CCSprite::createWithSpriteFrameName("gj_birdBtn_off_001.png");
	CCMenuItemToggler* birdToggle = CCMenuItemToggler::create(offSprite, onSprite, this, menu_selector(LevelSettingsLayer::onSelectMode));
	birdToggle->setSizeMult(1.2f);
	m_buttonMenu->addChild(birdToggle);
	birdToggle->setTag(3);
	m_modeToggles->addObject(birdToggle);

	cubeToggle->setPosition(m_buttonMenu->convertToNodeSpace(modeLabel->getPosition() + ccp(-75, -40)));
	shipToggle->setPosition(m_buttonMenu->convertToNodeSpace(modeLabel->getPosition() + ccp(-25, -40)));
	ballToggle->setPosition(m_buttonMenu->convertToNodeSpace(modeLabel->getPosition() + ccp(25, -40)));
	birdToggle->setPosition(m_buttonMenu->convertToNodeSpace(modeLabel->getPosition() + ccp(75, -40)));

	onSelectMode(nullptr);

	// background / ground art
	float artX = winSize.width * 0.5f + 180.0f;
	float limitOffset = 30.0f;

	if (!settings->getIsLimited())
	{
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
	okBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 130.0f)));

	m_controlTouchID = -1;

	if (!settings->getIsLimited())
	{
		// 2-player mode
		CCLabelBMFont* twoPlayerLabel = CCLabelBMFont::create("2-Player", "goldFont.fnt");
		twoPlayerLabel->setScale(0.6f);
		m_internalLayer->addChild(twoPlayerLabel);
		twoPlayerLabel->setPosition(ccp(winSize.width * 0.5f - 180.0f, winSize.height * 0.5f - 90.0f + 14.0f));

		CCLabelBMFont* twoPlayerModeLabel = CCLabelBMFont::create("Mode:", "goldFont.fnt");
		twoPlayerModeLabel->setScale(0.6f);
		m_internalLayer->addChild(twoPlayerModeLabel);
		twoPlayerModeLabel->setPosition(twoPlayerLabel->getPosition() + ccp(0, -14));

		createToggleButton("", menu_selector(LevelSettingsLayer::onTwoPlayerMode), !m_settingsObject->getTwoPlayerMode(), m_buttonMenu, twoPlayerModeLabel->getPosition() + ccp(0, -30));

		CCSprite* infoSprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
		infoSprite->setScale(0.6f);
		CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(infoSprite, nullptr, this, menu_selector(LevelSettingsLayer::onTwoPlayerModeInfo));
		infoBtn->setSizeMult(2.0f);
		m_buttonMenu->addChild(infoBtn);
		infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(twoPlayerLabel->getPosition() + ccp(0, 15)));

		// song
		CCLabelBMFont* songLabel = CCLabelBMFont::create("Select Song:", "goldFont.fnt");
		m_internalLayer->addChild(songLabel);
		songLabel->setScale(0.8f);
		songLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 60.0f));

		m_audioLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
		m_internalLayer->addChild(m_audioLabel);
		m_audioLabel->setPosition(songLabel->getPosition() + ccp(0, -30));
		updateAudioLabel();

		float audioY = m_audioLabel->getPosition().y;

		CCSprite* leftSprite = CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png");
		leftSprite->setScale(1.2f);
		CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(leftSprite, nullptr, this, menu_selector(LevelSettingsLayer::audioPrevious));
		m_buttonMenu->addChild(prevBtn);
		prevBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 120.0f, audioY)));
		prevBtn->setSizeMult(2.0f);

		CCSprite* rightSprite = CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png");
		rightSprite->setScale(1.2f);
		CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(rightSprite, nullptr, this, menu_selector(LevelSettingsLayer::audioNext));
		m_buttonMenu->addChild(nextBtn);
		nextBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 120.0f, audioY)));
		nextBtn->setSizeMult(2.0f);
	}
	else
	{
		CCLabelBMFont* flipLabel = CCLabelBMFont::create("Flip Gravity", "goldFont.fnt");
		flipLabel->setScale(0.6f);
		m_internalLayer->addChild(flipLabel);
		flipLabel->setPosition(ccp(winSize.width * 0.5f - 180.0f + 10.0f, winSize.height * 0.5f - 90.0f));

		createToggleButton("", menu_selector(LevelSettingsLayer::onGravityFlipped), !m_settingsObject->getGravityFlipped(), m_buttonMenu, flipLabel->getPosition() + ccp(0, -30));
	}

	// start speed
	m_speedButtons = CCArray::create();
	m_speedButtons->retain();

	CCLabelBMFont* speedLabel = CCLabelBMFont::create("Speed:", "goldFont.fnt");
	m_internalLayer->addChild(speedLabel);
	speedLabel->setScale(0.8f);
	speedLabel->setPosition(ccp(winSize.width * 0.5f - 180.0f, winSize.height * 0.5f + 130.0f));

	CCSprite* speedSprite = CCSprite::createWithSpriteFrameName("boost_01_001.png");
	speedSprite->setScale(0.5f);
	CCMenuItemSpriteExtra* speed1Btn = CCMenuItemSpriteExtra::create(speedSprite, nullptr, this, menu_selector(LevelSettingsLayer::onSelectSpeed));
	speed1Btn->setTag(1);
	speed1Btn->setSizeMult(1.5f);
	m_buttonMenu->addChild(speed1Btn);
	m_speedButtons->addObject(speed1Btn);

	speedSprite = CCSprite::createWithSpriteFrameName("boost_02_001.png");
	speedSprite->setScale(0.5f);
	CCMenuItemSpriteExtra* speed2Btn = CCMenuItemSpriteExtra::create(speedSprite, nullptr, this, menu_selector(LevelSettingsLayer::onSelectSpeed));
	speed2Btn->setTag(0);
	speed2Btn->setSizeMult(1.5f);
	m_buttonMenu->addChild(speed2Btn);
	m_speedButtons->addObject(speed2Btn);

	speedSprite = CCSprite::createWithSpriteFrameName("boost_03_001.png");
	speedSprite->setScale(0.5f);
	CCMenuItemSpriteExtra* speed3Btn = CCMenuItemSpriteExtra::create(speedSprite, nullptr, this, menu_selector(LevelSettingsLayer::onSelectSpeed));
	speed3Btn->setTag(2);
	speed3Btn->setSizeMult(1.5f);
	m_buttonMenu->addChild(speed3Btn);
	m_speedButtons->addObject(speed3Btn);

	speedSprite = CCSprite::createWithSpriteFrameName("boost_04_001.png");
	speedSprite->setScale(0.5f);
	CCMenuItemSpriteExtra* speed4Btn = CCMenuItemSpriteExtra::create(speedSprite, nullptr, this, menu_selector(LevelSettingsLayer::onSelectSpeed));
	speed4Btn->setTag(3);
	speed4Btn->setSizeMult(1.5f);
	m_buttonMenu->addChild(speed4Btn);
	m_speedButtons->addObject(speed4Btn);

	speed1Btn->setPosition(m_buttonMenu->convertToNodeSpace(speedLabel->getPosition() + ccp(-3, -30)));
	speed2Btn->setPosition(speed1Btn->getPosition() + ccp(0, -40));
	speed3Btn->setPosition(speed2Btn->getPosition() + ccp(0, -40));
	speed4Btn->setPosition(speed3Btn->getPosition() + ccp(0, -40));

	onSelectSpeed(nullptr);
	return true;
}

// 0x1d67d0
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

// 0x1d6a90
void LevelSettingsLayer::updateAudioLabel()
{
	int track = m_settingsObject->getAudioTrack();
	m_audioLabel->setString(CCString::createWithFormat("%02d: %s", track + 1, LevelTools::getAudioTitle(track))->getCString());

	float scale = 0.8f;
	if (0.8f > 200.0f / m_audioLabel->getContentSize().width)
		scale = 200.0f / m_audioLabel->getContentSize().width;
	m_audioLabel->setScale(scale);
}

// 0x1d8d40
void LevelSettingsLayer::selectSong(int song)
{
	if (song > 15)
		song = 15;
	if (song < 0)
		song = 0;
	m_settingsObject->setAudioTrack(song);
	updateAudioLabel();
}

// 0x1d8db0
void LevelSettingsLayer::audioPrevious(CCObject* sender)
{
	int track = m_settingsObject->getAudioTrack();
	if (track != 0)
		selectSong(track - 1);
}

// 0x1d8e00
void LevelSettingsLayer::audioNext(CCObject* sender)
{
	int track = m_settingsObject->getAudioTrack();
	if (track != 15)
		selectSong(track + 1);
}

// 0x1ce2e0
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

// 0x1cdd10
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

// 0x1cda90
void LevelSettingsLayer::onMiniMode(CCObject* sender)
{
	m_settingsObject->setStartMiniMode(!m_settingsObject->getStartMiniMode());
}

void LevelSettingsLayer::onDualMode(CCObject* sender)
{
	m_settingsObject->setStartDualMode(!m_settingsObject->getStartDualMode());
}

void LevelSettingsLayer::onTwoPlayerMode(CCObject* sender)
{
	m_settingsObject->setTwoPlayerMode(!m_settingsObject->getTwoPlayerMode());
}

void LevelSettingsLayer::onGravityFlipped(CCObject* sender)
{
	m_settingsObject->setGravityFlipped(!m_settingsObject->getGravityFlipped());
}

void LevelSettingsLayer::onTwoPlayerModeInfo(CCObject* sender)
{
	FLAlertLayer::create(nullptr, "2-Player Mode", CCString::createWithFormat("Players are controlled separately.\n<cl>Player 1:</c> Left side\n<cg>Player 2:</c> Right side\n<cy>(You can change the controls in the options menu)</c>")->getCString(), "OK", nullptr, 300.0f)->show();
}

// 0x1ce210
void LevelSettingsLayer::onBG(CCObject* sender)
{
	ColorPickerPopup* popup = ColorPickerPopup::create(0, m_settingsObject->getStartBGCustom(), 0);
	popup->setDelegate(this);
	popup->selectColor(m_settingsObject->getStartBGColor());
	popup->setTag(0);
	popup->show();
}

// 0x1ce140
void LevelSettingsLayer::onG(CCObject* sender)
{
	ColorPickerPopup* popup = ColorPickerPopup::create(1, m_settingsObject->getStartGCustom(), 0);
	popup->setDelegate(this);
	popup->selectColor(m_settingsObject->getStartGColor());
	popup->setTag(1);
	popup->show();
}

// 0x1ce070
void LevelSettingsLayer::onLine(CCObject* sender)
{
	ColorPickerPopup* popup = ColorPickerPopup::create(2, m_settingsObject->getStartLineCustom(), 0);
	popup->setDelegate(this);
	popup->selectColor(m_settingsObject->getStartLineColor());
	popup->setTag(2);
	popup->show();
}

// 0x1cdfa0
void LevelSettingsLayer::onObj(CCObject* sender)
{
	ColorPickerPopup* popup = ColorPickerPopup::create(3, m_settingsObject->getStartObjCustom(), 0);
	popup->setDelegate(this);
	popup->selectColor(m_settingsObject->getStartObjColor());
	popup->setTag(3);
	popup->show();
}

// 0x1cded0
void LevelSettingsLayer::onTObj(CCObject* sender)
{
	ColorPickerPopup* popup = ColorPickerPopup::create(4, m_settingsObject->getStartTintObjCustom(), m_settingsObject->getTintObjectsUseBlend());
	popup->setDelegate(this);
	popup->selectColor(m_settingsObject->getStartTintObjColor());
	popup->setTag(4);
	popup->show();
}

// 0x1ce520 (thunk from ColorPickerDelegate @0x1ce510)
void LevelSettingsLayer::colorPickerClosed(ColorPickerPopup* popup)
{
	switch (popup->getTag())
	{
	case 0:
		m_settingsObject->setStartBGColor(popup->getColorValue());
		m_settingsObject->setStartBGCustom(popup->getCustom());
		m_bgColorSprite->setColor(popup->getColorValue());
		break;
	case 1:
		m_settingsObject->setStartGColor(popup->getColorValue());
		m_settingsObject->setStartGCustom(popup->getCustom());
		m_gColorSprite->setColor(popup->getColorValue());
		break;
	case 2:
		m_settingsObject->setStartLineColor(popup->getColorValue());
		m_settingsObject->setStartLineCustom(popup->getCustom());
		m_lineColorSprite->setColor(popup->getColorValue());
		break;
	case 3:
		m_settingsObject->setStartObjColor(popup->getColorValue());
		m_settingsObject->setStartObjCustom(popup->getCustom());
		m_objColorSprite->setColor(popup->getColorValue());
		break;
	case 4:
		m_settingsObject->setStartTintObjColor(popup->getColorValue());
		m_settingsObject->setStartTintObjCustom(popup->getCustom());
		m_settingsObject->setTintObjectsUseBlend(popup->getCustom2() == 1);
		m_tintObjColorSprite->setColor(popup->getColorValue());
		break;
	}
}

// 0x1d9500
void LevelSettingsLayer::onBGArt(CCObject* sender)
{
	SelectArtLayer* layer = SelectArtLayer::create(kSelectArtTypeBackground);
	layer->setDelegate(this);
	layer->show();
}

// 0x1d94a0
void LevelSettingsLayer::onGArt(CCObject* sender)
{
	SelectArtLayer* layer = SelectArtLayer::create(kSelectArtTypeGround);
	layer->setDelegate(this);
	layer->show();
}

// 0x1cf120 (thunk from SelectArtDelegate @0x1cf110)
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

// 0x1cdad0
void LevelSettingsLayer::onClose(CCObject* sender)
{
	// the binary compares the start speed against 0 (not against m_initialStartSpeed):
	// getStartSpeed() != 0 || m_initialStartSpeed != 0
	if (m_settingsObject->getAudioTrack() != m_initialAudioTrack || m_settingsObject->getStartSpeed() || m_initialStartSpeed)
	{
		if (m_delegate)
			m_delegate->levelSettingsUpdated();
	}
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x1cdb70
void LevelSettingsLayer::keyBackClicked()
{
	onClose(nullptr);
}
