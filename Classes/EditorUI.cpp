#include "EditorUI.h"
#include "CreateMenuItem.h"
#include "EditButtonBar.h"
#include "EditorPauseLayer.h"
#include "LevelSettingsLayer.h"
#include "ColorSelectPopup.h"
#include "ObjectToolbox.h"
#include "FLAlertLayer.h"
#include "SetIDLayer.h"
#include "DrawGridLayer.h"
USING_NS_CC;

// ctor inlined in EditorUI::create @0x1e3a90 (0x12e, 0x174, 0x178, 0x17c are not initialized there)
EditorUI::EditorUI()
	: m_buttonBar(NULL), m_editButtonBar(NULL), m_positionSlider(NULL), unk_0x120(0), m_editAreaBottom(0), m_toolbarHeight(0),
	m_swipeEnabled(false), m_swipeSelecting(false),
	m_selectedObjects(NULL), m_deleteMenu(NULL), m_deleteModeBtn(NULL), m_buildModeBtn(NULL), m_editModeBtn(NULL),
	m_swipeBtn(NULL), m_deselectBtn(NULL), m_zoomInBtn(NULL), m_zoomOutBtn(NULL), m_undoBtn(NULL), m_redoBtn(NULL),
	m_editObjectBtn(NULL), m_duplicateBtn(NULL), m_deleteSelectedBtn(NULL), m_guideToggle(NULL),
	unk_0x180(0), unk_0x184(0), m_createButtonArray(NULL), m_editMode(kEditModeNone), m_editorLayer(NULL),
	m_selectedObject(NULL), m_isScrolling(false), m_percentLabel(NULL), m_selectedTab(0)
{
}

// 0x1d9c70
EditorUI::~EditorUI()
{
	CC_SAFE_RELEASE(m_selectedObjects);
	CC_SAFE_RELEASE(m_createButtonArray);
	CC_SAFE_RELEASE(m_createButtonBars);
	CC_SAFE_RELEASE(m_tabsArray);
}

