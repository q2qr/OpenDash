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
#include "GJRotationControl.h"
#include "UndoObject.h"
#include "StartPosObject.h"
#include "GameToolbox.h"
#include "GameManager.h"
#include "LevelTools.h"
#include "FMODAudioEngine.h"
#include "GameSoundManager.h"
#include "MusicDownloadManager.h"
#include "SetGroupIDLayer.h"
#include "CustomizeObjectLayer.h"
#include "SetupOpacityPopup.h"
#include "SetupSpawnPopup.h"
#include "SetupPulsePopup.h"
#include "SetupObjectTogglePopup.h"
#include "GJMoveCommandLayer.h"
#include "EditTriggersPopup.h"
#include "EffectGameObject.h"
#include "GJSpriteColor.h"
#include "GJSpecialColorSelect.h"
#include "TeleportPortalObject.h"
USING_NS_CC;

// ctor inlined in EditorUI::create @0x2d3f60 (0x164/0x198/0x1a4/0x25c-0x27c are CCPoint-constructed; 0x134, 0x15c, 0x1a0, 0x1c8,
// 0x1d8-0x1e4, 0x1f4, 0x1fc, 0x200, 0x208-0x23c, 0x248 and 0x250 are not initialized there)
EditorUI::EditorUI()
	: m_customTabBar(NULL), m_errorAlertShown(false), m_gridSize(30.0f), m_player1TouchID(-1), m_player2TouchID(-1),
	m_musicGuideActive(false), m_storedUndoObject(NULL), m_spaceHeld(false), m_clickedOnTouch(false), m_rotateSnapActive(false),
	m_rotationTouchID(-1), m_scaleTouchID(-1), m_touchID(-1), m_rotationControl(NULL), m_selectionChanged(false),
	m_scaleControl(NULL), m_editButtonDict(NULL), m_buttonBar(NULL), m_editButtonBar(NULL), m_positionSlider(NULL), m_toolbarTop(0),
	m_editAreaBottom(0), m_toolbarHeight(0), m_swipeEnabled(false), m_swipeSelecting(false), m_freeMoveEnabled(false),
	m_dragging(false), m_justSelected(false), m_updateTimeMarkers(false),
	m_selectedObjects(NULL), m_deleteMenu(NULL), m_customItemButtons(NULL), m_deleteModeBtn(NULL), m_buildModeBtn(NULL),
	m_editModeBtn(NULL), m_swipeBtn(NULL), m_deselectBtn(NULL), m_snapBtn(NULL), m_rotateBtn(NULL), m_undoBtn(NULL), m_redoBtn(NULL),
	m_editObjectBtn(NULL), m_duplicateBtn(NULL), m_guideToggle(NULL), unk_0x240(0), unk_0x244(0),
	m_createButtonArray(NULL), m_editMode(kEditModeNone), m_editorLayer(NULL),
	m_selectedObject(NULL), m_dragObject(NULL), m_isScrolling(false), m_isDragging(false), m_percentLabel(NULL),
	m_selectedTab(0), m_selectIndex(1)
{
}

// 0x2b7230
EditorUI::~EditorUI()
{
	MusicDownloadManager::sharedState()->removeMusicDownloadDelegate(this);
	CC_SAFE_RELEASE(m_selectedObjects);
	CC_SAFE_RELEASE(m_createButtonArray);
	CC_SAFE_RELEASE(m_customObjectButtons);
	CC_SAFE_RELEASE(m_createButtonBars);
	CC_SAFE_RELEASE(m_tabsArray);
	CC_SAFE_RELEASE(m_editButtonDict);
	CC_SAFE_RELEASE(m_rotationControl);
	CC_SAFE_RELEASE(m_scaleControl);
	CC_SAFE_RELEASE(m_snapPositions);
	CC_SAFE_RELEASE(m_uiItems);
	CC_SAFE_RELEASE(m_customItemButtons);
}

// 0x2d3f60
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

// 0x2d1d80
bool EditorUI::init(LevelEditorLayer* editorLayer)
{
	if (!CCLayer::init())
		return false;

	m_editorLayer = editorLayer;
	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);
	this->setKeyboardEnabled(true);
	this->setMouseEnabled(true);

	CCDirector* director = CCDirector::sharedDirector();
	CCSize winSize = director->getWinSize();

	m_uiItems = CCArray::create();
	m_uiItems->retain();

	m_positionSlider = Slider::create(this, menu_selector(EditorUI::sliderChanged), "sliderBar.png", "slidergroove_02.png", "GJ_moveBtn.png", "GJ_moveSBtn.png", 0.9f);
	m_positionSlider->setBarVisibility(false);
	this->addChild(m_positionSlider, 2);
	m_positionSlider->setPosition(ccp(winSize.width * 0.5f + 30.0f, director->getScreenTop() - 20.0f));
	m_uiItems->addObject(m_positionSlider);

	m_rotationControl = GJRotationControl::create();
	m_rotationControl->retain();
	m_editorLayer->getGameLayer()->addChild(m_rotationControl, 10);
	m_rotationControl->setDelegate(this);
	this->deactivateRotationControl();

	m_scaleControl = GJScaleControl::create();
	m_scaleControl->retain();
	m_editorLayer->getGameLayer()->addChild(m_scaleControl, 10);
	m_scaleControl->setDelegate(this);
	this->deactivateScaleControl();

	CCSprite* barBG = CCSprite::create("edit_barBG_001.png");
	barBG->setScaleX((winSize.width + 2.0f) / barBG->getTextureRect().size.width);
	barBG->setAnchorPoint(ccp(0.0f, 0.0f));
	barBG->setPosition(ccp(director->getScreenLeft() - 1.0f, director->getScreenBottom() - 1.0f));
	barBG->setOpacity(200);
	m_toolbarHeight = barBG->getTextureRect().size.height;
	m_editAreaBottom = barBG->getPosition().y + barBG->getTextureRect().size.height + 20.0f;
	this->addChild(barBG, 1);
	m_uiItems->addObject(barBG);

	m_selectedObjects = CCArray::create();
	m_selectedObjects->retain();
	m_snapPositions = CCArray::create();
	m_snapPositions->retain();

	float screenBottom = director->getScreenBottom();
	m_editMode = kEditModeNone;
	m_toolbarTop = screenBottom + 20.0f;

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
	m_uiItems->addObject(leftLine);

	m_swipeBtn = getSpriteButton("edit_swipeBtn_001.png", menu_selector(EditorUI::toggleSwipe), modeMenu, 1.0f);
	m_freeMoveBtn = getSpriteButton("edit_freeMoveBtn_001.png", menu_selector(EditorUI::toggleFreeMove), modeMenu, 1.0f, 1, ccp(0.0f, -1.0f));
	m_snapBtn = getSpriteButton("edit_snapBtn_001.png", menu_selector(EditorUI::toggleSnap), modeMenu, 1.0f);
	m_rotateBtn = getSpriteButton("edit_enableRotateBtn_001.png", menu_selector(EditorUI::toggleEnableRotate), modeMenu, 1.0f);

	m_rotateBtn->setPosition(modeMenu->convertToNodeSpace(ccp(director->getScreenRight() - 25.0f, director->getScreenBottom() + m_toolbarHeight - 26.0f)));
	m_snapBtn->setPosition(m_rotateBtn->getPosition() + ccp(0.0f, -43.0f));
	m_swipeBtn->setPosition(m_rotateBtn->getPosition() + ccp(-44.0f, 0.0f));
	m_freeMoveBtn->setPosition(m_snapBtn->getPosition() + ccp(-44.0f, 0.0f));

	CCSprite* rightLine = CCSprite::createWithSpriteFrameName(vLineFrame);
	this->addChild(rightLine, 2);
	rightLine->setPosition(ccp(director->getScreenRight() - 96.0f, director->getScreenBottom() + barBG->getTextureRect().size.height * 0.5f));
	m_uiItems->addObject(rightLine);

	m_undoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_undoBtn_001.png"), NULL, this, menu_selector(EditorUI::undoLastAction));
	modeMenu->addChild(m_undoBtn);
	m_undoBtn->setPosition(modeMenu->convertToNodeSpace(ccp(director->getScreenLeft() + 25.0f, director->getScreenTop() - 20.0f)));

	m_redoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_redoBtn_001.png"), NULL, this, menu_selector(EditorUI::redoLastAction));
	modeMenu->addChild(m_redoBtn);
	m_redoBtn->setPosition(m_undoBtn->getPosition() + ccp(50.0f, 0.0f));

	CCSprite* trashSprite = CCSprite::createWithSpriteFrameName("GJ_trashBtn_001.png");
	trashSprite->setScale(0.9f);
	m_trashBtn = CCMenuItemSpriteExtra::create(trashSprite, NULL, this, menu_selector(EditorUI::onDeleteSelected));
	modeMenu->addChild(m_trashBtn);
	m_trashBtn->setPosition(m_redoBtn->getPosition() + ccp(55.0f, 0.0f));

	m_playbackBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_playMusicBtn_001.png"), NULL, this, menu_selector(EditorUI::onPlayback));
	modeMenu->addChild(m_playbackBtn);
	m_playbackBtn->setPosition(m_undoBtn->getPosition() + ccp(0.0f, -45.0f));

	m_playtestBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_playEditorBtn_001.png"), NULL, this, menu_selector(EditorUI::onPlaytest));
	modeMenu->addChild(m_playtestBtn);
	m_playtestBtn->setPosition(m_playbackBtn->getPosition() + ccp(0.0f, -45.0f));

	m_playtestStopBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_stopEditorBtn_001.png"), NULL, this, menu_selector(EditorUI::onStopPlaytest));
	modeMenu->addChild(m_playtestStopBtn);
	m_playtestStopBtn->setPosition(m_playtestBtn->getPosition() + ccp(50.0f, 0.0f));
	m_playtestStopBtn->setVisible(false);

	CCSprite* zoomInSprite = CCSprite::createWithSpriteFrameName("GJ_zoomInBtn_001.png");
	zoomInSprite->setScale(0.8f);
	CCMenuItemSpriteExtra* zoomInBtn = CCMenuItemSpriteExtra::create(zoomInSprite, NULL, this, menu_selector(EditorUI::zoomIn));
	modeMenu->addChild(zoomInBtn);
	zoomInBtn->setPosition(m_playtestBtn->getPosition() + ccp(0.0f, -45.0f));

	CCSprite* zoomOutSprite = CCSprite::createWithSpriteFrameName("GJ_zoomOutBtn_001.png");
	zoomOutSprite->setScale(0.8f);
	CCMenuItemSpriteExtra* zoomOutBtn = CCMenuItemSpriteExtra::create(zoomOutSprite, NULL, this, menu_selector(EditorUI::zoomOut));
	modeMenu->addChild(zoomOutBtn);
	zoomOutBtn->setPosition(zoomInBtn->getPosition() + ccp(0.0f, -35.0f));

	this->setupDeleteMenu();
	this->setupCreateMenu();
	this->setupEditMenu();
	this->resetUI();

	CCMenuItemSpriteExtra* pauseBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_pauseBtn_001.png"), NULL, this, menu_selector(EditorUI::onPause));
	pauseBtn->setVolume(0.0f); // vtable slot 0x248 with arg 0
	CCMenu* topMenu = CCMenu::create(pauseBtn, NULL);
	this->addChild(topMenu, 10);
	topMenu->setPosition(director->getScreenRight() - 20.0f, director->getScreenTop() - 20.0f);

	this->toggleMode(m_buildModeBtn);

	m_editorLayer->getGameLayer()->setPosition(ccp(director->getScreenLeft() + 0.0f, m_editAreaBottom + 30.0f));
	this->constrainGameLayerPosition(-1.0f, -0.5f);
	this->updateSlider();

	CCMenuItemSpriteExtra* settingsBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_optionsBtn02_001.png"), NULL, this, menu_selector(EditorUI::onSettings));
	topMenu->addChild(settingsBtn);
	settingsBtn->setPosition(topMenu->convertToNodeSpace(ccp(director->getScreenRight() - 70.0f, director->getScreenTop() - 20.0f)));

	CCSprite* duplicateSprite = CCSprite::createWithSpriteFrameName("GJ_duplicateObjectBtn_001.png");
	duplicateSprite->setScale(0.85f);
	m_duplicateBtn = CCMenuItemSpriteExtra::create(duplicateSprite, NULL, this, menu_selector(EditorUI::onDuplicate));
	topMenu->addChild(m_duplicateBtn);
	m_duplicateBtn->setPosition(topMenu->convertToNodeSpace(ccp(director->getScreenRight() - 28.0f, director->getScreenTop() - 64.0f)));
	m_duplicateBtn->setSizeMult(1.2f);

	CCSprite* copySprite = CCSprite::createWithSpriteFrameName("GJ_copyBtn_001.png");
	copySprite->setScale(0.85f);
	m_copyBtn = CCMenuItemSpriteExtra::create(copySprite, NULL, this, menu_selector(EditorUI::onCopy));
	topMenu->addChild(m_copyBtn);
	m_copyBtn->setPosition(m_duplicateBtn->getPosition() + ccp(-44.0f, 0.0f));
	m_copyBtn->setSizeMult(1.2f);

	CCSprite* pasteSprite = CCSprite::createWithSpriteFrameName("GJ_pasteBtn_001.png");
	pasteSprite->setScale(0.85f);
	m_pasteBtn = CCMenuItemSpriteExtra::create(pasteSprite, NULL, this, menu_selector(EditorUI::onPaste));
	topMenu->addChild(m_pasteBtn);
	m_pasteBtn->setPosition(m_copyBtn->getPosition() + ccp(0.0f, -44.0f));
	m_pasteBtn->setSizeMult(1.2f);

	CCSprite* editObjSprite = CCSprite::createWithSpriteFrameName("GJ_editObjBtn_001.png");
	editObjSprite->setScale(0.85f);
	m_editObjectBtn = CCMenuItemSpriteExtra::create(editObjSprite, NULL, this, menu_selector(EditorUI::editObject));
	topMenu->addChild(m_editObjectBtn);
	m_editObjectBtn->setPosition(m_duplicateBtn->getPosition() + ccp(0.0f, -44.0f));
	m_editObjectBtn->setSizeMult(1.2f);

	CCSprite* deselSprite = CCSprite::createWithSpriteFrameName("GJ_deSelBtn_001.png");
	deselSprite->setScale(0.85f);
	m_deselectBtn = CCMenuItemSpriteExtra::create(deselSprite, NULL, this, menu_selector(EditorUI::onDeselectAll));
	topMenu->addChild(m_deselectBtn);
	m_deselectBtn->setPosition(m_editObjectBtn->getPosition() + ccp(0.0f, -44.0f));
	m_deselectBtn->setSizeMult(1.2f);

	CCSprite* groupSprite = CCSprite::createWithSpriteFrameName("GJ_groupIDBtn_001.png");
	groupSprite->setScale(0.85f);
	m_editGroupBtn = CCMenuItemSpriteExtra::create(groupSprite, NULL, this, menu_selector(EditorUI::editGroup));
	topMenu->addChild(m_editGroupBtn);
	m_editGroupBtn->setPosition(m_deselectBtn->getPosition() + ccp(-44.0f, 0.0f));
	m_editGroupBtn->setSizeMult(1.2f);

	CCSprite* checkOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* checkOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	checkOn->setScale(0.85f);
	checkOff->setScale(0.85f);
	m_guideToggle = CCMenuItemToggler::create(checkOn, checkOff, this, menu_selector(EditorUI::onToggleGuide));
	m_guideToggle->setDontToggle(true);
	topMenu->addChild(m_guideToggle);
	m_guideToggle->setPosition(m_deselectBtn->getPosition() + ccp(-88.0f, -38.0f));
	m_guideToggle->setSizeMult(1.2f);

	this->updateButtons();

	const char* arrowFrame = "GJ_arrow_03_001.png";
	CCSprite* upSprite = CCSprite::createWithSpriteFrameName(arrowFrame);
	upSprite->setFlipX(true);
	upSprite->setScale(0.6f);
	m_groupUpBtn = CCMenuItemSpriteExtra::create(upSprite, NULL, this, menu_selector(EditorUI::onGroupUp));
	topMenu->addChild(m_groupUpBtn);
	m_groupUpBtn->setPosition(m_deselectBtn->getPosition() + ccp(8.0f, -40.0f));
	m_groupUpBtn->setSizeMult(1.2f);

	CCSprite* downSprite = CCSprite::createWithSpriteFrameName(arrowFrame);
	downSprite->setScale(0.6f);
	m_groupDownBtn = CCMenuItemSpriteExtra::create(downSprite, NULL, this, menu_selector(EditorUI::onGroupDown));
	topMenu->addChild(m_groupDownBtn);
	m_groupDownBtn->setPosition(m_deselectBtn->getPosition() + ccp(-52.0f, -40.0f));
	m_groupDownBtn->setSizeMult(1.2f);

	m_groupIDLabel = CCLabelBMFont::create("All", "bigFont.fnt");
	this->addChild(m_groupIDLabel);
	m_groupIDLabel->setScale(0.6f);
	m_uiItems->addObject(m_groupIDLabel);
	m_groupIDLabel->setPosition(topMenu->convertToWorldSpace(m_groupUpBtn->getPosition()) + ccp(-29.0f, 1.0f));
	this->updateGroupIDLabel();

	m_objectInfoLabel = CCLabelBMFont::create(" ", "chatFont.fnt");
	m_objectInfoLabel->setScale(0.6f);
	m_objectInfoLabel->setAnchorPoint(ccp(0.0f, 1.0f));
	this->addChild(m_objectInfoLabel);
	m_objectInfoLabel->setPosition(ccp(52.0f, winSize.height - 50.0f));

	m_rotationTouchID = -1;
	m_scaleTouchID = -1;
	m_touchID = -1;
	// the toggles below flip the stored value back, so these keep the saved state
	m_swipeEnabled = !GameManager::sharedState()->getGameVariable("0003");
	m_freeMoveEnabled = !GameManager::sharedState()->getGameVariable("0004");
	GameManager::sharedState()->toggleGameVariable("0008");
	GameManager::sharedState()->toggleGameVariable("0007");
	this->toggleSwipe(NULL);
	this->toggleFreeMove(NULL);
	this->toggleSnap(NULL);
	this->toggleEnableRotate(NULL);

	MusicDownloadManager::sharedState()->addMusicDownloadDelegate(this);
	this->toggleObjectInfoLabel();

	m_uiItems->addObjectsFromArray(modeMenu->getChildren());
	m_uiItems->addObjectsFromArray(topMenu->getChildren());
	m_uiItems->removeObject(pauseBtn);
	m_uiItems->removeObject(m_playtestBtn);
	m_uiItems->removeObject(m_playtestStopBtn);
	m_uiItems->removeObject(m_guideToggle);
	return true;
}

// 0x2d4eb0 (Windows virtual key codes; 0x3e9-0x3f0 are controller buttons)
void EditorUI::keyDown(enumKeyCodes key)
{
	if (m_editorLayer->getPlayerState() == 1 && (key == 0x3e9 || key == 0x20 || key == KEY_Controller_B)) {
		m_editorLayer->pushButton(1, true);
		return;
	}

	CCKeyboardDispatcher* kbd = CCDirector::sharedDirector()->getKeyboardDispatcher();
	// ctrl/alt combos that do nothing fall through to the plain key handling below (only D has one)
	switch ((int)key) {
	case 0x5a: // Z
		if (kbd->getControlKeyPressed() && kbd->getShiftKeyPressed()) {
			this->redoLastAction(NULL);
			return;
		}
		if (kbd->getControlKeyPressed()) {
			this->undoLastAction(NULL);
			return;
		}
		break;
	case 0x44: // D
		if (kbd->getAltKeyPressed()) {
			this->onDeselectAll(NULL);
			return;
		}
		if (kbd->getControlKeyPressed()) {
			this->onDuplicate(NULL);
			return;
		}
		break;
	case 0x43: // C
		if (kbd->getControlKeyPressed()) {
			this->onCopy(NULL);
			return;
		}
		break;
	case 0x56: // V
		if (kbd->getControlKeyPressed()) {
			this->onPaste(NULL);
			return;
		}
		break;
	}

	switch ((int)key) {
	case 0x31: // 1
		this->toggleMode(m_buildModeBtn);
		break;
	case 0x32: // 2
		this->toggleMode(m_editModeBtn);
		break;
	case 0x33: // 3
		this->toggleMode(m_deleteModeBtn);
		break;
	case 0xb8:
		if (kbd->getShiftKeyPressed())
			this->zoomIn(NULL);
		else
			this->moveGamelayer(ccp(0.0f, -10.0f));
		break;
	case 0xbd: // -
		if (kbd->getShiftKeyPressed())
			this->zoomOut(NULL);
		else
			this->moveGamelayer(ccp(0.0f, 10.0f));
		break;
	case 0x20: // space
		m_spaceHeld = true;
		break;
	case 0x08: // backspace
	case 0x2e: // delete
		this->onDeleteSelected(NULL);
		break;
	case 0x3ed:
	case 0x1b: // escape
		this->onPause(NULL);
		break;
	case 0x51: // Q
		this->transformObjectCall(kbd->getAltKeyPressed() ? kEditCommandFlipX : kEditCommandRotateCCW);
		break;
	case 0x45: // E
		this->transformObjectCall(kbd->getAltKeyPressed() ? kEditCommandFlipY : kEditCommandRotateCW);
		break;
	case 0x41: // A
		this->moveObjectCall(kbd->getShiftKeyPressed() ? kEditCommandLeft : kEditCommandLeft2);
		break;
	case 0x44: // D
		this->moveObjectCall(kbd->getShiftKeyPressed() ? kEditCommandRight : kEditCommandRight2);
		break;
	case 0x57: // W
		this->moveObjectCall(kbd->getShiftKeyPressed() ? kEditCommandUp : kEditCommandUp2);
		break;
	case 0x53: // S
		this->moveObjectCall(kbd->getShiftKeyPressed() ? kEditCommandDown : kEditCommandDown2);
		break;
	case 0x52: // R
		this->toggleEnableRotate(NULL);
		break;
	case 0x46: // F
		this->toggleFreeMove(NULL);
		break;
	case 0x54: // T
		this->toggleSwipe(NULL);
		break;
	case 0x47: // G
		this->toggleSnap(NULL);
		break;
	case 0x0d: // enter
		if (kbd->getControlKeyPressed()) {
			this->onPlayback(NULL);
			break;
		}
		// fall through
	case 0x3eb:
		if (m_playtestStopBtn->isVisible())
			this->onStopPlaytest(NULL);
		else
			this->onPlaytest(NULL);
		break;
	case 0x70: // F1
		this->selectBuildTab(m_selectedTab - 1 < 0 ? 11 : m_selectedTab - 1);
		break;
	case 0x71: // F2
		this->selectBuildTab(m_selectedTab + 1 >= 12 ? 0 : m_selectedTab + 1);
		break;
	case KEY_Right:
		this->onGroupUp(NULL);
		break;
	case KEY_Left:
		this->onGroupDown(NULL);
		break;
	}
}

// 0x23a1a0
void EditorUI::keyUp(enumKeyCodes key)
{
	if (m_editorLayer->getPlayerState() == 1 && (key == 0x3e9 || key == 0x20 || key == KEY_Controller_B)) {
		m_editorLayer->releaseButton(1, true);
		return;
	}
	if (key == 0x20)
		m_spaceHeld = false;
}

// 0x2be270
void EditorUI::scrollWheel(float y, float x)
{
	this->moveGamelayer(ccp(x, y));
	this->updateSlider();
}

// 0x23a120
void EditorUI::setStoredUndoObject(UndoObject* obj)
{
	if (m_storedUndoObject != obj) {
		CC_SAFE_RETAIN(obj);
		CC_SAFE_RELEASE(m_storedUndoObject);
		m_storedUndoObject = obj;
	}
}

// 0x2402c0
void EditorUI::playerTouchBegan(CCTouch* touch, CCEvent* event)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint pos = touch->getLocation();
	pos = this->convertToNodeSpace(pos);
	if ((m_editorLayer->getDualMode() || GameManager::sharedState()->getGameVariable("0011")) && !(winSize.width * 0.5f >= pos.x)) {
		if (m_player2TouchID == -1) {
			m_player2TouchID = touch->getID();
			m_editorLayer->pushButton(1, false);
		}
		return;
	}
	if (m_player1TouchID == -1) {
		m_player1TouchID = touch->getID();
		m_editorLayer->pushButton(1, true);
	}
}

// 0x240420
void EditorUI::playerTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (touch->getID() == m_player1TouchID) {
		m_player1TouchID = -1;
		m_editorLayer->releaseButton(1, true);
	}
	else if (touch->getID() == m_player2TouchID) {
		m_player2TouchID = -1;
		m_editorLayer->releaseButton(1, false);
	}
}

// 0x2cf660
void EditorUI::onPlaytest(CCObject* sender)
{
	if (m_editorLayer->getPlayerState() != 1)
		this->toggleMode(m_editModeBtn);
	this->deselectAll();

	if (m_editorLayer->getPlayerState() == 1)
		m_editorLayer->onPausePlaytest();
	else if (m_editorLayer->getPlayerState() == 2)
		m_editorLayer->onResumePlaytest();
	else if (m_editorLayer->getPlayerState() == 0)
		m_editorLayer->onPlaytest();

	this->showUI(m_editorLayer->getPlayerState() != 1);
	CCSprite* sprite = (CCSprite*)m_playtestBtn->getNormalImage();
	if (m_editorLayer->getPlayerState() == 1)
		sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_pauseEditorBtn_001.png"));
	else
		sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_playEditorBtn_001.png"));
	m_playtestStopBtn->setVisible(true);
	this->updatePlaybackBtn();
}

// 0x2bab00
void EditorUI::onStopPlaytest(CCObject* sender)
{
	this->showUI(true);
	m_editorLayer->onStopPlaytest();
	this->playtestStopped();
}

// 0x2baa00
void EditorUI::playtestStopped()
{
	this->showUI(true);
	m_player1TouchID = -1;
	m_player2TouchID = -1;
	CCSprite* sprite = (CCSprite*)m_playtestBtn->getNormalImage();
	// keeps the button's on-screen width across the frame swap
	float width = sprite->getScale() * sprite->getTextureRect().size.width;
	sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_playEditorBtn_001.png"));
	sprite->setScale(width / sprite->getTextureRect().size.width);
	m_playtestStopBtn->setVisible(false);
	this->updatePlaybackBtn();
}

// 0x2ba7a0
void EditorUI::onPlayback(CCObject* sender)
{
	if (m_editorLayer->getPlayerState() != 0)
		return;
	if (!FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
		GameSoundManager::sharedManager()->playBackgroundMusic(m_editorLayer->getLevel()->getAudioFileName(), false, false);
		CCPoint pos = m_editorLayer->getGameLayer()->convertToNodeSpace(CCPointZero);
		float x = !(pos.x + 30.0f < 50.0f) ? pos.x : 0.0f;
		float offset = m_editorLayer->getLevelSettings()->getSongOffset();
		m_editorLayer->getGridLayer()->timeForXPos(x); // TODO: the binary calls it twice and drops the first result
		float time = m_editorLayer->getGridLayer()->timeForXPos(x) + offset;
		FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(time);
	}
	else {
		GameSoundManager::sharedManager()->stopBackgroundMusic();
	}
	this->updatePlaybackBtn();
}

