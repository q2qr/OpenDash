#include "EditorUI.h"
#include "CreateMenuItem.h"
#include "EditButtonBar.h"
#include "EditorPauseLayer.h"
#include "LevelSettingsLayer.h"
#include "ColorSelectPopup.h"
#include "FLAlertLayer.h"
#include "AppDelegate.h"
#include "ObjectToolbox.h"
USING_NS_CC;

// ctor inlined in EditorUI::create @0x157ec8 (the object is memset to 0 first)
EditorUI::EditorUI()
	: m_buttonBar(NULL), m_editButtonBar(NULL), m_positionSlider(NULL), unk_0x120(0), m_editAreaBottom(0), m_toolbarHeight(0),
	m_swipeEnabled(false), m_swipeSelecting(false),
	m_selectedObjects(NULL), m_deleteMenu(NULL), m_deleteModeBtn(NULL), m_buildModeBtn(NULL), m_editModeBtn(NULL),
	m_swipeBtn(NULL), m_deselectBtn(NULL), m_zoomInBtn(NULL), m_zoomOutBtn(NULL), m_undoBtn(NULL), m_redoBtn(NULL),
	m_editObjectBtn(NULL), unk_0x180(0), unk_0x184(0), m_createButtonArray(NULL), m_editMode(kEditModeNone), m_editorLayer(NULL),
	m_selectedObject(NULL), m_isScrolling(false)
{
}

// 1.3 0x155754
EditorUI::~EditorUI()
{
	CCLog("Editor UI released!");
	CC_SAFE_RELEASE(m_selectedObjects);
	CC_SAFE_RELEASE(m_createButtonArray);
}

// 1.3 0x157ec8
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

// 1.3 0x1573e4
// 1.3 binary: cocos2d-x 2.0.1 CCDirector::sharedDirector()->getOpenGLView()->getScreenTop()/Bottom()/Left()/Right() for the getScreen* calls
bool EditorUI::init(LevelEditorLayer* editorLayer)
{
	if (!CCLayer::init())
		return false;

	m_editorLayer = editorLayer;
	this->setTouchEnabled(true);

	CCDirector* director = CCDirector::sharedDirector();
	CCSize winSize = director->getWinSize();

	m_positionSlider = Slider::create(this, menu_selector_t(EditorUI, sliderChanged), "sliderBar.png", "slidergroove_02.png", "GJ_moveBtn.png", "GJ_moveSBtn.png");
	m_positionSlider->setBarVisibility(false);
	this->addChild(m_positionSlider, 2);
	m_positionSlider->setPosition(ccp(winSize.width * 0.5f, director->getScreenTop() - 20.0f));

	CCSprite* barBG = CCSprite::create("edit_barBG_001.png");
	barBG->setScaleX((winSize.width + 2.0f) / barBG->getTextureRect().size.width);
	barBG->setAnchorPoint(ccp(0.0f, 0.0f));
	barBG->setPosition(ccp(director->getScreenLeft() - 1.0f, director->getScreenBottom() - 1.0f));
	barBG->setOpacity(200);
	m_toolbarHeight = barBG->getTextureRect().size.height;
	m_editAreaBottom = barBG->getPosition().y + barBG->getTextureRect().size.height;
	this->addChild(barBG, 1);

	m_selectedObjects = CCArray::create();
	m_selectedObjects->retain();

	unk_0x120 = director->getScreenBottom() + 20.0f;
	m_editMode = kEditModeNone;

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
	pauseBtn->setVolume(0.0f);
	CCMenu* topMenu = CCMenu::create(pauseBtn, NULL);
	this->addChild(topMenu, 10);
	topMenu->setPosition(director->getScreenRight() - 20.0f, director->getScreenTop() - 20.0f);

	this->toggleMode(m_buildModeBtn);

	m_editorLayer->getGameLayer()->setPosition(ccp(director->getScreenLeft() + 30.0f, m_editAreaBottom + 30.0f));
	this->constrainGameLayerPosition();
	this->updateSlider(); // inlined in 1.3

	CCMenuItemSpriteExtra* settingsBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_optionsBtn02_001.png"), NULL, this, menu_selector(EditorUI::onSettings));
	topMenu->addChild(settingsBtn);
	settingsBtn->setPosition(topMenu->convertToNodeSpace(ccp(director->getScreenRight() - 70.0f, director->getScreenTop() - 20.0f)));

	return true;
}