// 0x1e3a90
EditorUI* EditorUI::create(LevelEditorLayer* editorLayer)
{
	EditorUI* ret = new EditorUI();
	if (ret->init(editorLayer)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x1e29a0
bool EditorUI::init(LevelEditorLayer* editorLayer)
{
	if (!CCLayer::init())
		return false;

	m_editorLayer = editorLayer;
	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);

	CCDirector* director = CCDirector::sharedDirector();
	CCSize winSize = director->getWinSize();

	m_positionSlider = Slider::create(this, menu_selector(EditorUI::sliderChanged), "sliderBar.png", "slidergroove_02.png", "GJ_moveBtn.png", "GJ_moveSBtn.png");
	m_positionSlider->setBarVisibility(false);
	this->addChild(m_positionSlider, 2);
	m_positionSlider->setPosition(ccp(winSize.width * 0.5f, director->getScreenTop() - 20.0f));

	CCSprite* barBG = CCSprite::create("edit_barBG_001.png");
	barBG->setScaleX((winSize.width + 2.0f) / barBG->getTextureRect().size.width);
	barBG->setAnchorPoint(ccp(0.0f, 0.0f));
	barBG->setPosition(ccp(director->getScreenLeft() - 1.0f, director->getScreenBottom() - 1.0f));
	barBG->setOpacity(200);
	m_toolbarHeight = barBG->getTextureRect().size.height;
	m_editAreaBottom = barBG->getPosition().y + barBG->getTextureRect().size.height + 20.0f;
	this->addChild(barBG, 1);

	m_selectedObjects = CCArray::create();
	m_selectedObjects->retain();

	float screenBottom = director->getScreenBottom();
	m_editMode = kEditModeNone;
	unk_0x120 = screenBottom + 20.0f;

	CCMenu* modeMenu = CCMenu::create();
	this->addChild(modeMenu, 2);

	m_buildModeBtn = getModeBtn("edit_buildBtn_001.png", kEditModeCreate);
	modeMenu->addChild(m_buildModeBtn);
	m_editModeBtn = getModeBtn("edit_editBtn_001.png", kEditModeEdit);
	modeMenu->addChild(m_editModeBtn);
	m_deleteModeBtn = getModeBtn("edit_deleteBtn_001.png", kEditModeDelete);
	modeMenu->addChild(m_deleteModeBtn);

	m_buildModeBtn->setPosition(modeMenu->convertToNodeSpace(ccp(director->getScreenLeft() + 42.0f, director->getScreenBottom() + 75.0f)));
	m_editModeBtn->setPosition(m_buildModeBtn->getPosition() + ccp(0.0f, -29.0f));
	m_deleteModeBtn->setPosition(m_editModeBtn->getPosition() + ccp(0.0f, -29.0f));

	const char* vLineFrame = "edit_vLine_001.png";
	CCSprite* leftLine = CCSprite::createWithSpriteFrameName(vLineFrame);
	this->addChild(leftLine, 2);
	leftLine->setPosition(ccp(director->getScreenLeft() + 85.0f, director->getScreenBottom() + barBG->getTextureRect().size.height * 0.5f));

	m_swipeBtn = getSpriteButton("edit_swipeBtn_001.png", menu_selector(EditorUI::toggleSwipe), modeMenu, 1.0f);
	m_deselectBtn = getSpriteButton("edit_deselectBtn_001.png", menu_selector(EditorUI::deselectAll), modeMenu, 1.0f);
	m_zoomInBtn = getSpriteButton("edit_zoomInBtn_001.png", menu_selector(EditorUI::zoomIn), modeMenu, 1.0f);
	m_zoomOutBtn = getSpriteButton("edit_zoomOutBtn_001.png", menu_selector(EditorUI::zoomOut), modeMenu, 1.0f);

	m_zoomInBtn->setPosition(modeMenu->convertToNodeSpace(ccp(director->getScreenRight() - 25.0f, director->getScreenBottom() + m_toolbarHeight - 26.0f)));
	m_zoomOutBtn->setPosition(m_zoomInBtn->getPosition() + ccp(0.0f, -43.0f));
	m_swipeBtn->setPosition(m_zoomInBtn->getPosition() + ccp(-44.0f, 0.0f));
	m_deselectBtn->setPosition(m_zoomOutBtn->getPosition() + ccp(-44.0f, 0.0f));

	CCSprite* rightLine = CCSprite::createWithSpriteFrameName(vLineFrame);
	this->addChild(rightLine, 2);
	rightLine->setPosition(ccp(director->getScreenRight() - 96.0f, director->getScreenBottom() + barBG->getTextureRect().size.height * 0.5f));

	m_undoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_undoBtn_001.png"), NULL, this, menu_selector(EditorUI::undoLastAction));
	modeMenu->addChild(m_undoBtn);
	m_undoBtn->setPosition(modeMenu->convertToNodeSpace(ccp(director->getScreenLeft() + 25.0f, director->getScreenTop() - 20.0f)));

	m_redoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_redoBtn_001.png"), NULL, this, menu_selector(EditorUI::redoLastAction));
	modeMenu->addChild(m_redoBtn);
	m_redoBtn->setPosition(m_undoBtn->getPosition() + ccp(50.0f, 0.0f));

	this->setupDeleteMenu();
	this->setupCreateMenu();
	this->setupEditMenu();
	this->resetUI();

	CCMenuItemSpriteExtra* pauseBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_pauseBtn_001.png"), NULL, this, menu_selector(EditorUI::onPause));
	pauseBtn->setVolume(0.0f); // vtable slot 0x244 with arg 0
	CCMenu* topMenu = CCMenu::create(pauseBtn, NULL);
	this->addChild(topMenu, 10);
	topMenu->setPosition(director->getScreenRight() - 20.0f, director->getScreenTop() - 20.0f);

	this->toggleMode(m_buildModeBtn);

	m_editorLayer->getGameLayer()->setPosition(ccp(director->getScreenLeft() + 30.0f, m_editAreaBottom + 30.0f));
	this->constrainGameLayerPosition();
	this->updateSlider();

	CCMenuItemSpriteExtra* settingsBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_optionsBtn02_001.png"), NULL, this, menu_selector(EditorUI::onSettings));
	topMenu->addChild(settingsBtn);
	settingsBtn->setPosition(topMenu->convertToNodeSpace(ccp(director->getScreenRight() - 70.0f, director->getScreenTop() - 20.0f)));

	m_duplicateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_copyBtn_001.png"), NULL, this, menu_selector(EditorUI::onDuplicate));
	topMenu->addChild(m_duplicateBtn);
	m_duplicateBtn->setPosition(topMenu->convertToNodeSpace(ccp(director->getScreenRight() - 28.0f, director->getScreenTop() - 75.0f)));

	m_editObjectBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_editObjBtn_001.png"), NULL, this, menu_selector(EditorUI::editObject));
	topMenu->addChild(m_editObjectBtn);
	m_editObjectBtn->setPosition(m_duplicateBtn->getPosition() + ccp(0.0f, -55.0f));

	CCSprite* checkOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* checkOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	m_guideToggle = CCMenuItemToggler::create(checkOn, checkOff, this, menu_selector(EditorUI::onToggleGuide));
	m_guideToggle->setDontToggle(true);
	topMenu->addChild(m_guideToggle);
	m_guideToggle->setPosition(m_editObjectBtn->getPosition() + ccp(0.0f, -55.0f));

	this->updateButtons();

	return true;
}

// 0x1df330
void EditorUI::setupCreateMenu()
{
	m_selectedObjectFrame = "";
	m_selectedTab = -1;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_createButtonArray = CCArray::create();
	m_createButtonArray->retain();
	m_createButtonBars = CCArray::create();
	m_createButtonBars->retain();
	m_tabsArray = CCArray::create();
	m_tabsArray->retain();

	m_tabsMenu = CCMenu::create();
	this->addChild(m_tabsMenu, 100);

	// first frame of every tab, used as the tab icon
	CCArray* tabIcons = CCArray::create();
	CCArray* btns = CCArray::create();
	CCPoint barPos = ccp(winSize.width * 0.5f - 5.0f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight - 6.0f);

	EditButtonBar* bar;
	CCNode* spacer;

	// tab 0
	tabIcons->addObject(CCString::create("square_01_001.png"));
	btns->addObject(getCreateBtn("square_01_001.png", 4));
	btns->addObject(getCreateBtn("square_08_001.png", 4));
	btns->addObject(getCreateBtn("square_02_001.png", 4));
	btns->addObject(getCreateBtn("square_03_001.png", 4));
	btns->addObject(getCreateBtn("square_04_001.png", 4));
	btns->addObject(getCreateBtn("square_05_001.png", 4));
	btns->addObject(getCreateBtn("square_06_001.png", 4));
	btns->addObject(getCreateBtn("square_07_001.png", 4));
	btns->addObject(getCreateBtn("square_c_01_001.png", 4));
	btns->addObject(getCreateBtn("square_c_02_001.png", 4));
	btns->addObject(getCreateBtn("square_c_03_001.png", 4));
	btns->addObject(getCreateBtn("square_c_04_001.png", 4));
	btns->addObject(getCreateBtn("square_c_05_001.png", 4));
	btns->addObject(getCreateBtn("square_c_06_001.png", 4));
	btns->addObject(getCreateBtn("square_c_07_001.png", 4));
	btns->addObject(getCreateBtn("square_d_01_001.png", 4));
	btns->addObject(getCreateBtn("square_d_02_001.png", 4));
	btns->addObject(getCreateBtn("square_d_03_001.png", 4));
	btns->addObject(getCreateBtn("square_d_05_001.png", 4));
	btns->addObject(getCreateBtn("square_d_06_001.png", 4));
	btns->addObject(getCreateBtn("square_d_07_001.png", 4));
	btns->addObject(getCreateBtn("square_e_01_001.png", 4));
	btns->addObject(getCreateBtn("square_e_02_001.png", 4));
	btns->addObject(getCreateBtn("square_e_03_001.png", 4));
	btns->addObject(getCreateBtn("square_e_04_001.png", 4));
	btns->addObject(getCreateBtn("square_e_05_001.png", 4));
	btns->addObject(getCreateBtn("square_e_06_001.png", 4));
	btns->addObject(getCreateBtn("square_e_07_001.png", 4));
	btns->addObject(getCreateBtn("square_f_01_001.png", 4));
	btns->addObject(getCreateBtn("square_f_02_001.png", 4));
	btns->addObject(getCreateBtn("square_f_03_001.png", 4));
	btns->addObject(getCreateBtn("square_f_04_001.png", 4));
	btns->addObject(getCreateBtn("square_f_05_001.png", 4));
	btns->addObject(getCreateBtn("square_f_06_001.png", 4));
	btns->addObject(getCreateBtn("square_f_07_001.png", 4));
	btns->addObject(getCreateBtn("square_g_01_001.png", 4));
	btns->addObject(getCreateBtn("square_g_02_001.png", 4));
	btns->addObject(getCreateBtn("square_g_03_001.png", 4));
	btns->addObject(getCreateBtn("square_g_04_001.png", 4));
	btns->addObject(getCreateBtn("square_g_05_001.png", 4));
	btns->addObject(getCreateBtn("square_g_06_001.png", 4));
	btns->addObject(getCreateBtn("square_g_07_001.png", 4));
	btns->addObject(getCreateBtn("square_g_08_001.png", 4));
	btns->addObject(getCreateBtn("square_g_09_001.png", 4));
	btns->addObject(getCreateBtn("square_g_10_001.png", 4));
	btns->addObject(getCreateBtn("square_g_11_001.png", 4));
	btns->addObject(getCreateBtn("lightsquare_01_01_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_01_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_01_03_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_01_04_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_01_05_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_01_06_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_01_07_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_02_01_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_02_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_02_03_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_02_04_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_02_05_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_02_06_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_02_07_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_02_08_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_03_01_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_03_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_03_03_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_03_04_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_03_05_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_03_06_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_03_07_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_04_01_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_04_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_04_03_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_04_05_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_04_06_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_04_07_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_05_01_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_05_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_05_03_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_05_04_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_05_05_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_05_06_001.png", 4, true));
	btns->addObject(getCreateBtn("lightsquare_05_07_001.png", 4, true));
	bar = EditButtonBar::create(btns, barPos, 0, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 1
	tabIcons->addObject(CCString::create("plank_01_001.png"));
	btns->addObject(getCreateBtn("plank_01_001.png", 4));
	btns->addObject(getCreateBtn("square_01_small_001.png", 4));
	btns->addObject(getCreateBtn("plank_01_small_001.png", 4));
	btns->addObject(getCreateBtn("colorPlank_01_001.png", 4, true));
	btns->addObject(getCreateBtn("colorSquare_01_small_001.png", 4, true));
	btns->addObject(getCreateBtn("colorPlank_01_small_001.png", 4, true));
	btns->addObject(getCreateBtn("invis_square_01_001.png", 4));
	btns->addObject(getCreateBtn("invis_plank_01_001.png", 4));
	btns->addObject(getCreateBtn("invis_square_01_small_001.png", 4));
	btns->addObject(getCreateBtn("invis_plank_01_small_001.png", 4));
	btns->addObject(getCreateBtn("square_b_01_001.png", 4));
	btns->addObject(getCreateBtn("square_b_05_001.png", 4));
	btns->addObject(getCreateBtn("square_b_04_001.png", 4));
	btns->addObject(getCreateBtn("square_b_06_001.png", 4));
	btns->addObject(getCreateBtn("square_h_01_001.png", 4));
	btns->addObject(getCreateBtn("square_h_02_001.png", 4));
	btns->addObject(getCreateBtn("square_h_03_001.png", 4));
	btns->addObject(getCreateBtn("square_h_08_001.png", 4));
	btns->addObject(getCreateBtn("square_h_04_001.png", 4));
	btns->addObject(getCreateBtn("square_h_09_001.png", 4));
	btns->addObject(getCreateBtn("square_h_05_001.png", 4));
	btns->addObject(getCreateBtn("square_h_06_001.png", 4));
	btns->addObject(getCreateBtn("square_h_07_001.png", 4));
	btns->addObject(getCreateBtn("square_h_10_001.png", 4));
	btns->addObject(getCreateBtn("brick_02_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 1, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 2
	tabIcons->addObject(CCString::create("spike_01_001.png"));
	btns->addObject(getCreateBtn("spike_01_001.png", 4));
	btns->addObject(getCreateBtn("spike_02_001.png", 4));
	btns->addObject(getCreateBtn("spike_03_001.png", 4));
	btns->addObject(getCreateBtn("colorSpike_01_001.png", 4, true));
	btns->addObject(getCreateBtn("colorSpike_02_001.png", 4, true));
	btns->addObject(getCreateBtn("colorSpike_03_001.png", 4, true));
	btns->addObject(getCreateBtn("invis_spike_01_001.png", 4));
	btns->addObject(getCreateBtn("invis_spike_02_001.png", 4));
	btns->addObject(getCreateBtn("invis_spike_03_001.png", 4));
	btns->addObject(getCreateBtn("iceSpike_01_001.png", 4));
	btns->addObject(getCreateBtn("iceSpike_02_001.png", 4));
	btns->addObject(getCreateBtn("iceSpike_03_001.png", 4));
	btns->addObject(getCreateBtn("fakeSpike_01_001.png", 4));
	btns->addObject(getCreateBtn("fakeSpike_02_001.png", 4));
	btns->addObject(getCreateBtn("fakeSpike_03_001.png", 4));
	btns->addObject(getCreateBtn("pit_01_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_02_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_03_001.png", 4));
	btns->addObject(getCreateBtn("pit_b_01_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 2, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 3
	tabIcons->addObject(CCString::create("ring_01_001.png"));
	btns->addObject(getCreateBtn("bump_01_001.png", 4));
	btns->addObject(getCreateBtn("bump_03_001.png", 4));
	btns->addObject(getCreateBtn("gravbump_01_001.png", 4));
	btns->addObject(getCreateBtn("ring_01_001.png", 4));
	btns->addObject(getCreateBtn("ring_03_001.png", 4));
	btns->addObject(getCreateBtn("gravring_01_001.png", 4));
	btns->addObject(getCreateBtn("portal_01_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_02_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_03_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_04_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_07_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_10_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_05_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_06_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_08_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_09_front_001.png", 4));
	btns->addObject(getCreateBtn("boost_01_001.png", 4));
	btns->addObject(getCreateBtn("boost_02_001.png", 4));
	btns->addObject(getCreateBtn("boost_03_001.png", 4));
	btns->addObject(getCreateBtn("boost_04_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 3, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 4
	tabIcons->addObject(CCString::create("d_spikes_01_001.png"));
	btns->addObject(getCreateBtn("d_spikes_01_001.png", 4));
	btns->addObject(getCreateBtn("d_spikes_02_001.png", 4));
	btns->addObject(getCreateBtn("d_spikes_03_001.png", 4));
	btns->addObject(getCreateBtn("d_spikes_04_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_01_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_02_001.png", 4));
	btns->addObject(getCreateBtn("d_brick_01_001.png", 4));
	btns->addObject(getCreateBtn("d_brick_02_001.png", 4));
	btns->addObject(getCreateBtn("d_brick_03_001.png", 4));
	btns->addObject(getCreateBtn("d_wave_01_001.png", 4));
	btns->addObject(getCreateBtn("d_wave_02_001.png", 4));
	btns->addObject(getCreateBtn("d_wave_03_001.png", 4));
	btns->addObject(getCreateBtn("d_bar_01_001.png", 4));
	btns->addObject(getCreateBtn("d_bar_02_001.png", 4));
	btns->addObject(getCreateBtn("d_bar_07_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 4, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 5
	tabIcons->addObject(CCString::create("chain_01_001.png"));
	btns->addObject(getCreateBtn("chain_01_001.png", 4));
	btns->addObject(getCreateBtn("d_chain_02_001.png", 4));
	btns->addObject(getCreateBtn("d_02_chain_01_001.png", 4));
	btns->addObject(getCreateBtn("d_02_chain_02_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_03_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_04_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_05_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_06_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_01_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_02_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_03_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_04_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_05_001.png", 4));
	btns->addObject(getCreateBtn("d_art_01_001.png", 4));
	btns->addObject(getCreateBtn("d_art_02_001.png", 4));
	btns->addObject(getCreateBtn("d_spikeart_01_001.png", 4));
	btns->addObject(getCreateBtn("d_spikeart_02_001.png", 4));
	btns->addObject(getCreateBtn("d_spikeart_03_001.png", 4));
	btns->addObject(getCreateBtn("d_swirve_01_001.png", 4));
	btns->addObject(getCreateBtn("d_swirve_02_001.png", 4));
	btns->addObject(getCreateBtn("d_bar_03_001.png", 4));
	btns->addObject(getCreateBtn("d_bar_04_001.png", 4));
	btns->addObject(getCreateBtn("d_link_01_001.png", 4));
	btns->addObject(getCreateBtn("d_link_02_001.png", 4));
	btns->addObject(getCreateBtn("d_link_03_001.png", 4));
	btns->addObject(getCreateBtn("d_link_04_001.png", 4));
	btns->addObject(getCreateBtn("d_link_05_001.png", 4));
	btns->addObject(getCreateBtn("d_smallbar_01_001.png", 4));
	btns->addObject(getCreateBtn("d_smallbar_02_001.png", 4));
	btns->addObject(getCreateBtn("d_smallbar_03_001.png", 4));
	btns->addObject(getCreateBtn("d_smallbar_04_001.png", 4));
	btns->addObject(getCreateBtn("d_smallbar_05_001.png", 4));
	btns->addObject(getCreateBtn("d_square_01_001.png", 4));
	btns->addObject(getCreateBtn("d_square_02_001.png", 4));
	btns->addObject(getCreateBtn("d_square_03_01_001.png", 4));
	btns->addObject(getCreateBtn("d_square_04_001.png", 4));
	btns->addObject(getCreateBtn("d_square_05_001.png", 4));
	btns->addObject(getCreateBtn("d_square_03_02_001.png", 4));
	btns->addObject(getCreateBtn("d_square_03_03_001.png", 4));
	btns->addObject(getCreateBtn("lightsquare_05_brick02_001.png", 4));
	btns->addObject(getCreateBtn("lightsquare_05_brick03_001.png", 4));
	btns->addObject(getCreateBtn("square_f_brick01_001.png", 4));
	btns->addObject(getCreateBtn("square_f_brick02_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 5, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 6
	tabIcons->addObject(CCString::create("d_ball_01_001.png"));
	btns->addObject(getCreateBtn("rod_01_001.png", 4));
	btns->addObject(getCreateBtn("rod_02_001.png", 4));
	btns->addObject(getCreateBtn("rod_03_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_01_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_02_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_03_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_04_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_05_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_06_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_07_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_08_001.png", 4));
	btns->addObject(getCreateBtn("d_arrow_01_001.png", 4));
	btns->addObject(getCreateBtn("d_exmark_01_001.png", 4));
	btns->addObject(getCreateBtn("d_qmark_01_001.png", 4));
	btns->addObject(getCreateBtn("d_cross_01_001.png", 4));
	btns->addObject(getCreateBtn("d_circle_01_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 6, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 7
	tabIcons->addObject(CCString::create("sawblade_01_001.png"));
	btns->addObject(getCreateBtn("sawblade_01_001.png", 4));
	btns->addObject(getCreateBtn("sawblade_02_001.png", 4));
	btns->addObject(getCreateBtn("sawblade_03_001.png", 4));
	btns->addObject(getCreateBtn("blade_01_001.png", 4));
	btns->addObject(getCreateBtn("blade_02_001.png", 4));
	btns->addObject(getCreateBtn("blade_03_001.png", 4));
	btns->addObject(getCreateBtn("blade_b_01_001.png", 4));
	btns->addObject(getCreateBtn("blade_b_02_001.png", 4));
	btns->addObject(getCreateBtn("blade_b_03_001.png", 4));
	btns->addObject(getCreateBtn("d_cogwheel_01_001.png", 4));
	btns->addObject(getCreateBtn("d_cogwheel_02_001.png", 4));
	btns->addObject(getCreateBtn("d_cogwheel_03_001.png", 4));
	btns->addObject(getCreateBtn("d_cogwheel_04_001.png", 4));
	btns->addObject(getCreateBtn("d_wheel_01_001.png", 4));
	btns->addObject(getCreateBtn("d_wheel_02_001.png", 4));
	btns->addObject(getCreateBtn("d_wheel_03_001.png", 4));
	btns->addObject(getCreateBtn("d_spikewheel_01_001.png", 4));
	btns->addObject(getCreateBtn("d_spikewheel_02_001.png", 4));
	btns->addObject(getCreateBtn("d_spikewheel_03_001.png", 4));
	btns->addObject(getCreateBtn("d_cartwheel_01_001.png", 4));
	btns->addObject(getCreateBtn("d_cartwheel_02_001.png", 4));
	btns->addObject(getCreateBtn("d_cartwheel_03_001.png", 4));
	btns->addObject(getCreateBtn("d_roundCloud_01_001.png", 4));
	btns->addObject(getCreateBtn("d_roundCloud_02_001.png", 4));
	btns->addObject(getCreateBtn("d_roundCloud_03_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 7, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 8
	tabIcons->addObject(CCString::create("edit_eTintBGBtn_001.png"));
	btns->addObject(getCreateBtn("edit_eTintBGBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eTintGBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eTintLBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eTintObjBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eTintColObjBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eStartPosBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eGhostDBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eGhostEBtn_001.png", 4));
	spacer = CCNode::create();
	spacer->setTag(0);
	btns->addObject(spacer);
	btns->addObject(getCreateBtn("edit_eeNoneBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeFTBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeFBBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeFLBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeFRBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeSUBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeSDBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeFALBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeFARBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeFRHBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eeFRHInvBtn_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 8, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	for (unsigned int i = 0; i < tabIcons->count(); i++) {
		const char* icon = ((CCString*)tabIcons->objectAtIndex(i))->getCString();

		CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_tabOff_001.png");
		CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_tabOn_001.png");
		offSprite->setScale(1.1f);
		onSprite->setScale(offSprite->getScale());

		float maxHeight = offSprite->getContentSize().height - 4.0f;
		float maxWidth = offSprite->getContentSize().width - 8.0f;

		CCSprite* offIcon = CCSprite::createWithSpriteFrameName(icon);
		CCSprite* onIcon = CCSprite::createWithSpriteFrameName(icon);
		offSprite->addChild(offIcon);
		onSprite->addChild(onIcon);

		offIcon->setPosition(offSprite->convertToNodeSpace(CCPointZero) + ccp(0.0f, -1.0f));
		onIcon->setPosition(offIcon->getPosition());
		offIcon->setScale(MIN(maxHeight / offIcon->getContentSize().height, maxWidth / offIcon->getContentSize().width));
		onIcon->setScale(offIcon->getScale());

		offSprite->setOpacity(150);
		offIcon->setOpacity(150);

		CCMenuItemToggler* tabToggle = CCMenuItemToggler::create(offSprite, onSprite, this, menu_selector(EditorUI::onSelectBuildTab));
		tabToggle->setDontToggle(true);
		tabToggle->setTag(i);
		m_tabsMenu->addChild(tabToggle);
		m_tabsArray->addObject(tabToggle);
	}

	m_tabsMenu->alignItemsHorizontallyWithPadding(2.0f);

	for (unsigned int i = 0; i < m_tabsArray->count(); i++)
		((CCMenuItemToggler*)m_tabsArray->objectAtIndex(i))->setSizeMult(1.2f);

	m_tabsMenu->setPosition(barPos + ccp(0.0f, 14.0f));

	for (unsigned int i = 0; i < m_createButtonBars->count(); i++) {
		EditButtonBar* tabBar = (EditButtonBar*)m_createButtonBars->objectAtIndex(i);
		tabBar->goToPage(m_editorLayer->getLevel()->getLastBuildPageForTab(i));
	}

	this->selectBuildTab(m_editorLayer->getLevel()->getLastBuildTab());
	m_buttonBar->goToPage(m_editorLayer->getLevel()->getLastBuildPage());
	this->updateCreateMenu(false);
}

// 0x1df2f0
CreateMenuItem* EditorUI::getCreateBtn(char const* frame, int bgType)
{
	return this->getCreateBtn(frame, bgType, false);
}

// 0x1def10
CreateMenuItem* EditorUI::getCreateBtn(char const* frame, int bgType, bool colorOverlay)
{
	const char* bgFrame = CCString::createWithFormat("GJ_button_%02d.png", bgType)->getCString();
	CCSprite* sprite = CCSprite::createWithSpriteFrameName(frame);

	if (colorOverlay) {
		std::string colorFrame = frame;
		std::string from = "_001.png";
		std::string to = "_color_001.png";
		size_t pos = 0;
		while ((pos = colorFrame.find(from.c_str(), pos, from.size())) != std::string::npos) {
			colorFrame.replace(pos, from.size(), to.c_str(), to.size());
			pos += to.size();
		}
		const char* colorFrameStr = CCString::create(colorFrame.c_str())->getCString();

		CCSprite* colorSprite = CCSprite::createWithSpriteFrameName(colorFrameStr);
		sprite->addChild(colorSprite, -1);
		colorSprite->setOpacity(100);
		colorSprite->setPosition(sprite->convertToNodeSpace(CCPointZero));
	}

	// binary: ButtonSprite::create(CCSprite*, int, int, float, float, bool, char const*); the repo's overload takes a trailing (unused) font
	ButtonSprite* btnSprite = ButtonSprite::create(sprite, 32, 0, 32.0f, 1.0f, true, bgFrame, NULL);
	CreateMenuItem* btn = CreateMenuItem::create(btnSprite, NULL, this, menu_selector(EditorUI::onCreateButton));
	btn->setObjectFrame(frame);
	btn->setScale(0.9f);
	btn->setOriginalScale(0.9f);
	m_createButtonArray->addObject(btn);
	return btn;
}

// 0x1da120
CCMenuItemSpriteExtra* EditorUI::getButton(char const* label, int width, SEL_MenuHandler selector, CCMenu* menu)
{
	ButtonSprite* sprite = ButtonSprite::create(label, width, 0, 1.0f, false);
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(sprite, NULL, this, selector);
	if (menu)
		menu->addChild(btn);
	return btn;
}

// 0x1da1c0
CCMenuItemSpriteExtra* EditorUI::getSpriteButton(char const* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale)
{
	// binary: ButtonSprite::create(CCSprite*, int, int, float, float, bool, char const*); the repo's overload takes a trailing (unused) font
	ButtonSprite* btnSprite = ButtonSprite::create(CCSprite::createWithSpriteFrameName(sprite), 32, 0, 32.0f, 1.0f, true, "GJ_button_01.png", NULL);
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(btnSprite, NULL, this, selector);
	btn->setScale(scale);
	btn->setOriginalScale(scale);
	if (menu)
		menu->addChild(btn);
	return btn;
}

// 0x1da530
CCMenuItemSpriteExtra* EditorUI::getModeBtn(char const* sprite, int tag)
{
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(sprite), NULL, this, menu_selector(EditorUI::toggleMode));
	btn->setTag(tag);
	return btn;
}

// 0x1da5b0
void EditorUI::setupDeleteMenu()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_deleteMenu = CCMenu::create();
	this->addChild(m_deleteMenu, 2);
	m_deleteMenu->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight * 0.5f));

	ButtonSprite* sprite = ButtonSprite::create("Delete Selected", 100, 0, 1.0f, true, "bigFont.fnt", "GJ_button_04.png");
	m_deleteSelectedBtn = CCMenuItemSpriteExtra::create(sprite, NULL, this, menu_selector(EditorUI::onDeleteSelected));
	m_deleteMenu->addChild(m_deleteSelectedBtn);

	sprite = ButtonSprite::create("Delete Start Pos", 100, 0, 1.0f, true, "bigFont.fnt", "GJ_button_04.png");
	CCMenuItemSpriteExtra* startPosBtn = CCMenuItemSpriteExtra::create(sprite, NULL, this, menu_selector(EditorUI::onDeleteStartPos));
	m_deleteMenu->addChild(startPosBtn);

	m_deleteMenu->alignItemsHorizontallyWithPadding(10.0f);
}

// 0x1da780
void EditorUI::updateDeleteMenu()
{
	m_deleteMenu->setVisible(m_editMode == kEditModeDelete);

	ccColor3B color;
	if (m_selectedObject || m_selectedObjects->count() != 0) {
		m_deleteSelectedBtn->setEnabled(true);
		color = ccc3(255, 255, 255);
	}
	else {
		m_deleteSelectedBtn->setEnabled(false);
		color = ccc3(166, 166, 166);
	}
	((ButtonSprite*)m_deleteSelectedBtn->getNormalImage())->setColor(color);
}

// 0x1dbdd0
void EditorUI::createMoveMenu()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCArray* btns = CCArray::create();
	CCMenuItemSpriteExtra* btn;

	btn = getSpriteButton("edit_upBtn_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandUp);
	btns->addObject(btn);
	btn = getSpriteButton("edit_downBtn_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandDown);
	btns->addObject(btn);
	btn = getSpriteButton("edit_leftBtn_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandLeft);
	btns->addObject(btn);
	btn = getSpriteButton("edit_rightBtn_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRight);
	btns->addObject(btn);

	btn = getSpriteButton("edit_upBtn2_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandUp2);
	btns->addObject(btn);
	btn = getSpriteButton("edit_downBtn2_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandDown2);
	btns->addObject(btn);
	btn = getSpriteButton("edit_leftBtn2_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandLeft2);
	btns->addObject(btn);
	btn = getSpriteButton("edit_rightBtn2_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRight2);
	btns->addObject(btn);

	btn = getSpriteButton("edit_flipXBtn_001.png", menu_selector(EditorUI::transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandFlipX);
	btns->addObject(btn);
	btn = getSpriteButton("edit_flipYBtn_001.png", menu_selector(EditorUI::transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandFlipY);
	btns->addObject(btn);
	btn = getSpriteButton("edit_cwBtn_001.png", menu_selector(EditorUI::transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRotateCW);
	btns->addObject(btn);
	btn = getSpriteButton("edit_ccwBtn_001.png", menu_selector(EditorUI::transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRotateCCW);
	btns->addObject(btn);

	btn = getSpriteButton("edit_upBtn3_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandUp3);
	btns->addObject(btn);
	btn = getSpriteButton("edit_downBtn3_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandDown3);
	btns->addObject(btn);
	btn = getSpriteButton("edit_leftBtn3_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandLeft3);
	btns->addObject(btn);
	btn = getSpriteButton("edit_rightBtn3_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRight3);
	btns->addObject(btn);

	CCPoint barPos = ccp(winSize.width * 0.5f - 5.0f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight - 6.0f);
	m_editButtonBar = EditButtonBar::create(btns, barPos, 0, false);
	this->addChild(m_editButtonBar, 10);
}

// 0x1dc410
void EditorUI::setupEditMenu()
{
	this->createMoveMenu();
	this->updateEditMenu();
}

// 0x1db100
void EditorUI::updateEditMenu()
{
	m_editButtonBar->setVisible(m_editMode == kEditModeEdit);
}

// 0x1dab20
void EditorUI::selectBuildTab(int tab)
{
	if (m_selectedTab == tab)
		return;

	unsigned int lastTab = m_createButtonBars->count() - 1;
	if ((unsigned int)tab > lastTab)
		tab = lastTab;
	m_selectedTab = tab;

	for (unsigned int i = 0; i < m_createButtonBars->count(); i++) {
		EditButtonBar* tabBar = (EditButtonBar*)m_createButtonBars->objectAtIndex(i);
		tabBar->setVisible(i == m_selectedTab);
		if (i == m_selectedTab)
			m_buttonBar = tabBar;
	}

	for (unsigned int i = 0; i < m_tabsArray->count(); i++)
		((CCMenuItemToggler*)m_tabsArray->objectAtIndex(i))->toggle(i == m_selectedTab);
}

// 0x1dac80
void EditorUI::onSelectBuildTab(CCObject* sender)
{
	this->selectBuildTab(((CCNode*)sender)->getTag());
}

// 0x1dacc0
void EditorUI::updateCreateMenu(bool goToSelected)
{
	if (m_editMode != kEditModeCreate) {
		m_buttonBar->setVisible(false);
		m_tabsMenu->setVisible(false);
		return;
	}

	m_buttonBar->setVisible(true);
	m_tabsMenu->setVisible(true);

	for (unsigned int i = 0; i < m_createButtonArray->count(); i++)
		this->enableButton((CCMenuItemSpriteExtra*)m_createButtonArray->objectAtIndex(i));

	for (unsigned int i = 0; i < m_createButtonArray->count(); i++) {
		CreateMenuItem* btn = (CreateMenuItem*)m_createButtonArray->objectAtIndex(i);
		if (btn->getObjectFrame() == m_selectedObjectFrame) {
			this->disableButton(btn);
			if (goToSelected) {
				this->selectBuildTab(btn->getTab());
				m_buttonBar->goToPage(btn->getPage());
			}
			return;
		}
	}
}

// 0x1daf30
void EditorUI::onCreateButton(CCObject* sender)
{
	std::string frame = ((CreateMenuItem*)sender)->getObjectFrame();
	if (m_selectedObjectFrame == frame)
		m_selectedObjectFrame = "";
	else
		m_selectedObjectFrame = frame;
	this->updateCreateMenu(false);
}

// 0x1da080
void EditorUI::enableButton(CCMenuItemSpriteExtra* btn)
{
	((ButtonSprite*)btn->getNormalImage())->setColor(ccc3(255, 255, 255));
}

// 0x1da0d0
void EditorUI::disableButton(CCMenuItemSpriteExtra* btn)
{
	((ButtonSprite*)btn->getNormalImage())->setColor(ccc3(166, 166, 166));
}

// 0x1db260
void EditorUI::toggleMode(CCObject* sender)
{
	int tag = ((CCNode*)sender)->getTag();
	if (m_editMode == tag)
		return;

	m_editMode = (EditMode)tag;
	this->resetUI();

	switch (m_editMode) {
	case kEditModeDelete:
		((CCSprite*)m_deleteModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_deleteSBtn_001.png"));
		break;
	case kEditModeCreate:
		((CCSprite*)m_buildModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_buildSBtn_001.png"));
		break;
	case kEditModeEdit:
		((CCSprite*)m_editModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_editSBtn_001.png"));
		break;
	default:
		break;
	}
}

// 0x1db150
void EditorUI::resetUI()
{
	((CCSprite*)m_deleteModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_deleteBtn_001.png"));
	((CCSprite*)m_buildModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_buildBtn_001.png"));
	((CCSprite*)m_editModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_editBtn_001.png"));

	this->updateDeleteMenu();
	this->updateCreateMenu(false);
	this->updateEditMenu();
}

// 0x1d97a0
void EditorUI::toggleSwipe(CCObject* sender)
{
	m_swipeEnabled = !m_swipeEnabled;
	ButtonSprite* sprite = (ButtonSprite*)m_swipeBtn->getNormalImage();
	if (m_swipeEnabled)
		sprite->updateBGImage("GJ_button_02.png");
	else
		sprite->updateBGImage("GJ_button_01.png");
}

// 0x1db630
void EditorUI::updateButtons()
{
	this->toggleEditObjectButton();
	this->toggleDuplicateButton();
	this->toggleGuideButton();
	this->updateDeleteMenu();
}

// 0x1db360
void EditorUI::toggleEditObjectButton()
{
	if (m_selectedObject) {
		int key = atoi(ObjectToolbox::sharedState()->frameToKey(m_selectedObject->getFrame().c_str()));
		if (key == 29 || key == 30 || key == 104 || key == 105 || key == 142 || key == 221) {
			m_editObjectBtn->setEnabled(true);
			m_editObjectBtn->setColor(ccc3(255, 255, 255));
			m_editObjectBtn->setOpacity(255);
			return;
		}
	}

	m_editObjectBtn->setEnabled(false);
	m_editObjectBtn->setColor(ccc3(166, 166, 166));
	m_editObjectBtn->setOpacity(175);
}

// 0x1db540
void EditorUI::toggleDuplicateButton()
{
	if (m_selectedObject || m_selectedObjects->count() != 0) {
		m_duplicateBtn->setEnabled(true);
		m_duplicateBtn->setColor(ccc3(255, 255, 255));
		m_duplicateBtn->setOpacity(255);
	}
	else {
		m_duplicateBtn->setEnabled(false);
		m_duplicateBtn->setColor(ccc3(166, 166, 166));
		m_duplicateBtn->setOpacity(175);
	}
}

// 0x1da3e0
void EditorUI::toggleGuideButton()
{
	if (m_selectedObject) {
		int key = atoi(ObjectToolbox::sharedState()->frameToKey(m_selectedObject->getFrame().c_str()));
		if (key == 13 || key == 47 || key == 111 || (key >= 200 && key <= 203)) {
			m_guideToggle->setVisible(true);
			// TODO: the binary toggles with !GameObject vtable slot 0x3d8, which annotate.py resolves to getEditorSelected()
			m_guideToggle->toggle(!m_selectedObject->getEditorSelected());
			return;
		}
	}

	m_guideToggle->setVisible(false);
}

// 0x1da2a0 (no caller in 1.71; m_percentLabel is never created)
void EditorUI::updatePercentLabel()
{
	int levelDistance = m_editorLayer->getLevelDistance();
	float x = m_editorLayer->getGameLayer()->getPosition().x;
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	float percent = -(x - winSize.width * 0.5f / m_editorLayer->getGameLayer()->getScale()) / levelDistance;
	if (!(percent > 0.0f))
		percent = 0.0f;
	percent = MIN(percent, 1.0f);
	m_percentLabel->setString(CCString::createWithFormat("%i%%", (int)roundf(percent * 100.0f))->getCString());
}

// 0x1d9850
void EditorUI::onPause(CCObject* sender)
{
	GJGameLevel* level = m_editorLayer->getLevel();
	level->setLastCameraPos(m_editorLayer->getGameLayer()->getPosition());
	m_editorLayer->getLevel()->setLastEditorZoom(m_editorLayer->getGameLayer()->getScale());
	m_editorLayer->getLevel()->setLastBuildPage(m_buttonBar->getPage());
	m_editorLayer->getLevel()->setLastBuildTab(m_selectedTab);

	for (unsigned int i = 0; i < m_createButtonBars->count(); i++) {
		int page = ((EditButtonBar*)m_createButtonBars->objectAtIndex(i))->getPage();
		m_editorLayer->getLevel()->setLastBuildPageForTab(page, i);
	}

	EditorPauseLayer* pauseLayer = EditorPauseLayer::create(m_editorLayer);
	this->getParent()->addChild(pauseLayer, 100);
}

// 0x1d9a00
void EditorUI::keyBackClicked()
{
	this->onPause(NULL);
}

// 0x1d9a30
void EditorUI::onSettings(CCObject* sender)
{
	LevelSettingsLayer* layer = LevelSettingsLayer::create(m_editorLayer->getLevelSettings());
	layer->setEditorLayer(m_editorLayer);
	layer->setDelegate(m_editorLayer);
	layer->show();
}

// 0x1d9ac0
void EditorUI::draw()
{
	if (m_swipeSelecting) {
		ccDrawColor4B(0, 255, 0, 255);
		ccDrawRect(m_touchStart, m_swipeEnd);
	}
}

// 0x1d9b60
void EditorUI::editObject(CCObject* sender)
{
	if (!m_selectedObject)
		return;

	if (m_selectedObject->getType() == SecretCoin) {
		SetIDLayer::create(m_selectedObject)->show();
	}
	else {
		ColorSelectPopup::create(m_selectedObject)->show();
	}
}

// 0x1dc450
void EditorUI::colorSelectClosed(ccColor3B color)
{
	m_selectedObject->setTintColor(color);
}

// 0x1da8d0
void EditorUI::showMaxError()
{
	FLAlertLayer::create(NULL, "Max Objects", CCString::createWithFormat("You cannot create more than <cy>%i</c> <cg>objects</c> in a single level.", 10000)->getCString(), "OK", NULL, 300.0f)->show();
}

// 0x1da860
void EditorUI::showDeleteConfirmation()
{
	FLAlertLayer::create(this, "Delete All", "Are you sure you want to <cr>Delete</c> all objects? (<cy>This action cannot be undone</c>)", "Cancel", "Yes", 300.0f)->show();
}

// 0x1dbc00
void EditorUI::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (btn2)
		this->onDeleteAll(NULL);
}

// 0x1dbc40
void EditorUI::onDelete(CCObject* sender)
{
	this->deselectAll(NULL);
	GameObject* obj = m_editorLayer->objectAtPosition(m_clickPos);
	if (obj)
		m_editorLayer->removeObject(obj);
}

// 0x1d9820
void EditorUI::onDeleteStartPos(CCObject* sender)
{
	m_editorLayer->removeAllObjectsOfType(31);
}

// 0x1d96d0
void EditorUI::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

// 0x1d96a0
void EditorUI::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	this->ccTouchEnded(touch, event);
}

// 0x1d9e80
void EditorUI::onToggleGuide(CCObject* sender)
{
	if (!m_selectedObject)
		return;

	m_selectedObject->setEditorSelected(!m_selectedObject->getEditorSelected());
	m_guideToggle->toggle(!m_selectedObject->getEditorSelected());

	int key = atoi(ObjectToolbox::sharedState()->frameToKey(m_selectedObject->getFrame().c_str()));
	if (key == 13 || key == 47 || key == 111) {
		if (m_selectedObject->getEditorSelected())
			m_editorLayer->getGridLayer()->addToGuides(m_selectedObject);
		else
			m_editorLayer->getGridLayer()->removeFromGuides(m_selectedObject);
	}
	else if (key >= 200 && key <= 203) {
		if (m_selectedObject->getEditorSelected())
			m_editorLayer->getGridLayer()->addToSpeedObjects(m_selectedObject);
		else
			m_editorLayer->getGridLayer()->removeFromSpeedObjects(m_selectedObject);
	}
}

// 0x1da950
void EditorUI::onCopy(CCObject* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;

	CCArray* objects;
	if (m_selectedObjects->count() == 0) {
		objects = CCArray::create();
		objects->addObject(m_selectedObject);
	}
	else {
		objects = m_selectedObjects;
	}

	std::string str = "";
	for (unsigned int i = 0; i < objects->count(); i++) {
		str += ((GameObject*)objects->objectAtIndex(i))->getSaveString();
		str += ";";
	}
	m_clipboard = str;
}

// 0x1db4f0
void EditorUI::deselectObject()
{
	if (m_selectedObject)
		m_selectedObject->deselectObject();
	m_selectedObject = NULL;
	this->toggleEditObjectButton();
}

// 0x1db680
void EditorUI::deselectAll(CCObject* sender)
{
	this->deselectObject();
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
		((GameObject*)m_selectedObjects->objectAtIndex(i))->deselectObject();
	m_selectedObjects->removeAllObjects();
	this->updateButtons();
}

// 0x1db710
void EditorUI::redoLastAction(CCObject* sender)
{
	this->deselectAll(NULL);
	m_editorLayer->redoLastAction();
}

// 0x1db760
void EditorUI::undoLastAction(CCObject* sender)
{
	this->deselectAll(NULL);
	m_editorLayer->undoLastAction();
}

// 0x1db7b0
void EditorUI::selectObject(GameObject* obj)
{
	this->deselectAll(NULL);
	m_selectedObject = obj;
	obj->selectObject(ccGREEN);
}

// 0x1db820
void EditorUI::selectObjectsInRect(CCRect rect)
{
	CCArray* objects = m_editorLayer->objectsInRect(rect);
	if (m_selectedObject && !objects->containsObject(m_selectedObject))
		objects->addObject(m_selectedObject);

	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if (!m_selectedObjects->containsObject(obj)) {
			m_selectedObjects->addObject(obj);
			obj->selectObject(ccGREEN);
		}
	}

	if (objects->count() == 1 && m_selectedObjects->count() == 1)
		this->selectObject((GameObject*)objects->objectAtIndex(0));
}

// 0x1db970
void EditorUI::onPaste(CCObject* sender)
{
	CCArray* objects = m_editorLayer->createObjectsFromString(m_clipboard);
	if (!objects || objects->count() == 0)
		return;

	this->deselectAll(NULL);

	if (objects->count() == 1) {
		this->selectObject((GameObject*)objects->objectAtIndex(0));
		if (m_selectedObject)
			m_selectedObject->selectObject(ccc3(0, 255, 255));
		return;
	}

	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		m_selectedObjects->addObject(obj);
		obj->selectObject(ccc3(0, 255, 255));
	}
}

// 0x1dbae0
void EditorUI::onDeleteSelected(CCObject* sender)
{
	if (m_selectedObjects->count() == 0) {
		if (m_selectedObject) {
			m_selectedObject->deselectObject();
			m_editorLayer->removeObject(m_selectedObject);
		}
	}
	else {
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
			obj->deselectObject();
			m_editorLayer->removeObject(obj);
		}
	}
	this->deselectAll(NULL);
}

// 0x1dbba0
void EditorUI::onDeleteAll(CCObject* sender)
{
	this->deselectAll(NULL);
	m_editorLayer->removeAllObjects();
}

// 0x1dbcc0
void EditorUI::onDuplicate(CCObject* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;

	if (m_editorLayer->getObjectCount() > 9999) {
		this->showMaxError();
		return;
	}

	m_editorLayer->getGridLayer()->setBlockTimeMarkers(true);
	this->onCopy(NULL);
	this->onPaste(NULL);
	m_editorLayer->getGridLayer()->setBlockTimeMarkers(false);
	m_editorLayer->getGridLayer()->updateTimeMarkers();
	this->updateButtons();
}

// 0x1dc490
void EditorUI::moveObject(GameObject* obj, CCPoint offset)
{
	CCPoint pos = obj->getPosition() + offset;
	pos.x = MIN(MAX(pos.x, 301.0f), 45000.0f);
	pos.y = MIN(MAX(pos.y, 91.0f), 1590.0f);
	obj->setPosition(pos);
	m_editorLayer->reorderObjectSection(obj);

	int key = atoi(ObjectToolbox::sharedState()->frameToKey(obj->getFrame().c_str()));
	if (key >= 200 && key <= 203) {
		m_updateTimeMarkers = true;
		m_editorLayer->getGridLayer()->updateTimeMarkers();
	}
}

// 0x1dc600
void EditorUI::moveObjectCall(CCObject* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;

	int tag = ((CCNode*)sender)->getTag();
	CCPoint offset;
	switch (tag) {
	case kEditCommandLeft: offset = ccp(-2.0f, 0.0f); break;
	case kEditCommandRight: offset = ccp(2.0f, 0.0f); break;
	case kEditCommandUp: offset = ccp(0.0f, 2.0f); break;
	case kEditCommandDown: offset = ccp(0.0f, -2.0f); break;
	case kEditCommandLeft2: offset = ccp(-30.0f, 0.0f); break;
	case kEditCommandRight2: offset = ccp(30.0f, 0.0f); break;
	case kEditCommandUp2: offset = ccp(0.0f, 30.0f); break;
	case kEditCommandDown2: offset = ccp(0.0f, -30.0f); break;
	case kEditCommandLeft3: offset = ccp(-150.0f, 0.0f); break;
	case kEditCommandRight3: offset = ccp(150.0f, 0.0f); break;
	case kEditCommandUp3: offset = ccp(0.0f, 150.0f); break;
	case kEditCommandDown3: offset = ccp(0.0f, -150.0f); break;
	// 13..16: no button carries these tags in 1.71
	case 13: offset = ccp(-1.0f, 0.0f); break;
	case 14: offset = ccp(1.0f, 0.0f); break;
	case 15: offset = ccp(0.0f, 1.0f); break;
	case 16: offset = ccp(0.0f, -1.0f); break;
	default:
		return;
	}

	if (m_selectedObjects->count() == 0) {
		this->moveObject(m_selectedObject, offset);
		return;
	}

	m_updateTimeMarkers = false;
	m_editorLayer->getGridLayer()->setBlockTimeMarkers(true);
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
		this->moveObject((GameObject*)m_selectedObjects->objectAtIndex(i), offset);
	m_editorLayer->getGridLayer()->setBlockTimeMarkers(false);

	if (m_updateTimeMarkers) {
		m_updateTimeMarkers = false;
		m_editorLayer->getGridLayer()->updateTimeMarkers();
	}
}

// 0x1dc9c0
void EditorUI::constrainGameLayerPosition()
{
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	CCPoint pos = gameLayer->getPosition();
	gameLayer->setPosition(CCPointZero);

	CCPoint minPos = ccp(CCDirector::sharedDirector()->getScreenLeft(), m_editAreaBottom);
	CCPoint levelMin = gameLayer->convertToWorldSpace(ccp(270.0f, 60.0f));
	levelMin = m_editorLayer->convertToNodeSpace(levelMin);

	CCPoint maxPos = ccp(CCDirector::sharedDirector()->getScreenRight(), CCDirector::sharedDirector()->getScreenTop());
	CCPoint levelMax = gameLayer->convertToWorldSpace(ccp(45030.0f, 1620.0f));
	levelMax = m_editorLayer->convertToNodeSpace(levelMax);

	pos.x = MAX(maxPos.x - levelMax.x, MIN(minPos.x - levelMin.x, pos.x));
	pos.y = MAX(maxPos.y - levelMax.y, MIN(minPos.y - levelMin.y, pos.y));
	gameLayer->setPosition(pos);
}

// 0x1dcbf0
float EditorUI::getXMin()
{
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	CCPoint pos = gameLayer->getPosition();
	gameLayer->setPosition(CCPointZero);

	CCPoint minPos = ccp(CCDirector::sharedDirector()->getScreenLeft(), m_editAreaBottom);
	CCPoint levelMin = gameLayer->convertToWorldSpace(ccp(270.0f, 60.0f));
	levelMin = m_editorLayer->convertToNodeSpace(levelMin);

	gameLayer->setPosition(pos);
	return minPos.x - levelMin.x;
}

// 0x1dcd40
float EditorUI::valueFromXPos(float x)
{
	float xMin = this->getXMin();
	int sectionCount = m_editorLayer->getSectionCount();
	float scale = m_editorLayer->getGameLayer()->getScale();
	float value = -(x - xMin) / ((float)sectionCount * 100.0f * scale);
	if (!(value > 0.0f))
		value = 0.0f;
	return MIN(value, 1.0f);
}

// 0x1dd170
float EditorUI::xPosFromValue(float value)
{
	float xMin = this->getXMin();
	int sectionCount = m_editorLayer->getSectionCount();
	float scale = m_editorLayer->getGameLayer()->getScale();
	return (float)sectionCount * 100.0f * scale * value - xMin;
}

// 0x1dce00
void EditorUI::updateSlider()
{
	m_positionSlider->setValue(this->valueFromXPos(m_editorLayer->getGameLayer()->getPosition().x));
}

// 0x1dd210
void EditorUI::sliderChanged(CCObject* sender)
{
	float value = ((SliderThumb*)sender)->getValue();
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	float y = m_editorLayer->getGameLayer()->getPosition().y;
	gameLayer->setPosition(ccp(-this->xPosFromValue(value), y));
	this->constrainGameLayerPosition();
}

// 0x1dce70
void EditorUI::zoomGameLayer(bool zoomIn)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCLayer* gameLayer = m_editorLayer->getGameLayer();

	float parentScale = m_editorLayer->getParent()->getScale();
	m_editorLayer->getParent()->setScale(1.0f);

	CCPoint center = gameLayer->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	float scale = m_editorLayer->getGameLayer()->getScale();
	if (zoomIn)
		scale += 0.1f;
	else
		scale -= 0.1f;
	if (scale > 1.0f)
		scale = 1.0f;
	else if (scale < 0.5f)
		scale = 0.5f;
	m_editorLayer->getGameLayer()->setScale(scale);

	CCPoint newCenter = gameLayer->convertToWorldSpace(center);
	CCPoint delta = ccp(winSize.width * 0.5f, winSize.height * 0.5f) - newCenter;
	gameLayer->setPosition(gameLayer->getPosition() + delta);
	this->constrainGameLayerPosition();

	m_editorLayer->getParent()->setScale(parentScale);
	this->updateSlider();
}

// 0x1dd110
void EditorUI::zoomOut(CCObject* sender)
{
	this->zoomGameLayer(false);
}

// 0x1dd140
void EditorUI::zoomIn(CCObject* sender)
{
	this->zoomGameLayer(true);
}

// 0x1dd2f0
CCPoint EditorUI::getGridSnappedPos(CCPoint pos)
{
	float x = floorf(pos.x / 30.0f);
	float y = floorf(pos.y / 30.0f);
	return CCPoint((x + 0.5f) * 30.0f, (y + 0.5f) * 30.0f);
}

// 0x1dd3b0
CCPoint EditorUI::getTouchPoint(CCTouch* touch, CCEvent* event)
{
	CCPoint point = touch->getLocationInView();
	point = CCDirector::sharedDirector()->convertToGL(point);
	point = this->convertToWorldSpace(point);
	return point;
}

// 0x1dd460
bool EditorUI::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	m_touchStart = this->getTouchPoint(touch, event);
	if (m_swipeEnabled && m_editMode == kEditModeEdit) {
		m_swipeSelecting = true;
		m_swipeEnd = m_touchStart;
	}
	return true;
}

// 0x1dd510 (switch on the object key; jump table @0x5fc428)
CCPoint EditorUI::offsetForFrame(char const* frame)
{
	int key = atoi(ObjectToolbox::sharedState()->frameToKey(frame));
	switch (key) {
	case 9:
		return ccp(0.0f, -12.5f);
	case 15:
		return ccp(0.0f, 6.0f);
	case 16:
		return ccp(0.0f, -1.0f);
	case 17:
	case 21:
	case 127:
	case 178:
		return ccp(0.0f, -8.0f);
	case 18:
	case 19:
	case 151:
		return ccp(0.0f, 4.0f);
	case 20:
	case 49:
	case 114:
		return ccp(0.0f, -2.0f);
	case 35:
	case 140:
		return ccp(0.0f, -13.0f);
	case 39:
	case 198:
	case 205:
	case 217:
		return ccp(0.0f, -9.0f);
	case 40:
	case 147:
	case 215:
		return ccp(0.0f, 8.0f);
	case 41:
		return ccp(0.0f, 19.5f);
	case 48:
		return ccp(0.0f, 2.0f);
	case 61:
	case 135:
	case 243:
	case 244:
		return ccp(0.0f, -11.0f);
	case 62:
	case 65:
	case 66:
	case 68:
	case 128:
		return ccp(0.0f, 7.0f);
	case 64:
		return ccp(-8.0f, 8.0f);
	case 67:
		return ccp(0.0f, -12.0f);
	case 103:
	case 145:
	case 153:
	case 179:
	case 199:
	case 218:
		return ccp(0.0f, -6.0f);
	case 106:
		return ccp(0.0f, 17.5f);
	case 107:
		return ccp(0.0f, 3.0f);
	case 110:
	case 113:
	case 134:
		return ccp(0.0f, 1.0f);
	case 115:
		return ccp(0.0f, -5.0f);
	case 125:
	case 157:
	case 158:
	case 159:
		return ccp(0.0f, -1.5f);
	case 126:
		return ccp(0.0f, -6.5f);
	case 152:
		return ccp(0.0f, 0.0f);
	case 170:
	case 171:
	case 172:
	case 174:
	case 176:
	case 192:
	case 194:
	case 197:
		return ccp(0.0f, 4.5f);
	case 190:
		return ccp(0.0f, 9.0f);
	case 227:
		return ccp(0.0f, -4.0f);
	case 228:
	case 235:
	case 246:
		return ccp(-7.5f, -7.5f);
	case 234:
	case 245:
		return ccp(0.0f, -7.5f);
	default:
		return CCPointZero;
	}
}

// 0x1dd8d0
CCPoint EditorUI::getRelativeOffset(GameObject* obj)
{
	CCPoint offset = this->offsetForFrame(obj->getFrame().c_str());
	bool flipY = obj->isFlipY();
	bool flipX = obj->isFlipX();
	float rotation = obj->getRotation();
	float absRotation = fabsf(rotation);
	bool sideways = absRotation == 90.0f || absRotation == 270.0f;

	if (absRotation == 180.0f) {
		if (!flipY)
			offset.y = -offset.y;
		offset.x = -offset.x;
	}
	else {
		if (flipY)
			offset.y = -offset.y;
		if (flipX != (absRotation == 90.0f))
			offset.x = -offset.x;
	}

	if (sideways) {
		float mult = (rotation == 270.0f || rotation == -90.0f) ? -1.0f : 1.0f;
		offset = ccp(mult * offset.y, offset.x);
	}
	return offset;
}

// 0x1ddb00
void EditorUI::applyOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	obj->setPosition(obj->getPosition() + offset);
	m_editorLayer->reorderObjectSection(obj);
}

// 0x1ddba0
void EditorUI::removeOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	obj->setPosition(obj->getPosition() - offset);
	m_editorLayer->reorderObjectSection(obj);
}

// 0x1ddc40
void EditorUI::transformObject(GameObject* obj, EditCommand command)
{
	this->removeOffset(obj);

	float absRotation = fabsf(obj->getRotation());
	bool sideways = absRotation == 90.0f || absRotation == 270.0f;

	switch (command) {
	case kEditCommandFlipX:
		if (sideways)
			obj->setFlipY(!obj->isFlipY());
		else
			obj->setFlipX(!obj->isFlipX());
		break;
	case kEditCommandFlipY:
		if (sideways)
			obj->setFlipX(!obj->isFlipX());
		else
			obj->setFlipY(!obj->isFlipY());
		break;
	case kEditCommandRotateCW:
		obj->setRotation(obj->getRotation() + 90.0f);
		if (fabsf(obj->getRotation()) == 360.0f)
			obj->setRotation(0.0f);
		break;
	case kEditCommandRotateCCW:
		obj->setRotation(obj->getRotation() - 90.0f);
		if (fabsf(obj->getRotation()) == 360.0f)
			obj->setRotation(0.0f);
		break;
	default:
		break;
	}

	this->applyOffset(obj);
}

// 0x1dde30
void EditorUI::transformObjectCall(CCObject* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;

	EditCommand command = (EditCommand)((CCNode*)sender)->getTag();
	if (m_selectedObjects->count() == 0) {
		this->transformObject(m_selectedObject, command);
		return;
	}
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
		this->transformObject((GameObject*)m_selectedObjects->objectAtIndex(i), command);
}

// 0x1ddf00
void EditorUI::onCreateObject(char const* frame)
{
	CCPoint pos = this->getGridSnappedPos(m_clickPos);
	pos.x = pos.x < 315.0f ? 315.0f : MIN(pos.x, 44985.0f);
	pos.y = pos.y < 105.0f ? 105.0f : MIN(pos.y, 1575.0f);

	CCPoint offset = this->offsetForFrame(frame);
	CCPoint checkPos;
	bool flipX = false;
	bool flipY = false;
	float rotation = 0.0f;

	// placing the same object as the selected one copies its flip/rotation
	if (m_selectedObject && std::string(frame) == m_selectedObject->getFrame()) {
		flipX = m_selectedObject->isFlipX();
		flipY = m_selectedObject->isFlipY();
		rotation = m_selectedObject->getRotation();
		checkPos = pos + this->getRelativeOffset(m_selectedObject);
	}
	else {
		checkPos = pos + offset;
	}
	pos = pos + offset;

	if (m_editorLayer->typeExistsAtPosition(frame, checkPos, flipX, flipY, rotation)) {
		m_lastSwipeGridPos = CCPointZero;
		return;
	}

	GameObject* obj = m_editorLayer->createObject(frame, pos);
	if (m_selectedObject && obj->getFrame() == m_selectedObject->getFrame()) {
		this->removeOffset(obj);
		obj->setRotation(rotation);
		obj->setFlipX(flipX);
		obj->setFlipY(flipY);
		this->applyOffset(obj);
	}

	this->selectObject(obj);

	if (obj) {
		int key = atoi(ObjectToolbox::sharedState()->frameToKey(obj->getFrame().c_str()));
		if (key >= 200 && key <= 203) {
			obj->setEditorSelected(true);
			m_editorLayer->getGridLayer()->addToSpeedObjects(m_selectedObject);
		}
	}

	this->updateSlider();
}

// 0x1de5d0
bool EditorUI::onCreate()
{
	if (m_selectedObjectFrame == "")
		return false;

	if (m_editorLayer->getObjectCount() > 9999)
		this->showMaxError();
	else
		this->onCreateObject(m_selectedObjectFrame.c_str());
	return true;
}

// 0x1de760
void EditorUI::clickOnPosition(CCPoint pos)
{
	if (m_editAreaBottom > pos.y)
		return;

	m_clickPos = m_editorLayer->getGameLayer()->convertToNodeSpace(pos);

	switch (m_editMode) {
	case kEditModeDelete:
		this->onDelete(NULL);
		break;
	case kEditModeCreate:
		if (!this->onCreate()) {
			// nothing selected to build: pick the frame of the object under the touch
			GameObject* obj = m_editorLayer->objectAtPosition(m_clickPos);
			if (obj) {
				m_selectedObjectFrame = obj->getFrame();
				this->updateCreateMenu(true);
			}
		}
		break;
	case kEditModeEdit: {
		GameObject* obj = m_editorLayer->objectAtPosition(m_clickPos);
		if (obj)
			this->selectObject(obj);
		this->updateEditMenu();
		break;
	}
	default:
		break;
	}

	this->updateButtons();
}

// 0x1de930
void EditorUI::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (m_swipeSelecting) {
		CCLayer* gameLayer = m_editorLayer->getGameLayer();
		CCPoint start = gameLayer->convertToNodeSpace(m_touchStart);
		CCPoint end = gameLayer->convertToNodeSpace(m_swipeEnd);
		CCRect rect = CCRect(MIN(end.x, start.x), MIN(end.y, start.y), fabsf(start.x - end.x), fabsf(start.y - end.y));
		this->selectObjectsInRect(rect);
	}
	else if (m_isScrolling) {
		m_isScrolling = false;
	}
	else {
		float distance = ccpDistance(m_touchStart, this->getTouchPoint(touch, event));
		if (!m_swipeEnabled || distance < 20.0f)
			this->clickOnPosition(m_touchStart);
	}

	m_swipeSelecting = false;
	m_lastSwipeGridPos = CCPointZero;
	this->updateButtons();
}

// 0x1deb10
void EditorUI::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	CCPoint touchPoint = this->getTouchPoint(touch, event);

	if (m_swipeEnabled) {
		CCPoint swipePoint = this->getTouchPoint(touch, event);
		if (m_editMode == kEditModeEdit) {
			m_swipeEnd = swipePoint;
		}
		else {
			swipePoint = this->getGridSnappedPos(swipePoint);
			m_lastSwipeGridPos = swipePoint;
			this->clickOnPosition(this->getTouchPoint(touch, event));
		}
		return;
	}

	if (m_isScrolling) {
		CCPoint delta = touchPoint - m_lastScrollPos;
		CCPoint pos = m_editorLayer->getGameLayer()->getPosition();
		m_editorLayer->getGameLayer()->setPosition(pos + delta);
		this->constrainGameLayerPosition();
		m_lastScrollPos = touchPoint;
		this->updateSlider();
	}
	else if (fabsf(ccpDistance(touchPoint, m_touchStart)) >= 20.0f) {
		m_lastScrollPos = touchPoint;
		m_isScrolling = true;
	}
}