// 0x23c740
void EditorUI::updatePlaybackBtn()
{
	bool canPlay = m_editorLayer->getPlayerState() == 0;
	CCSprite* sprite = (CCSprite*)m_playbackBtn->getNormalImage();
	if (FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying() && canPlay) {
		sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_stopMusicBtn_001.png"));
		m_playbackBtn->setShouldAnimate(true);
		((CCSprite*)m_playbackBtn->getNormalImage())->setColor(ccWHITE);
		m_playbackBtn->setOpacity(255);
	}
	else {
		sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_playMusicBtn_001.png"));
		m_playbackBtn->setShouldAnimate(canPlay);
		if (canPlay) {
			((CCSprite*)m_playbackBtn->getNormalImage())->setColor(ccWHITE);
			m_playbackBtn->setOpacity(255);
		}
		else {
			((CCSprite*)m_playbackBtn->getNormalImage())->setColor(ccc3(166, 166, 166));
			m_playbackBtn->setOpacity(175);
		}
	}
	m_musicGuideActive = FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying() && m_editorLayer->getPlayerState() == 0;
}

// 0x23d3e0
void EditorUI::tryUpdateTimeMarkers()
{
	DrawGridLayer* grid = m_editorLayer->getGridLayer();
	if (m_updateTimeMarkers || grid->getTimeNeedsUpdate()) {
		m_updateTimeMarkers = false;
		grid->updateTimeMarkers();
	}
}

// 0x23d9f0
void EditorUI::deselectObject()
{
	if (m_selectedObject)
		m_selectedObject->deselectObject();
	m_selectedObject = NULL;
	this->toggleEditObjectButton();
	m_selectionChanged = true;
}

// 0x2bc4b0
void EditorUI::deselectObject(GameObject* obj)
{
	if (m_selectedObject && m_selectedObject->getM_ID() == obj->getM_ID()) {
		this->deselectObject();
		m_selectionChanged = true;
	}
	else {
		obj->deselectObject();
		if (m_selectedObjects->containsObject(obj)) {
			m_selectionChanged = true;
			m_selectedObjects->removeObject(obj, true);
		}
	}
	if (m_selectionChanged)
		this->updateObjectInfoLabel();
}

// 0x2cf5c0
void EditorUI::deselectAll()
{
	this->deselectObject();
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
		((GameObject*)m_selectedObjects->objectAtIndex(i))->deselectObject();
	m_selectedObjects->removeAllObjects();
	this->updateButtons();
	this->deactivateRotationControl();
	this->deactivateScaleControl();
	this->updateObjectInfoLabel();
}

// 0x24c5f0
void EditorUI::onDeselectAll(CCObject* sender)
{
	if (m_selectedObject || m_selectedObjects->count() != 0)
		this->createUndoSelectObject(false);
	this->deselectAll();
}

// 0x2cfa00
void EditorUI::selectObject(GameObject* obj)
{
	m_justSelected = true;
	this->deselectAll();
	m_selectedObject = obj;
	obj->selectObject(ccGREEN);
	m_selectedObject->setEditorSelectIdx(m_selectIndex);
	m_selectionChanged = true;
	this->updateObjectInfoLabel();
}

// 0x2d5590
void EditorUI::selectObjects(CCArray* objects)
{
	if (!objects || objects->count() == 0)
		return;

	if (m_selectedObject && !objects->containsObject(m_selectedObject)) {
		objects->addObject(m_selectedObject);
		m_selectionChanged = true;
	}
	m_selectedObject = NULL;

	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if (!m_selectedObjects->containsObject(obj)) {
			m_selectedObjects->addObject(obj);
			obj->selectObject(ccGREEN);
			m_selectionChanged = true;
		}
	}

	if (objects->count() == 1 && m_selectedObjects->count() == 1)
		this->selectObject((GameObject*)objects->objectAtIndex(0));
	this->updateObjectInfoLabel();
	this->updateScaleControl();
}

// 0x2d5710
void EditorUI::selectObjectsInRect(CCRect rect)
{
	CCArray* objects = m_editorLayer->objectsInRect(rect, false);
	if (objects->count() == 0)
		return;

	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if ((m_selectedObject && m_selectedObject->getM_ID() != obj->getM_ID()) || !m_selectedObjects->containsObject(obj)) {
			this->createUndoSelectObject(false);
			break;
		}
	}
	this->selectObjects(objects);
}

// 0x2ba2f0 (teleport exits (749) are left out)
CCArray* EditorUI::getSelectedObjects()
{
	if (m_selectedObject && m_selectedObject->getObjectKey() != 749)
		return CCArray::createWithObject(m_selectedObject);
	CCArray* objects = CCArray::create();
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
		if (obj->getObjectKey() != 749)
			objects->addObject(obj);
	}
	return objects;
}

// 0x24f160
void EditorUI::changeSelectedObjects(CCArray* objects)
{
	this->deselectAll();
	if (objects->count() != 0)
		this->selectObjects(objects);
	m_selectionChanged = true;
}

// 0x2ba3b0
void EditorUI::createUndoSelectObject(bool redo)
{
	if (this->getSelectedObjects()->count() == 0)
		return;
	UndoObject* undo = UndoObject::createWithArray(this->getSelectedObjects(), kUndoCommandSelect);
	undo->setIsLinked(redo);
	m_editorLayer->addToUndoList(undo, false);
}

// 0x2404c0
GameObject* EditorUI::getCycledObject(CCArray* objects, bool unk)
{
	// TODO: name of the bool unknown; when set, selected objects are cycled through too
	GameObject* result = NULL;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if (obj->getIsSelected() && !unk)
			continue;
		if (!result || obj->getEditorSelectIdx() < result->getEditorSelectIdx())
			result = obj;
	}
	if (result)
		result->setEditorSelectIdx(m_selectIndex);
	return result;
}

// 0x2d0ad0
void EditorUI::deleteObject(GameObject* obj, bool noUndo)
{
	if (!obj)
		return;
	obj->setWasSelected(obj->getIsSelected());
	this->deselectObject(obj);
	m_editorLayer->removeObject(obj, noUndo);
	this->deactivateRotationControl();
	this->deactivateScaleControl();
}

// 0x241ae0
bool EditorUI::shouldSnap(GameObject* obj)
{
	int rotation = (int)obj->getRotation();
	return rotation % 90 == 0;
}

// 0x2bea50
void EditorUI::activateRotationControl(CCObject* sender)
{
	if (m_selectedObjects->count() == 0 && !m_selectedObject)
		return;
	if (m_rotationControl->isVisible() && !m_selectionChanged)
		return;

	m_selectionChanged = false;
	if (m_selectedObjects->count() == 0) {
		m_rotationControl->setPosition(m_selectedObject->getPosition());
	}
	else {
		m_pivotPoint = this->getGroupCenter(m_selectedObjects, false);
		m_rotationControl->setPosition(m_pivotPoint);
	}
	m_rotationControl->setScale(1.0f / m_editorLayer->getGameLayer()->getScale());
	m_rotationControl->setVisible(true);
}

// 0x2cea50
void EditorUI::deactivateRotationControl()
{
	m_rotationTouchID = -1;
	if (m_rotationControl->isVisible()) {
		m_rotationControl->setVisible(false);
		m_rotationControl->finishTouch();
	}
}

// 0x2d48d0
void EditorUI::activateScaleControl(CCObject* sender)
{
	if (m_selectedObjects->count() == 0 && !m_selectedObject)
		return;
	if (m_scaleControl->isVisible()) {
		this->deactivateScaleControl();
		return;
	}
	if (m_scaleControl->isVisible() && !m_selectionChanged)
		return;

	if (m_editButtonDict) {
		CCMenuItemSpriteExtra* btn = (CCMenuItemSpriteExtra*)m_editButtonDict->objectForKey(CCString::createWithFormat("%i", 25)->getCString());
		if (btn)
			((ButtonSprite*)btn->getNormalImage())->setColor(ccc3(166, 166, 166));
	}
	m_selectionChanged = false;
	if (m_selectedObjects->count() == 0)
		m_pivotPoint = m_selectedObject->getPosition();
	else
		m_pivotPoint = this->getGroupCenter(m_selectedObjects, false);
	m_scaleControl->setPosition(m_pivotPoint + ccp(0.0f, 40.0f));
	m_scaleControl->setScale(1.0f / m_editorLayer->getGameLayer()->getScale());
	m_scaleControl->setVisible(true);
	this->updateScaleControl();
}

// 0x2cf470
void EditorUI::deactivateScaleControl()
{
	if (m_scaleControl->isVisible()) {
		m_scaleControl->setVisible(false);
		m_scaleControl->finishTouch();
	}
	if (m_editButtonDict) {
		CCMenuItemSpriteExtra* btn = (CCMenuItemSpriteExtra*)m_editButtonDict->objectForKey(CCString::createWithFormat("%i", 25)->getCString());
		if (btn)
			((ButtonSprite*)btn->getNormalImage())->setColor(ccc3(255, 255, 255));
	}
}

// 0x2d4870
void EditorUI::updateScaleControl()
{
	if (m_scaleControl->isVisible())
		m_scaleControl->loadValues(m_selectedObject, m_selectedObjects);
}

// 0x239d60
void EditorUI::angleChangeBegin()
{
	UndoObject* undo;
	if (m_selectedObjects->count() == 0)
		undo = UndoObject::create(m_selectedObject, kUndoCommandTransform);
	else
		undo = UndoObject::createWithTransformObjects(m_selectedObjects, kUndoCommandTransform);
	m_editorLayer->addToUndoList(undo, false);
}

// 0x23d470
void EditorUI::angleChangeEnded()
{
	this->tryUpdateTimeMarkers();
}


// 0x2b6700
void EditorUI::scaleChangeBegin()
{
	UndoObject* undo;
	if (m_selectedObjects->count() == 0)
		undo = UndoObject::create(m_selectedObject, kUndoCommandTransform);
	else
		undo = UndoObject::createWithTransformObjects(m_selectedObjects, kUndoCommandTransform);
	m_editorLayer->addToUndoList(undo, false);
}

// 0x2bb590
void EditorUI::scaleChangeEnded()
{
	this->tryUpdateTimeMarkers();
}

// 0x2bee50
void EditorUI::scaleChanged(float scale)
{
	if (m_selectedObject)
		m_selectedObject->updateCustomScale(scale);
	else if (m_selectedObjects->count() != 0)
		this->scaleObjects(m_selectedObjects, scale, m_pivotPoint);
}

// 0x23ffb0
void EditorUI::angleChanged(float angle)
{
	if (m_selectedObject) {
		m_selectedObject->setRotation(m_selectedObject->getRotation() + angle);
	}
	else if (m_selectedObjects->count() != 0) {
		this->rotateObjects(m_selectedObjects, angle, m_pivotPoint);
	}
}

// 0x2ceac0
void EditorUI::toggleSpecialEditButtons()
{
	bool canRotate = false;
	if (m_selectedObjects->count() == 0) {
		if (m_selectedObject && m_selectedObject->canRotateFree())
			canRotate = true;
	}
	else {
		canRotate = true;
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			if (!((GameObject*)m_selectedObjects->objectAtIndex(i))->canRotateFree()) {
				canRotate = false;
				break;
			}
		}
	}

	int keys[] = { 23, 24, 21, 22 };
	for (int i = 0; i < 4; i++) {
		CCMenuItemSpriteExtra* btn = (CCMenuItemSpriteExtra*)m_editButtonDict->objectForKey(CCString::createWithFormat("%i", keys[i])->getCString());
		if (btn) {
			((ButtonSprite*)btn->getNormalImage())->setColor(canRotate ? ccc3(255, 255, 255) : ccc3(166, 166, 166));
			btn->setEnabled(canRotate);
		}
	}

	if (canRotate) {
		if (GameManager::sharedState()->getGameVariable("0007"))
			this->activateRotationControl(NULL);
	}
	else {
		this->deactivateRotationControl();
	}
	this->updateGridNodeSize();
}

// 0x239f50
void EditorUI::toggleSnap(CCObject* sender)
{
	bool enabled = !GameManager::sharedState()->getGameVariable("0008");
	GameManager::sharedState()->setGameVariable("0008", enabled);
	ButtonSprite* sprite = (ButtonSprite*)m_snapBtn->getNormalImage();
	if (enabled)
		sprite->updateBGImage("GJ_button_02.png");
	else
		sprite->updateBGImage("GJ_button_01.png");
}

// 0x24a320
void EditorUI::toggleEnableRotate(CCObject* sender)
{
	bool enabled = !GameManager::sharedState()->getGameVariable("0007");
	GameManager::sharedState()->setGameVariable("0007", enabled);
	ButtonSprite* sprite = (ButtonSprite*)m_rotateBtn->getNormalImage();
	if (enabled) {
		sprite->updateBGImage("GJ_button_02.png");
		this->toggleSpecialEditButtons();
	}
	else {
		sprite->updateBGImage("GJ_button_01.png");
		this->deactivateRotationControl();
	}
}

// 0x23a090
void EditorUI::toggleSwipe(CCObject* sender)
{
	m_swipeEnabled = !m_swipeEnabled;
	ButtonSprite* sprite = (ButtonSprite*)m_swipeBtn->getNormalImage();
	if (m_swipeEnabled)
		sprite->updateBGImage("GJ_button_02.png");
	else
		sprite->updateBGImage("GJ_button_01.png");
	GameManager::sharedState()->setGameVariable("0003", m_swipeEnabled);
}

// 0x23a000
void EditorUI::toggleFreeMove(CCObject* sender)
{
	m_freeMoveEnabled = !m_freeMoveEnabled;
	ButtonSprite* sprite = (ButtonSprite*)m_freeMoveBtn->getNormalImage();
	if (m_freeMoveEnabled)
		sprite->updateBGImage("GJ_button_02.png");
	else
		sprite->updateBGImage("GJ_button_01.png");
	GameManager::sharedState()->setGameVariable("0004", m_freeMoveEnabled);
}

// 0x2cece0
void EditorUI::updateButtons()
{
	this->toggleEditObjectButton();
	this->toggleDuplicateButton();
	this->toggleGuideButton();
	this->updateDeleteMenu();
	this->toggleSpecialEditButtons();

	bool hasSelection = m_selectedObject || m_selectedObjects->count() != 0;
	if (hasSelection) {
		m_deselectBtn->setShouldAnimate(true);
		m_deselectBtn->setColor(ccWHITE);
		m_deselectBtn->setOpacity(255);
	}
	else {
		m_deselectBtn->setShouldAnimate(false);
		m_deselectBtn->setColor(ccc3(166, 166, 166));
		m_deselectBtn->setOpacity(175);
	}

	bool canUndo = m_editorLayer->hasAction(true);
	m_undoBtn->setShouldAnimate(canUndo);
	if (canUndo) {
		m_undoBtn->setColor(ccWHITE);
		m_undoBtn->setOpacity(255);
	}
	else {
		m_undoBtn->setColor(ccc3(166, 166, 166));
		m_undoBtn->setOpacity(175);
	}

	m_deleteSelectedBtn->setEnabled(hasSelection);
	((ButtonSprite*)m_deleteSelectedBtn->getNormalImage())->setColor(hasSelection ? ccc3(255, 255, 255) : ccc3(166, 166, 166));
	m_trashBtn->setShouldAnimate(hasSelection);
	if (hasSelection) {
		m_trashBtn->setColor(ccWHITE);
		m_trashBtn->setOpacity(255);
	}
	else {
		m_trashBtn->setColor(ccc3(166, 166, 166));
		m_trashBtn->setOpacity(175);
	}

	bool canRedo = m_editorLayer->hasAction(false);
	m_redoBtn->setShouldAnimate(canRedo);
	if (canRedo) {
		m_redoBtn->setColor(ccWHITE);
		m_redoBtn->setOpacity(255);
	}
	else {
		m_redoBtn->setColor(ccc3(166, 166, 166));
		m_redoBtn->setOpacity(175);
	}

	m_editGroupBtn->setShouldAnimate(hasSelection);
	if (hasSelection) {
		m_editGroupBtn->setColor(ccWHITE);
		m_editGroupBtn->setOpacity(255);
	}
	else {
		m_editGroupBtn->setColor(ccc3(166, 166, 166));
		m_editGroupBtn->setOpacity(175);
	}
}

// 0x23d930
void EditorUI::toggleEditObjectButton()
{
	bool usable = this->editButtonUsable();
	m_editObjectBtn->setShouldAnimate(usable);
	if (usable) {
		m_editObjectBtn->setColor(ccWHITE);
		m_editObjectBtn->setOpacity(255);
	}
	else {
		m_editObjectBtn->setColor(ccc3(166, 166, 166));
		m_editObjectBtn->setOpacity(175);
	}
}

// 0x2bb9b0
bool EditorUI::editButtonUsable()
{
	if (m_selectedObject) {
		switch (m_selectedObject->getObjectKey()) {
		case 29: case 30: case 31: case 105: case 142: case 221: case 717: case 718: case 743: case 744:
		case 899: case 900: case 901: case 915: case 1006: case 1007: case 1049: case 1268:
			return true;
		}
		// anything whose colour can be customized opens CustomizeObjectLayer
		if (m_selectedObject && m_selectedObject->canChangeCustomColor())
			return true;
	}
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
		if (((GameObject*)m_selectedObjects->objectAtIndex(i))->canChangeCustomColor())
			return true;
	}
	if (m_selectedObjects->count() == 0)
		return false;

	// a multi-selection of one kind of trigger is edited together
	int sameKeys[] = { 901, 1006, 1007, 1268, 1049 };
	for (int k = 0; k < 5; k++) {
		bool all = true;
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			if (((GameObject*)m_selectedObjects->objectAtIndex(i))->getObjectKey() != sameKeys[k]) {
				all = false;
				break;
			}
		}
		if (all)
			return true;
	}

	// color triggers (any mix of them)
	bool allColor = true;
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
		switch (((GameObject*)m_selectedObjects->objectAtIndex(i))->getObjectKey()) {
		case 29: case 30: case 105: case 744: case 899: case 900: case 915:
			break;
		default:
			allColor = false;
			break;
		}
		if (!allColor)
			break;
	}
	if (allColor)
		return true;

	for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
		if (!((GameObject*)m_selectedObjects->objectAtIndex(i))->isSpawnableTrigger())
			return false;
	}
	return true;
}

// 0x23db10
void EditorUI::toggleDuplicateButton()
{
	if (m_selectedObject || m_selectedObjects->count() != 0) {
		m_duplicateBtn->setShouldAnimate(true);
		m_duplicateBtn->setColor(ccWHITE);
		m_duplicateBtn->setOpacity(255);
		m_copyBtn->setShouldAnimate(true);
		m_copyBtn->setColor(ccWHITE);
		m_copyBtn->setOpacity(255);
	}
	else {
		m_duplicateBtn->setShouldAnimate(false);
		m_duplicateBtn->setColor(ccc3(166, 166, 166));
		m_duplicateBtn->setOpacity(175);
		m_copyBtn->setShouldAnimate(false);
		m_copyBtn->setColor(ccc3(166, 166, 166));
		m_copyBtn->setOpacity(175);
	}

	bool canPaste = m_clipboard.length() != 0;
	m_pasteBtn->setShouldAnimate(canPaste);
	if (canPaste) {
		m_pasteBtn->setColor(ccWHITE);
		m_pasteBtn->setOpacity(255);
	}
	else {
		m_pasteBtn->setColor(ccc3(166, 166, 166));
		m_pasteBtn->setOpacity(175);
	}
}

// 0x2bdb60
void EditorUI::moveObject(GameObject* obj, CCPoint offset)
{
	obj->setPosition(this->getLimitedPosition(obj->getPosition() + offset));
	obj->updateStartValues();
	m_editorLayer->reorderObjectSection(obj);

	int key = obj->getObjectKey();
	if (key >= 200 && key <= 203) {
		m_updateTimeMarkers = true;
	} else if (key == 747) {
		// teleport portal: its linked exit portal is re-sectioned too
		if (((TeleportPortalObject*)obj)->getTargetPortal())
			m_editorLayer->reorderObjectSection(((TeleportPortalObject*)obj)->getTargetPortal());
	} else {
		m_editorLayer->objectMoved(obj);
	}
}

// 0x2bd800
CCPoint EditorUI::moveForCommand(EditCommand command)
{
	// the 2nd/3rd steps follow the active grid size (m_gridSize, 30 by default)
	float grid = m_gridSize;
	float bigGrid = m_gridSize * 5.0f;
	CCPoint offset;
	switch (command) {
	case kEditCommandLeft: offset = ccp(-2.0f, 0.0f); break;
	case kEditCommandRight: offset = ccp(2.0f, 0.0f); break;
	case kEditCommandUp: offset = ccp(0.0f, 2.0f); break;
	case kEditCommandDown: offset = ccp(0.0f, -2.0f); break;
	case kEditCommandLeft2: offset = ccp(-grid, 0.0f); break;
	case kEditCommandRight2: offset = ccp(grid, 0.0f); break;
	case kEditCommandUp2: offset = ccp(0.0f, grid); break;
	case kEditCommandDown2: offset = ccp(0.0f, -grid); break;
	case kEditCommandLeft3: offset = ccp(-bigGrid, 0.0f); break;
	case kEditCommandRight3: offset = ccp(bigGrid, 0.0f); break;
	case kEditCommandUp3: offset = ccp(0.0f, bigGrid); break;
	case kEditCommandDown3: offset = ccp(0.0f, -bigGrid); break;
	case kEditCommandSmallLeft: offset = ccp(-0.5f, 0.0f); break;
	case kEditCommandSmallRight: offset = ccp(0.5f, 0.0f); break;
	case kEditCommandSmallUp: offset = ccp(0.0f, 0.5f); break;
	case kEditCommandSmallDown: offset = ccp(0.0f, -0.5f); break;
	default: break;
	}
	return offset;
}

// 0x2bdaa0
float EditorUI::rotationforCommand(EditCommand command)
{
	switch (command) {
	case kEditCommandRotateCW: return 90.0f;
	case kEditCommandRotateCCW: return -90.0f;
	case kEditCommandRotate45R: return 45.0f;
	case kEditCommandRotate45L: return -45.0f;
	default: return 0.0f;
	}
}

// 0x2d4ba0
void EditorUI::moveObjectCall(EditCommand command)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;

	CCPoint offset = this->moveForCommand(command);
	if (m_selectedObjects->count() == 0) {
		m_editorLayer->addToUndoList(UndoObject::create(m_selectedObject, kUndoCommandTransform), false);
		this->moveObject(m_selectedObject, offset);
	}
	else {
		m_editorLayer->addToUndoList(UndoObject::createWithTransformObjects(m_selectedObjects, kUndoCommandTransform), false);
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
			this->moveObject((GameObject*)m_selectedObjects->objectAtIndex(i), offset);
	}

	if (m_rotationControl->isVisible()) {
		m_selectionChanged = true;
		this->activateRotationControl(NULL);
	}
	this->updateScaleControl();
	this->tryUpdateTimeMarkers();
	this->updateButtons();
}

// 0x249de0
void EditorUI::moveObjectCall(CCObject* sender)
{
	this->moveObjectCall((EditCommand)((CCNode*)sender)->getTag());
}

// 0x2c0d00
void EditorUI::transformObject(GameObject* obj, EditCommand command, bool noOffset)
{
	bool skipOffset;
	if (noOffset) {
		skipOffset = true;
	}
	else {
		if (this->isSpecialSnapObject(obj->getObjectKey()) && (command == kEditCommandFlipX || command == kEditCommandFlipY)) {
			skipOffset = true;
		}
		else {
			skipOffset = true;
			if ((int)fabsf(obj->getRotation()) % 90 == 0)
				skipOffset = command == kEditCommandRotateSnap;
		}
		if (!skipOffset)
			this->removeOffset(obj);
	}

	float absRotation = fabsf(obj->getRotation());
	bool sideways = absRotation == 90.0f || absRotation == 270.0f;
	bool freeRotated = (int)absRotation % 90 != 0;

	switch (command) {
	case kEditCommandFlipX:
		if (sideways)
			obj->setFlipY(!obj->isFlipY());
		else
			obj->setFlipX(!obj->isFlipX());
		if (freeRotated)
			obj->setRotation(-obj->getRotation());
		break;
	case kEditCommandFlipY:
		if (sideways)
			obj->setFlipX(!obj->isFlipX());
		else
			obj->setFlipY(!obj->isFlipY());
		if (freeRotated)
			obj->setRotation(-obj->getRotation());
		break;
	case kEditCommandRotateCW:
	case kEditCommandRotateCCW:
	case kEditCommandRotate45R:
	case kEditCommandRotate45L:
		obj->setRotation(obj->getRotation() + this->rotationforCommand(command));
		if (fabsf(obj->getRotation()) == 360.0f)
			obj->setRotation(0.0f);
		break;
	case kEditCommandRotateFree:
		break;
	case kEditCommandRotateSnap: {
		float rotation = m_editorLayer->rotationForSlopeNearObject(obj);
		if (rotation != -1.0f)
			obj->setRotation(rotation);
		break;
	}
	default:
		break;
	}

	if (obj->getRotation() >= 360.0f || -360.0f >= obj->getRotation())
		obj->setRotation((float)((int)obj->getRotation() % 360));
	if (!skipOffset)
		this->applyOffset(obj);
	if (m_rotateSnapActive)
		this->moveObject(obj, CCPointZero);
}

// 0x2c14d0
void EditorUI::transformObjectCall(EditCommand command)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;

	UndoObject* undo;
	if (m_selectedObjects->count() == 0)
		undo = UndoObject::create(m_selectedObject, kUndoCommandTransform);
	else
		undo = UndoObject::createWithTransformObjects(m_selectedObjects, kUndoCommandTransform);
	if (undo)
		m_editorLayer->addToUndoList(undo, false);

	if (m_selectedObjects->count() != 0 && (command == kEditCommandFlipX || command == kEditCommandFlipY)) {
		if (command == kEditCommandFlipX)
			this->flipObjectsX(m_selectedObjects);
		else
			this->flipObjectsY(m_selectedObjects);
	}
	else if (m_selectedObjects->count() != 0 && command >= kEditCommandRotateCW && command <= kEditCommandRotate45L) {
		this->rotateObjects(m_selectedObjects, this->rotationforCommand(command), CCPointZero);
	}
	else if (m_selectedObjects->count() != 0 && command == kEditCommandRotateSnap) {
		// the whole selection snaps to the slope found near the first object that has one
		float rotation = -1.0f;
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			rotation = m_editorLayer->rotationForSlopeNearObject((GameObject*)m_selectedObjects->objectAtIndex(i));
			if (rotation != -1.0f)
				break;
		}
		if (rotation != -1.0f)
			this->rotateObjects(m_selectedObjects, rotation, CCPointZero);
	}
	else if (m_selectedObjects->count() == 0) {
		if (this->isSpecialSnapObject(m_selectedObject->getObjectKey())
			&& ((command >= kEditCommandRotateCW && command <= kEditCommandRotate45L) || command == kEditCommandRotateSnap))
			m_rotateSnapActive = true;
		this->transformObject(m_selectedObject, command, false);
		m_rotateSnapActive = false;
	}
	else {
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
			this->transformObject((GameObject*)m_selectedObjects->objectAtIndex(i), command, false);
	}
	this->tryUpdateTimeMarkers();
}

// 0x2c17e0
void EditorUI::transformObjectCall(CCObject* sender)
{
	this->transformObjectCall((EditCommand)((CCNode*)sender)->getTag());
}