// 1.3 0x155e08
void EditorUI::setupCreateMenu()
{
	m_selectedObjectFrame = " ";

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_createButtonArray = CCArray::create();
	m_createButtonArray->retain();

	CCArray* btns = CCArray::create();
	CCNode* spacer;

	btns->addObject(getCreateBtn("square_01_001.png", 4));
	btns->addObject(getCreateBtn("square_08_001.png", 4));
	btns->addObject(getCreateBtn("square_02_001.png", 4));
	btns->addObject(getCreateBtn("square_03_001.png", 4));
	btns->addObject(getCreateBtn("square_04_001.png", 4));
	btns->addObject(getCreateBtn("square_05_001.png", 4));
	btns->addObject(getCreateBtn("square_06_001.png", 4));
	btns->addObject(getCreateBtn("square_07_001.png", 4));
	btns->addObject(getCreateBtn("spike_01_001.png", 4));
	btns->addObject(getCreateBtn("spike_02_001.png", 4));
	btns->addObject(getCreateBtn("pit_01_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_001.png", 4));
	btns->addObject(getCreateBtn("plank_01_001.png", 4));
	btns->addObject(getCreateBtn("square_b_01_001.png", 4));
	btns->addObject(getCreateBtn("square_b_05_001.png", 4));
	btns->addObject(getCreateBtn("square_b_04_001.png", 4));
	btns->addObject(getCreateBtn("square_b_06_001.png", 4));
	btns->addObject(getCreateBtn("bump_01_001.png", 4));
	btns->addObject(getCreateBtn("gravbump_01_001.png", 4));
	btns->addObject(getCreateBtn("ring_01_001.png", 4));
	btns->addObject(getCreateBtn("gravring_01_001.png", 4));
	btns->addObject(getCreateBtn("portal_01_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_02_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_03_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_04_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_05_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_06_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_07_front_001.png", 4));
	btns->addObject(getCreateBtn("rod_01_001.png", 4));
	btns->addObject(getCreateBtn("rod_02_001.png", 4));
	btns->addObject(getCreateBtn("rod_03_001.png", 4));
	btns->addObject(getCreateBtn("d_spikes_01_001.png", 4));
	btns->addObject(getCreateBtn("d_spikes_02_001.png", 4));
	btns->addObject(getCreateBtn("d_spikes_03_001.png", 4));
	btns->addObject(getCreateBtn("d_spikes_04_001.png", 4));
	btns->addObject(getCreateBtn("chain_01_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_01_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_02_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_01_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_02_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_03_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_04_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_05_001.png", 4));
	btns->addObject(getCreateBtn("d_ball_06_001.png", 4));
	btns->addObject(getCreateBtn("square_c_01_001.png", 4));
	btns->addObject(getCreateBtn("square_c_02_001.png", 4));
	btns->addObject(getCreateBtn("square_c_03_001.png", 4));
	btns->addObject(getCreateBtn("square_c_04_001.png", 4));
	btns->addObject(getCreateBtn("square_c_05_001.png", 4));
	btns->addObject(getCreateBtn("square_c_06_001.png", 4));
	btns->addObject(getCreateBtn("square_c_07_001.png", 4));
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
	spacer = CCNode::create();
	spacer->setTag(0);
	btns->addObject(spacer);
	btns->addObject(getCreateBtn("edit_eTintBGBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eTintGBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eStartPosBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eGhostDBtn_001.png", 4));
	btns->addObject(getCreateBtn("edit_eGhostEBtn_001.png", 4));

	m_buttonBar = EditButtonBar::create(btns, ccp(winSize.width * 0.5f - 5.0f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight - 6.0f));
	this->addChild(m_buttonBar, 10);

	this->updateCreateMenu();
}