// 0x2be7a0
CCPoint EditorUI::getGroupCenter(CCArray* objects, bool ignoreGroupParent)
{
	if (objects->count() == 1) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(0);
		obj->updateStartPos();
		return obj->getPosition();
	}

	float maxX = 0.0f, minX = 0.0f, maxY = 0.0f, minY = 0.0f;
	GameObject* groupParent = NULL;
	bool skipParent = ignoreGroupParent;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->updateStartPos();
		CCRect rect = obj->getObjectRect(1.0f, 1.0f);
		float rMaxX = rect.getMaxX();
		float rMinX = rect.getMinX();
		float rMaxY = rect.getMaxY();
		float rMinY = rect.getMinY();
		maxX = rMaxX > maxX ? rMaxX : maxX;
		if (minX > rMinX || minX == -9999.0f)
			minX = rMinX;
		maxY = rMaxY > maxY ? rMaxY : maxY;
		if (minY > rMinY || minY == -9999.0f)
			minY = rMinY;
		if (obj->getIsGroupParent()) {
			// a second group parent means there is no single parent to center on
			if (!groupParent)
				groupParent = obj;
			else
				skipParent = true;
		}
	}
	if (groupParent && !skipParent)
		return groupParent->getRealPosition();
	return CCPoint(minX + (maxX - minX) * 0.5f, minY + (maxY - minY) * 0.5f);
}

// 0x2bebd0
void EditorUI::scaleObjects(CCArray* objects, float scale, CCPoint pivot)
{
	for (unsigned int i = 0; i < objects->count(); i++) {
		float newScale = ((GameObject*)objects->objectAtIndex(i))->getEditorCustomScale() * scale;
		if (newScale < 0.5f || newScale > 2.0f)
			return;
	}
	if (pivot.equals(CCPointZero))
		pivot = this->getGroupCenter(objects, false);

	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		CCPoint offset = obj->getPosition() - pivot;
		offset = offset * (obj->getEditorCustomScale() / obj->getCustomScale());
		CCPoint target = pivot + offset * scale;
		obj->updateCustomScale(obj->getEditorCustomScale() * scale);
		this->moveObject(obj, target - obj->getPosition());
	}
}

// 0x2beed0
void EditorUI::rotateObjects(CCArray* objects, float angle, CCPoint pivot)
{
	if (pivot.equals(CCPointZero))
		pivot = this->getGroupCenter(objects, false);

	float negAngle = -angle;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		CCPoint diff = obj->getPosition() - pivot;
		double dist = sqrt((double)diff.x * diff.x + (double)diff.y * diff.y);
		float a = (float)atan2((double)diff.y, (double)diff.x);
		double newAngle = negAngle * 0.0174532925f + a;
		CCPoint target = pivot + CCPoint((float)cos(newAngle), (float)sin(newAngle)) * (float)dist;

		obj->setRotation(obj->getRotation() + angle);
		if (obj->getRotation() >= 360.0f || -360.0f >= obj->getRotation())
			obj->setRotation((float)((int)obj->getRotation() % 360));
		this->moveObject(obj, target - obj->getPosition());
	}
}

// 0x2c1300
void EditorUI::flipObjectsX(CCArray* objects)
{
	float maxX = -9999.0f, minX = -9999.0f;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->updateStartPos();
		CCRect rect = obj->getObjectRect(1.0f, 1.0f);
		float rMaxX = rect.getMaxX();
		float rMinX = rect.getMinX();
		maxX = rMaxX > maxX ? rMaxX : maxX;
		if (minX > rMinX || minX == 0.0f)
			minX = rMinX;
		this->transformObject(obj, kEditCommandFlipX, true);
	}
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		float x = maxX - (obj->getPosition().x - minX);
		this->moveObject(obj, ccp(x, obj->getPosition().y) - obj->getPosition());
	}
}

// 0x2c1130
void EditorUI::flipObjectsY(CCArray* objects)
{
	float maxY = -9999.0f, minY = -9999.0f;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->updateStartPos();
		CCRect rect = obj->getObjectRect(1.0f, 1.0f);
		float rMaxY = rect.getMaxY();
		float rMinY = rect.getMinY();
		maxY = rMaxY > maxY ? rMaxY : maxY;
		if (minY > rMinY || minY == 0.0f)
			minY = rMinY;
		this->transformObject(obj, kEditCommandFlipY, true);
	}
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		float y = maxY - (obj->getPosition().y - minY);
		this->moveObject(obj, ccp(obj->getPosition().x, y) - obj->getPosition());
	}
}

// 0x240bc0
CCPoint EditorUI::getRelativeOffset(GameObject* obj)
{
	return GameToolbox::getRelativeOffset(obj, this->offsetForKey(obj->getObjectKey()));
}

// 0x240c40
void EditorUI::applyOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	obj->setPosition(obj->getPosition() + offset);
	m_editorLayer->reorderObjectSection(obj);
}

// 0x240ce0
void EditorUI::removeOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	obj->setPosition(obj->getPosition() - offset);
	m_editorLayer->reorderObjectSection(obj);
}

// 0x240d80
CCPoint EditorUI::positionWithoutOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	return obj->getPosition() - offset;
}

// 0x2c07a0 (object keys whose offset flips toward the grid cell; a compare tree in 2.011)
bool EditorUI::isSpecialSnapObject(int key)
{
	switch (key) {
	case 234: case 245: case 277: case 291: case 295: case 301: case 307: case 311: case 317: case 323:
	case 327: case 329: case 333: case 339: case 345: case 351: case 355: case 364: case 367: case 372:
	case 484: case 493: case 652: case 655: case 656: case 662: case 663: case 664: case 666: case 674:
	case 682: case 684: case 686: case 688: case 690: case 692: case 694: case 696: case 698: case 700:
	case 702: case 704: case 706: case 708: case 710: case 712: case 714: case 716: case 727: case 729:
	case 731: case 733: case 828: case 829: case 873: case 878: case 889: case 891: case 1015: case 1054:
	case 1079: case 1080: case 1081: case 1092: case 1096: case 1097: case 1098: case 1108: case 1111: case 1188:
	case 1199:
		return true;
	default:
		return false;
	}
}

// 0x240e40
CCPoint EditorUI::applySpecialOffset(CCPoint offset, GameObject* obj, CCPoint snapPos)
{
	if (this->isSpecialSnapObject(obj->getObjectKey())) {
		CCPoint snapped = this->getGridSnappedPos(obj->getPosition());
		if (!snapPos.equals(CCPointZero))
			snapped = snapPos;
		CCPoint pos = obj->getPosition();
		if (fabsf(offset.x) > 0.0f) {
			float ax = fabsf(offset.x);
			offset.x = fabsf(pos.x + ax - snapped.x) >= fabsf(pos.x - ax - snapped.x) ? ax : -ax;
		}
		if (fabsf(offset.y) > 0.0f) {
			float ay = fabsf(offset.y);
			offset.y = fabsf(pos.y + ay - snapped.y) >= fabsf(pos.y - ay - snapped.y) ? ay : -ay;
		}
	}
	return offset;
}

// 0x241b20
void EditorUI::findSnapObject(CCPoint pos, float range)
{
	if (m_selectedObjects->count() == 0) {
		this->findSnapObject((CCArray*)NULL, range);
		return;
	}
	CCArray* hits = CCArray::create();
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
		m_editorLayer->getObjectRect(obj, false); // result unused; the binary calls it twice
		if (m_editorLayer->getObjectRect(obj, false).containsPoint(pos))
			hits->addObject(obj);
	}
	this->findSnapObject(hits, range);
}

// 0x2c1860 (sets m_dragObject to the object closest to its grid position)
void EditorUI::findSnapObject(CCArray* objects, float range)
{
	if (!objects || objects->count() == 0) {
		if (!m_selectedObject)
			return;
		if ((int)m_selectedObject->getRotation() % 90 != 0)
			return;
		CCPoint pos = this->applySpecialOffset(this->positionWithoutOffset(m_selectedObject), m_selectedObject, CCPointZero);
		CCPoint snapped = this->getGridSnappedPos(pos);
		if (!(0.0f >= range) && (!(range >= fabsf(snapped.x - pos.x)) || !(range >= fabsf(snapped.y - pos.y))))
			return;
		m_dragObject = m_selectedObject;
		return;
	}

	float best = 999.0f;
	bool noRange = 0.0f >= range;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->updateStartPos();
		CCPoint pos = this->applySpecialOffset(this->positionWithoutOffset(obj), obj, CCPointZero);
		CCPoint snapped = this->getGridSnappedPos(pos);
		float dx = fabsf(snapped.x - pos.x);
		float dy = fabsf(snapped.y - pos.y);
		if (noRange || (range >= dx && range >= dy)) {
			float dist = dx + dy;
			if (best > dist) {
				m_dragObject = obj;
				if (this->shouldSnap(obj))
					best = dist;
			}
		}
		if (best == 0.0f)
			return;
	}
}

// 0x2bf890 (jump table for keys 9..1328)
CCPoint EditorUI::offsetForKey(int key)
{
	switch (key) {
	case 9:
	case 408:
	case 1046:
	case 1048:
		return ccp(0.0f, -12.5f);
	case 15:
		return ccp(0.0f, 6.0f);
	case 16:
	case 125:
	case 463:
		return ccp(0.0f, -1.0f);
	case 17:
	case 21:
	case 178:
	case 406:
	case 446:
	case 447:
		return ccp(0.0f, -8.0f);
	case 18:
	case 19:
	case 151:
	case 451:
		return ccp(0.0f, 4.0f);
	case 20:
	case 49:
	case 114:
	case 1050:
	case 1051:
	case 1052:
		return ccp(0.0f, -2.0f);
	case 35:
	case 140:
		return ccp(0.0f, -13.0f);
	case 39:
	case 198:
	case 205:
	case 217:
	case 414:
	case 421:
	case 422:
		return ccp(0.0f, -9.0f);
	case 40:
	case 128:
	case 147:
	case 215:
	case 369:
	case 370:
	case 466:
		return ccp(0.0f, 8.0f);
	case 41:
		return ccp(0.0f, 19.5f);
	case 48:
		return ccp(0.0f, 2.0f);
	case 61:
	case 135:
	case 243:
	case 244:
	case 368:
	case 407:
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
	case 103:
	case 145:
	case 153:
	case 179:
	case 199:
	case 218:
	case 939:
		return ccp(0.0f, -6.0f);
	case 106:
		return ccp(0.0f, 17.5f);
	case 107:
	case 1328:
		return ccp(0.0f, 3.0f);
	case 110:
	case 113:
	case 134:
		return ccp(0.0f, 1.0f);
	case 115:
	case 503:
		return ccp(0.0f, -5.0f);
	case 124:
	case 462:
		return ccp(0.0f, 0.5f);
	case 126:
	case 464:
	case 906:
		return ccp(0.0f, -5.5f);
	case 127:
	case 465:
		return ccp(0.0f, -7.0f);
	case 152:
		return ccp(0.0f, 0.0f);
	case 157:
	case 158:
	case 159:
		return ccp(0.0f, -1.5f);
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
	case 448:
	case 449:
	case 452:
		return ccp(0.0f, -4.0f);
	case 228:
		return ccp(-7.5f, -7.5f);
	case 234:
	case 245:
	case 277:
	case 655:
	case 656:
	case 662:
	case 663:
	case 664:
	case 723:
	case 735:
	case 873:
	case 891:
	case 1054:
	case 1079:
	case 1080:
	case 1081:
	case 1096:
	case 1097:
	case 1098:
	case 1111:
		return ccp(7.5f, 0.0f);
	case 291:
	case 295:
	case 301:
	case 307:
	case 311:
	case 317:
	case 323:
	case 327:
	case 329:
	case 333:
	case 339:
	case 345:
	case 351:
	case 355:
	case 364:
	case 367:
	case 372:
	case 484:
	case 493:
	case 652:
	case 666:
	case 674:
	case 682:
	case 684:
	case 686:
	case 688:
	case 690:
	case 692:
	case 694:
	case 696:
	case 698:
	case 700:
	case 702:
	case 704:
	case 706:
	case 708:
	case 710:
	case 712:
	case 714:
	case 716:
	case 727:
	case 729:
	case 731:
	case 733:
	case 763:
	case 828:
	case 829:
	case 878:
	case 887:
	case 889:
	case 896:
	case 961:
	case 1015:
	case 1034:
	case 1038:
	case 1042:
	case 1044:
	case 1092:
	case 1108:
	case 1188:
	case 1199:
	case 1257:
	case 1259:
	case 1306:
	case 1317:
		return ccp(15.0f, 0.0f);
	case 365:
		return ccp(0.0f, -14.0f);
	case 373:
		return ccp(-7.5f, 8.5f);
	case 374:
		return ccp(0.5f, 8.5f);
	case 392:
	case 393:
	case 458:
	case 459:
		return ccp(0.0f, -2.25f);
	case 419:
	case 420:
	case 1292:
	case 1327:
		return ccp(0.0f, -2.5f);
	case 450:
		return ccp(0.0f, 15.0f);
	case 468:
		return ccp(0.0f, 14.25f);
	case 475:
		return ccp(0.0f, -14.25f);
	case 504:
	case 1273:
	case 1274:
		return ccp(5.0f, -5.0f);
	case 506:
	case 507:
	case 515:
	case 516:
	case 524:
	case 525:
	case 533:
	case 534:
	case 542:
	case 543:
	case 551:
	case 552:
	case 560:
	case 561:
	case 569:
	case 570:
	case 578:
	case 579:
	case 587:
	case 588:
	case 596:
	case 597:
	case 605:
	case 606:
	case 614:
	case 615:
	case 623:
	case 624:
	case 632:
	case 633:
	case 919:
	case 942:
	case 943:
	case 944:
	case 980:
	case 981:
	case 1024:
	case 1025:
	case 1063:
	case 1064:
		return ccp(0.0f, -10.0f);
	case 508:
	case 512:
	case 517:
	case 521:
	case 526:
	case 530:
	case 535:
	case 539:
	case 544:
	case 548:
	case 553:
	case 557:
	case 562:
	case 566:
	case 571:
	case 575:
	case 580:
	case 584:
	case 589:
	case 593:
	case 598:
	case 602:
	case 607:
	case 611:
	case 616:
	case 620:
	case 625:
	case 629:
	case 634:
	case 638:
	case 945:
	case 949:
	case 982:
	case 986:
	case 1026:
	case 1030:
	case 1065:
	case 1069:
		return ccp(-7.5f, -10.0f);
	case 509:
	case 510:
	case 511:
	case 518:
	case 519:
	case 520:
	case 527:
	case 528:
	case 529:
	case 536:
	case 537:
	case 538:
	case 545:
	case 546:
	case 547:
	case 554:
	case 555:
	case 556:
	case 563:
	case 564:
	case 565:
	case 572:
	case 573:
	case 574:
	case 581:
	case 582:
	case 583:
	case 590:
	case 591:
	case 592:
	case 599:
	case 600:
	case 601:
	case 608:
	case 609:
	case 610:
	case 617:
	case 618:
	case 619:
	case 626:
	case 627:
	case 628:
	case 635:
	case 636:
	case 637:
	case 946:
	case 947:
	case 948:
	case 983:
	case 984:
	case 985:
	case 1027:
	case 1028:
	case 1029:
	case 1066:
	case 1067:
	case 1068:
		return ccp(-10.0f, -10.0f);
	case 513:
	case 522:
	case 531:
	case 540:
	case 549:
	case 558:
	case 567:
	case 576:
	case 585:
	case 594:
	case 603:
	case 612:
	case 621:
	case 630:
	case 639:
	case 902:
	case 950:
	case 987:
	case 1031:
	case 1070:
		return ccp(10.0f, 5.0f);
	case 514:
	case 523:
	case 532:
	case 541:
	case 550:
	case 559:
	case 568:
	case 577:
	case 586:
	case 595:
	case 604:
	case 613:
	case 622:
	case 631:
	case 640:
	case 951:
	case 988:
	case 1032:
	case 1071:
		return ccp(-5.0f, 5.0f);
	case 667:
	case 668:
	case 719:
	case 908:
	case 909:
	case 941:
		return ccp(0.0f, -7.5f);
	case 670:
		return ccp(11.25f, -11.25f);
	case 720:
	case 721:
		return ccp(-11.5f, -11.5f);
	case 767:
		return ccp(-7.5f, -2.5f);
	case 907:
		return ccp(0.0f, -4.5f);
	case 910:
		return ccp(0.0f, -9.5f);
	case 920:
	case 921:
	case 1262:
		return ccp(0.0f, 16.5f);
	case 923:
		return ccp(0.0f, 11.5f);
	case 924:
		return ccp(0.0f, 5.5f);
	case 991:
	case 992:
		return ccp(11.5f, -11.5f);
	case 1009:
	case 1271:
	case 1272:
		return ccp(2.5f, -2.5f);
	case 1154:
		return ccp(0.0f, 6.75f);
	case 1202:
		return ccp(0.0f, 13.5f);
	case 1220:
		return ccp(0.0f, 12.0f);
	case 1260:
		return ccp(0.0f, 15.75f);
	case 1264:
		return ccp(0.0f, 18.0f);
	case 1291:
		return ccp(-7.5f, -5.0f);
	case 1293:
		return ccp(-7.5f, 0.0f);
	default:
		return CCPointZero;
	}
}

// 0x2b7820
CCMenuItemSpriteExtra* EditorUI::getSpriteButton(CCSprite* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale, int buttonType, CCPoint offset)
{
	const char* bgFrame = "GJ_button_01.png";
	switch (buttonType) {
	case 2: bgFrame = "GJ_button_02.png"; break;
	case 3: bgFrame = "GJ_button_03.png"; break;
	case 4: bgFrame = "GJ_button_04.png"; break;
	case 5: bgFrame = "GJ_button_05.png"; break;
	case 6: bgFrame = "GJ_button_06.png"; break;
	}
	ButtonSprite* btnSprite = ButtonSprite::create(sprite, 32, 0, 32.0f, 1.0f, true, bgFrame, true);
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(btnSprite, NULL, this, selector);
	btn->setScale(scale);
	btn->setOriginalScale(scale);
	if (menu)
		menu->addChild(btn);
	btnSprite->updateSpriteOffset(offset);
	return btn;
}

// 0x23ab10
CCMenuItemSpriteExtra* EditorUI::getSpriteButton(char const* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale, int buttonType, CCPoint offset)
{
	return this->getSpriteButton(CCSprite::createWithSpriteFrameName(sprite), selector, menu, scale, buttonType, offset);
}

// 0x23acd0
CCMenuItemSpriteExtra* EditorUI::getSpriteButton(char const* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale)
{
	return this->getSpriteButton(sprite, selector, menu, scale, 1, CCPointZero);
}
// 0x2b7780
CCMenuItemSpriteExtra* EditorUI::getButton(char const* label, int width, SEL_MenuHandler selector, CCMenu* menu)
{
	ButtonSprite* sprite = ButtonSprite::create(label, width, 0, 1.0f, true);
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(sprite, NULL, this, selector);
	if (menu)
		menu->addChild(btn);
	return btn;
}


// 0x23b130
CCMenuItemSpriteExtra* EditorUI::getModeBtn(char const* sprite, int tag)
{
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(sprite), NULL, this, menu_selector(EditorUI::toggleMode));
	btn->setTag(tag);
	return btn;
}

// 0x1da5b0

// 0x23b1b0
void EditorUI::setupDeleteMenu()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_deleteMenu = CCMenu::create();
	this->addChild(m_deleteMenu, 2);
	m_deleteMenu->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight * 0.5f));

	m_deleteSelectedBtn = this->getSpriteButton("edit_delBtn_001.png", menu_selector(EditorUI::onDeleteSelected), m_deleteMenu, 0.9f, 4, ccp(0.0f, -1.0f));
	CCPoint barPos = ccp(winSize.width * 0.5f - 5.0f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight - 6.0f);
	CCPoint leftPos = m_deleteMenu->convertToNodeSpace(ccp(barPos.x - 108.0f - 10.0f + 18.0f, barPos.y - 18.0f));
	m_deleteSelectedBtn->setPosition(leftPos);

	CCSprite* startPosSprite = CCSprite::create();
	CCSprite* icon = CCSprite::createWithSpriteFrameName("GJ_deleteAllIcon_001.png");
	startPosSprite->addChild(icon);
	icon->setPosition(ccp(0.0f, 8.0f));
	icon = CCSprite::createWithSpriteFrameName("edit_eStartPosBtn_001.png");
	startPosSprite->addChild(icon);
	icon->setPosition(ccp(0.0f, -8.0f));
	icon->setScale(0.7f);
	CCMenuItemSpriteExtra* startPosBtn = this->getSpriteButton(startPosSprite, menu_selector(EditorUI::onDeleteStartPos), m_deleteMenu, 0.9f, 4, ccp(0.0f, 0.0f));
	startPosBtn->setPosition(leftPos + ccp(40.0f, 0.0f));

	CCSprite* typeSprite = CCSprite::create();
	icon = CCSprite::createWithSpriteFrameName("GJ_deleteAllIcon_001.png");
	typeSprite->addChild(icon);
	icon->setPosition(ccp(0.0f, 8.0f));
	m_deleteTypeIcon = CCSprite::create();
	typeSprite->addChild(m_deleteTypeIcon);
	m_deleteTypeIcon->setPosition(ccp(0.0f, -8.0f));
	m_deleteTypeBtn = this->getSpriteButton(typeSprite, menu_selector(EditorUI::onDeleteSelectedType), m_deleteMenu, 0.9f, 4, ccp(0.0f, 0.0f));
	m_deleteTypeBtn->setPosition(leftPos + ccp(0.0f, -40.0f));

	CCPoint rightPos = m_deleteMenu->convertToNodeSpace(ccp(barPos.x + 108.0f + 10.0f, barPos.y - 18.0f));

	m_deleteFilterNone = this->getSpriteButton("deleteFilter_none_001.png", menu_selector(EditorUI::onUpdateDeleteFilter), m_deleteMenu, 0.9f, 4, CCPointZero);
	m_deleteFilterNone->setTag(0);
	m_deleteFilterNone->setPosition(rightPos + ccp(-40.0f, 0.0f));

	m_deleteFilterStatic = this->getSpriteButton("deleteFilter_static_001.png", menu_selector(EditorUI::onUpdateDeleteFilter), m_deleteMenu, 0.9f, 4, CCPointZero);
	m_deleteFilterStatic->setTag(2);
	m_deleteFilterStatic->setPosition(rightPos);

	m_deleteFilterDetails = this->getSpriteButton("deleteFilter_details_001.png", menu_selector(EditorUI::onUpdateDeleteFilter), m_deleteMenu, 0.9f, 4, CCPointZero);
	m_deleteFilterDetails->setTag(1);
	m_deleteFilterDetails->setPosition(rightPos + ccp(-40.0f, -40.0f));

	CCSprite* customSprite = CCSprite::createWithSpriteFrameName("deleteFilter_custom_001.png");
	m_deleteFilterIcon = CCSprite::create();
	customSprite->addChild(m_deleteFilterIcon, -1);
	m_deleteFilterIcon->setPosition(customSprite->convertToNodeSpace(ccp(0.0f, -4.0f)));
	m_deleteFilterCustom = this->getSpriteButton(customSprite, menu_selector(EditorUI::onUpdateDeleteFilter), m_deleteMenu, 0.9f, 4, CCPointZero);
	m_deleteFilterCustom->setTag(3);
	m_deleteFilterCustom->setPosition(rightPos + ccp(0.0f, -40.0f));

	CCSprite* infoSprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
	infoSprite->setScale(0.6f);
	CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(infoSprite, NULL, this, menu_selector(EditorUI::onDeleteInfo));
	infoBtn->setSizeMult(1.5f);
	m_deleteMenu->addChild(infoBtn);
	infoBtn->setPosition(m_deleteMenu->convertToNodeSpace(barPos + ccp(40.0f, -8.0f)));
}

// 0x239ef0
void EditorUI::onDeleteInfo(CCObject* sender)
{
	FLAlertLayer::create(NULL, "Delete Filters",
		"<co>Only remove certain objects.</c>\n<cy>Static:</c> Blocks, Spikes...\n<cg>Details</c>: Details, portals, triggers...\n<cl>Custom</c>: Selected object\n<cr>None:</c> Disabled",
		"OK", NULL, 300.0f)->show();
}

// 0x23c4f0
void EditorUI::onUpdateDeleteFilter(CCObject* sender)
{
	int tag = ((CCNode*)sender)->getTag();
	if (tag >= 0) {
		if (tag <= 2) {
			GameManager::sharedState()->setIntGameVariable("0005", tag);
		}
		else if (tag == 3) {
			if (m_selectedObject) {
				GameManager::sharedState()->setIntGameVariable("0005", 3);
				GameManager::sharedState()->setIntGameVariable("0006", m_selectedObject->getObjectKey());
			}
			else {
				GameManager::sharedState()->setIntGameVariable("0005", 0);
			}
		}
	}
	this->updateDeleteButtons();
}

// 0x2b97d0 (delete filter "0005": 0 none, 1 details, 2 static, 3 custom key "0006")
bool EditorUI::shouldDeleteObject(GameObject* obj)
{
	if (!obj || obj->getObjectKey() == 749) // teleport exits go with their entrance
		return false;
	switch (GameManager::sharedState()->getIntGameVariable("0005")) {
	case 0:
		return true;
	case 1:
		return obj->getType() == Decoration;
	case 2:
		return obj->getType() == 0 || obj->getType() == Slope;
	case 3:
		return GameManager::sharedState()->getIntGameVariable("0006") == obj->getObjectKey();
	default:
		return false;
	}
}

// 0x249740
bool EditorUI::tryDeleteObject(GameObject* obj, bool noUndo)
{
	if (!obj || !this->shouldDeleteObject(obj))
		return false;
	this->deleteObject(obj, noUndo);
	return true;
}

// 0x2b99c0
void EditorUI::updateDeleteButtons()
{
	int filter = GameManager::sharedState()->getIntGameVariable("0005");
	((ButtonSprite*)m_deleteFilterNone->getNormalImage())->updateBGImage(filter == 0 ? "GJ_button_02.png" : "GJ_button_04.png");
	((ButtonSprite*)m_deleteFilterStatic->getNormalImage())->updateBGImage(filter == 2 ? "GJ_button_02.png" : "GJ_button_04.png");
	((ButtonSprite*)m_deleteFilterDetails->getNormalImage())->updateBGImage(filter == 1 ? "GJ_button_02.png" : "GJ_button_04.png");

	if (filter == 3) {
		((ButtonSprite*)m_deleteFilterCustom->getNormalImage())->updateBGImage("GJ_button_02.png");
		int key = GameManager::sharedState()->getIntGameVariable("0006");
		m_deleteFilterIcon->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(ObjectToolbox::sharedState()->intKeyToFrame(key)));
		m_deleteFilterIcon->setVisible(true);
	}
	else {
		((ButtonSprite*)m_deleteFilterCustom->getNormalImage())->updateBGImage("GJ_button_04.png");
		if (m_selectedObject && !m_selectedObject->isSpecialObject()) {
			m_deleteFilterIcon->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(m_selectedObject->getFrame().c_str()));
			m_deleteFilterIcon->setVisible(true);
		}
		else {
			m_deleteFilterIcon->setVisible(false);
		}
	}
	CCSize size = m_deleteFilterIcon->getContentSize();
	m_deleteFilterIcon->setScale(size.height > size.width ? 20.0f / size.height : 20.0f / size.width);
	m_deleteFilterIcon->setScale(1.0f > m_deleteFilterIcon->getScale() ? m_deleteFilterIcon->getScale() : 1.0f);

	if (m_selectedObject && m_selectedObjects->count() == 0 && !m_selectedObject->isSpecialObject()) {
		m_deleteTypeIcon->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(m_selectedObject->getFrame().c_str()));
		m_deleteTypeIcon->setVisible(true);
	}
	else {
		m_deleteTypeIcon->setVisible(false);
	}
	size = m_deleteTypeIcon->getContentSize();
	m_deleteTypeIcon->setScale(size.height > size.width ? 15.0f / size.height : 15.0f / size.width);
	m_deleteTypeIcon->setScale(1.0f > m_deleteTypeIcon->getScale() ? m_deleteTypeIcon->getScale() : 1.0f);

	bool enabled = m_selectedObject || m_selectedObjects->count() != 0;
	m_deleteSelectedBtn->setEnabled(enabled);
	((ButtonSprite*)m_deleteSelectedBtn->getNormalImage())->setColor(enabled ? ccc3(255, 255, 255) : ccc3(166, 166, 166));

	enabled = m_selectedObject && m_selectedObjects->count() == 0;
	m_deleteTypeBtn->setEnabled(enabled);
	((ButtonSprite*)m_deleteTypeBtn->getNormalImage())->setColor(enabled ? ccc3(255, 255, 255) : ccc3(166, 166, 166));

	enabled = filter == 3 || (m_selectedObject && m_selectedObjects->count() == 0);
	m_deleteFilterCustom->setEnabled(enabled);
	((ButtonSprite*)m_deleteFilterCustom->getNormalImage())->setColor(enabled ? ccc3(255, 255, 255) : ccc3(166, 166, 166));
}

// 0x23c5e0
void EditorUI::updateDeleteMenu()
{
	m_deleteMenu->setVisible(m_editMode == kEditModeDelete);
	this->updateDeleteButtons();
}

// 0x24f2a0
void EditorUI::onDeleteSelectedType(CCObject* sender)
{
	if (!m_selectedObject)
		return;
	int key = m_selectedObject->getObjectKey();
	this->deselectAll();
	m_editorLayer->removeAllObjectsOfType(key);
	this->updateButtons();
	this->tryUpdateTimeMarkers();
}

// 0x2bc8c0
void EditorUI::createMoveMenu()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_editButtonDict = CCDictionary::create();
	m_editButtonDict->retain();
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
	btn = getSpriteButton("edit_rotate45rBtn_001.png", menu_selector(EditorUI::transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRotate45R);
	btns->addObject(btn);
	m_editButtonDict->setObject(btn, CCString::createWithFormat("%i", btn->getTag())->getCString());
	btn = getSpriteButton("edit_rotate45lBtn_001.png", menu_selector(EditorUI::transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRotate45L);
	btns->addObject(btn);
	m_editButtonDict->setObject(btn, CCString::createWithFormat("%i", btn->getTag())->getCString());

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

	CCMenuItemSpriteExtra* smallUp = getSpriteButton("edit_upBtn_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	smallUp->setTag(kEditCommandSmallUp);
	btns->addObject(smallUp);
	CCMenuItemSpriteExtra* smallDown = getSpriteButton("edit_downBtn_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	smallDown->setTag(kEditCommandSmallDown);
	btns->addObject(smallDown);
	CCMenuItemSpriteExtra* smallLeft = getSpriteButton("edit_leftBtn_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	smallLeft->setTag(kEditCommandSmallLeft);
	btns->addObject(smallLeft);
	CCMenuItemSpriteExtra* smallRight = getSpriteButton("edit_rightBtn_001.png", menu_selector(EditorUI::moveObjectCall), NULL, 0.9f);
	smallRight->setTag(kEditCommandSmallRight);
	btns->addObject(smallRight);
	((ButtonSprite*)smallUp->getNormalImage())->getBtnSprite()->setScale(0.8f);
	((ButtonSprite*)smallDown->getNormalImage())->getBtnSprite()->setScale(0.8f);
	((ButtonSprite*)smallLeft->getNormalImage())->getBtnSprite()->setScale(0.8f);
	((ButtonSprite*)smallRight->getNormalImage())->getBtnSprite()->setScale(0.8f);

	btn = getSpriteButton("edit_freeRotateBtn_001.png", menu_selector(EditorUI::activateRotationControl), NULL, 0.9f);
	btn->setTag(kEditCommandRotateFree);
	btns->addObject(btn);
	m_editButtonDict->setObject(btn, CCString::createWithFormat("%i", btn->getTag())->getCString());
	btn = getSpriteButton("edit_rotateSnapBtn_001.png", menu_selector(EditorUI::transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRotateSnap);
	btns->addObject(btn);
	m_editButtonDict->setObject(btn, CCString::createWithFormat("%i", btn->getTag())->getCString());
	btn = getSpriteButton("edit_scaleBtn_001.png", menu_selector(EditorUI::activateScaleControl), NULL, 0.9f);
	btn->setTag(kEditCommandScale);
	btns->addObject(btn);
	m_editButtonDict->setObject(btn, CCString::createWithFormat("%i", btn->getTag())->getCString());

	int buttonsPerRow = GameManager::sharedState()->getIntGameVariable("0049");
	int rows = GameManager::sharedState()->getIntGameVariable("0050");
	CCPoint barPos = ccp(winSize.width * 0.5f - 5.0f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight - 6.0f);
	m_editButtonBar = EditButtonBar::create(btns, barPos, 0, false, buttonsPerRow, rows);
	this->addChild(m_editButtonBar, 10);
}

// 0x2d0d70
void EditorUI::onDelete(CCObject* sender)
{
	CCArray* objects = m_editorLayer->objectsAtPosition(m_clickPos);
	if (m_swipeEnabled && !CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed()) {
		// swipe: everything under the cursor
		bool portalsDeselected = false;
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (!this->shouldDeleteObject(obj))
				continue;
			if (!portalsDeselected && obj->getObjectKey() == 747) {
				this->deselectTargetPortals();
				portalsDeselected = true;
			}
			this->deleteObject(obj, false);
		}
	}
	else {
		// cycle until one object can be deleted
		while (objects->count() != 0) {
			GameObject* obj = this->getCycledObject(objects, true);
			if (this->shouldDeleteObject(obj)) {
				if (obj->getObjectKey() == 747)
					this->deselectTargetPortals();
				this->deleteObject(obj, false);
				break;
			}
			objects->removeObject(obj, true);
		}
	}
	this->tryUpdateTimeMarkers();
}

// 0x2d0bf0
void EditorUI::onDeleteSelected(CCObject* sender)
{
	if (m_selectedObjects->count() == 0) {
		if (m_selectedObject)
			this->tryDeleteObject(m_selectedObject, false);
	}
	else {
		CCArray* objects = CCArray::create();
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
			if (this->shouldDeleteObject(obj))
				objects->addObject(obj);
		}
		bool deletedPortal = false;
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (obj->getObjectKey() == 747)
				deletedPortal = true;
			this->deleteObject(obj, true);
		}
		m_editorLayer->addToUndoList(UndoObject::createWithArray(objects, kUndoCommandDeleteMulti), false);
		// deleting a teleport portal (747) also drops its linked exit portals (749) from the selection
		if (deletedPortal)
			this->deselectTargetPortals();
	}
	this->updateButtons();
	this->tryUpdateTimeMarkers();
}

// 0x24f1c0
void EditorUI::onDeleteStartPos(CCObject* sender)
{
	this->deselectAll();
	m_editorLayer->removeAllObjectsOfType(31);
}

// 0x24f210
void EditorUI::onDeleteAll(CCObject* sender)
{
	this->deselectAll();
	m_editorLayer->removeAllObjects();
}

// 0x2bad80
void EditorUI::showMaxError()
{
	if (m_errorAlertShown)
		return;
	m_errorAlertShown = true;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Max Objects", CCString::createWithFormat("You cannot create more than <cy>%i</c> <cg>objects</c> in a single level.", 30000)->getCString(), "OK", NULL, 300.0f);
	alert->setTag(122);
	alert->show();
}

// 0x2baea0
void EditorUI::showMaxCoinError()
{
	if (m_errorAlertShown)
		return;
	m_errorAlertShown = true;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Max Coins", CCString::createWithFormat("You cannot add more than <cy>3</c> <cg>coins</c> in a single level.")->getCString(), "OK", NULL, 300.0f);
	alert->setTag(122);
	alert->show();
}

// 0x2ba450
void EditorUI::showUI(bool show)
{
	if (!GameManager::sharedState()->getGameVariable("0046"))
		show = true;
	for (unsigned int i = 0; i < m_uiItems->count(); i++)
		((CCNode*)m_uiItems->objectAtIndex(i))->setVisible(show);
	if (m_buttonBar)
		m_buttonBar->setVisible(show ? m_editMode == kEditModeCreate : false);
	if (show)
		m_editButtonBar->setVisible(m_editMode == kEditModeEdit);
	else
		m_editButtonBar->setVisible(false);
	m_deleteMenu->setVisible(show ? m_editMode == kEditModeDelete : false);
}

// 0x2b8af0
void EditorUI::toggleObjectInfoLabel()
{
	bool show = GameManager::sharedState()->getGameVariable("0041");
	m_objectInfoLabel->setVisible(show);
	if (show)
		this->updateObjectInfoLabel();
}

// 0x2b6350 (qsort comparator for the CCInteger keys of updateObjectInfoLabel's group dictionary)
static int groupIDCompare2(const void* a, const void* b)
{
	return (int)((float)(*(CCInteger**)a)->getValue() - (float)(*(CCInteger**)b)->getValue());
}

// 0x2b7ea0
// -2: no color sprite yet / -1: not set yet / -9999: the selected objects differ
void EditorUI::updateObjectInfoLabel()
{
	if (!GameManager::sharedState()->getGameVariable("0041"))
		return;

	int colorMode1 = -2;
	int colorMode2 = -2;
	int zLayer = -1;
	int zOrder = -1;
	int editorLayer = -1;
	int editorLayer2 = -1;

	if (m_selectedObjects && m_selectedObjects->count() != 0) {
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
			if (colorMode1 != -9999) {
				GJSpriteColor* color = obj->getRelativeSpriteColor(1);
				if (color) {
					int mode = color->getColorMode();
					if (colorMode1 == -2)
						colorMode1 = mode;
					else if (colorMode1 != mode)
						colorMode1 = -9999;
				}
			}
			if (colorMode2 != -9999) {
				GJSpriteColor* color = obj->getRelativeSpriteColor(2);
				if (color) {
					int mode = color->getColorMode();
					if (colorMode2 == -2)
						colorMode2 = mode;
					else if (colorMode2 != mode)
						colorMode2 = -9999;
				}
			}
			if (zLayer != -9999) {
				if (zLayer == -1)
					zLayer = obj->getObjectZLayer();
				else if (zLayer != obj->getObjectZLayer())
					zLayer = -9999;
			}
			if (zOrder != -9999) {
				if (zOrder == -1)
					zOrder = obj->getObjectZOrder();
				else if (zOrder != obj->getObjectZOrder())
					zOrder = -9999;
			}
			if (editorLayer != -9999) {
				if (editorLayer == -1)
					editorLayer = obj->getEditorLayerID();
				else if (editorLayer != obj->getEditorLayerID())
					editorLayer = -9999;
			}
			if (editorLayer2 != -9999) {
				if (editorLayer2 == -1)
					editorLayer2 = obj->getEditorLayerID2();
				else if (editorLayer2 != obj->getEditorLayerID2())
					editorLayer2 = -9999;
			}
		}
	} else if (m_selectedObject) {
		GJSpriteColor* color = m_selectedObject->getRelativeSpriteColor(1);
		colorMode1 = color ? color->getColorMode() : -2;
		color = m_selectedObject->getRelativeSpriteColor(2);
		colorMode2 = color ? color->getColorMode() : -2;
		zLayer = m_selectedObject->getObjectZLayer();
		zOrder = m_selectedObject->getObjectZOrder();
		editorLayer = m_selectedObject->getEditorLayerID();
		editorLayer2 = m_selectedObject->getEditorLayerID2();
	} else {
		m_objectInfoLabel->setString(" ");
		return;
	}

	// group ID -> CCNode whose tag counts the selected objects in that group
	CCDictionary* groups = CCDictionary::create();
	int groupCount = 0;
	if (m_selectedObjects && m_selectedObjects->count() != 0) {
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
			int j;
			for (j = 0; j < obj->getGroupCount(); j++) {
				int groupID = obj->getGroupID(j);
				CCNode* node = (CCNode*)groups->objectForKey(groupID);
				if (!groups->objectForKey(groupID)) {
					node = CCNode::create();
					node->setTag(0);
					groups->setObject(node, groupID);
				}
				node->setTag(node->getTag() + 1);
			}
			groupCount += j;
		}
	} else if (m_selectedObject) {
		for (groupCount = 0; groupCount < m_selectedObject->getGroupCount(); groupCount++)
			groups->setObject(CCNode::create(), m_selectedObject->getGroupID(groupCount));
	}

	CCArray* keys = NULL;
	if (groupCount != 0) {
		keys = groups->allKeys();
		qsort(keys->data->arr, keys->data->num, sizeof(CCObject*), groupIDCompare2);
	}

	const char* color1Str;
	if (colorMode1 == -9999)
		color1Str = "?";
	else if (colorMode1 > 999)
		color1Str = GJSpecialColorSelect::textForColorIdx(colorMode1);
	else
		color1Str = CCString::createWithFormat("%i", colorMode1)->getCString();

	const char* color2Str;
	if (colorMode2 == -9999)
		color2Str = "?";
	else if (colorMode2 < 0)
		color2Str = "-";
	else if (colorMode2 > 999)
		color2Str = GJSpecialColorSelect::textForColorIdx(colorMode2);
	else
		color2Str = CCString::createWithFormat("%i", colorMode2)->getCString();

	if (colorMode1 == -2)
		color1Str = "-";
	if (colorMode2 == -2)
		color2Str = "-";

	const char* layerStr;
	switch (zLayer) {
	case 1:
		layerStr = "bot";
		break;
	case 3:
		layerStr = "mid";
		break;
	case 5:
		layerStr = "top";
		break;
	case 7:
		layerStr = "top+";
		break;
	default:
		layerStr = "?";
		break;
	}

	const char* zStr = zOrder == -9999 ? "?" : CCString::createWithFormat("%i", zOrder)->getCString();
	// TODO: the binary also formats editorLayer here ("%i" unless -9999) but never uses the result
	if (editorLayer != -9999)
		CCString::createWithFormat("%i", editorLayer);

	std::string text = "";
	bool noColor2 = colorMode2 == -2;
	if (colorMode1 == -2 || noColor2) {
		text += "C: ";
		text += noColor2 ? color1Str : color2Str;
		text += "\n";
	} else {
		text += CCString::createWithFormat("C1: %s\nC2: %s\n", color1Str, color2Str)->getCString();
	}

	if (groupCount != 0) {
		text += "G: ";
		for (unsigned int i = 0; i < keys->count(); i++) {
			if (i == 5)
				break;
			int groupID = ((CCInteger*)keys->objectAtIndex(i))->getValue();
			CCNode* node = (CCNode*)groups->objectForKey(groupID);
			// in a multi-selection, groups not every selected object has are shown in brackets
			bool inAll = true;
			if (!m_selectedObject)
				inAll = (unsigned int)node->getTag() >= m_selectedObjects->count();
			if (i != 0)
				text += ",";
			if (inAll)
				text += CCString::createWithFormat("%i", groupID)->getCString();
			else
				text += CCString::createWithFormat("(%i)", groupID)->getCString();
		}
		if (keys->count() > 5)
			text += "...";
		text += "\n";
	}

	text += CCString::createWithFormat("Layer: %s\nZ: %s\n", layerStr, zStr)->getCString();

	std::string editorLayerText = "";
	if (editorLayer != 0)
		editorLayerText += CCString::createWithFormat("%i", editorLayer)->getCString();
	if (editorLayer2 != 0) {
		if (editorLayerText.length() != 0)
			editorLayerText += CCString::createWithFormat(", %i", editorLayer2)->getCString();
		else
			editorLayerText += CCString::createWithFormat("%i", editorLayer)->getCString(); // the binary formats editorLayer here, not editorLayer2
	}
	if (editorLayerText.length() != 0)
		text += CCString::createWithFormat("EL: %s", editorLayerText.c_str())->getCString();

	m_objectInfoLabel->setString(text.c_str());
}

// 0x2c2b30
CCArray* EditorUI::createCustomItems()
{
	m_customObjectButtons->removeAllObjects();
	CCArray* items = CCArray::create();
	CCArray* keys = GameManager::sharedState()->getOrderedCustomObjectKeys();
	int count = keys->count();
	for (int i = 0; i < count; i++) {
		int key = keys->stringAtIndex(i)->intValue();
		std::string objectString = GameManager::sharedState()->stringForCustomObject(key);
		if (objectString.length() != 0)
			items->addObject(this->menuItemFromObjectString(objectString.c_str(), key));
	}

	if (!m_customItemButtons) {
		m_customItemButtons = CCArray::create();
		m_customItemButtons->retain();
		m_customItemButtons->addObject(this->getCreateMenuItemButton(CCSprite::createWithSpriteFrameName("edit_upBtn_001.png"), menu_selector(EditorUI::orderUpCustomItem), NULL, 0.9f, 5, CCPointZero));
		m_customItemButtons->addObject(this->getCreateMenuItemButton(CCSprite::createWithSpriteFrameName("edit_downBtn_001.png"), menu_selector(EditorUI::orderDownCustomItem), NULL, 0.9f, 5, CCPointZero));
		m_customItemButtons->addObject(this->getCreateMenuItemButton(CCSprite::createWithSpriteFrameName("edit_addCBtn_001.png"), menu_selector(EditorUI::onNewCustomItem), NULL, 0.9f, 1, CCPointZero));
		m_customItemButtons->addObject(this->getCreateMenuItemButton(CCSprite::createWithSpriteFrameName("edit_delCBtn_001.png"), menu_selector(EditorUI::onDeleteCustomItem), NULL, 0.9f, 6, CCPointZero));
	}
	items->addObjectsFromArray(m_customItemButtons);
	return items;
}

// 0x2cde30
void EditorUI::reloadCustomItems()
{
	int cols = GameManager::sharedState()->getIntGameVariable("0049");
	int rows = GameManager::sharedState()->getIntGameVariable("0050");
	m_customTabBar->loadFromItems(this->createCustomItems(), cols, rows, true);
}

// 0x2c23e0
CreateMenuItem* EditorUI::menuItemFromObjectString(std::string str, int key)
{
	CCSprite* sprite = CCSprite::create();
	CCArray* objects = m_editorLayer->createObjectsFromString(str, true);
	CCPoint center = ccp(1000.0f, 1000.0f);
	this->repositionObjectsToCenter(objects, center, true);

	float minX = 0.0f;
	float maxX = 0.0f;
	float minY = 0.0f;
	float maxY = 0.0f;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		m_editorLayer->removeObject(obj, true);
		obj->setPosition(obj->getPosition() - center);

		int zOrder = obj->getObjectZOrder();
		if (obj->getZLayer() == 3)
			zOrder += 1000;
		else if (obj->getZLayer() == 5)
			zOrder += 10000;
		sprite->addChild(obj, zOrder);
		obj->setStartPos(obj->getPosition());

		// TODO(GameObject::getObjectTextureRect): the 2.011 virtual returns a CCRect* (no hidden return slot)
		CCRect rect = obj->getObjectTextureRect();
		float rectMinX = rect.getMinX();
		float rectMaxX = rect.getMaxX();
		float rectMinY = rect.getMinY();
		float rectMaxY = rect.getMaxY();
		minX = minX == 0.0f ? rectMinX : MIN(rectMinX, minX);
		maxX = maxX == 0.0f ? rectMaxX : MAX(rectMaxX, maxX);
		minY = minY == 0.0f ? rectMinY : MIN(rectMinY, minY);
		maxY = maxY == 0.0f ? rectMaxY : MAX(rectMaxY, maxY);
	}

	sprite->setContentSize(CCSize(maxX - minX, maxY - minY));
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->setPosition(sprite->convertToNodeSpace(obj->getPosition()));
	}

	float size = sprite->getContentSize().width > sprite->getContentSize().height ? sprite->getContentSize().width : sprite->getContentSize().height;
	sprite->setScale(40.0f / size);

	ButtonSprite* buttonSprite = ButtonSprite::create(sprite, 32, 0, 32.0f, 1.0f, true, "GJ_button_04.png", false);
	sprite->setPosition(sprite->getPosition() + ccp(0.0f, -1.0f));

	CreateMenuItem* item = CreateMenuItem::create(buttonSprite, NULL, this, menu_selector(EditorUI::onCreateButton));
	item->setObjectKey(key);
	item->setScale(0.9f);
	item->setOriginalScale(0.9f);
	m_customObjectButtons->addObject(item);
	return item;
}

// 0x2ce060
void EditorUI::onNewCustomItem(CCObject* sender)
{
	if (m_selectedObjects && m_selectedObjects->count() > 100) {
		FLAlertLayer::create(NULL, "Max limit", CCString::createWithFormat("A custom object can't contain more than <cy>%i</c> objects.", 100)->getCString(), "OK", NULL, 340.0f)->show();
		return;
	}
	if (GameManager::sharedState()->getCustomObjectDict()->count() > 49) {
		FLAlertLayer::create(NULL, "Max custom objects", CCString::createWithFormat("You can't create more than <cy>%i</c> custom objects.", 100)->getCString(), "OK", NULL, 340.0f)->show();
		return;
	}

	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;
	if (m_selectedObject && m_selectedObject->getObjectKey() == 749)
		return;

	CCArray* objects = m_selectedObjects;
	if (m_selectedObjects->count() == 0) {
		objects = CCArray::create();
		objects->addObject(m_selectedObject);
	}

	std::string objectString = this->copyObjects(objects);
	if (objectString.length() != 0) {
		GameManager::sharedState()->addNewCustomObject(objectString);
		m_selectedObjectKey = 0;
		this->reloadCustomItems();
	}
}

// 0x2cdff0 (custom objects have negative keys)
void EditorUI::onDeleteCustomItem(CCObject* sender)
{
	int key = m_selectedObjectKey;
	if (key < 0) {
		GameManager::sharedState()->removeCustomObject(key);
		m_selectedObjectKey = 0;
		this->reloadCustomItems();
	}
}

// 0x2cdf60
void EditorUI::orderUpCustomItem(CCObject* sender)
{
	if (m_selectedObjectKey < 0) {
		int key = GameManager::sharedState()->reorderKey(m_selectedObjectKey, true);
		if (key != m_selectedObjectKey) {
			this->reloadCustomItems();
			m_selectedObjectKey = key;
			this->updateCreateMenu(false);
		}
	}
}

// 0x2cded0
void EditorUI::orderDownCustomItem(CCObject* sender)
{
	if (m_selectedObjectKey < 0) {
		int key = GameManager::sharedState()->reorderKey(m_selectedObjectKey, false);
		if (key != m_selectedObjectKey) {
			this->reloadCustomItems();
			m_selectedObjectKey = key;
			this->updateCreateMenu(false);
		}
	}
}

// 0x2b8b70
void EditorUI::recreateButtonTabs()
{
	int cols = GameManager::sharedState()->getIntGameVariable("0049");
	int rows = GameManager::sharedState()->getIntGameVariable("0050");
	for (unsigned int i = 0; i < m_createButtonBars->count(); i++)
		((EditButtonBar*)m_createButtonBars->objectAtIndex(i))->reloadItems(cols, rows);
	m_editButtonBar->reloadItems(cols, rows);
}

// 0x2cfe50
void EditorUI::onDuplicate(CCObject* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;
	if (m_editorLayer->getObjectCount() > 29999) {
		this->showMaxError();
		return;
	}

	CCArray* objects = m_selectedObjects;
	if (m_selectedObjects->count() == 0) {
		objects = CCArray::create();
		objects->addObject(m_selectedObject);
	}
	std::string str = this->copyObjects(objects);
	m_editorLayer->setDontApplyLayerFilter(true);
	this->pasteObjects(str);
	m_editorLayer->setDontApplyLayerFilter(false);
	this->tryUpdateTimeMarkers();
	this->updateButtons();
}

// 0x2cfc40
void EditorUI::onPaste(CCObject* sender)
{
	if (m_clipboard.length() == 0)
		return;
	if (m_editorLayer->getObjectCount() > 29999) {
		this->showMaxError();
		return;
	}

	CCArray* objects = this->pasteObjects(m_clipboard);
	if (objects && objects->count() != 0) {
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		CCLayer* gameLayer = m_editorLayer->getGameLayer();
		// centre of the edit area above the toolbar, in game layer space
		CCPoint center = gameLayer->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f + m_toolbarHeight * 0.5f));
		center = this->getGridSnappedPos(center);
		this->repositionObjectsToCenter(objects, center, false);
	}
	this->updateButtons();
}

// 0x24e030
CCArray* EditorUI::pasteObjects(std::string str)
{
	CCArray* objects = m_editorLayer->createObjectsFromString(str, true);
	if (!objects)
		return objects;
	m_editorLayer->addToUndoList(UndoObject::createWithArray(objects, kUndoCommandPaste), false);
	if (objects->count() == 0)
		return objects;

	this->deselectAll();
	if (objects->count() == 1) {
		this->selectObject((GameObject*)objects->objectAtIndex(0));
		if (m_selectedObject)
			m_selectedObject->selectObject(ccc3(0, 255, 255));
	}
	else {
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			m_selectedObjects->addObject(obj);
			obj->selectObject(ccc3(0, 255, 255));
		}
	}
	return objects;
}

// 0x2bf310
void EditorUI::repositionObjectsToCenter(CCArray* objects, CCPoint pos, bool ignoreGroupParent)
{
	CCPoint offset = pos - this->getGroupCenter(objects, ignoreGroupParent);
	for (unsigned int i = 0; i < objects->count(); i++)
		this->moveObject((GameObject*)objects->objectAtIndex(i), offset);
}

// 0x2ba290
void EditorUI::addSnapPosition(CCPoint pos)
{
	CCNode* node = CCNode::create();
	node->setPosition(pos);
	m_snapPositions->addObject(node);
}

// 0x2ba1f0
bool EditorUI::positionIsInSnapped(CCPoint pos)
{
	for (unsigned int i = 0; i < m_snapPositions->count(); i++) {
		CCNode* node = (CCNode*)m_snapPositions->objectAtIndex(i);
		if (node->getPosition().x == pos.x && node->getPosition().y == pos.y)
			return true;
	}
	return false;
}

// 0x2bc590
void EditorUI::deselectTargetPortals()
{
	if (m_selectedObjects && m_selectedObjects->count() != 0) {
		CCArray* portals = CCArray::create();
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
			if (obj->getObjectKey() == 749)
				portals->addObject(obj);
		}
		for (unsigned int i = 0; i < portals->count(); i++)
			this->deselectObject((GameObject*)portals->objectAtIndex(i));
	}
	else if (m_selectedObject && m_selectedObject->getObjectKey() == 749) {
		this->deselectObject();
	}
}