// 1.3 0x155d34
CreateMenuItem* EditorUI::getCreateBtn(char const* frame, int bgType)
{
	const char* bgFrame = CCString::createWithFormat("GJ_button_%02d.png", bgType)->getCString();
	CCSprite* sprite = CCSprite::createWithSpriteFrameName(frame);
	// binary: ButtonSprite::create(CCSprite*, int, int, float, float, bool, char const*); the repo's overload takes a trailing (unused) font
	ButtonSprite* btnSprite = ButtonSprite::create(sprite, 32, 0, 32.0f, 1.0f, true, bgFrame);
	CreateMenuItem* btn = CreateMenuItem::create(btnSprite, NULL, this, menu_selector_t(EditorUI, onCreateButton));
	btn->setObjectFrame(frame);
	btn->setScale(0.9f);
	btn->setOriginalScale(0.9f);
	m_createButtonArray->addObject(btn);
	return btn;
}

// 1.3 0x154d10
CCMenuItemSpriteExtra* EditorUI::getButton(char const* label, int width, SEL_MenuHandler selector, CCMenu* menu)
{
	ButtonSprite* sprite = ButtonSprite::create(label, width, 0, 1.0f, false);
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(sprite, NULL, this, selector);
	if (menu)
		menu->addChild(btn);
	return btn;
}

// 1.3 0x154790
CCMenuItemSpriteExtra* EditorUI::getSpriteButton(char const* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale)
{
	// binary: ButtonSprite::create(CCSprite*, int, int, float, float, bool, char const*); the repo's overload takes a trailing (unused) font
	ButtonSprite* btnSprite = ButtonSprite::create(CCSprite::createWithSpriteFrameName(sprite), 32, 0, 32.0f, 1.0f, true, "GJ_button_01.png");
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(btnSprite, NULL, this, selector);
	btn->setScale(scale);
	btn->setOriginalScale(scale);
	if (menu)
		menu->addChild(btn);
	return btn;
}

// 1.3 0x154754
CCMenuItemSpriteExtra* EditorUI::getModeBtn(char const* sprite, int tag)
{
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(sprite), NULL, this, menu_selector_t(EditorUI, toggleMode));
	btn->setTag(tag);
	return btn;
}

// 1.3 0x154684 (the delete menu gets no buttons in 1.3)
void EditorUI::setupDeleteMenu()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_deleteMenu = CCMenu::create();
	this->addChild(m_deleteMenu, 2);
	m_deleteMenu->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight * 0.5f));
	m_deleteMenu->alignItemsHorizontallyWithPadding(10.0f);
}

// 1.3 0x153c44
void EditorUI::updateDeleteMenu()
{
	m_deleteMenu->setVisible(m_editMode == kEditModeDelete);
}

// 1.3 0x154800
void EditorUI::createMoveMenu()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCArray* btns = CCArray::create();
	CCMenuItemSpriteExtra* btn;

	btn = getSpriteButton("edit_upBtn_001.png", menu_selector_t(EditorUI, moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandUp);
	btns->addObject(btn);
	btn = getSpriteButton("edit_downBtn_001.png", menu_selector_t(EditorUI, moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandDown);
	btns->addObject(btn);
	btn = getSpriteButton("edit_leftBtn_001.png", menu_selector_t(EditorUI, moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandLeft);
	btns->addObject(btn);
	btn = getSpriteButton("edit_rightBtn_001.png", menu_selector_t(EditorUI, moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRight);
	btns->addObject(btn);

	btn = getSpriteButton("edit_upBtn2_001.png", menu_selector_t(EditorUI, moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandUp2);
	btns->addObject(btn);
	btn = getSpriteButton("edit_downBtn2_001.png", menu_selector_t(EditorUI, moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandDown2);
	btns->addObject(btn);
	btn = getSpriteButton("edit_leftBtn2_001.png", menu_selector_t(EditorUI, moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandLeft2);
	btns->addObject(btn);
	btn = getSpriteButton("edit_rightBtn2_001.png", menu_selector_t(EditorUI, moveObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRight2);
	btns->addObject(btn);

	btn = getSpriteButton("edit_flipXBtn_001.png", menu_selector_t(EditorUI, transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandFlipX);
	btns->addObject(btn);
	btn = getSpriteButton("edit_flipYBtn_001.png", menu_selector_t(EditorUI, transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandFlipY);
	btns->addObject(btn);
	btn = getSpriteButton("edit_cwBtn_001.png", menu_selector_t(EditorUI, transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRotateCW);
	btns->addObject(btn);
	btn = getSpriteButton("edit_ccwBtn_001.png", menu_selector_t(EditorUI, transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRotateCCW);
	btns->addObject(btn);

	m_editObjectBtn = getSpriteButton("edit_editObjBtn_001.png", menu_selector(EditorUI::editObject), NULL, 0.9f);
	btns->addObject(m_editObjectBtn);

	m_editButtonBar = EditButtonBar::create(btns, ccp(winSize.width * 0.5f - 5.0f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight - 6.0f));
	this->addChild(m_editButtonBar, 10);
}

// 1.3 0x156d64
void EditorUI::setupEditMenu()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize(); // unused in 1.3 too
	this->createMoveMenu();
	this->updateEditMenu();
}

// 1.3 0x156bdc (the edit-object button is only shown for the BG / ground tint triggers)
void EditorUI::updateEditMenu()
{
	if (m_editMode != kEditModeEdit) {
		m_editButtonBar->setVisible(false);
		return;
	}

	m_editButtonBar->setVisible(true);

	if (m_selectedObject && (m_selectedObject->getFrame() == "edit_eTintBGBtn_001.png" || m_selectedObject->getFrame() == "edit_eTintGBtn_001.png"))
		m_editObjectBtn->setVisible(true);
	else
		m_editObjectBtn->setVisible(false);
}

// 1.3 0x1554e8
void EditorUI::updateCreateMenu()
{
	if (m_editMode != kEditModeCreate) {
		m_buttonBar->setVisible(false);
		return;
	}

	m_buttonBar->setVisible(true);

	for (unsigned int i = 0; i < m_createButtonArray->count(); i++)
		this->enableButton((CCMenuItemSpriteExtra*)m_createButtonArray->objectAtIndex(i));

	for (unsigned int i = 0; i < m_createButtonArray->count(); i++) {
		CreateMenuItem* btn = (CreateMenuItem*)m_createButtonArray->objectAtIndex(i);
		if (btn->getObjectFrame() == m_selectedObjectFrame)
			this->disableButton(btn);
	}
}

// 1.3 0x155ce0
void EditorUI::onCreateButton(CCNode* sender)
{
	m_selectedObjectFrame = ((CreateMenuItem*)sender)->getObjectFrame();
	this->updateCreateMenu();
}

// 1.3 0x154d7c
void EditorUI::enableButton(CCMenuItemSpriteExtra* btn)
{
	((ButtonSprite*)btn->getNormalImage())->setColor(ccc3(255, 255, 255));
}

// 1.3 0x154d5c
void EditorUI::disableButton(CCMenuItemSpriteExtra* btn)
{
	((ButtonSprite*)btn->getNormalImage())->setColor(ccc3(166, 166, 166));
}

// 1.3 0x15731c
void EditorUI::toggleMode(CCNode* sender)
{
	int tag = sender->getTag();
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

// 1.3 0x157278
void EditorUI::resetUI()
{
	((CCSprite*)m_deleteModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_deleteBtn_001.png"));
	((CCSprite*)m_buildModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_buildBtn_001.png"));
	((CCSprite*)m_editModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_editBtn_001.png"));

	this->updateDeleteMenu();
	this->updateCreateMenu();
	this->updateEditMenu();
}

// 1.3 0x1545b0
void EditorUI::toggleSwipe(CCObject*)
{
	m_swipeEnabled = !m_swipeEnabled;
	ButtonSprite* sprite = (ButtonSprite*)m_swipeBtn->getNormalImage();
	if (m_swipeEnabled)
		sprite->updateBGImage("GJ_button_02.png");
	else
		sprite->updateBGImage("GJ_button_01.png");
}

// 1.3 0x154d9c
void EditorUI::onPause(CCObject*)
{
	m_editorLayer->getLevel()->setLastCameraPos(m_editorLayer->getGameLayer()->getPosition());
	m_editorLayer->getLevel()->setLastEditorZoom(m_editorLayer->getGameLayer()->getScale());

	EditorPauseLayer* pauseLayer = EditorPauseLayer::create(m_editorLayer);
	this->getParent()->addChild(pauseLayer, 100);
}

// 1.3 0x154e5c
void EditorUI::onSettings(CCObject*)
{
	LevelSettingsLayer* layer = LevelSettingsLayer::create(m_editorLayer->getLevelSettings());
	layer->setDelegate(m_editorLayer);
	layer->show();
}

// 1.3 0x1543f0
void EditorUI::draw()
{
	if (m_swipeSelecting) {
		ccDrawColor4B(0, 255, 0, 255);
		ccDrawRect(m_touchStart, m_swipeEnd);
	}
}

// 1.3 0x154458
void EditorUI::editObject(CCObject*)
{
	if (m_selectedObject)
		ColorSelectPopup::create(m_selectedObject)->show();
}

// 1.3 0x153c90
void EditorUI::colorSelectClosed(ccColor3B color)
{
	m_selectedObject->setTintColor(color);
}

// 1.3 0x154474
void EditorUI::showMaxError()
{
	FLAlertLayer::create(NULL, "Max Objects", CCString::createWithFormat("You cannot create more than <cy>%i</c> <cg>objects</c> in a single level.", 6000)->getCString(), "OK", NULL, 300.0f)->show();
}

// 1.3 0x1544c0
void EditorUI::showDeleteConfirmation()
{
	FLAlertLayer::create(this, "Delete All", "Are you sure you want to <cr>Delete</c> all objects? (<cy>This action cannot be undone</c>)", "Cancel", "Yes", 300.0f)->show();
}

// 1.3 0x15461c
void EditorUI::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (btn2)
		this->onDeleteAll();
}

// 1.3 0x154628
void EditorUI::onDelete()
{
	this->deselectAll();
	GameObject* obj = m_editorLayer->objectAtPosition(m_clickPos);
	if (obj)
		m_editorLayer->removeObject(obj);
}

// 1.3 0x153ef8
void EditorUI::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

// 1.3 0x153cc0
void EditorUI::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	this->ccTouchEnded(touch, event);
}

// 1.3 0x153c64 (1.3 has no GameObject::deselectObject; the object is tinted back to white)
void EditorUI::deselectObject()
{
	if (m_selectedObject)
		m_selectedObject->setColor(ccWHITE);
	m_selectedObject = NULL;
}

// 1.3 0x154504
void EditorUI::deselectAll(CCObject*)
{
	this->deselectObject();
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
		((GameObject*)m_selectedObjects->objectAtIndex(i))->setColor(ccWHITE);
	m_selectedObjects->removeAllObjects();
}

// 1.3 0x154560
void EditorUI::redoLastAction(CCObject*)
{
	this->deselectAll();
	m_editorLayer->redoLastAction();
}

// 1.3 0x154574
void EditorUI::undoLastAction(CCObject*)
{
	this->deselectAll();
	m_editorLayer->undoLastAction();
}

// 1.3 0x154588 (1.3 has no GameObject::selectObject; the object is tinted green)
void EditorUI::selectObject(GameObject* obj)
{
	this->deselectAll();
	m_selectedObject = obj;
	obj->setColor(ccGREEN);
}

// 1.3 0x15564c
void EditorUI::selectObjectsInRect(CCRect rect)
{
	CCArray* objects = m_editorLayer->objectsInRect(rect);

	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if (!m_selectedObjects->containsObject(obj)) {
			m_selectedObjects->addObject(obj);
			obj->setColor(ccGREEN);
		}
	}

	if (objects->count() == 1 && m_selectedObjects->count() == 1)
		this->selectObject((GameObject*)objects->objectAtIndex(0));
}

// 1.3 0x1545f4
void EditorUI::onDeleteAll()
{
	this->deselectAll();
	m_editorLayer->removeAllObjects();
}

// 1.3 0x154f44
void EditorUI::moveObject(GameObject* obj, CCPoint offset)
{
	CCPoint pos = obj->getPosition() + offset;
	pos.x = MIN(MAX(pos.x, 1.0f), 30000.0f);
	pos.y = MIN(MAX(pos.y, 91.0f), 1290.0f);
	obj->setPosition(pos);
	m_editorLayer->reorderObjectSection(obj);
}

// 1.3 0x15501c
void EditorUI::moveObjectCall(CCNode* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;

	int tag = sender->getTag();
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
	default:
		return;
	}

	if (m_selectedObjects->count() == 0) {
		this->moveObject(m_selectedObject, offset);
		return;
	}

	for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
		this->moveObject((GameObject*)m_selectedObjects->objectAtIndex(i), offset);
}

// 1.3 0x15402c
void EditorUI::constrainGameLayerPosition()
{
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	CCPoint pos = gameLayer->getPosition();
	gameLayer->setPosition(CCPointZero);

	CCPoint minPos = ccp(CCDirector::sharedDirector()->getScreenLeft(), m_editAreaBottom);
	CCPoint levelMin = gameLayer->convertToWorldSpace(ccp(270.0f, 60.0f));
	levelMin = m_editorLayer->convertToNodeSpace(levelMin);

	CCPoint maxPos = ccp(CCDirector::sharedDirector()->getScreenRight(), CCDirector::sharedDirector()->getScreenTop());
	CCPoint levelMax = gameLayer->convertToWorldSpace(ccp(30030.0f, 1320.0f));
	levelMax = m_editorLayer->convertToNodeSpace(levelMax);

	pos.x = MAX(maxPos.x - levelMax.x, MIN(minPos.x - levelMin.x, pos.x));
	pos.y = MAX(maxPos.y - levelMax.y, MIN(minPos.y - levelMin.y, pos.y));
	gameLayer->setPosition(pos);
}

// 1.3 0x153f18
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

// 1.3 0x154b74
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

// 1.3 0x154c2c
float EditorUI::xPosFromValue(float value)
{
	float xMin = this->getXMin();
	int sectionCount = m_editorLayer->getSectionCount();
	float scale = m_editorLayer->getGameLayer()->getScale();
	return (float)sectionCount * 100.0f * scale * value - xMin;
}

// 1.3 0x154bf8
void EditorUI::updateSlider()
{
	m_positionSlider->setValue(this->valueFromXPos(m_editorLayer->getGameLayer()->getPosition().x));
}

// 1.3 0x154c84
void EditorUI::sliderChanged(SliderThumb* thumb)
{
	float value = thumb->getValue();
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	float y = m_editorLayer->getGameLayer()->getPosition().y;
	gameLayer->setPosition(ccp(-this->xPosFromValue(value), y));
	this->constrainGameLayerPosition();
}

// 1.3 0x15529c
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
}

// 1.3 0x1554d0
void EditorUI::zoomOut(CCObject*)
{
	this->zoomGameLayer(false);
}

// 1.3 0x1554dc
void EditorUI::zoomIn(CCObject*)
{
	this->zoomGameLayer(true);
}

// 1.3 0x154398
CCPoint EditorUI::getGridSnappedPos(CCPoint pos)
{
	float x = floorf(pos.x / 30.0f);
	float y = floorf(pos.y / 30.0f);
	return CCPoint((x + 0.5f) * 30.0f, (y + 0.5f) * 30.0f);
}

// 1.3 0x154254
CCPoint EditorUI::getTouchPoint(CCTouch* touch, CCEvent* event)
{
	CCPoint point = touch->getLocationInView(); // 1.3 binary: cocos2d-x 2.0.1 reads the touch point field directly
	point = CCDirector::sharedDirector()->convertToGL(point);
	point = this->convertToWorldSpace(point);
	if (AppDelegate::get()->getIsIOS()) {
		float scale = this->getScale();
		this->setScale(CCDirector::sharedDirector()->getScreenScaleFactor()); // 1.3 binary: cocos2d-x 2.0.1 CCEGLView::getScreenScaleFactor()
		point = this->convertToNodeSpace(point);
		this->setScale(scale);
	}
	return point;
}

// 1.3 0x154324
bool EditorUI::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	m_touchStart = this->getTouchPoint(touch, event);
	if (m_swipeEnabled && m_editMode == kEditModeEdit) {
		this->deselectObject();
		m_swipeSelecting = true;
		m_swipeEnd = m_touchStart;
	}
	return true;
}

// 1.3 0x153dd4 (switch on the object key 9..68; jump table @0x39a9c4)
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
		return ccp(0.0f, -8.0f);
	case 18:
	case 19:
		return ccp(0.0f, 4.0f);
	case 20:
	case 49:
		return ccp(0.0f, -2.0f);
	case 35:
		return ccp(0.0f, -13.0f);
	case 39:
		return ccp(0.0f, -9.0f);
	case 40:
		return ccp(0.0f, 8.0f);
	case 41:
		return ccp(0.0f, 18.0f);
	case 48:
		return ccp(0.0f, 2.0f);
	case 61:
		return ccp(0.0f, -11.0f);
	case 62:
	case 65:
	case 66:
	case 68:
		return ccp(0.0f, 7.0f);
	case 64:
		return ccp(-8.0f, 8.0f);
	case 67:
		return ccp(0.0f, -12.0f);
	default:
		return CCPointZero;
	}
}

// 1.3 0x15588c
CCPoint EditorUI::getRelativeOffset(GameObject* obj)
{
	CCPoint offset = this->offsetForFrame(obj->getFrame().c_str());
	bool flipY = obj->isFlipY();
	float rotation = obj->getRotation();
	float absRotation = fabsf(rotation);
	bool sideways = absRotation == 90.0f || absRotation == 270.0f;

	if (flipY != (absRotation == 180.0f))
		offset.y = -offset.y;

	if (sideways) {
		float mult = (rotation == 270.0f || rotation == -90.0f) ? -1.0f : 1.0f;
		offset = ccp(mult * offset.y, offset.x);
	}
	return offset;
}

// 1.3 0x1559a0
void EditorUI::applyOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	obj->setPosition(obj->getPosition() + offset);
	m_editorLayer->reorderObjectSection(obj);
}

// 1.3 0x155a2c
void EditorUI::removeOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	obj->setPosition(obj->getPosition() - offset);
	m_editorLayer->reorderObjectSection(obj);
}

// 1.3 0x155ab8
void EditorUI::transformObject(GameObject* obj, EditCommand command)
{
	this->removeOffset(obj);

	switch (command) {
	case kEditCommandFlipX:
		obj->setFlipX(!obj->isFlipX());
		break;
	case kEditCommandFlipY:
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

// 1.3 0x155b60
void EditorUI::transformObjectCall(CCNode* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;

	EditCommand command = (EditCommand)sender->getTag();
	if (m_selectedObjects->count() == 0) {
		this->transformObject(m_selectedObject, command);
		return;
	}
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
		this->transformObject((GameObject*)m_selectedObjects->objectAtIndex(i), command);
}

// 1.3 0x15662c
void EditorUI::onCreateObject(char const* frame)
{
	CCPoint pos = this->getGridSnappedPos(m_clickPos);
	pos.x = pos.x < 315.0f ? 315.0f : MIN(pos.x, 29985.0f);
	pos.y = pos.y < 105.0f ? 105.0f : MIN(pos.y, 1275.0f);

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
	this->updateSlider(); // inlined in 1.3
}

// 1.3 0x156b00 (" " = no object selected, see setupCreateMenu)
void EditorUI::onCreate()
{
	if (m_selectedObjectFrame == " ")
		return;

	if (m_editorLayer->getObjectCount() > 5999)
		this->showMaxError();
	else
		this->onCreateObject(m_selectedObjectFrame.c_str());
}

// 1.3 0x156da0
void EditorUI::clickOnPosition(CCPoint pos)
{
	if (m_editAreaBottom > pos.y)
		return;

	m_clickPos = m_editorLayer->getGameLayer()->convertToNodeSpace(pos);

	switch (m_editMode) {
	case kEditModeDelete:
		this->onDelete();
		break;
	case kEditModeCreate:
		this->onCreate();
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
}

// 1.3 0x156e78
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
}

// 1.3 0x157070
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