// 0x2d4da0
void EditorUI::redoLastAction(CCObject* sender)
{
	m_editorLayer->redoLastAction();
	this->updateButtons();
	if (m_rotationControl->isVisible()) {
		m_selectionChanged = true;
		this->activateRotationControl(NULL);
	}
	this->tryUpdateTimeMarkers();
	this->updateScaleControl();
}

// 0x2d4e20
void EditorUI::undoLastAction(CCObject* sender)
{
	m_editorLayer->undoLastAction();
	this->updateButtons();
	if (m_rotationControl->isVisible()) {
		m_selectionChanged = true;
		this->activateRotationControl(NULL);
	}
	this->tryUpdateTimeMarkers();
	this->updateScaleControl();
}

// 0x23cca0
void EditorUI::onPause(CCObject* sender)
{
	this->onStopPlaytest(NULL);
	this->updatePlaybackBtn();

	GJGameLevel* level = m_editorLayer->getLevel();
	level->setLastCameraPos(m_editorLayer->getGameLayer()->getPosition());
	m_editorLayer->getLevel()->setLastEditorZoom(m_editorLayer->getGameLayer()->getScale());
	m_editorLayer->getLevel()->setLastBuildPage(m_buttonBar->getPage());
	m_editorLayer->getLevel()->setLastBuildTab(m_selectedTab);
	m_editorLayer->getLevel()->setLastBuildGroupID(m_editorLayer->getGroupIDFilter());

	for (unsigned int i = 0; i < m_createButtonBars->count(); i++) {
		int page = ((EditButtonBar*)m_createButtonBars->objectAtIndex(i))->getPage();
		m_editorLayer->getLevel()->setLastBuildPageForTab(page, i);
	}

	EditorPauseLayer* pauseLayer = EditorPauseLayer::create(m_editorLayer);
	this->getParent()->addChild(pauseLayer, 100);
}

// 0x2bbe00
void EditorUI::editObject(CCObject* sender)
{
	if (!this->editButtonUsable())
		return;

	// which trigger popup the whole selection shares
	bool allMove = false;
	bool allPulse = false;
	bool allAlpha = false;
	bool allSpawn = false;
	bool allToggle = false;
	bool allColor = false;
	bool allSpawnable = false;
	if (m_selectedObjects->count() != 0) {
		allMove = allPulse = allAlpha = allSpawn = allToggle = allColor = allSpawnable = true;
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
			GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
			if (allMove)
				allMove = obj->getObjectKey() == 901;
			if (allPulse)
				allPulse = obj->getObjectKey() == 1006;
			if (allAlpha)
				allAlpha = obj->getObjectKey() == 1007;
			if (allSpawn)
				allSpawn = obj->getObjectKey() == 1268;
			if (allToggle)
				allToggle = obj->getObjectKey() == 1049;
			if (allColor) {
				switch (obj->getObjectKey()) {
				case 29:
				case 30:
				case 105:
				case 744:
				case 899:
				case 900:
				case 915:
					break;
				default:
					allColor = false;
					break;
				}
			}
			if (allSpawnable)
				allSpawnable = obj->isSpawnableTrigger();
		}
	}

	GameObject* obj = m_selectedObject;
	if (obj && obj->getType() == SecretCoin) {
		SetIDLayer::create(obj)->show();
		return;
	}
	if (obj && obj->getObjectKey() == 31) {
		LevelSettingsLayer::create(((StartPosObject*)obj)->getSettings(), m_editorLayer)->show();
		return;
	}
	if (allAlpha || (obj && obj->getObjectKey() == 1007)) {
		SetupOpacityPopup::create((EffectGameObject*)obj, m_selectedObjects)->show();
		return;
	}
	if (allSpawn || (obj && obj->getObjectKey() == 1268)) {
		SetupSpawnPopup::create((EffectGameObject*)obj, m_selectedObjects)->show();
		return;
	}
	if (allPulse || (obj && obj->getObjectKey() == 1006)) {
		SetupPulsePopup::create((EffectGameObject*)obj, m_selectedObjects)->show();
		return;
	}
	if (allToggle || (obj && obj->getObjectKey() == 1049)) {
		SetupObjectTogglePopup::create((EffectGameObject*)obj, m_selectedObjects)->show();
		return;
	}
	if (allMove || (obj && obj->getObjectKey() == 901)) {
		GJMoveCommandLayer::create((EffectGameObject*)obj, m_selectedObjects)->show();
		return;
	}
	if (allColor || (obj && !obj->canChangeCustomColor())) {
		ColorSelectPopup::create((EffectGameObject*)obj, m_selectedObjects)->show();
		return;
	}
	if (allSpawnable) {
		EditTriggersPopup::create((EffectGameObject*)obj, m_selectedObjects)->show();
		return;
	}
	if (m_selectedObjects->count() == 0 && !(obj && obj->canChangeCustomColor()))
		return;
	CustomizeObjectLayer::create(obj, m_selectedObjects)->show();
}

// 0x2d09b0
bool EditorUI::onCreate()
{
	if (m_selectedObjectKey == 0)
		return false;

	// start positions (31) can still be placed at the object limit
	if (m_editorLayer->getObjectCount() > 29999 && m_selectedObjectKey != 31) {
		this->showMaxError();
		return true;
	}
	if (m_selectedObjectKey == 1329 && m_editorLayer->getCoinCount() > 2) {
		this->showMaxCoinError();
		return true;
	}
	if (m_selectedObject || m_selectedObjects->count() != 0)
		this->createUndoSelectObject(true);
	this->onCreateObject(m_selectedObjectKey);
	this->tryUpdateTimeMarkers();
	return true;
}

// 0x2d0f00
void EditorUI::clickOnPosition(CCPoint pos)
{
	if (m_toolbarHeight > pos.y)
		return;

	m_clickPos = m_editorLayer->getGameLayer()->convertToNodeSpace(pos);

	switch (m_editMode) {
	case kEditModeDelete:
		this->onDelete(NULL);
		break;
	case kEditModeCreate:
		if (!this->onCreate() && !m_swipeEnabled) {
			// nothing selected to build: pick the object under the touch
			GameObject* obj = m_editorLayer->objectAtPosition(m_clickPos);
			if (obj) {
				m_selectedObjectKey = obj->getObjectKey();
				this->updateCreateMenu(true);
			}
		}
		break;
	case kEditModeEdit: {
		GameObject* obj = m_editorLayer->objectAtPosition(m_clickPos);
		if (obj && !(m_selectedObject && m_selectedObject->getM_ID() == obj->getM_ID())) {
			this->createUndoSelectObject(false);
			this->selectObject(obj);
		}
		this->updateEditMenu();
		break;
	}
	default:
		break;
	}

	this->updateButtons();
	this->updateObjectInfoLabel();
}

// 0x23ece0
void EditorUI::constrainGameLayerPosition(float x, float y)
{
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	CCPoint pos = gameLayer->getPosition();
	gameLayer->setPosition(CCPointZero);

	CCPoint minPos = ccp(CCDirector::sharedDirector()->getScreenLeft(), m_editAreaBottom);
	CCPoint levelMin = gameLayer->convertToWorldSpace(ccp(x * 30.0f - 30.0f, y * 30.0f + 90.0f));
	levelMin = m_editorLayer->convertToNodeSpace(levelMin);

	CCPoint maxPos = ccp(CCDirector::sharedDirector()->getScreenRight(), CCDirector::sharedDirector()->getScreenTop());
	CCPoint levelMax = gameLayer->convertToWorldSpace(ccp(45030.0f, 1620.0f));
	levelMax = m_editorLayer->convertToNodeSpace(levelMax);

	pos.x = MAX(maxPos.x - levelMax.x, MIN(minPos.x - levelMin.x, pos.x));
	pos.y = MAX(maxPos.y - levelMax.y, MIN(minPos.y - levelMin.y, pos.y));
	gameLayer->setPosition(pos);
}

// 0x23ef40
void EditorUI::constrainGameLayerPosition()
{
	this->constrainGameLayerPosition(-3.0f, -1.0f);
}

// 0x23f020
float EditorUI::getXMin(int x)
{
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	CCPoint pos = gameLayer->getPosition();
	gameLayer->setPosition(CCPointZero);

	CCPoint minPos = ccp(CCDirector::sharedDirector()->getScreenLeft(), m_editAreaBottom);
	CCPoint levelMin = gameLayer->convertToWorldSpace(ccp((float)x * 30.0f - 30.0f, 60.0f));
	levelMin = m_editorLayer->convertToNodeSpace(levelMin);

	gameLayer->setPosition(pos);
	return minPos.x - levelMin.x;
}

// 0x23f180
float EditorUI::valueFromXPos(float x)
{
	float xMin = this->getXMin(0);
	int sectionCount = MAX(m_editorLayer->getSectionCount(), 100);
	float scale = m_editorLayer->getGameLayer()->getScale();
	float value = -(x - xMin) / ((float)sectionCount * 100.0f * scale);
	if (!(value > 0.0f))
		value = 0.0f;
	return MIN(value, 1.0f);
}

// 0x23f6d0
float EditorUI::xPosFromValue(float value)
{
	float xMin = this->getXMin(0);
	int sectionCount = MAX(m_editorLayer->getSectionCount(), 100);
	float scale = m_editorLayer->getGameLayer()->getScale();
	return (float)sectionCount * 100.0f * scale * value - xMin;
}
// 0x23f250
void EditorUI::updateSlider()
{
	m_positionSlider->setValue(this->valueFromXPos(m_editorLayer->getGameLayer()->getPosition().x));
}

// 0x23f780
void EditorUI::sliderChanged(CCObject* sender)
{
	float value = ((SliderThumb*)sender)->getValue();
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	float y = m_editorLayer->getGameLayer()->getPosition().y;
	gameLayer->setPosition(ccp(-this->xPosFromValue(value), y));
	this->constrainGameLayerPosition();
}

// 0x1dce70

// 0x23f2c0
void EditorUI::updateZoom(float scale)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCLayer* gameLayer = m_editorLayer->getGameLayer();

	float parentScale = m_editorLayer->getParent()->getScale();
	m_editorLayer->getParent()->setScale(1.0f);

	CCPoint center = gameLayer->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	m_editorLayer->getGameLayer()->setScale(scale);

	CCPoint newCenter = gameLayer->convertToWorldSpace(center);
	CCPoint delta = ccp(winSize.width * 0.5f, winSize.height * 0.5f) - newCenter;
	gameLayer->setPosition(gameLayer->getPosition() + delta);
	this->constrainGameLayerPosition();

	m_editorLayer->getParent()->setScale(parentScale);
	this->updateSlider();
	m_rotationControl->setScale(1.0f / scale);
}

// 0x2be4f0
void EditorUI::zoomGameLayer(bool zoomIn)
{
	float scale = m_editorLayer->getGameLayer()->getScale();
	if (zoomIn)
		scale += 0.1f;
	else
		scale -= 0.1f;
	scale = scale > 1.5f ? 1.5f : MAX(0.3f, scale);
	this->updateZoom(scale);
	m_editorLayer->updateGroundWidth();
}

// 0x23ef80
void EditorUI::moveGamelayer(CCPoint offset)
{
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	gameLayer->setPosition(gameLayer->getPosition() + offset);
	this->constrainGameLayerPosition();
}
// 0x23f590
void EditorUI::zoomOut(CCObject* sender)
{
	this->zoomGameLayer(false);
}

// 0x23f5c0
void EditorUI::zoomIn(CCObject* sender)
{
	this->zoomGameLayer(true);
}

// 0x240120
CCPoint EditorUI::getGridSnappedPos(CCPoint pos)
{
	float size = m_editorLayer->getGridLayer()->getActiveGridNodeSize();
	float x = floorf(pos.x / size);
	float y = floorf(pos.y / size);
	return this->getLimitedPosition(CCPoint((x + 0.5f) * size, (y + 0.5f) * size));
}

// 0x240220
CCPoint EditorUI::getTouchPoint(CCTouch* touch, CCEvent* event)
{
	CCPoint point = touch->getLocationInView();
	point = CCDirector::sharedDirector()->convertToGL(point);
	point = this->convertToWorldSpace(point);
	return point;
}

// 0x1dd460

// 0x2d1770
bool EditorUI::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (m_rotationTouchID == -1 && m_rotationControl->isVisible() && m_rotationControl->ccTouchBegan(touch, event)) {
		m_rotationTouchID = touch->getID();
		return true;
	}
	if (m_scaleTouchID == -1 && m_scaleControl->isVisible() && m_scaleControl->ccTouchBegan(touch, event)) {
		m_scaleTouchID = touch->getID();
		return true;
	}

	m_touchStart = this->getTouchPoint(touch, event);
	bool playbackVisible = m_playbackBtn->isVisible();
	if (m_toolbarHeight > m_touchStart.y && (m_editorLayer->getPlayerState() != 1 || playbackVisible))
		return false;

	if (m_editorLayer->getPlayerState() == 1) {
		this->playerTouchBegan(touch, event);
		return true;
	}
	if (m_touchID != -1)
		return false;

	this->setStoredUndoObject(NULL);
	CCKeyboardDispatcher* keyboard = CCDirector::sharedDirector()->getKeyboardDispatcher();

	if (!m_spaceHeld && !keyboard->getShiftKeyPressed()
		&& (m_freeMoveEnabled || keyboard->getControlKeyPressed() || keyboard->getCommandKeyPressed())
		&& m_editMode == kEditModeEdit) {
		m_justSelected = false;
		m_dragObject = NULL;
		CCPoint local = m_editorLayer->getGameLayer()->convertToNodeSpace(m_touchStart);

		if (keyboard->getAltKeyPressed() && (m_selectedObject || m_selectedObjects->count() != 0)) {
			this->onDuplicate(NULL);
			m_duplicatedOnTouch = true;
		}

		if (m_selectedObjects->count() != 0) {
			this->findSnapObject(local, 0.0f);
		}
		else if (!m_selectedObject) {
			m_clickedOnTouch = true;
			this->clickOnPosition(m_touchStart);
			if (m_justSelected)
				m_dragObject = m_selectedObject;
		}
		else {
			CCArray* objects = m_editorLayer->objectsAtPosition(local);
			for (unsigned int i = 0; i < objects->count(); i++) {
				GameObject* obj = (GameObject*)objects->objectAtIndex(i);
				if (obj->getM_ID() == m_selectedObject->getM_ID()) {
					m_dragObject = obj;
					break;
				}
			}
			if (!m_dragObject && (!m_selectedObject || !m_swipeEnabled)) {
				m_clickedOnTouch = true;
				this->clickOnPosition(m_touchStart);
				if (m_justSelected)
					m_dragObject = m_selectedObject;
			}
		}

		if (m_dragObject) {
			m_dragging = true;
			m_dragStartPos = m_dragObject->getPosition();
		}
		m_lastTouchPos = local;

		if (!m_duplicatedOnTouch) {
			if (m_selectedObjects->count() != 0)
				this->setStoredUndoObject(UndoObject::createWithTransformObjects(m_selectedObjects, kUndoCommandTransform));
			else
				this->setStoredUndoObject(UndoObject::create(m_selectedObject, kUndoCommandTransform));
		}
	}

	if (!m_spaceHeld && (m_swipeEnabled || keyboard->getShiftKeyPressed()) && m_editMode == kEditModeEdit) {
		m_swipeSelecting = true;
		m_swipeEnd = m_touchStart;
	}

	m_swipeOrShift = m_swipeEnabled || keyboard->getShiftKeyPressed();
	m_movedOnTouch = false;
	m_touchID = touch->getID();
	return true;
}

// 0x2d10d0
void EditorUI::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	if (touch->getID() == m_rotationTouchID) {
		m_rotationControl->ccTouchMoved(touch, event);
		return;
	}
	if (touch->getID() == m_scaleTouchID) {
		m_scaleControl->ccTouchMoved(touch, event);
		return;
	}
	if (m_editorLayer->getPlayerState() == 1)
		return;
	if (touch->getID() != m_touchID)
		return;

	CCPoint touchPos = this->getTouchPoint(touch, event);

	if (m_dragging) {
		if (!m_isDragging) {
			if (!(fabsf(ccpDistance(touchPos, m_touchStart)) >= 4.0f))
				return;
			m_isDragging = true;
		}
		touchPos = m_editorLayer->getGameLayer()->convertToNodeSpace(touchPos);
		if (touchPos.equals(m_lastTouchPos))
			return;

		if (!m_movedOnTouch && m_dragObject && GameManager::sharedState()->getGameVariable("0008") && this->shouldSnap(m_dragObject))
			m_dragObject->setColor(ccc3(255, 155, 50));
		m_movedOnTouch = true;

		CCPoint offset = touchPos - m_lastTouchPos;
		if (m_selectedObjects->count() == 0) {
			this->moveObject(m_selectedObject, offset);
		}
		else {
			for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
				this->moveObject((GameObject*)m_selectedObjects->objectAtIndex(i), offset);
		}
		m_lastTouchPos = touchPos;

		m_pivotPoint = m_pivotPoint + offset;
		if (m_rotationControl->isVisible())
			m_rotationControl->setPosition(m_rotationControl->getPosition() + offset);
		else if (m_scaleControl->isVisible())
			m_scaleControl->setPosition(m_scaleControl->getPosition() + offset);
		return;
	}

	if (!m_spaceHeld && (m_swipeEnabled || CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed())) {
		CCPoint pos = this->getTouchPoint(touch, event);
		if (m_editMode == kEditModeEdit) {
			m_swipeEnd = pos;
			return;
		}
		pos = this->getGridSnappedPos(pos);
		m_lastSwipeGridPos = pos;
		this->clickOnPosition(this->getTouchPoint(touch, event));
		return;
	}

	if (!m_isScrolling) {
		if (fabsf(ccpDistance(touchPos, m_touchStart)) >= 20.0f) {
			m_lastTouchPos = touchPos;
			m_isScrolling = true;
		}
		return;
	}

	CCPoint offset = touchPos - m_lastTouchPos;
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	gameLayer->setPosition(gameLayer->getPosition() + offset);
	this->constrainGameLayerPosition();
	m_lastTouchPos = touchPos;
	this->updateSlider();
}

// 0x2d5880
void EditorUI::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (touch->getID() == m_rotationTouchID) {
		m_rotationTouchID = -1;
		m_rotationControl->ccTouchEnded(touch, event);
		return;
	}
	if (touch->getID() == m_scaleTouchID) {
		m_scaleTouchID = -1;
		m_scaleControl->ccTouchEnded(touch, event);
		return;
	}
	if (m_editorLayer->getPlayerState() == 1) {
		this->playerTouchEnded(touch, event);
		return;
	}
	if (touch->getID() != m_touchID)
		return;
	m_touchID = -1;

	if (m_dragging && m_movedOnTouch && m_dragObject) {
		CCPoint snapOffset = CCPointZero;
		CCPoint touchPos = this->getTouchPoint(touch, event);
		CCPoint local = m_editorLayer->getGameLayer()->convertToNodeSpace(touchPos);

		if (GameManager::sharedState()->getGameVariable("0008") && m_dragObject
			&& this->shouldSnap(m_dragObject) && !touchPos.equals(m_touchStart)) {
			CCPoint snapped = this->getGridSnappedPos(local);
			CCPoint offset = this->applySpecialOffset(this->getRelativeOffset(m_dragObject), m_dragObject, snapped);
			snapped = snapped + offset;
			CCPoint oldPos = m_dragObject->getPosition();
			m_dragObject->setPosition(snapped);
			snapOffset = snapped - oldPos;

			for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
				GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
				if (obj->getM_ID() != m_dragObject->getM_ID())
					this->moveObject(obj, snapOffset);
			}
			m_pivotPoint = m_pivotPoint + snapOffset;
			if (m_rotationControl->isVisible())
				m_rotationControl->setPosition(m_rotationControl->getPosition() + snapOffset);
			else if (m_scaleControl->isVisible())
				m_scaleControl->setPosition(m_scaleControl->getPosition() + snapOffset);
		}

		if (m_dragObject->getPosition().equals(m_dragStartPos))
			m_duplicatedOnTouch = true;
		m_dragObject->getPosition() - m_dragStartPos; // result unused in the binary
		if (!m_duplicatedOnTouch && m_storedUndoObject) {
			m_editorLayer->addToUndoList(m_storedUndoObject, false);
			this->setStoredUndoObject(NULL);
		}
		this->tryUpdateTimeMarkers();
	}
	else if (m_swipeSelecting) {
		CCLayer* gameLayer = m_editorLayer->getGameLayer();
		CCPoint start = gameLayer->convertToNodeSpace(m_touchStart);
		CCPoint end = gameLayer->convertToNodeSpace(m_swipeEnd);
		CCRect rect(MIN(end.x, start.x), MIN(end.y, start.y), fabsf(start.x - end.x), fabsf(start.y - end.y));
		if (8.0f > ccpDistance(m_touchStart, this->getTouchPoint(touch, event))) {
			GameObject* obj = this->getCycledObject(m_editorLayer->objectsAtPosition(end), false);
			if (obj) {
				this->createUndoSelectObject(false);
				this->selectObjects(CCArray::createWithObject(obj));
			}
		}
		else {
			this->selectObjectsInRect(rect);
		}
	}
	else if (m_isScrolling) {
		m_isScrolling = false;
	}
	else {
		float dist = ccpDistance(m_touchStart, this->getTouchPoint(touch, event));
		if (!m_swipeOrShift || 20.0f > dist) {
			if (m_editMode == kEditModeEdit) {
				CCPoint local = m_editorLayer->getGameLayer()->convertToNodeSpace(m_touchStart);
				if (!m_dragObject || !m_clickedOnTouch) {
					GameObject* obj = this->getCycledObject(m_editorLayer->objectsAtPosition(local), false);
					if (obj) {
						this->createUndoSelectObject(false);
						this->selectObject(obj);
					}
				}
			}
			else {
				this->clickOnPosition(m_touchStart);
			}
		}
	}

	if (m_dragObject) {
		if (m_dragging && m_movedOnTouch) {
			if (m_dragObject->getIsSelected())
				m_dragObject->selectObject(ccc3(0, 255, 0));
			else
				m_dragObject->deselectObject();
		}
		m_dragObject = NULL;
	}
	m_swipeOrShift = false;
	m_swipeSelecting = false;
	m_dragging = false;
	m_duplicatedOnTouch = false;
	m_lastSwipeGridPos = CCPointZero;
	m_movedOnTouch = false;
	m_clickedOnTouch = false;
	m_lastTouchStart = m_touchStart;
	m_isDragging = false;
	this->updateButtons();
	m_selectIndex++;
	m_snapPositions->removeAllObjects();
}

// 0x2c2ef0
void EditorUI::setupCreateMenu()
{
	m_selectedObjectKey = 0;
	m_selectedTab = -1;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_createButtonArray = CCArray::create();
	m_createButtonArray->retain();
	m_customObjectButtons = CCArray::create();
	m_customObjectButtons->retain();
	m_createButtonBars = CCArray::create();
	m_createButtonBars->retain();
	m_tabsArray = CCArray::create();
	m_tabsArray->retain();

	m_tabsMenu = CCMenu::create();
	this->addChild(m_tabsMenu, 100);

	// buttons per row / rows of the create bars
	int cols = GameManager::sharedState()->getIntGameVariable("0049");
	int rows = GameManager::sharedState()->getIntGameVariable("0050");
	if (cols <= 5) {
		GameManager::sharedState()->setIntGameVariable("0049", 6);
		cols = 6;
	}
	if (rows <= 1) {
		GameManager::sharedState()->setIntGameVariable("0050", 2);
		rows = 2;
	}

	// first frame of every tab, used as the tab icon ("custom" gets a "C" label glyph)
	CCArray* tabIcons = CCArray::create();
	CCArray* btns = CCArray::create();
	CCPoint barPos = ccp(winSize.width * 0.5f - 5.0f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight - 6.0f);

	EditButtonBar* bar;
	CCNode* spacer;

	// tab 0
	tabIcons->addObject(CCString::create("square_01_001.png"));
	btns->addObject(this->getCreateBtn(1, 4));
	btns->addObject(this->getCreateBtn(83, 4));
	btns->addObject(this->getCreateBtn(2, 4));
	btns->addObject(this->getCreateBtn(3, 4));
	btns->addObject(this->getCreateBtn(4, 4));
	btns->addObject(this->getCreateBtn(5, 4));
	btns->addObject(this->getCreateBtn(502, 4));
	btns->addObject(this->getCreateBtn(6, 4));
	btns->addObject(this->getCreateBtn(7, 4));
	btns->addObject(this->getCreateBtn(69, 4));
	btns->addObject(this->getCreateBtn(70, 4));
	btns->addObject(this->getCreateBtn(71, 4));
	btns->addObject(this->getCreateBtn(72, 4));
	btns->addObject(this->getCreateBtn(73, 4));
	btns->addObject(this->getCreateBtn(74, 4));
	btns->addObject(this->getCreateBtn(75, 4));
	btns->addObject(this->getCreateBtn(76, 4));
	btns->addObject(this->getCreateBtn(77, 4));
	btns->addObject(this->getCreateBtn(78, 4));
	btns->addObject(this->getCreateBtn(80, 4));
	btns->addObject(this->getCreateBtn(81, 4));
	btns->addObject(this->getCreateBtn(82, 4));
	btns->addObject(this->getCreateBtn(90, 4));
	btns->addObject(this->getCreateBtn(91, 4));
	btns->addObject(this->getCreateBtn(92, 4));
	btns->addObject(this->getCreateBtn(93, 4));
	btns->addObject(this->getCreateBtn(94, 4));
	btns->addObject(this->getCreateBtn(95, 4));
	btns->addObject(this->getCreateBtn(96, 4));
	btns->addObject(this->getCreateBtn(116, 4));
	btns->addObject(this->getCreateBtn(117, 4));
	btns->addObject(this->getCreateBtn(118, 4));
	btns->addObject(this->getCreateBtn(119, 4));
	btns->addObject(this->getCreateBtn(120, 4));
	btns->addObject(this->getCreateBtn(121, 4));
	btns->addObject(this->getCreateBtn(122, 4));
	btns->addObject(this->getCreateBtn(207, 4));
	btns->addObject(this->getCreateBtn(208, 4));
	btns->addObject(this->getCreateBtn(209, 4));
	btns->addObject(this->getCreateBtn(210, 4));
	btns->addObject(this->getCreateBtn(211, 4));
	btns->addObject(this->getCreateBtn(212, 4));
	btns->addObject(this->getCreateBtn(213, 4));
	btns->addObject(this->getCreateBtn(247, 4));
	btns->addObject(this->getCreateBtn(248, 4));
	btns->addObject(this->getCreateBtn(249, 4));
	btns->addObject(this->getCreateBtn(250, 4));
	btns->addObject(this->getCreateBtn(251, 4));
	btns->addObject(this->getCreateBtn(252, 4));
	btns->addObject(this->getCreateBtn(253, 4));
	btns->addObject(this->getCreateBtn(254, 4));
	btns->addObject(this->getCreateBtn(255, 4));
	btns->addObject(this->getCreateBtn(256, 4));
	btns->addObject(this->getCreateBtn(257, 4));
	btns->addObject(this->getCreateBtn(258, 4));
	btns->addObject(this->getCreateBtn(259, 4));
	btns->addObject(this->getCreateBtn(260, 4));
	btns->addObject(this->getCreateBtn(261, 4));
	btns->addObject(this->getCreateBtn(263, 4));
	btns->addObject(this->getCreateBtn(264, 4));
	btns->addObject(this->getCreateBtn(265, 4));
	btns->addObject(this->getCreateBtn(266, 4));
	btns->addObject(this->getCreateBtn(267, 4));
	btns->addObject(this->getCreateBtn(268, 4));
	btns->addObject(this->getCreateBtn(269, 4));
	btns->addObject(this->getCreateBtn(270, 4));
	btns->addObject(this->getCreateBtn(271, 4));
	btns->addObject(this->getCreateBtn(272, 4));
	btns->addObject(this->getCreateBtn(273, 4));
	btns->addObject(this->getCreateBtn(274, 4));
	btns->addObject(this->getCreateBtn(275, 4));
	btns->addObject(this->getCreateBtn(1142, 4));
	btns->addObject(this->getCreateBtn(1140, 4));
	btns->addObject(this->getCreateBtn(1141, 4));
	btns->addObject(this->getCreateBtn(1143, 4));
	btns->addObject(this->getCreateBtn(1144, 4));
	btns->addObject(this->getCreateBtn(1149, 4));
	btns->addObject(this->getCreateBtn(1145, 4));
	btns->addObject(this->getCreateBtn(1146, 4));
	btns->addObject(this->getCreateBtn(1147, 4));
	btns->addObject(this->getCreateBtn(1153, 4));
	btns->addObject(this->getCreateBtn(1148, 4));
	btns->addObject(this->getCreateBtn(1150, 4));
	btns->addObject(this->getCreateBtn(1151, 4));
	btns->addObject(this->getCreateBtn(1152, 4));
	btns->addObject(this->getCreateBtn(476, 4));
	btns->addObject(this->getCreateBtn(477, 4));
	btns->addObject(this->getCreateBtn(478, 4));
	btns->addObject(this->getCreateBtn(479, 4));
	btns->addObject(this->getCreateBtn(480, 4));
	btns->addObject(this->getCreateBtn(481, 4));
	btns->addObject(this->getCreateBtn(482, 4));
	btns->addObject(this->getCreateBtn(485, 4));
	btns->addObject(this->getCreateBtn(486, 4));
	btns->addObject(this->getCreateBtn(487, 4));
	btns->addObject(this->getCreateBtn(488, 4));
	btns->addObject(this->getCreateBtn(489, 4));
	btns->addObject(this->getCreateBtn(490, 4));
	btns->addObject(this->getCreateBtn(491, 4));
	btns->addObject(this->getCreateBtn(644, 4));
	btns->addObject(this->getCreateBtn(650, 4));
	btns->addObject(this->getCreateBtn(641, 4));
	btns->addObject(this->getCreateBtn(1075, 4));
	btns->addObject(this->getCreateBtn(646, 4));
	btns->addObject(this->getCreateBtn(642, 4));
	btns->addObject(this->getCreateBtn(739, 4));
	btns->addObject(this->getCreateBtn(643, 4));
	btns->addObject(this->getCreateBtn(645, 4));
	btns->addObject(this->getCreateBtn(647, 4));
	btns->addObject(this->getCreateBtn(648, 4));
	btns->addObject(this->getCreateBtn(649, 4));
	btns->addObject(this->getCreateBtn(1077, 4));
	btns->addObject(this->getCreateBtn(1298, 4));
	btns->addObject(this->getCreateBtn(1076, 4));
	btns->addObject(this->getCreateBtn(658, 4));
	btns->addObject(this->getCreateBtn(722, 4));
	btns->addObject(this->getCreateBtn(659, 4));
	btns->addObject(this->getCreateBtn(734, 4));
	btns->addObject(this->getCreateBtn(752, 4));
	btns->addObject(this->getCreateBtn(753, 4));
	btns->addObject(this->getCreateBtn(754, 4));
	btns->addObject(this->getCreateBtn(755, 4));
	btns->addObject(this->getCreateBtn(756, 4));
	btns->addObject(this->getCreateBtn(757, 4));
	btns->addObject(this->getCreateBtn(758, 4));
	btns->addObject(this->getCreateBtn(759, 4));
	btns->addObject(this->getCreateBtn(903, 4));
	btns->addObject(this->getCreateBtn(904, 4));
	btns->addObject(this->getCreateBtn(905, 4));
	btns->addObject(this->getCreateBtn(911, 4));
	btns->addObject(this->getCreateBtn(1045, 4));
	btns->addObject(this->getCreateBtn(1046, 4));
	btns->addObject(this->getCreateBtn(1294, 4));
	btns->addObject(this->getCreateBtn(1295, 4));
	btns->addObject(this->getCreateBtn(952, 4));
	btns->addObject(this->getCreateBtn(953, 4));
	btns->addObject(this->getCreateBtn(954, 4));
	btns->addObject(this->getCreateBtn(955, 4));
	btns->addObject(this->getCreateBtn(956, 4));
	btns->addObject(this->getCreateBtn(957, 4));
	btns->addObject(this->getCreateBtn(958, 4));
	btns->addObject(this->getCreateBtn(959, 4));
	btns->addObject(this->getCreateBtn(974, 4));
	btns->addObject(this->getCreateBtn(975, 4));
	btns->addObject(this->getCreateBtn(976, 4));
	btns->addObject(this->getCreateBtn(977, 4));
	btns->addObject(this->getCreateBtn(1047, 4));
	btns->addObject(this->getCreateBtn(1048, 4));
	btns->addObject(this->getCreateBtn(1296, 4));
	btns->addObject(this->getCreateBtn(1297, 4));
	btns->addObject(this->getCreateBtn(1299, 4));
	btns->addObject(this->getCreateBtn(1300, 4));
	btns->addObject(this->getCreateBtn(1301, 4));
	btns->addObject(this->getCreateBtn(1302, 4));
	btns->addObject(this->getCreateBtn(1303, 4));
	btns->addObject(this->getCreateBtn(1304, 4));
	btns->addObject(this->getCreateBtn(1162, 4));
	btns->addObject(this->getCreateBtn(1163, 4));
	btns->addObject(this->getCreateBtn(1164, 4));
	btns->addObject(this->getCreateBtn(1165, 4));
	btns->addObject(this->getCreateBtn(1166, 4));
	btns->addObject(this->getCreateBtn(1167, 4));
	btns->addObject(this->getCreateBtn(1168, 4));
	btns->addObject(this->getCreateBtn(1169, 4));
	btns->addObject(this->getCreateBtn(1170, 4));
	btns->addObject(this->getCreateBtn(1171, 4));
	btns->addObject(this->getCreateBtn(1172, 4));
	btns->addObject(this->getCreateBtn(1173, 4));
	btns->addObject(this->getCreateBtn(1174, 4));
	btns->addObject(this->getCreateBtn(1175, 4));
	btns->addObject(this->getCreateBtn(1176, 4));
	btns->addObject(this->getCreateBtn(1177, 4));
	btns->addObject(this->getCreateBtn(1178, 4));
	btns->addObject(this->getCreateBtn(1179, 4));
	btns->addObject(this->getCreateBtn(1180, 4));
	btns->addObject(this->getCreateBtn(1181, 4));
	btns->addObject(this->getCreateBtn(1182, 4));
	btns->addObject(this->getCreateBtn(1183, 4));
	btns->addObject(this->getCreateBtn(1184, 4));
	btns->addObject(this->getCreateBtn(1185, 4));
	btns->addObject(this->getCreateBtn(1186, 4));
	btns->addObject(this->getCreateBtn(1322, 4));
	btns->addObject(this->getCreateBtn(1191, 4));
	btns->addObject(this->getCreateBtn(1192, 4));
	btns->addObject(this->getCreateBtn(1193, 4));
	btns->addObject(this->getCreateBtn(1197, 4));
	btns->addObject(this->getCreateBtn(1196, 4));
	btns->addObject(this->getCreateBtn(1194, 4));
	btns->addObject(this->getCreateBtn(1195, 4));
	btns->addObject(this->getCreateBtn(807, 4));
	btns->addObject(this->getCreateBtn(808, 4));
	btns->addObject(this->getCreateBtn(809, 4));
	btns->addObject(this->getCreateBtn(810, 4));
	btns->addObject(this->getCreateBtn(811, 4));
	btns->addObject(this->getCreateBtn(812, 4));
	btns->addObject(this->getCreateBtn(813, 4));
	btns->addObject(this->getCreateBtn(814, 4));
	btns->addObject(this->getCreateBtn(815, 4));
	btns->addObject(this->getCreateBtn(816, 4));
	btns->addObject(this->getCreateBtn(817, 4));
	btns->addObject(this->getCreateBtn(818, 4));
	btns->addObject(this->getCreateBtn(819, 4));
	btns->addObject(this->getCreateBtn(820, 4));
	btns->addObject(this->getCreateBtn(821, 4));
	btns->addObject(this->getCreateBtn(822, 4));
	btns->addObject(this->getCreateBtn(823, 4));
	btns->addObject(this->getCreateBtn(824, 4));
	btns->addObject(this->getCreateBtn(825, 4));
	btns->addObject(this->getCreateBtn(1082, 4));
	btns->addObject(this->getCreateBtn(1100, 4));
	btns->addObject(this->getCreateBtn(1083, 4));
	btns->addObject(this->getCreateBtn(1101, 4));
	btns->addObject(this->getCreateBtn(1084, 4));
	btns->addObject(this->getCreateBtn(1102, 4));
	btns->addObject(this->getCreateBtn(1085, 4));
	btns->addObject(this->getCreateBtn(1103, 4));
	btns->addObject(this->getCreateBtn(1086, 4));
	btns->addObject(this->getCreateBtn(1104, 4));
	btns->addObject(this->getCreateBtn(1088, 4));
	btns->addObject(this->getCreateBtn(1105, 4));
	btns->addObject(this->getCreateBtn(1089, 4));
	btns->addObject(this->getCreateBtn(1106, 4));
	btns->addObject(this->getCreateBtn(1087, 4));
	btns->addObject(this->getCreateBtn(1090, 4));
	btns->addObject(this->getCreateBtn(1099, 4));
	btns->addObject(this->getCreateBtn(841, 4));
	btns->addObject(this->getCreateBtn(1112, 4));
	btns->addObject(this->getCreateBtn(842, 4));
	btns->addObject(this->getCreateBtn(1113, 4));
	btns->addObject(this->getCreateBtn(843, 4));
	btns->addObject(this->getCreateBtn(844, 4));
	btns->addObject(this->getCreateBtn(1114, 4));
	btns->addObject(this->getCreateBtn(845, 4));
	btns->addObject(this->getCreateBtn(1115, 4));
	btns->addObject(this->getCreateBtn(846, 4));
	btns->addObject(this->getCreateBtn(1116, 4));
	btns->addObject(this->getCreateBtn(847, 4));
	btns->addObject(this->getCreateBtn(1117, 4));
	btns->addObject(this->getCreateBtn(848, 4));
	btns->addObject(this->getCreateBtn(1118, 4));
	btns->addObject(this->getCreateBtn(867, 4));
	btns->addObject(this->getCreateBtn(868, 4));
	btns->addObject(this->getCreateBtn(869, 4));
	btns->addObject(this->getCreateBtn(870, 4));
	btns->addObject(this->getCreateBtn(871, 4));
	btns->addObject(this->getCreateBtn(872, 4));
	btns->addObject(this->getCreateBtn(1266, 4));
	btns->addObject(this->getCreateBtn(1267, 4));
	btns->addObject(this->getCreateBtn(873, 4));
	btns->addObject(this->getCreateBtn(874, 4));
	btns->addObject(this->getCreateBtn(880, 4));
	btns->addObject(this->getCreateBtn(881, 4));
	btns->addObject(this->getCreateBtn(882, 4));
	btns->addObject(this->getCreateBtn(883, 4));
	btns->addObject(this->getCreateBtn(884, 4));
	btns->addObject(this->getCreateBtn(885, 4));
	btns->addObject(this->getCreateBtn(1062, 4));
	btns->addObject(this->getCreateBtn(1159, 4));
	btns->addObject(this->getCreateBtn(1160, 4));
	btns->addObject(this->getCreateBtn(1161, 4));
	btns->addObject(this->getCreateBtn(890, 4));
	btns->addObject(this->getCreateBtn(1247, 4));
	btns->addObject(this->getCreateBtn(1277, 4));
	btns->addObject(this->getCreateBtn(1278, 4));
	btns->addObject(this->getCreateBtn(1248, 4));
	btns->addObject(this->getCreateBtn(1279, 4));
	btns->addObject(this->getCreateBtn(1249, 4));
	btns->addObject(this->getCreateBtn(1280, 4));
	btns->addObject(this->getCreateBtn(1250, 4));
	btns->addObject(this->getCreateBtn(1281, 4));
	btns->addObject(this->getCreateBtn(1251, 4));
	btns->addObject(this->getCreateBtn(1252, 4));
	btns->addObject(this->getCreateBtn(1253, 4));
	btns->addObject(this->getCreateBtn(1282, 4));
	btns->addObject(this->getCreateBtn(1254, 4));
	btns->addObject(this->getCreateBtn(1283, 4));
	btns->addObject(this->getCreateBtn(1255, 4));
	btns->addObject(this->getCreateBtn(1284, 4));
	btns->addObject(this->getCreateBtn(1285, 4));
	btns->addObject(this->getCreateBtn(1286, 4));
	btns->addObject(this->getCreateBtn(1287, 4));
	btns->addObject(this->getCreateBtn(1288, 4));
	btns->addObject(this->getCreateBtn(1289, 4));
	btns->addObject(this->getCreateBtn(1290, 4));
	btns->addObject(this->getCreateBtn(927, 4));
	btns->addObject(this->getCreateBtn(928, 4));
	btns->addObject(this->getCreateBtn(929, 4));
	btns->addObject(this->getCreateBtn(930, 4));
	btns->addObject(this->getCreateBtn(931, 4));
	btns->addObject(this->getCreateBtn(932, 4));
	btns->addObject(this->getCreateBtn(933, 4));
	btns->addObject(this->getCreateBtn(934, 4));
	btns->addObject(this->getCreateBtn(935, 4));
	btns->addObject(this->getCreateBtn(1229, 4));
	btns->addObject(this->getCreateBtn(1230, 4));
	btns->addObject(this->getCreateBtn(1238, 4));
	btns->addObject(this->getCreateBtn(1231, 4));
	btns->addObject(this->getCreateBtn(1232, 4));
	btns->addObject(this->getCreateBtn(1233, 4));
	btns->addObject(this->getCreateBtn(1234, 4));
	btns->addObject(this->getCreateBtn(1237, 4));
	btns->addObject(this->getCreateBtn(1235, 4));
	btns->addObject(this->getCreateBtn(1236, 4));
	btns->addObject(this->getCreateBtn(1239, 4));
	btns->addObject(this->getCreateBtn(1240, 4));
	bar = EditButtonBar::create(btns, barPos, 0, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 1
	tabIcons->addObject(CCString::create("plank_01_001.png"));
	btns->addObject(this->getCreateBtn(40, 4));
	btns->addObject(this->getCreateBtn(369, 4));
	btns->addObject(this->getCreateBtn(370, 4));
	btns->addObject(this->getCreateBtn(195, 4));
	btns->addObject(this->getCreateBtn(196, 4));
	btns->addObject(this->getCreateBtn(215, 4));
	btns->addObject(this->getCreateBtn(220, 4));
	btns->addObject(this->getCreateBtn(219, 4));
	btns->addObject(this->getCreateBtn(146, 5));
	btns->addObject(this->getCreateBtn(147, 5));
	btns->addObject(this->getCreateBtn(206, 5));
	btns->addObject(this->getCreateBtn(204, 5));
	btns->addObject(this->getCreateBtn(673, 5));
	btns->addObject(this->getCreateBtn(674, 5));
	btns->addObject(this->getCreateBtn(62, 4));
	btns->addObject(this->getCreateBtn(66, 4));
	btns->addObject(this->getCreateBtn(65, 4));
	btns->addObject(this->getCreateBtn(68, 4));
	btns->addObject(this->getCreateBtn(63, 4));
	btns->addObject(this->getCreateBtn(64, 4));
	btns->addObject(this->getCreateBtn(170, 4));
	btns->addObject(this->getCreateBtn(171, 4));
	btns->addObject(this->getCreateBtn(172, 4));
	btns->addObject(this->getCreateBtn(192, 4));
	btns->addObject(this->getCreateBtn(173, 4));
	btns->addObject(this->getCreateBtn(194, 4));
	btns->addObject(this->getCreateBtn(174, 4));
	btns->addObject(this->getCreateBtn(175, 4));
	btns->addObject(this->getCreateBtn(176, 4));
	btns->addObject(this->getCreateBtn(197, 4));
	btns->addObject(this->getCreateBtn(143, 4));
	btns->addObject(this->getCreateBtn(653, 4));
	btns->addObject(this->getCreateBtn(724, 4));
	btns->addObject(this->getCreateBtn(654, 4));
	btns->addObject(this->getCreateBtn(736, 4));
	btns->addObject(this->getCreateBtn(657, 4));
	btns->addObject(this->getCreateBtn(656, 4));
	btns->addObject(this->getCreateBtn(723, 4));
	btns->addObject(this->getCreateBtn(655, 4));
	btns->addObject(this->getCreateBtn(735, 4));
	btns->addObject(this->getCreateBtn(769, 4));
	btns->addObject(this->getCreateBtn(770, 4));
	btns->addObject(this->getCreateBtn(967, 4));
	btns->addObject(this->getCreateBtn(968, 4));
	btns->addObject(this->getCreateBtn(1078, 4));
	btns->addObject(this->getCreateBtn(1079, 4));
	btns->addObject(this->getCreateBtn(1080, 4));
	btns->addObject(this->getCreateBtn(1081, 4));
	btns->addObject(this->getCreateBtn(1095, 4));
	btns->addObject(this->getCreateBtn(1110, 4));
	btns->addObject(this->getCreateBtn(1096, 4));
	btns->addObject(this->getCreateBtn(1097, 4));
	btns->addObject(this->getCreateBtn(1098, 4));
	btns->addObject(this->getCreateBtn(1111, 4));
	btns->addObject(this->getCreateBtn(850, 4));
	btns->addObject(this->getCreateBtn(853, 4));
	btns->addObject(this->getCreateBtn(854, 4));
	btns->addObject(this->getCreateBtn(855, 4));
	btns->addObject(this->getCreateBtn(856, 4));
	btns->addObject(this->getCreateBtn(857, 4));
	btns->addObject(this->getCreateBtn(859, 4));
	btns->addObject(this->getCreateBtn(861, 4));
	btns->addObject(this->getCreateBtn(862, 4));
	btns->addObject(this->getCreateBtn(863, 4));
	btns->addObject(this->getCreateBtn(891, 4));
	btns->addObject(this->getCreateBtn(893, 4));
	btns->addObject(this->getCreateBtn(894, 4));
	bar = EditButtonBar::create(btns, barPos, 1, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 2
	tabIcons->addObject(CCString::create("blockOutline_01_001.png"));
	btns->addObject(this->getCreateBtn(467, 4));
	btns->addObject(this->getCreateBtn(468, 4));
	btns->addObject(this->getCreateBtn(469, 4));
	btns->addObject(this->getCreateBtn(470, 4));
	btns->addObject(this->getCreateBtn(471, 4));
	btns->addObject(this->getCreateBtn(665, 4));
	btns->addObject(this->getCreateBtn(666, 4));
	btns->addObject(this->getCreateBtn(472, 4));
	btns->addObject(this->getCreateBtn(473, 4));
	btns->addObject(this->getCreateBtn(474, 4));
	btns->addObject(this->getCreateBtn(661, 4));
	btns->addObject(this->getCreateBtn(662, 4));
	btns->addObject(this->getCreateBtn(663, 4));
	btns->addObject(this->getCreateBtn(664, 4));
	btns->addObject(this->getCreateBtn(1154, 4));
	btns->addObject(this->getCreateBtn(1155, 4));
	btns->addObject(this->getCreateBtn(1156, 4));
	btns->addObject(this->getCreateBtn(1157, 4));
	btns->addObject(this->getCreateBtn(1158, 4));
	btns->addObject(this->getCreateBtn(475, 4));
	btns->addObject(this->getCreateBtn(1210, 4));
	btns->addObject(this->getCreateBtn(1202, 4));
	btns->addObject(this->getCreateBtn(1203, 4));
	btns->addObject(this->getCreateBtn(1204, 4));
	btns->addObject(this->getCreateBtn(1209, 4));
	btns->addObject(this->getCreateBtn(1205, 4));
	btns->addObject(this->getCreateBtn(1206, 4));
	btns->addObject(this->getCreateBtn(1207, 4));
	btns->addObject(this->getCreateBtn(1208, 4));
	btns->addObject(this->getCreateBtn(1227, 4));
	btns->addObject(this->getCreateBtn(1220, 4));
	btns->addObject(this->getCreateBtn(1221, 4));
	btns->addObject(this->getCreateBtn(1222, 4));
	btns->addObject(this->getCreateBtn(1226, 4));
	btns->addObject(this->getCreateBtn(1223, 4));
	btns->addObject(this->getCreateBtn(1224, 4));
	btns->addObject(this->getCreateBtn(1225, 4));
	btns->addObject(this->getCreateBtn(1260, 4));
	btns->addObject(this->getCreateBtn(1261, 4));
	btns->addObject(this->getCreateBtn(1262, 4));
	btns->addObject(this->getCreateBtn(1263, 4));
	btns->addObject(this->getCreateBtn(1264, 4));
	btns->addObject(this->getCreateBtn(1265, 4));
	bar = EditButtonBar::create(btns, barPos, 2, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 3
	tabIcons->addObject(CCString::create("triangle_a_02_001.png"));
	btns->addObject(this->getCreateBtn(289, 4));
	btns->addObject(this->getCreateBtn(291, 4));
	btns->addObject(this->getCreateBtn(299, 4));
	btns->addObject(this->getCreateBtn(301, 4));
	btns->addObject(this->getCreateBtn(305, 4));
	btns->addObject(this->getCreateBtn(307, 4));
	btns->addObject(this->getCreateBtn(309, 4));
	btns->addObject(this->getCreateBtn(311, 4));
	btns->addObject(this->getCreateBtn(315, 4));
	btns->addObject(this->getCreateBtn(317, 4));
	btns->addObject(this->getCreateBtn(321, 4));
	btns->addObject(this->getCreateBtn(323, 4));
	btns->addObject(this->getCreateBtn(324, 4));
	btns->addObject(this->getCreateBtn(325, 4));
	btns->addObject(this->getCreateBtn(358, 4));
	btns->addObject(this->getCreateBtn(294, 4));
	btns->addObject(this->getCreateBtn(295, 4));
	btns->addObject(this->getCreateBtn(296, 4));
	btns->addObject(this->getCreateBtn(297, 4));
	btns->addObject(this->getCreateBtn(326, 4));
	btns->addObject(this->getCreateBtn(327, 4));
	btns->addObject(this->getCreateBtn(328, 4));
	btns->addObject(this->getCreateBtn(329, 4));
	btns->addObject(this->getCreateBtn(331, 4));
	btns->addObject(this->getCreateBtn(333, 4));
	btns->addObject(this->getCreateBtn(337, 4));
	btns->addObject(this->getCreateBtn(339, 4));
	btns->addObject(this->getCreateBtn(343, 4));
	btns->addObject(this->getCreateBtn(345, 4));
	btns->addObject(this->getCreateBtn(349, 4));
	btns->addObject(this->getCreateBtn(351, 4));
	btns->addObject(this->getCreateBtn(353, 4));
	btns->addObject(this->getCreateBtn(355, 4));
	btns->addObject(this->getCreateBtn(483, 4));
	btns->addObject(this->getCreateBtn(484, 4));
	btns->addObject(this->getCreateBtn(492, 4));
	btns->addObject(this->getCreateBtn(493, 4));
	btns->addObject(this->getCreateBtn(651, 4));
	btns->addObject(this->getCreateBtn(652, 4));
	btns->addObject(this->getCreateBtn(709, 4));
	btns->addObject(this->getCreateBtn(710, 4));
	btns->addObject(this->getCreateBtn(726, 4));
	btns->addObject(this->getCreateBtn(727, 4));
	btns->addObject(this->getCreateBtn(711, 4));
	btns->addObject(this->getCreateBtn(712, 4));
	btns->addObject(this->getCreateBtn(728, 4));
	btns->addObject(this->getCreateBtn(729, 4));
	btns->addObject(this->getCreateBtn(762, 4));
	btns->addObject(this->getCreateBtn(763, 4));
	btns->addObject(this->getCreateBtn(764, 4));
	btns->addObject(this->getCreateBtn(765, 4));
	btns->addObject(this->getCreateBtn(766, 4));
	btns->addObject(this->getCreateBtn(1033, 4));
	btns->addObject(this->getCreateBtn(1034, 4));
	btns->addObject(this->getCreateBtn(1035, 4));
	btns->addObject(this->getCreateBtn(1036, 4));
	btns->addObject(this->getCreateBtn(1041, 4));
	btns->addObject(this->getCreateBtn(1042, 4));
	btns->addObject(this->getCreateBtn(771, 4));
	btns->addObject(this->getCreateBtn(772, 4));
	btns->addObject(this->getCreateBtn(773, 4));
	btns->addObject(this->getCreateBtn(774, 4));
	btns->addObject(this->getCreateBtn(775, 4));
	btns->addObject(this->getCreateBtn(960, 4));
	btns->addObject(this->getCreateBtn(961, 4));
	btns->addObject(this->getCreateBtn(964, 4));
	btns->addObject(this->getCreateBtn(965, 4));
	btns->addObject(this->getCreateBtn(966, 4));
	btns->addObject(this->getCreateBtn(1037, 4));
	btns->addObject(this->getCreateBtn(1038, 4));
	btns->addObject(this->getCreateBtn(1039, 4));
	btns->addObject(this->getCreateBtn(1040, 4));
	btns->addObject(this->getCreateBtn(1043, 4));
	btns->addObject(this->getCreateBtn(1044, 4));
	btns->addObject(this->getCreateBtn(969, 4));
	btns->addObject(this->getCreateBtn(970, 4));
	btns->addObject(this->getCreateBtn(971, 4));
	btns->addObject(this->getCreateBtn(972, 4));
	btns->addObject(this->getCreateBtn(973, 4));
	btns->addObject(this->getCreateBtn(1305, 4));
	btns->addObject(this->getCreateBtn(1306, 4));
	btns->addObject(this->getCreateBtn(1307, 4));
	btns->addObject(this->getCreateBtn(1308, 4));
	btns->addObject(this->getCreateBtn(1309, 4));
	spacer = CCNode::create();
	spacer->setTag(0);
	btns->addObject(spacer);
	btns->addObject(this->getCreateBtn(681, 4));
	btns->addObject(this->getCreateBtn(682, 4));
	btns->addObject(this->getCreateBtn(683, 4));
	btns->addObject(this->getCreateBtn(684, 4));
	btns->addObject(this->getCreateBtn(685, 4));
	btns->addObject(this->getCreateBtn(686, 4));
	btns->addObject(this->getCreateBtn(687, 4));
	btns->addObject(this->getCreateBtn(688, 4));
	btns->addObject(this->getCreateBtn(689, 4));
	btns->addObject(this->getCreateBtn(690, 4));
	btns->addObject(this->getCreateBtn(691, 4));
	btns->addObject(this->getCreateBtn(692, 4));
	btns->addObject(this->getCreateBtn(693, 4));
	btns->addObject(this->getCreateBtn(694, 4));
	btns->addObject(this->getCreateBtn(695, 4));
	btns->addObject(this->getCreateBtn(696, 4));
	btns->addObject(this->getCreateBtn(697, 4));
	btns->addObject(this->getCreateBtn(698, 4));
	btns->addObject(this->getCreateBtn(699, 4));
	btns->addObject(this->getCreateBtn(700, 4));
	btns->addObject(this->getCreateBtn(701, 4));
	btns->addObject(this->getCreateBtn(702, 4));
	btns->addObject(this->getCreateBtn(703, 4));
	btns->addObject(this->getCreateBtn(704, 4));
	btns->addObject(this->getCreateBtn(705, 4));
	btns->addObject(this->getCreateBtn(706, 4));
	btns->addObject(this->getCreateBtn(707, 4));
	btns->addObject(this->getCreateBtn(708, 4));
	btns->addObject(this->getCreateBtn(713, 4));
	btns->addObject(this->getCreateBtn(714, 4));
	btns->addObject(this->getCreateBtn(730, 4));
	btns->addObject(this->getCreateBtn(731, 4));
	btns->addObject(this->getCreateBtn(715, 4));
	btns->addObject(this->getCreateBtn(716, 4));
	btns->addObject(this->getCreateBtn(732, 4));
	btns->addObject(this->getCreateBtn(733, 4));
	btns->addObject(this->getCreateBtn(1187, 4));
	btns->addObject(this->getCreateBtn(1188, 4));
	btns->addObject(this->getCreateBtn(1189, 4));
	btns->addObject(this->getCreateBtn(1190, 4));
	btns->addObject(this->getCreateBtn(1325, 4));
	btns->addObject(this->getCreateBtn(1326, 4));
	btns->addObject(this->getCreateBtn(1198, 4));
	btns->addObject(this->getCreateBtn(1199, 4));
	btns->addObject(this->getCreateBtn(1200, 4));
	btns->addObject(this->getCreateBtn(1201, 4));
	btns->addObject(this->getCreateBtn(826, 4));
	btns->addObject(this->getCreateBtn(827, 4));
	btns->addObject(this->getCreateBtn(828, 4));
	btns->addObject(this->getCreateBtn(829, 4));
	btns->addObject(this->getCreateBtn(830, 4));
	btns->addObject(this->getCreateBtn(831, 4));
	btns->addObject(this->getCreateBtn(832, 4));
	btns->addObject(this->getCreateBtn(833, 4));
	btns->addObject(this->getCreateBtn(1091, 4));
	btns->addObject(this->getCreateBtn(1107, 4));
	btns->addObject(this->getCreateBtn(1092, 4));
	btns->addObject(this->getCreateBtn(1108, 4));
	btns->addObject(this->getCreateBtn(1093, 4));
	btns->addObject(this->getCreateBtn(1094, 4));
	btns->addObject(this->getCreateBtn(1109, 4));
	btns->addObject(this->getCreateBtn(877, 4));
	btns->addObject(this->getCreateBtn(878, 4));
	btns->addObject(this->getCreateBtn(888, 4));
	btns->addObject(this->getCreateBtn(889, 4));
	btns->addObject(this->getCreateBtn(895, 4));
	btns->addObject(this->getCreateBtn(896, 4));
	btns->addObject(this->getCreateBtn(1256, 4));
	btns->addObject(this->getCreateBtn(1257, 4));
	btns->addObject(this->getCreateBtn(1258, 4));
	btns->addObject(this->getCreateBtn(1259, 4));
	btns->addObject(this->getCreateBtn(1014, 4));
	btns->addObject(this->getCreateBtn(1015, 4));
	btns->addObject(this->getCreateBtn(1016, 4));
	btns->addObject(this->getCreateBtn(1017, 4));
	btns->addObject(this->getCreateBtn(1018, 4));
	bar = EditButtonBar::create(btns, barPos, 3, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 4
	tabIcons->addObject(CCString::create("spike_01_001.png"));
	btns->addObject(this->getCreateBtn(8, 4));
	btns->addObject(this->getCreateBtn(39, 4));
	btns->addObject(this->getCreateBtn(103, 4));
	btns->addObject(this->getCreateBtn(392, 4));
	btns->addObject(this->getCreateBtn(216, 4));
	btns->addObject(this->getCreateBtn(217, 4));
	btns->addObject(this->getCreateBtn(218, 4));
	btns->addObject(this->getCreateBtn(458, 4));
	btns->addObject(this->getCreateBtn(144, 5));
	btns->addObject(this->getCreateBtn(205, 5));
	btns->addObject(this->getCreateBtn(145, 5));
	btns->addObject(this->getCreateBtn(459, 5));
	btns->addObject(this->getCreateBtn(177, 4));
	btns->addObject(this->getCreateBtn(178, 4));
	btns->addObject(this->getCreateBtn(179, 4));
	btns->addObject(this->getCreateBtn(191, 4));
	btns->addObject(this->getCreateBtn(198, 4));
	btns->addObject(this->getCreateBtn(199, 4));
	btns->addObject(this->getCreateBtn(393, 4));
	btns->addObject(this->getCreateBtn(9, 4));
	btns->addObject(this->getCreateBtn(61, 4));
	btns->addObject(this->getCreateBtn(243, 4));
	btns->addObject(this->getCreateBtn(244, 4));
	btns->addObject(this->getCreateBtn(135, 4));
	btns->addObject(this->getCreateBtn(363, 4));
	btns->addObject(this->getCreateBtn(364, 4));
	btns->addObject(this->getCreateBtn(365, 4));
	btns->addObject(this->getCreateBtn(366, 4));
	btns->addObject(this->getCreateBtn(367, 4));
	btns->addObject(this->getCreateBtn(368, 4));
	btns->addObject(this->getCreateBtn(421, 4));
	btns->addObject(this->getCreateBtn(422, 4));
	btns->addObject(this->getCreateBtn(768, 4));
	btns->addObject(this->getCreateBtn(446, 4));
	btns->addObject(this->getCreateBtn(447, 4));
	btns->addObject(this->getCreateBtn(667, 4));
	btns->addObject(this->getCreateBtn(720, 4));
	btns->addObject(this->getCreateBtn(989, 4));
	btns->addObject(this->getCreateBtn(991, 4));
	bar = EditButtonBar::create(btns, barPos, 4, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 5
	tabIcons->addObject(CCString::create("persp_outline_01_001.png"));
	btns->addObject(this->getCreateBtn(506, 4));
	btns->addObject(this->getCreateBtn(507, 4));
	btns->addObject(this->getCreateBtn(508, 4));
	btns->addObject(this->getCreateBtn(509, 4));
	btns->addObject(this->getCreateBtn(510, 4));
	btns->addObject(this->getCreateBtn(511, 4));
	btns->addObject(this->getCreateBtn(512, 4));
	btns->addObject(this->getCreateBtn(513, 4));
	btns->addObject(this->getCreateBtn(514, 4));
	btns->addObject(this->getCreateBtn(515, 4));
	btns->addObject(this->getCreateBtn(516, 4));
	btns->addObject(this->getCreateBtn(517, 4));
	btns->addObject(this->getCreateBtn(518, 4));
	btns->addObject(this->getCreateBtn(519, 4));
	btns->addObject(this->getCreateBtn(520, 4));
	btns->addObject(this->getCreateBtn(521, 4));
	btns->addObject(this->getCreateBtn(522, 4));
	btns->addObject(this->getCreateBtn(523, 4));
	btns->addObject(this->getCreateBtn(524, 4));
	btns->addObject(this->getCreateBtn(525, 4));
	btns->addObject(this->getCreateBtn(526, 4));
	btns->addObject(this->getCreateBtn(527, 4));
	btns->addObject(this->getCreateBtn(528, 4));
	btns->addObject(this->getCreateBtn(529, 4));
	btns->addObject(this->getCreateBtn(530, 4));
	btns->addObject(this->getCreateBtn(531, 4));
	btns->addObject(this->getCreateBtn(532, 4));
	btns->addObject(this->getCreateBtn(533, 4));
	btns->addObject(this->getCreateBtn(534, 4));
	btns->addObject(this->getCreateBtn(535, 4));
	btns->addObject(this->getCreateBtn(536, 4));
	btns->addObject(this->getCreateBtn(537, 4));
	btns->addObject(this->getCreateBtn(538, 4));
	btns->addObject(this->getCreateBtn(539, 4));
	btns->addObject(this->getCreateBtn(540, 4));
	btns->addObject(this->getCreateBtn(541, 4));
	btns->addObject(this->getCreateBtn(542, 4));
	btns->addObject(this->getCreateBtn(543, 4));
	btns->addObject(this->getCreateBtn(544, 4));
	btns->addObject(this->getCreateBtn(545, 4));
	btns->addObject(this->getCreateBtn(546, 4));
	btns->addObject(this->getCreateBtn(547, 4));
	btns->addObject(this->getCreateBtn(548, 4));
	btns->addObject(this->getCreateBtn(549, 4));
	btns->addObject(this->getCreateBtn(550, 4));
	btns->addObject(this->getCreateBtn(551, 4));
	btns->addObject(this->getCreateBtn(552, 4));
	btns->addObject(this->getCreateBtn(553, 4));
	btns->addObject(this->getCreateBtn(554, 4));
	btns->addObject(this->getCreateBtn(555, 4));
	btns->addObject(this->getCreateBtn(556, 4));
	btns->addObject(this->getCreateBtn(557, 4));
	btns->addObject(this->getCreateBtn(558, 4));
	btns->addObject(this->getCreateBtn(559, 4));
	btns->addObject(this->getCreateBtn(560, 4));
	btns->addObject(this->getCreateBtn(561, 4));
	btns->addObject(this->getCreateBtn(562, 4));
	btns->addObject(this->getCreateBtn(563, 4));
	btns->addObject(this->getCreateBtn(564, 4));
	btns->addObject(this->getCreateBtn(565, 4));
	btns->addObject(this->getCreateBtn(566, 4));
	btns->addObject(this->getCreateBtn(567, 4));
	btns->addObject(this->getCreateBtn(568, 4));
	btns->addObject(this->getCreateBtn(569, 4));
	btns->addObject(this->getCreateBtn(570, 4));
	btns->addObject(this->getCreateBtn(571, 4));
	btns->addObject(this->getCreateBtn(572, 4));
	btns->addObject(this->getCreateBtn(573, 4));
	btns->addObject(this->getCreateBtn(574, 4));
	btns->addObject(this->getCreateBtn(575, 4));
	btns->addObject(this->getCreateBtn(576, 4));
	btns->addObject(this->getCreateBtn(577, 4));
	btns->addObject(this->getCreateBtn(578, 4));
	btns->addObject(this->getCreateBtn(579, 4));
	btns->addObject(this->getCreateBtn(580, 4));
	btns->addObject(this->getCreateBtn(581, 4));
	btns->addObject(this->getCreateBtn(582, 4));
	btns->addObject(this->getCreateBtn(583, 4));
	btns->addObject(this->getCreateBtn(584, 4));
	btns->addObject(this->getCreateBtn(585, 4));
	btns->addObject(this->getCreateBtn(586, 4));
	btns->addObject(this->getCreateBtn(902, 4));
	btns->addObject(this->getCreateBtn(587, 4));
	btns->addObject(this->getCreateBtn(588, 4));
	btns->addObject(this->getCreateBtn(589, 4));
	btns->addObject(this->getCreateBtn(590, 4));
	btns->addObject(this->getCreateBtn(591, 4));
	btns->addObject(this->getCreateBtn(592, 4));
	btns->addObject(this->getCreateBtn(593, 4));
	btns->addObject(this->getCreateBtn(594, 4));
	btns->addObject(this->getCreateBtn(595, 4));
	btns->addObject(this->getCreateBtn(596, 4));
	btns->addObject(this->getCreateBtn(597, 4));
	btns->addObject(this->getCreateBtn(598, 4));
	btns->addObject(this->getCreateBtn(599, 4));
	btns->addObject(this->getCreateBtn(600, 4));
	btns->addObject(this->getCreateBtn(601, 4));
	btns->addObject(this->getCreateBtn(602, 4));
	btns->addObject(this->getCreateBtn(603, 4));
	btns->addObject(this->getCreateBtn(604, 4));
	btns->addObject(this->getCreateBtn(605, 4));
	btns->addObject(this->getCreateBtn(606, 4));
	btns->addObject(this->getCreateBtn(607, 4));
	btns->addObject(this->getCreateBtn(608, 4));
	btns->addObject(this->getCreateBtn(609, 4));
	btns->addObject(this->getCreateBtn(610, 4));
	btns->addObject(this->getCreateBtn(611, 4));
	btns->addObject(this->getCreateBtn(612, 4));
	btns->addObject(this->getCreateBtn(613, 4));
	btns->addObject(this->getCreateBtn(614, 4));
	btns->addObject(this->getCreateBtn(615, 4));
	btns->addObject(this->getCreateBtn(616, 4));
	btns->addObject(this->getCreateBtn(617, 4));
	btns->addObject(this->getCreateBtn(618, 4));
	btns->addObject(this->getCreateBtn(619, 4));
	btns->addObject(this->getCreateBtn(620, 4));
	btns->addObject(this->getCreateBtn(621, 4));
	btns->addObject(this->getCreateBtn(622, 4));
	btns->addObject(this->getCreateBtn(623, 4));
	btns->addObject(this->getCreateBtn(624, 4));
	btns->addObject(this->getCreateBtn(625, 4));
	btns->addObject(this->getCreateBtn(626, 4));
	btns->addObject(this->getCreateBtn(627, 4));
	btns->addObject(this->getCreateBtn(628, 4));
	btns->addObject(this->getCreateBtn(629, 4));
	btns->addObject(this->getCreateBtn(630, 4));
	btns->addObject(this->getCreateBtn(631, 4));
	btns->addObject(this->getCreateBtn(632, 4));
	btns->addObject(this->getCreateBtn(633, 4));
	btns->addObject(this->getCreateBtn(634, 4));
	btns->addObject(this->getCreateBtn(635, 4));
	btns->addObject(this->getCreateBtn(636, 4));
	btns->addObject(this->getCreateBtn(637, 4));
	btns->addObject(this->getCreateBtn(638, 4));
	btns->addObject(this->getCreateBtn(639, 4));
	btns->addObject(this->getCreateBtn(640, 4));
	btns->addObject(this->getCreateBtn(943, 4));
	btns->addObject(this->getCreateBtn(944, 4));
	btns->addObject(this->getCreateBtn(945, 4));
	btns->addObject(this->getCreateBtn(946, 4));
	btns->addObject(this->getCreateBtn(947, 4));
	btns->addObject(this->getCreateBtn(948, 4));
	btns->addObject(this->getCreateBtn(949, 4));
	btns->addObject(this->getCreateBtn(950, 4));
	btns->addObject(this->getCreateBtn(951, 4));
	btns->addObject(this->getCreateBtn(1024, 4));
	btns->addObject(this->getCreateBtn(1025, 4));
	btns->addObject(this->getCreateBtn(1026, 4));
	btns->addObject(this->getCreateBtn(1027, 4));
	btns->addObject(this->getCreateBtn(1028, 4));
	btns->addObject(this->getCreateBtn(1029, 4));
	btns->addObject(this->getCreateBtn(1030, 4));
	btns->addObject(this->getCreateBtn(1031, 4));
	btns->addObject(this->getCreateBtn(1032, 4));
	btns->addObject(this->getCreateBtn(980, 4));
	btns->addObject(this->getCreateBtn(981, 4));
	btns->addObject(this->getCreateBtn(982, 4));
	btns->addObject(this->getCreateBtn(983, 4));
	btns->addObject(this->getCreateBtn(984, 4));
	btns->addObject(this->getCreateBtn(985, 4));
	btns->addObject(this->getCreateBtn(986, 4));
	btns->addObject(this->getCreateBtn(987, 4));
	btns->addObject(this->getCreateBtn(988, 4));
	btns->addObject(this->getCreateBtn(1063, 4));
	btns->addObject(this->getCreateBtn(1064, 4));
	btns->addObject(this->getCreateBtn(1065, 4));
	btns->addObject(this->getCreateBtn(1066, 4));
	btns->addObject(this->getCreateBtn(1067, 4));
	btns->addObject(this->getCreateBtn(1068, 4));
	btns->addObject(this->getCreateBtn(1069, 4));
	btns->addObject(this->getCreateBtn(1070, 4));
	btns->addObject(this->getCreateBtn(1071, 4));
	bar = EditButtonBar::create(btns, barPos, 5, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 6
	tabIcons->addObject(CCString::create("ring_01_001.png"));
	btns->addObject(this->getCreateBtn(35, 4));
	btns->addObject(this->getCreateBtn(140, 4));
	btns->addObject(this->getCreateBtn(67, 4));
	btns->addObject(this->getCreateBtn(36, 4));
	btns->addObject(this->getCreateBtn(141, 4));
	btns->addObject(this->getCreateBtn(84, 4));
	btns->addObject(this->getCreateBtn(1022, 4));
	btns->addObject(this->getCreateBtn(10, 4));
	btns->addObject(this->getCreateBtn(11, 4));
	btns->addObject(this->getCreateBtn(12, 4));
	btns->addObject(this->getCreateBtn(13, 4));
	btns->addObject(this->getCreateBtn(47, 4));
	btns->addObject(this->getCreateBtn(111, 4));
	btns->addObject(this->getCreateBtn(660, 4));
	btns->addObject(this->getCreateBtn(745, 4));
	btns->addObject(this->getCreateBtn(45, 4));
	btns->addObject(this->getCreateBtn(46, 4));
	btns->addObject(this->getCreateBtn(99, 4));
	btns->addObject(this->getCreateBtn(101, 4));
	btns->addObject(this->getCreateBtn(286, 4));
	btns->addObject(this->getCreateBtn(287, 4));
	btns->addObject(this->getCreateBtn(747, 4));
	btns->addObject(this->getCreateBtn(200, 4));
	btns->addObject(this->getCreateBtn(201, 4));
	btns->addObject(this->getCreateBtn(202, 4));
	btns->addObject(this->getCreateBtn(203, 4));
	btns->addObject(this->getCreateBtn(1275, 4));
	btns->addObject(this->getCreateBtn(1276, 4));
	btns->addObject(this->getCreateBtn(1329, 4));
	btns->addObject(this->getCreateBtn(914, 4));
	btns->addObject(this->getCreateBtn(918, 4));
	btns->addObject(this->getCreateBtn(1327, 4));
	btns->addObject(this->getCreateBtn(1328, 4));
	btns->addObject(this->getCreateBtn(919, 4));
	btns->addObject(this->getCreateBtn(1050, 4));
	btns->addObject(this->getCreateBtn(1051, 4));
	btns->addObject(this->getCreateBtn(1052, 4));
	btns->addObject(this->getCreateBtn(1228, 4));
	btns->addObject(this->getCreateBtn(1053, 4));
	btns->addObject(this->getCreateBtn(1054, 4));
	btns->addObject(this->getCreateBtn(920, 4));
	btns->addObject(this->getCreateBtn(923, 4));
	btns->addObject(this->getCreateBtn(924, 4));
	btns->addObject(this->getCreateBtn(921, 4));
	bar = EditButtonBar::create(btns, barPos, 6, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 7
	tabIcons->addObject(CCString::create("d_spikes_01_001.png"));
	btns->addObject(this->getCreateBtn(18, 4));
	btns->addObject(this->getCreateBtn(19, 4));
	btns->addObject(this->getCreateBtn(20, 4));
	btns->addObject(this->getCreateBtn(21, 4));
	btns->addObject(this->getCreateBtn(48, 4));
	btns->addObject(this->getCreateBtn(49, 4));
	btns->addObject(this->getCreateBtn(113, 4));
	btns->addObject(this->getCreateBtn(114, 4));
	btns->addObject(this->getCreateBtn(115, 4));
	btns->addObject(this->getCreateBtn(157, 4));
	btns->addObject(this->getCreateBtn(158, 4));
	btns->addObject(this->getCreateBtn(159, 4));
	btns->addObject(this->getCreateBtn(227, 4));
	btns->addObject(this->getCreateBtn(228, 4));
	btns->addObject(this->getCreateBtn(242, 4));
	btns->addObject(this->getCreateBtn(419, 4));
	btns->addObject(this->getCreateBtn(420, 4));
	btns->addObject(this->getCreateBtn(767, 4));
	btns->addObject(this->getCreateBtn(448, 4));
	btns->addObject(this->getCreateBtn(449, 4));
	btns->addObject(this->getCreateBtn(450, 4));
	btns->addObject(this->getCreateBtn(451, 4));
	btns->addObject(this->getCreateBtn(452, 4));
	btns->addObject(this->getCreateBtn(1292, 5));
	btns->addObject(this->getCreateBtn(1010, 5));
	btns->addObject(this->getCreateBtn(1009, 5));
	btns->addObject(this->getCreateBtn(1271, 5));
	btns->addObject(this->getCreateBtn(1272, 5));
	btns->addObject(this->getCreateBtn(503, 5));
	btns->addObject(this->getCreateBtn(505, 5));
	btns->addObject(this->getCreateBtn(504, 5));
	btns->addObject(this->getCreateBtn(1273, 5));
	btns->addObject(this->getCreateBtn(1274, 5));
	btns->addObject(this->getCreateBtn(1291, 5));
	btns->addObject(this->getCreateBtn(1011, 5));
	btns->addObject(this->getCreateBtn(1013, 5));
	btns->addObject(this->getCreateBtn(1012, 5));
	btns->addObject(this->getCreateBtn(1269, 5));
	btns->addObject(this->getCreateBtn(1270, 5));
	btns->addObject(this->getCreateBtn(1293, 5));
	bar = EditButtonBar::create(btns, barPos, 7, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 8
	tabIcons->addObject(CCString::create("chain_01_001.png"));
	btns->addObject(this->getCreateBtn(41, 4));
	btns->addObject(this->getCreateBtn(110, 4));
	btns->addObject(this->getCreateBtn(106, 4));
	btns->addObject(this->getCreateBtn(107, 4));
	btns->addObject(this->getCreateBtn(498, 5));
	btns->addObject(this->getCreateBtn(499, 5));
	btns->addObject(this->getCreateBtn(129, 4));
	btns->addObject(this->getCreateBtn(130, 4));
	btns->addObject(this->getCreateBtn(131, 4));
	btns->addObject(this->getCreateBtn(128, 4));
	btns->addObject(this->getCreateBtn(123, 4));
	btns->addObject(this->getCreateBtn(124, 4));
	btns->addObject(this->getCreateBtn(125, 4));
	btns->addObject(this->getCreateBtn(126, 4));
	btns->addObject(this->getCreateBtn(127, 4));
	btns->addObject(this->getCreateBtn(134, 4));
	btns->addObject(this->getCreateBtn(190, 4));
	btns->addObject(this->getCreateBtn(151, 4));
	btns->addObject(this->getCreateBtn(152, 4));
	btns->addObject(this->getCreateBtn(153, 4));
	btns->addObject(this->getCreateBtn(225, 4));
	btns->addObject(this->getCreateBtn(226, 4));
	btns->addObject(this->getCreateBtn(500, 5));
	btns->addObject(this->getCreateBtn(501, 5));
	btns->addObject(this->getCreateBtn(229, 4));
	btns->addObject(this->getCreateBtn(230, 4));
	btns->addObject(this->getCreateBtn(237, 4));
	btns->addObject(this->getCreateBtn(238, 4));
	btns->addObject(this->getCreateBtn(239, 4));
	btns->addObject(this->getCreateBtn(240, 4));
	btns->addObject(this->getCreateBtn(241, 4));
	btns->addObject(this->getCreateBtn(231, 4));
	btns->addObject(this->getCreateBtn(232, 4));
	btns->addObject(this->getCreateBtn(283, 4));
	btns->addObject(this->getCreateBtn(284, 4));
	btns->addObject(this->getCreateBtn(285, 4));
	btns->addObject(this->getCreateBtn(279, 4));
	btns->addObject(this->getCreateBtn(280, 4));
	btns->addObject(this->getCreateBtn(233, 4));
	btns->addObject(this->getCreateBtn(281, 4));
	btns->addObject(this->getCreateBtn(282, 4));
	btns->addObject(this->getCreateBtn(234, 4));
	btns->addObject(this->getCreateBtn(235, 4));
	btns->addObject(this->getCreateBtn(277, 5));
	btns->addObject(this->getCreateBtn(278, 5));
	btns->addObject(this->getCreateBtn(245, 4));
	btns->addObject(this->getCreateBtn(246, 4));
	btns->addObject(this->getCreateBtn(906, 4));
	btns->addObject(this->getCreateBtn(414, 4));
	btns->addObject(this->getCreateBtn(406, 4));
	btns->addObject(this->getCreateBtn(407, 4));
	btns->addObject(this->getCreateBtn(408, 4));
	btns->addObject(this->getCreateBtn(907, 4));
	btns->addObject(this->getCreateBtn(908, 4));
	btns->addObject(this->getCreateBtn(909, 4));
	btns->addObject(this->getCreateBtn(910, 4));
	btns->addObject(this->getCreateBtn(940, 4));
	btns->addObject(this->getCreateBtn(941, 4));
	btns->addObject(this->getCreateBtn(942, 4));
	btns->addObject(this->getCreateBtn(409, 4));
	btns->addObject(this->getCreateBtn(410, 4));
	btns->addObject(this->getCreateBtn(411, 4));
	btns->addObject(this->getCreateBtn(412, 4));
	btns->addObject(this->getCreateBtn(413, 4));
	btns->addObject(this->getCreateBtn(453, 4));
	btns->addObject(this->getCreateBtn(454, 4));
	btns->addObject(this->getCreateBtn(455, 4));
	btns->addObject(this->getCreateBtn(456, 4));
	btns->addObject(this->getCreateBtn(457, 4));
	btns->addObject(this->getCreateBtn(1001, 4));
	btns->addObject(this->getCreateBtn(1002, 4));
	btns->addObject(this->getCreateBtn(1003, 4));
	btns->addObject(this->getCreateBtn(1004, 4));
	btns->addObject(this->getCreateBtn(1005, 4));
	btns->addObject(this->getCreateBtn(668, 4));
	btns->addObject(this->getCreateBtn(669, 4));
	btns->addObject(this->getCreateBtn(670, 4));
	btns->addObject(this->getCreateBtn(671, 4));
	btns->addObject(this->getCreateBtn(672, 4));
	btns->addObject(this->getCreateBtn(738, 4));
	btns->addObject(this->getCreateBtn(719, 5));
	btns->addObject(this->getCreateBtn(721, 5));
	btns->addObject(this->getCreateBtn(990, 5));
	btns->addObject(this->getCreateBtn(992, 5));
	btns->addObject(this->getCreateBtn(916, 4));
	btns->addObject(this->getCreateBtn(917, 4));
	btns->addObject(this->getCreateBtn(925, 4));
	btns->addObject(this->getCreateBtn(926, 4));
	btns->addObject(this->getCreateBtn(936, 4));
	btns->addObject(this->getCreateBtn(937, 4));
	btns->addObject(this->getCreateBtn(938, 4));
	btns->addObject(this->getCreateBtn(939, 4));
	btns->addObject(this->getCreateBtn(1120, 5));
	btns->addObject(this->getCreateBtn(1122, 5));
	btns->addObject(this->getCreateBtn(1123, 5));
	btns->addObject(this->getCreateBtn(1124, 5));
	btns->addObject(this->getCreateBtn(1125, 5));
	btns->addObject(this->getCreateBtn(1126, 5));
	btns->addObject(this->getCreateBtn(1127, 5));
	btns->addObject(this->getCreateBtn(1132, 5));
	btns->addObject(this->getCreateBtn(1133, 5));
	btns->addObject(this->getCreateBtn(1134, 5));
	btns->addObject(this->getCreateBtn(1135, 5));
	btns->addObject(this->getCreateBtn(1136, 5));
	btns->addObject(this->getCreateBtn(1137, 5));
	btns->addObject(this->getCreateBtn(1241, 5));
	btns->addObject(this->getCreateBtn(1242, 5));
	btns->addObject(this->getCreateBtn(1243, 5));
	btns->addObject(this->getCreateBtn(1244, 5));
	btns->addObject(this->getCreateBtn(1245, 5));
	btns->addObject(this->getCreateBtn(1246, 5));
	btns->addObject(this->getCreateBtn(1138, 5));
	btns->addObject(this->getCreateBtn(1139, 5));
	btns->addObject(this->getCreateBtn(1310, 4));
	btns->addObject(this->getCreateBtn(1311, 4));
	btns->addObject(this->getCreateBtn(1312, 4));
	btns->addObject(this->getCreateBtn(1313, 4));
	btns->addObject(this->getCreateBtn(1314, 4));
	btns->addObject(this->getCreateBtn(1315, 4));
	btns->addObject(this->getCreateBtn(1316, 4));
	btns->addObject(this->getCreateBtn(1317, 4));
	btns->addObject(this->getCreateBtn(1318, 4));
	btns->addObject(this->getCreateBtn(1319, 4));
	btns->addObject(this->getCreateBtn(1320, 4));
	bar = EditButtonBar::create(btns, barPos, 8, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 9
	tabIcons->addObject(CCString::create("d_ball_01_001.png"));
	btns->addObject(this->getCreateBtn(15, 4));
	btns->addObject(this->getCreateBtn(16, 4));
	btns->addObject(this->getCreateBtn(17, 4));
	btns->addObject(this->getCreateBtn(50, 4));
	btns->addObject(this->getCreateBtn(51, 4));
	btns->addObject(this->getCreateBtn(52, 4));
	btns->addObject(this->getCreateBtn(53, 4));
	btns->addObject(this->getCreateBtn(54, 4));
	btns->addObject(this->getCreateBtn(60, 4));
	btns->addObject(this->getCreateBtn(148, 4));
	btns->addObject(this->getCreateBtn(149, 4));
	btns->addObject(this->getCreateBtn(405, 4));
	btns->addObject(this->getCreateBtn(132, 4));
	btns->addObject(this->getCreateBtn(460, 4));
	btns->addObject(this->getCreateBtn(494, 4));
	btns->addObject(this->getCreateBtn(133, 4));
	btns->addObject(this->getCreateBtn(136, 4));
	btns->addObject(this->getCreateBtn(150, 4));
	btns->addObject(this->getCreateBtn(236, 4));
	btns->addObject(this->getCreateBtn(497, 4));
	btns->addObject(this->getCreateBtn(495, 4));
	btns->addObject(this->getCreateBtn(496, 4));
	bar = EditButtonBar::create(btns, barPos, 9, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 10
	tabIcons->addObject(CCString::create("sawblade_02_001.png"));
	btns->addObject(this->getCreateBtn(88, 4));
	btns->addObject(this->getCreateBtn(89, 4));
	btns->addObject(this->getCreateBtn(98, 4));
	btns->addObject(this->getCreateBtn(397, 4));
	btns->addObject(this->getCreateBtn(398, 4));
	btns->addObject(this->getCreateBtn(399, 4));
	btns->addObject(this->getCreateBtn(675, 4));
	btns->addObject(this->getCreateBtn(676, 4));
	btns->addObject(this->getCreateBtn(677, 4));
	btns->addObject(this->getCreateBtn(186, 4));
	btns->addObject(this->getCreateBtn(187, 4));
	btns->addObject(this->getCreateBtn(188, 4));
	btns->addObject(this->getCreateBtn(740, 5));
	btns->addObject(this->getCreateBtn(741, 5));
	btns->addObject(this->getCreateBtn(742, 5));
	btns->addObject(this->getCreateBtn(678, 4));
	btns->addObject(this->getCreateBtn(679, 4));
	btns->addObject(this->getCreateBtn(680, 4));
	btns->addObject(this->getCreateBtn(183, 4));
	btns->addObject(this->getCreateBtn(184, 4));
	btns->addObject(this->getCreateBtn(185, 4));
	btns->addObject(this->getCreateBtn(85, 4));
	btns->addObject(this->getCreateBtn(86, 4));
	btns->addObject(this->getCreateBtn(87, 4));
	btns->addObject(this->getCreateBtn(97, 4));
	btns->addObject(this->getCreateBtn(137, 4));
	btns->addObject(this->getCreateBtn(138, 4));
	btns->addObject(this->getCreateBtn(139, 4));
	btns->addObject(this->getCreateBtn(154, 4));
	btns->addObject(this->getCreateBtn(155, 4));
	btns->addObject(this->getCreateBtn(156, 4));
	btns->addObject(this->getCreateBtn(180, 4));
	btns->addObject(this->getCreateBtn(181, 4));
	btns->addObject(this->getCreateBtn(182, 4));
	btns->addObject(this->getCreateBtn(222, 4));
	btns->addObject(this->getCreateBtn(223, 4));
	btns->addObject(this->getCreateBtn(224, 4));
	btns->addObject(this->getCreateBtn(375, 4));
	btns->addObject(this->getCreateBtn(376, 4));
	btns->addObject(this->getCreateBtn(377, 4));
	btns->addObject(this->getCreateBtn(378, 4));
	btns->addObject(this->getCreateBtn(394, 4));
	btns->addObject(this->getCreateBtn(395, 4));
	btns->addObject(this->getCreateBtn(396, 4));
	btns->addObject(this->getCreateBtn(997, 4));
	btns->addObject(this->getCreateBtn(998, 4));
	btns->addObject(this->getCreateBtn(999, 4));
	btns->addObject(this->getCreateBtn(1000, 4));
	btns->addObject(this->getCreateBtn(1019, 4));
	btns->addObject(this->getCreateBtn(1020, 4));
	btns->addObject(this->getCreateBtn(1021, 4));
	btns->addObject(this->getCreateBtn(1055, 4));
	btns->addObject(this->getCreateBtn(1056, 4));
	btns->addObject(this->getCreateBtn(1057, 4));
	btns->addObject(this->getCreateBtn(1058, 4));
	btns->addObject(this->getCreateBtn(1059, 4));
	btns->addObject(this->getCreateBtn(1060, 4));
	btns->addObject(this->getCreateBtn(1061, 4));
	bar = EditButtonBar::create(btns, barPos, 10, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 11
	tabIcons->addObject(CCString::create("edit_eTintBGBtn_001.png"));
	btns->addObject(this->getCreateBtn(29, 4));
	btns->addObject(this->getCreateBtn(30, 4));
	btns->addObject(this->getCreateBtn(900, 4));
	btns->addObject(this->getCreateBtn(915, 4));
	btns->addObject(this->getCreateBtn(105, 4));
	btns->addObject(this->getCreateBtn(744, 4));
	btns->addObject(this->getCreateBtn(899, 4));
	btns->addObject(this->getCreateBtn(31, 4));
	btns->addObject(this->getCreateBtn(33, 4));
	btns->addObject(this->getCreateBtn(32, 4));
	btns->addObject(this->getCreateBtn(901, 4));
	btns->addObject(this->getCreateBtn(1006, 4));
	btns->addObject(this->getCreateBtn(1007, 4));
	btns->addObject(this->getCreateBtn(1049, 4));
	btns->addObject(this->getCreateBtn(1268, 4));
	btns->addObject(this->getCreateBtn(22, 4));
	btns->addObject(this->getCreateBtn(24, 4));
	btns->addObject(this->getCreateBtn(23, 4));
	btns->addObject(this->getCreateBtn(25, 4));
	btns->addObject(this->getCreateBtn(26, 4));
	btns->addObject(this->getCreateBtn(27, 4));
	btns->addObject(this->getCreateBtn(28, 4));
	btns->addObject(this->getCreateBtn(56, 4));
	btns->addObject(this->getCreateBtn(57, 4));
	btns->addObject(this->getCreateBtn(58, 4));
	btns->addObject(this->getCreateBtn(59, 4));
	bar = EditButtonBar::create(btns, barPos, 11, true, cols, rows);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 12: custom objects
	tabIcons->addObject(CCString::create("custom"));
	m_customTabBar = EditButtonBar::create(this->createCustomItems(), barPos, 12, true, cols, rows);
	this->addChild(m_customTabBar, 10);
	m_createButtonBars->addObject(m_customTabBar);
	btns->removeAllObjects();

	for (unsigned int i = 0; i < tabIcons->count(); i++) {
		const char* icon = ((CCString*)tabIcons->objectAtIndex(i))->getCString();

		CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_tabOff_001.png");
		CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_tabOn_001.png");
		offSprite->setScale(1.0f);
		onSprite->setScale(offSprite->getScale());

		float maxHeight = offSprite->getContentSize().height - 4.0f;
		float maxWidth = offSprite->getContentSize().width - 8.0f;

		CCSprite* offIcon;
		CCSprite* onIcon;
		if (std::string(icon) == std::string("custom")) {
			CCLabelBMFont* label = CCLabelBMFont::create("C", "bigFont.fnt");
			CCSprite* glyph = (CCSprite*)label->getChildren()->objectAtIndex(0);
			offIcon = CCSprite::createWithTexture(glyph->getTexture(), glyph->getTextureRect());
			onIcon = CCSprite::createWithTexture(glyph->getTexture(), glyph->getTextureRect());
		} else {
			offIcon = CCSprite::createWithSpriteFrameName(icon);
			onIcon = CCSprite::createWithSpriteFrameName(icon);
		}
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
	m_editorLayer->setGroupIDFilter(m_editorLayer->getLevel()->getLastBuildGroupID());
	this->updateCreateMenu(false);
}


// 0x2c1eb0
CreateMenuItem* EditorUI::getCreateBtn(int key, int bgType)
{
	const char* bgFrame = "GJ_button_01.png";
	switch (bgType) {
	case 2: bgFrame = "GJ_button_02.png"; break;
	case 3: bgFrame = "GJ_button_03.png"; break;
	case 4: bgFrame = "GJ_button_04.png"; break;
	case 5: bgFrame = "GJ_button_05.png"; break;
	case 6: bgFrame = "GJ_button_06.png"; break;
	}

	GameObject* obj;
	if (key == 914)
		obj = GameObject::createWithTexture(CCTextureCache::sharedTextureCache()->addImage("bigFont.png", false));
	else
		obj = GameObject::createWithKey(key);
	obj->customSetup();
	obj->addColorSprite();
	obj->setupCustomSprites();
	switch (key) {
	case 211:
	case 251:
	case 259:
	case 266:
	case 273:
		obj->setEditorSelected(true);
		break;
	case 914:
		obj->updateTextObject("A", true);
		break;
	case 1049:
		((EffectGameObject*)obj)->updateSpecialColor();
		break;
	}
	if (obj->isColorObject() && obj->getEditorSelected())
		obj->setColor(ccc3(200, 200, 255));

	ButtonSprite* btnSprite = ButtonSprite::create(obj, 32, 0, 32.0f, 1.0f, true, bgFrame, true);
	CreateMenuItem* btn = CreateMenuItem::create(btnSprite, NULL, this, menu_selector(EditorUI::onCreateButton));
	btn->setObjectFrame(obj->getFrame());
	btn->setObjectKey(key);
	btn->setScale(0.9f);
	btn->setOriginalScale(0.9f);
	m_createButtonArray->addObject(btn);

	if (obj->getColorSprite() && !obj->getLockColorAsChild()) {
		obj->addChild(obj->getColorSprite(), obj->getColorOnTop() ? 1 : -1);
		obj->getColorSprite()->setPosition(ccp(obj->getContentSize().width * 0.5f, obj->getContentSize().height * 0.5f));
		obj->getColorSprite()->setColor(ccc3(200, 200, 255));
		obj->getColorSprite()->setScale(1.0f);
	}
	return btn;
}

// 0x2c29a0
CreateMenuItem* EditorUI::getCreateMenuItemButton(CCSprite* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale, int buttonType, CCPoint offset)
{
	const char* bgFrame = "GJ_button_01.png";
	switch (buttonType) {
	case 2: bgFrame = "GJ_button_02.png"; break;
	case 3: bgFrame = "GJ_button_03.png"; break;
	case 4: bgFrame = "GJ_button_04.png"; break;
	case 5: bgFrame = "GJ_button_05.png"; break;
	case 6: bgFrame = "GJ_button_06.png"; break;
	}
	ButtonSprite* btnSprite = ButtonSprite::create(sprite, 32, 0, 32.0f, 1.0f, true, bgFrame, true);
	CreateMenuItem* btn = CreateMenuItem::create(btnSprite, NULL, this, selector);
	btn->setScale(scale);
	btn->setOriginalScale(scale);
	if (menu)
		menu->addChild(btn);
	btnSprite->updateSpriteOffset(offset);
	return btn;
}

// 0x23e6d0
void EditorUI::setupEditMenu()
{
	this->createMoveMenu();
	this->updateEditMenu();
}

// 0x23d4a0
void EditorUI::updateEditMenu()
{
	m_editButtonBar->setVisible(m_editMode == kEditModeEdit);
}

// 0x23d050
void EditorUI::selectBuildTab(int tab)
{
	// 1.93: outside build mode only the first call (m_selectedTab still -1) goes through
	if (m_selectedTab == tab || (m_editMode != kEditModeCreate && m_selectedTab != -1))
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

// 0x23d1c0
void EditorUI::onSelectBuildTab(CCObject* sender)
{
	this->selectBuildTab(((CCNode*)sender)->getTag());
}

// 0x2bb280
void EditorUI::updateCreateMenu(bool goToSelected)
{
	if (m_editMode != kEditModeCreate) {
		m_buttonBar->setVisible(false);
		m_tabsMenu->setVisible(false);
		return;
	}

	m_buttonBar->setVisible(true);
	m_tabsMenu->setVisible(true);

	for (int a = 0; a < 2; a++) {
		CCArray* buttons = a == 0 ? m_createButtonArray : m_customObjectButtons;
		for (unsigned int i = 0; i < buttons->count(); i++)
			this->enableButton((CreateMenuItem*)buttons->objectAtIndex(i));
	}

	for (int a = 0; a < 2; a++) {
		CCArray* buttons = a == 0 ? m_createButtonArray : m_customObjectButtons;
		for (unsigned int i = 0; i < buttons->count(); i++) {
			CreateMenuItem* btn = (CreateMenuItem*)buttons->objectAtIndex(i);
			if (btn->getObjectKey() == m_selectedObjectKey) {
				this->disableButton(btn);
				if (goToSelected) {
					this->selectBuildTab(btn->getTab());
					m_buttonBar->goToPage(btn->getPage());
				}
				return;
			}
		}
	}
}

// 0x23d370
void EditorUI::onCreateButton(CCObject* sender)
{
	int key = ((CreateMenuItem*)sender)->getObjectKey();
	m_selectedObjectKey = m_selectedObjectKey == key ? 0 : key;
	this->updateCreateMenu(false);
	this->updateGridNodeSize();
}

// 0x2b74e0
void EditorUI::enableButton(CreateMenuItem* btn)
{
	ButtonSprite* sprite = (ButtonSprite*)btn->getNormalImage();
	if (sprite->getBGSprite())
		sprite->getBGSprite()->setColor(ccc3(255, 255, 255));
	else if (sprite->getBGImage())
		sprite->getBGImage()->setColor(ccc3(255, 255, 255));

	if (btn->getObjectKey() < 0)
		return;
	GameObject* obj = (GameObject*)sprite->getBtnSprite();
	ccColor3B color = ccc3(255, 255, 255);
	if (obj->isColorObject() && obj->getEditorSelected()) {
		color = ccc3(200, 200, 255);
	}
	else {
		int key = obj->getObjectKey();
		if (key >= 918 && (key <= 919 || (unsigned int)(key - 1327) <= 1))
			color = ccc3(0, 0, 0);
	}
	obj->setObjectColor(color);
	obj->setChildColor(ccc3(200, 200, 255));
}

// 0x2b7630
void EditorUI::disableButton(CreateMenuItem* btn)
{
	ButtonSprite* sprite = (ButtonSprite*)btn->getNormalImage();
	if (sprite->getBGSprite())
		sprite->getBGSprite()->setColor(ccc3(127, 127, 127));
	else if (sprite->getBGImage())
		sprite->getBGImage()->setColor(ccc3(127, 127, 127));

	if (btn->getObjectKey() < 0)
		return;
	GameObject* obj = (GameObject*)sprite->getBtnSprite();
	ccColor3B color = ccc3(127, 127, 127);
	ccColor3B childColor = ccc3(100, 100, 127);
	if (obj->isColorObject() && obj->getEditorSelected())
		color = childColor;
	obj->setObjectColor(color);
	obj->setChildColor(childColor);
}

// 0x23d5f0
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

// 0x23d4f0
void EditorUI::resetUI()
{
	((CCSprite*)m_deleteModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_deleteBtn_001.png"));
	((CCSprite*)m_buildModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_buildBtn_001.png"));
	((CCSprite*)m_editModeBtn->getNormalImage())->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("edit_editBtn_001.png"));

	this->updateDeleteMenu();
	this->updateCreateMenu(false);
	this->updateEditMenu();
	this->updateGridNodeSize();
}

// 0x1d97a0
// 0x23b060
void EditorUI::toggleGuideButton()
{
	if (m_selectedObject) {
		int key = m_selectedObject->getObjectKey();
		if (key == 13 || key == 47 || key == 111 || (key >= 200 && key <= 203) || key == 660) {
			m_guideToggle->setVisible(true);
			m_guideToggle->toggle(!m_selectedObject->getEditorSelected());
			return;
		}
	}

	m_guideToggle->setVisible(false);
}

// 0x23af20 (no caller in 1.8; m_percentLabel is never created)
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

// 0x23cea0
void EditorUI::keyBackClicked()
{
	this->onPause(NULL);
}

// 0x2b6780
void EditorUI::onSettings(CCObject* sender)
{
	LevelSettingsLayer* layer = LevelSettingsLayer::create(m_editorLayer->getLevelSettings(), m_editorLayer);
	layer->setDelegate(m_editorLayer);
	layer->show();
}

// 0x23a240
void EditorUI::draw()
{
	if (m_swipeSelecting) {
		ccDrawColor4B(0, 255, 0, 255);
		ccDrawRect(m_touchStart, m_swipeEnd);
	}
}

// 0x2bd7f0 (empty in 2.011)
void EditorUI::colorSelectClosed(ccColor3B color)
{
}

// 0x1da8d0
// 0x23bdc0
void EditorUI::showDeleteConfirmation()
{
	FLAlertLayer::create(this, "Delete All", "Are you sure you want to <cr>Delete</c> all objects? (<cy>This action cannot be undone</c>)", "Cancel", "Yes", 300.0f)->show();
}

// 0x2cf980
void EditorUI::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (layer->getTag() == 122) {
		m_errorAlertShown = false;
		return;
	}
	if (btn2)
		this->onDeleteAll(NULL);
}

// 0x1dbc40
// 0x239d00
void EditorUI::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

// 0x239b60
void EditorUI::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	this->ccTouchEnded(touch, event);
}

// 0x2bb5c0
void EditorUI::onToggleGuide(CCObject* sender)
{
	if (!m_selectedObject)
		return;

	m_selectedObject->setEditorSelected(!m_selectedObject->getEditorSelected());
	m_guideToggle->toggle(!m_selectedObject->getEditorSelected());

	int key = m_selectedObject->getObjectKey();
	if (key == 13 || key == 47 || key == 111 || key == 660) {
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
		m_updateTimeMarkers = true;
		this->tryUpdateTimeMarkers();
	}
}

// 0x2cf0d0
void EditorUI::onCopy(CCObject* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;
	if (m_selectedObject && m_selectedObject->getObjectKey() == 749)
		return;

	CCArray* objects;
	if (m_selectedObjects->count() == 0) {
		objects = CCArray::create();
		objects->addObject(m_selectedObject);
	}
	else {
		objects = m_selectedObjects;
	}
	m_clipboard = this->copyObjects(objects);
	this->updateButtons();
}

// 0x2bafb0 (teleport exits (749) are left out)
std::string EditorUI::copyObjects(CCArray* objects)
{
	std::string str = "";
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if (obj->getObjectKey() == 749)
			continue;
		str += obj->getSaveString();
		str += ";";
	}
	return str;
}

// 0x2b6d90
void EditorUI::editGroup(CCObject* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;
	SetGroupIDLayer* layer = SetGroupIDLayer::create(m_selectedObject, m_selectedObjects);
	layer->setNextFreeGroupID(m_editorLayer->getNextFreeGroupID());
	layer->show();
}

// 0x23e710
void EditorUI::updateGroupIDLabel()
{
	int group = m_editorLayer->getGroupIDFilter();
	const char* str = "All";
	if (group >= 0)
		str = CCString::createWithFormat("%i", group)->getCString();
	m_groupIDLabel->setString(str);
}

// 0x23e800
void EditorUI::onGroupUp(CCObject* sender)
{
	m_editorLayer->setGroupIDFilter(m_editorLayer->getGroupIDFilter() + 1);
	this->updateGroupIDLabel();
}

// 0x23e790
void EditorUI::onGroupDown(CCObject* sender)
{
	int group = m_editorLayer->getGroupIDFilter() - 1;
	m_editorLayer->setGroupIDFilter(group < 0 ? -1 : group);
	this->updateGroupIDLabel();
}

// 0x23ad40
void EditorUI::updateGridNodeSize(int key)
{
	m_gridSize = ObjectToolbox::sharedState()->gridNodeSizeForKey(key);
	m_editorLayer->getGridLayer()->setActiveGridNodeSize(m_gridSize);
}

// 0x23adb0 (create mode: the selected build button; otherwise the selection, while every selected object has the same size)
void EditorUI::updateGridNodeSize()
{
	if (m_editMode == kEditModeCreate) {
		this->updateGridNodeSize(m_selectedObjectKey);
		return;
	}
	if (m_selectedObject) {
		this->updateGridNodeSize(m_selectedObject->getObjectKey());
		return;
	}
	if (m_selectedObjects->count() == 0) {
		this->updateGridNodeSize(-1);
		return;
	}

	float size = -1.0f;
	int key = 0;
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
		float objSize = ObjectToolbox::sharedState()->gridNodeSizeForKey(obj->getObjectKey());
		if (size == -1.0f) {
			key = obj->getObjectKey();
			size = objSize;
		}
		else if (size != objSize) {
			return;
		}
		this->updateGridNodeSize(key);
	}
}

// 0x2bdad0 (object positions stay inside x 1..90000, y -90..1890)
CCPoint EditorUI::getLimitedPosition(CCPoint pos)
{
	pos.x = pos.x > 1.0f ? MIN(pos.x, 90000.0f) : 1.0f;
	pos.y = pos.y > -90.0f ? MIN(pos.y, 1890.0f) : -90.0f;
	return pos;
}

// 0x23c900
void EditorUI::songStateChanged()
{
	this->updatePlaybackBtn();
}

// 0x2d0020
GameObject* EditorUI::onCreateObject(int key)
{
	CCPoint pos = this->getGridSnappedPos(m_clickPos);
	CCPoint snappedPos = pos;
	// keep the whole grid cell inside the level area
	float half = m_gridSize * 0.5f;
	pos.x = MIN(MAX(0.0f + half, pos.x), 90000.0f - half);
	pos.y = MIN(MAX(-90.0f, pos.y), 1890.0f - half);

	CCPoint offset = this->offsetForKey(key);
	CCPoint checkPos;
	bool flipX = false;
	bool flipY = false;
	float rotation = 0.0f;

	// placing the same object as the selected one copies its flip/rotation
	if (m_selectedObject && key == m_selectedObject->getObjectKey()) {
		flipX = m_selectedObject->isFlipX();
		flipY = m_selectedObject->isFlipY();
		rotation = m_selectedObject->getRotation();
		checkPos = pos + this->getRelativeOffset(m_selectedObject);
	}
	else {
		checkPos = pos + offset;
	}
	pos = pos + offset;

	if (m_editorLayer->typeExistsAtPosition(key, checkPos, flipX, flipY, rotation)
		|| (key < 0 && this->positionIsInSnapped(snappedPos))) {
		m_lastSwipeGridPos = CCPointZero;
		return NULL;
	}
	this->addSnapPosition(snappedPos);

	if (key > 0) {
		GameObject* obj = m_editorLayer->createObject(key, pos, false);
		if (m_selectedObject && obj->getObjectKey() == m_selectedObject->getObjectKey()) {
			this->removeOffset(obj);
			obj->duplicateValues(m_selectedObject);
			this->applyOffset(obj);
		}
		if (key == 914)
			obj->updateTextObject("A", false);

		this->selectObject(obj);

		if (obj && (unsigned int)(obj->getObjectKey() - 200) <= 3) {
			obj->setEditorSelected(true);
			m_editorLayer->getGridLayer()->addToSpeedObjects(m_selectedObject);
		}

		this->updateSlider();
		return obj;
	}

	// custom object (key <= 0): paste its saved string and line it up with the current selection
	CCArray* oldSelection = CCArray::create();
	if (m_selectedObject)
		oldSelection->addObject(m_selectedObject);
	else
		oldSelection->addObjectsFromArray(m_selectedObjects);

	CCArray* objects = this->pasteObjects(GameManager::sharedState()->stringForCustomObject(key));
	if (objects && objects->count() != 0) {
		GameObject* parent = NULL;
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (obj->getIsGroupParent()) {
				parent = obj;
				break;
			}
		}
		CCPoint center = snappedPos;
		if (parent)
			center = center + (this->getGroupCenter(objects, false) - parent->getPosition());
		this->repositionObjectsToCenter(objects, center, false);

		if (objects->count() == oldSelection->count()) {
			GameObject* oldParent = NULL;
			for (unsigned int i = 0; i < oldSelection->count(); i++) {
				GameObject* obj = (GameObject*)oldSelection->objectAtIndex(i);
				if (obj->getIsGroupParent()) {
					oldParent = obj;
					break;
				}
			}
			GameObject* newParent = NULL;
			for (unsigned int i = 0; i < objects->count(); i++) {
				GameObject* obj = (GameObject*)objects->objectAtIndex(i);
				if (obj->getIsGroupParent()) {
					newParent = obj;
					break;
				}
			}
			if (newParent && oldParent && oldParent->getObjectKey() == newParent->getObjectKey()
				&& oldParent->getRotation() != newParent->getRotation()) {
				int angle = (int)(oldParent->getRotation() - newParent->getRotation());
				bool canRotate = true;
				if (angle % 90 != 0) {
					for (unsigned int i = 0; i < objects->count(); i++) {
						if (!((GameObject*)objects->objectAtIndex(i))->canRotateFree()) {
							canRotate = false;
							break;
						}
					}
				}
				if (canRotate)
					this->rotateObjects(objects, (float)angle, CCPointZero);
			}
		}
	}
	return NULL;
}

// 0x1de5d0
