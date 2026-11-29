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
#include "SimpleAudioEngine.h"
USING_NS_CC;

// ctor inlined in EditorUI::create @0x22afe0 (0x174/0x17c/0x210-0x230 are CCPoint-constructed; 0x1cc-0x1f4 are not initialized there)
EditorUI::EditorUI()
	: m_player1TouchID(-1), m_player2TouchID(-1), m_musicGuideActive(false), m_storedUndoObject(NULL),
	m_spaceHeld(false), m_clickedOnTouch(false), m_rotationTouchID(-1), m_touchID(-1), m_rotationControl(NULL),
	m_selectionChanged(false), m_buttonBar(NULL), m_editButtonBar(NULL), m_positionSlider(NULL), m_toolbarTop(0),
	m_editAreaBottom(0), m_toolbarHeight(0), m_swipeEnabled(false), m_swipeSelecting(false), m_freeMoveEnabled(false),
	m_dragging(false), m_justSelected(false), m_updateTimeMarkers(false),
	m_selectedObjects(NULL), m_deleteMenu(NULL), m_deleteModeBtn(NULL), m_buildModeBtn(NULL), m_editModeBtn(NULL),
	m_swipeBtn(NULL), m_deselectBtn(NULL), m_snapBtn(NULL), m_rotateBtn(NULL), m_undoBtn(NULL), m_redoBtn(NULL),
	m_editObjectBtn(NULL), m_duplicateBtn(NULL), m_guideToggle(NULL), unk_0x1f8(0), unk_0x1fc(0),
	m_createButtonArray(NULL), m_editMode(kEditModeNone), m_editorLayer(NULL),
	m_selectedObject(NULL), m_dragObject(NULL), m_isScrolling(false), m_isDragging(false), m_percentLabel(NULL),
	m_selectedTab(0), m_selectIndex(1)
{
}

// 0x21c6c0
EditorUI::~EditorUI()
{
	CC_SAFE_RELEASE(m_selectedObjects);
	CC_SAFE_RELEASE(m_createButtonArray);
	CC_SAFE_RELEASE(m_createButtonBars);
	CC_SAFE_RELEASE(m_tabsArray);
	CC_SAFE_RELEASE(m_editButtonDict);
	CC_SAFE_RELEASE(m_rotationControl);
}

// 0x22afe0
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

// 0x229890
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

	m_positionSlider = Slider::create(this, menu_selector(EditorUI::sliderChanged), "sliderBar.png", "slidergroove_02.png", "GJ_moveBtn.png", "GJ_moveSBtn.png");
	m_positionSlider->setBarVisibility(false);
	this->addChild(m_positionSlider, 2);
	m_positionSlider->setPosition(ccp(winSize.width * 0.5f, director->getScreenTop() - 20.0f));

	m_rotationControl = GJRotationControl::create();
	m_rotationControl->retain();
	m_editorLayer->getGameLayer()->addChild(m_rotationControl, 10);
	m_rotationControl->setDelegate(this);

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

	m_undoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_undoBtn_001.png"), NULL, this, menu_selector(EditorUI::undoLastAction));
	modeMenu->addChild(m_undoBtn);
	m_undoBtn->setPosition(modeMenu->convertToNodeSpace(ccp(director->getScreenLeft() + 25.0f, director->getScreenTop() - 20.0f)));

	m_redoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_redoBtn_001.png"), NULL, this, menu_selector(EditorUI::redoLastAction));
	modeMenu->addChild(m_redoBtn);
	m_redoBtn->setPosition(m_undoBtn->getPosition() + ccp(50.0f, 0.0f));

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

	m_editorLayer->getGameLayer()->setPosition(ccp(director->getScreenLeft() + 300.0f, m_editAreaBottom + 30.0f));
	this->constrainGameLayerPosition(9.0f, -0.5f);
	this->updateSlider();

	CCMenuItemSpriteExtra* settingsBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_optionsBtn02_001.png"), NULL, this, menu_selector(EditorUI::onSettings));
	topMenu->addChild(settingsBtn);
	settingsBtn->setPosition(topMenu->convertToNodeSpace(ccp(director->getScreenRight() - 70.0f, director->getScreenTop() - 20.0f)));

	CCSprite* copySprite = CCSprite::createWithSpriteFrameName("GJ_copyBtn_001.png");
	copySprite->setScale(0.85f);
	m_duplicateBtn = CCMenuItemSpriteExtra::create(copySprite, NULL, this, menu_selector(EditorUI::onDuplicate));
	topMenu->addChild(m_duplicateBtn);
	m_duplicateBtn->setPosition(topMenu->convertToNodeSpace(ccp(director->getScreenRight() - 28.0f, director->getScreenTop() - 68.0f)));
	m_duplicateBtn->setSizeMult(1.2f);

	CCSprite* editObjSprite = CCSprite::createWithSpriteFrameName("GJ_editObjBtn_001.png");
	editObjSprite->setScale(0.85f);
	m_editObjectBtn = CCMenuItemSpriteExtra::create(editObjSprite, NULL, this, menu_selector(EditorUI::editObject));
	topMenu->addChild(m_editObjectBtn);
	m_editObjectBtn->setPosition(m_duplicateBtn->getPosition() + ccp(0.0f, -46.0f));
	m_editObjectBtn->setSizeMult(1.2f);

	CCSprite* deselSprite = CCSprite::createWithSpriteFrameName("GJ_deSelBtn_001.png");
	deselSprite->setScale(0.85f);
	m_deselectBtn = CCMenuItemSpriteExtra::create(deselSprite, NULL, this, menu_selector(EditorUI::onDeselectAll));
	topMenu->addChild(m_deselectBtn);
	m_deselectBtn->setPosition(m_editObjectBtn->getPosition() + ccp(0.0f, -46.0f));
	m_deselectBtn->setSizeMult(1.2f);

	CCSprite* checkOn = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* checkOff = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	checkOn->setScale(0.85f);
	checkOff->setScale(0.85f);
	m_guideToggle = CCMenuItemToggler::create(checkOn, checkOff, this, menu_selector(EditorUI::onToggleGuide));
	m_guideToggle->setDontToggle(true);
	topMenu->addChild(m_guideToggle);
	m_guideToggle->setPosition(m_deselectBtn->getPosition() + ccp(0.0f, -43.0f));
	m_guideToggle->setSizeMult(1.2f);

	this->updateButtons();

	m_rotationTouchID = -1;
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

	return true;
}

// 0x22b8a0 (keys are macOS virtual key codes)
void EditorUI::keyDown(int key)
{
	if (m_editorLayer->getPlayerState() == 1 && key == 0x31) { // space
		m_editorLayer->pushButton(1, true);
		return;
	}

	CCKeyboardDispatcher* kbd;
	switch (key) {
	case 0x06: // Z
		kbd = CCDirector::sharedDirector()->getKeyboardDispatcher();
		if ((kbd->getControlKeyPressed() || kbd->getCommandKeyPressed()) && kbd->getShiftKeyPressed())
			this->redoLastAction(NULL);
		else if (kbd->getControlKeyPressed() || kbd->getCommandKeyPressed())
			this->undoLastAction(NULL);
		break;
	case 0x02: // D
		kbd = CCDirector::sharedDirector()->getKeyboardDispatcher();
		if (kbd->getControlKeyPressed() || kbd->getCommandKeyPressed())
			this->onDeselectAll(NULL);
		else
			this->moveObjectCall(kbd->getShiftKeyPressed() ? kEditCommandRight : kEditCommandRight2);
		break;
	case 0x12: // 1
		this->toggleMode(m_buildModeBtn);
		break;
	case 0x13: // 2
		this->toggleMode(m_editModeBtn);
		break;
	case 0x14: // 3
		this->toggleMode(m_deleteModeBtn);
		break;
	case 0x1b: // -
		if (CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed())
			this->zoomIn(NULL);
		else
			this->moveGamelayer(ccp(0.0f, -10.0f));
		break;
	case 0x2c: // /
		if (CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed())
			this->zoomOut(NULL);
		else
			this->moveGamelayer(ccp(0.0f, 10.0f));
		break;
	case 0x31: // space
		m_spaceHeld = true;
		break;
	case 0x33: // delete
		this->onDeleteSelected(NULL);
		break;
	case 0x35: // escape
		this->onPause(NULL);
		break;
	case 0x0c: // Q
		if (CCDirector::sharedDirector()->getKeyboardDispatcher()->getAltKeyPressed())
			this->transformObjectCall(kEditCommandFlipX);
		else
			this->transformObjectCall(kEditCommandRotateCCW);
		break;
	case 0x0e: // E
		if (CCDirector::sharedDirector()->getKeyboardDispatcher()->getAltKeyPressed())
			this->transformObjectCall(kEditCommandFlipY);
		else
			this->transformObjectCall(kEditCommandRotateCW);
		break;
	case 0x00: // A
		this->moveObjectCall(CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed() ? kEditCommandLeft : kEditCommandLeft2);
		break;
	case 0x0d: // W
		this->moveObjectCall(CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed() ? kEditCommandUp : kEditCommandUp2);
		break;
	case 0x01: // S
		this->moveObjectCall(CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed() ? kEditCommandDown : kEditCommandDown2);
		break;
	}
}

// 0x21bfc0
void EditorUI::keyUp(int key)
{
	if (m_editorLayer->getPlayerState() == 1) {
		if (key == 0x31)
			m_editorLayer->releaseButton(1, true);
	}
	else if (key == 0x31) {
		m_spaceHeld = false;
	}
}

// 0x221020
void EditorUI::scrollWheel(float y, float x)
{
	if (CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed()) {
		if (y > 0.0f || x > 0.0f)
			this->zoomGameLayer(true);
		else
			this->zoomGameLayer(false);
		return;
	}
	this->moveGamelayer(ccp(x, y));
	this->updateSlider();
}

// 0x21bf40
void EditorUI::setStoredUndoObject(UndoObject* obj)
{
	if (m_storedUndoObject != obj) {
		CC_SAFE_RETAIN(obj);
		CC_SAFE_RELEASE(m_storedUndoObject);
		m_storedUndoObject = obj;
	}
}

// 0x221b70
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

// 0x221cd0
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

// 0x22b6c0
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

	CCSprite* sprite = (CCSprite*)m_playtestBtn->getNormalImage();
	if (m_editorLayer->getPlayerState() == 1)
		sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_pauseEditorBtn_001.png"));
	else
		sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_playEditorBtn_001.png"));
	m_playtestStopBtn->setVisible(true);
	this->updatePlaybackBtn();
}

// 0x21e800
void EditorUI::onStopPlaytest(CCObject* sender)
{
	m_editorLayer->onStopPlaytest();
	this->playtestStopped();
}

// 0x21e710
void EditorUI::playtestStopped()
{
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

// 0x21e5b0
void EditorUI::onPlayback(CCObject* sender)
{
	if (m_editorLayer->getPlayerState() != 0)
		return;
	if (!CocosDenshion::SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
		const char* file = LevelTools::getAudioFileName(m_editorLayer->getLevelSettings()->getAudioTrack());
		CocosDenshion::SimpleAudioEngine::sharedEngine()->playBackgroundMusic(file, false);
		CCPoint pos = m_editorLayer->getGameLayer()->convertToNodeSpace(CCPointZero);
		float x = !(pos.x - 270.0f < 50.0f) ? pos.x : 0.0f;
		float time = m_editorLayer->getGridLayer()->timeForXPos(x);
		CocosDenshion::SimpleAudioEngine::sharedEngine()->setBackgroundMusicTime(time);
	}
	else {
		CocosDenshion::SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	}
	this->updatePlaybackBtn();
}

// 0x21e400
void EditorUI::updatePlaybackBtn()
{
	bool canPlay = m_editorLayer->getPlayerState() == 0;
	CCSprite* sprite = (CCSprite*)m_playbackBtn->getNormalImage();
	if (CocosDenshion::SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying() && canPlay) {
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
	m_musicGuideActive = CocosDenshion::SimpleAudioEngine::sharedEngine()->isBackgroundMusicPlaying() && m_editorLayer->getPlayerState() == 0;
}

// 0x21f260
void EditorUI::tryUpdateTimeMarkers()
{
	DrawGridLayer* grid = m_editorLayer->getGridLayer();
	if (m_updateTimeMarkers || grid->getTimeNeedsUpdate()) {
		m_updateTimeMarkers = false;
		grid->updateTimeMarkers();
	}
}

// 0x21f800
void EditorUI::deselectObject()
{
	if (m_selectedObject)
		m_selectedObject->deselectObject();
	m_selectedObject = NULL;
	this->toggleEditObjectButton();
	m_selectionChanged = true;
}

// 0x21f860
void EditorUI::deselectObject(GameObject* obj)
{
	if (m_selectedObject && m_selectedObject->getM_ID() == obj->getM_ID()) {
		this->deselectObject();
		m_selectionChanged = true;
		return;
	}
	obj->deselectObject();
	if (m_selectedObjects->containsObject(obj)) {
		m_selectionChanged = true;
		m_selectedObjects->removeObject(obj, true);
	}
}

// 0x22b630
void EditorUI::deselectAll()
{
	this->deselectObject();
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
		((GameObject*)m_selectedObjects->objectAtIndex(i))->deselectObject();
	m_selectedObjects->removeAllObjects();
	this->updateButtons();
	this->deactivateRotationControl();
}

// 0x22b820
void EditorUI::onDeselectAll(CCObject* sender)
{
	if (m_selectedObject || m_selectedObjects->count() != 0)
		this->createUndoSelectObject(false);
	this->deselectAll();
}

// 0x22bd60
void EditorUI::selectObject(GameObject* obj)
{
	m_justSelected = true;
	this->deselectAll();
	m_selectedObject = obj;
	obj->selectObject(ccGREEN);
	m_selectedObject->setEditorSelectIdx(m_selectIndex);
	m_selectionChanged = true;
}

// 0x22bdf0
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
}

// 0x22bf50
void EditorUI::selectObjectsInRect(CCRect rect)
{
	CCArray* objects = m_editorLayer->objectsInRect(rect);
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

// 0x21e300
CCArray* EditorUI::getSelectedObjects()
{
	if (m_selectedObject)
		return CCArray::createWithObject(m_selectedObject);
	CCArray* objects = CCArray::create();
	objects->addObjectsFromArray(m_selectedObjects);
	return objects;
}

// 0x22e1e0
void EditorUI::changeSelectedObjects(CCArray* objects)
{
	this->deselectAll();
	if (objects->count() != 0)
		this->selectObjects(objects);
	m_selectionChanged = true;
}

// 0x21e370
void EditorUI::createUndoSelectObject(bool redo)
{
	UndoObject* undo = UndoObject::createWithArray(this->getSelectedObjects(), kUndoCommandSelect);
	undo->setIsLinked(redo);
	m_editorLayer->addToUndoList(undo, false);
}

// 0x221d70
GameObject* EditorUI::getCycledObject(CCArray* objects)
{
	GameObject* result = NULL;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		if (obj->getIsSelected())
			continue;
		if (!result || obj->getEditorSelectIdx() < result->getEditorSelectIdx())
			result = obj;
	}
	if (result)
		result->setEditorSelectIdx(m_selectIndex);
	return result;
}

// 0x22b330
void EditorUI::deleteObject(GameObject* obj, bool noUndo)
{
	if (!obj)
		return;
	obj->setWasSelected(obj->getIsSelected());
	this->deselectObject(obj);
	m_editorLayer->removeObject(obj, noUndo);
	this->deactivateRotationControl();
}

// 0x223330
bool EditorUI::shouldSnap(GameObject* obj)
{
	int rotation = (int)obj->getRotation();
	return rotation % 90 == 0;
}

// 0x221480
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
		m_pivotPoint = this->getGroupCenter(m_selectedObjects);
		m_rotationControl->setPosition(m_pivotPoint);
	}
	m_rotationControl->setScale(1.0f / m_editorLayer->getGameLayer()->getScale());
	m_rotationControl->setVisible(true);
}

// 0x228fb0
void EditorUI::deactivateRotationControl()
{
	m_rotationTouchID = -1;
	if (m_rotationControl->isVisible()) {
		m_rotationControl->setVisible(false);
		m_rotationControl->finishTouch();
		m_pivotPoint = CCPointZero;
	}
}

// 0x21bb80
void EditorUI::angleChangeBegin()
{
	UndoObject* undo;
	if (m_selectedObjects->count() == 0)
		undo = UndoObject::create(m_selectedObject, kUndoCommandTransform);
	else
		undo = UndoObject::createWithTransformObjects(m_selectedObjects, kUndoCommandTransform);
	m_editorLayer->addToUndoList(undo, false);
}

// 0x21f2f0
void EditorUI::angleChangeEnded()
{
	this->tryUpdateTimeMarkers();
}

// 0x221950
void EditorUI::angleChanged(float angle)
{
	if (m_selectedObject) {
		m_selectedObject->setRotation(m_selectedObject->getRotation() + angle);
	}
	else if (m_selectedObjects->count() != 0) {
		this->rotateObjects(m_selectedObjects, angle, m_pivotPoint);
	}
}

// 0x229040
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

	((CCNode*)m_editButtonDict->objectForKey(CCString::createWithFormat("%i", 21)->getCString()))->setVisible(canRotate);
	((CCNode*)m_editButtonDict->objectForKey(CCString::createWithFormat("%i", 22)->getCString()))->setVisible(m_selectedObject ? canRotate : false);

	if (canRotate) {
		if (GameManager::sharedState()->getGameVariable("0007"))
			this->activateRotationControl(NULL);
	}
	else {
		this->deactivateRotationControl();
	}
}

// 0x21bd70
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

// 0x2297d0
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

// 0x21beb0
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

// 0x21be20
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

// 0x229280
void EditorUI::updateButtons()
{
	this->toggleEditObjectButton();
	this->toggleDuplicateButton();
	this->toggleGuideButton();
	this->updateDeleteMenu();
	this->toggleSpecialEditButtons();

	if (m_selectedObject || m_selectedObjects->count() != 0) {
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
}

// 0x21f740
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

// 0x21f580
bool EditorUI::editButtonUsable()
{
	if (!m_selectedObject)
		return false;
	int key = atoi(ObjectToolbox::sharedState()->frameToKey(m_selectedObject->getFrame().c_str()));
	return (key >= 29 && key <= 31) || key == 104 || key == 105 || key == 142 || key == 221;
}

// 0x21f920
void EditorUI::toggleDuplicateButton()
{
	if (m_selectedObject || m_selectedObjects->count() != 0) {
		m_duplicateBtn->setShouldAnimate(true);
		m_duplicateBtn->setColor(ccWHITE);
		m_duplicateBtn->setOpacity(255);
	}
	else {
		m_duplicateBtn->setShouldAnimate(false);
		m_duplicateBtn->setColor(ccc3(166, 166, 166));
		m_duplicateBtn->setOpacity(175);
	}
}

// 0x220590
void EditorUI::moveObject(GameObject* obj, CCPoint offset)
{
	CCPoint pos = obj->getPosition() + offset;
	pos.x = MIN(MAX(pos.x, 301.0f), 45000.0f);
	pos.y = MIN(MAX(pos.y, 91.0f), 1590.0f);
	obj->setPosition(pos);
	m_editorLayer->reorderObjectSection(obj);

	int key = atoi(ObjectToolbox::sharedState()->frameToKey(obj->getFrame().c_str()));
	if (key >= 200 && key <= 203)
		m_updateTimeMarkers = true;
}

// 0x2202f0
CCPoint EditorUI::moveForCommand(EditCommand command)
{
	CCPoint offset;
	switch (command) {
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
	// 13..16: no button or key carries these
	case 13: offset = ccp(-1.0f, 0.0f); break;
	case 14: offset = ccp(1.0f, 0.0f); break;
	case 15: offset = ccp(0.0f, 1.0f); break;
	case 16: offset = ccp(0.0f, -1.0f); break;
	default: break;
	}
	return offset;
}

// 0x220560
float EditorUI::rotationforCommand(EditCommand command)
{
	switch (command) {
	case kEditCommandRotateCW: return 90.0f;
	case kEditCommandRotateCCW: return -90.0f;
	default: return 0.0f;
	}
}

// 0x2294d0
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
	this->tryUpdateTimeMarkers();
	this->updateButtons();
}

// 0x229690
void EditorUI::moveObjectCall(CCObject* sender)
{
	this->moveObjectCall((EditCommand)((CCNode*)sender)->getTag());
}

// 0x2228d0
void EditorUI::transformObject(GameObject* obj, EditCommand command, bool noOffset)
{
	bool skipOffset;
	if (noOffset) {
		skipOffset = true;
	}
	else {
		std::string frame = obj->getFrame();
		if (this->isSpecialSnapObject(frame.c_str()) && (command == kEditCommandFlipX || command == kEditCommandFlipY)) {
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
}

// 0x2230d0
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
	else if (m_selectedObjects->count() != 0 && (command == kEditCommandRotateCW || command == kEditCommandRotateCCW)) {
		this->rotateObjects(m_selectedObjects, this->rotationforCommand(command), CCPointZero);
	}
	else if (m_selectedObjects->count() == 0) {
		this->transformObject(m_selectedObject, command, false);
	}
	else {
		for (unsigned int i = 0; i < m_selectedObjects->count(); i++)
			this->transformObject((GameObject*)m_selectedObjects->objectAtIndex(i), command, false);
	}
	this->tryUpdateTimeMarkers();
}

// 0x2232f0
void EditorUI::transformObjectCall(CCObject* sender)
{
	this->transformObjectCall((EditCommand)((CCNode*)sender)->getTag());
}

// 0x221280
CCPoint EditorUI::getGroupCenter(CCArray* objects)
{
	float maxX = 0.0f, minX = 0.0f, maxY = 0.0f, minY = 0.0f;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->setStartPos(obj->getPosition());
		CCRect rect = obj->getObjectRect(1.0f, 1.0f);
		float rMaxX = rect.getMaxX();
		float rMinX = rect.getMinX();
		float rMaxY = rect.getMaxY();
		float rMinY = rect.getMinY();
		maxX = rMaxX > maxX ? rMaxX : maxX;
		if (minX > rMinX || minX == 0.0f)
			minX = rMinX;
		maxY = rMaxY > maxY ? rMaxY : maxY;
		if (minY > rMinY || minY == 0.0f)
			minY = rMinY;
	}
	return CCPoint(minX + (maxX - minX) * 0.5f, minY + (maxY - minY) * 0.5f);
}

// 0x2215f0
void EditorUI::rotateObjects(CCArray* objects, float angle, CCPoint pivot)
{
	if (pivot.equals(CCPointZero))
		pivot = this->getGroupCenter(objects);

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

// 0x222ee0
void EditorUI::flipObjectsX(CCArray* objects)
{
	float maxX = 0.0f, minX = 0.0f;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->setStartPos(obj->getPosition());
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
		obj->setPosition(ccp(x, obj->getPosition().y));
		m_editorLayer->reorderObjectSection(obj);
	}
}

// 0x222cf0
void EditorUI::flipObjectsY(CCArray* objects)
{
	float maxY = 0.0f, minY = 0.0f;
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = (GameObject*)objects->objectAtIndex(i);
		obj->setStartPos(obj->getPosition());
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
		obj->setPosition(ccp(obj->getPosition().x, y));
		m_editorLayer->reorderObjectSection(obj);
	}
}

// 0x222300
CCPoint EditorUI::getRelativeOffset(GameObject* obj)
{
	return GameToolbox::getRelativeOffset(obj, this->offsetForFrame(obj->getFrame().c_str()));
}

// 0x2223d0
void EditorUI::applyOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	obj->setPosition(obj->getPosition() + offset);
	m_editorLayer->reorderObjectSection(obj);
}

// 0x222470
void EditorUI::removeOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	obj->setPosition(obj->getPosition() - offset);
	m_editorLayer->reorderObjectSection(obj);
}

// 0x222510
CCPoint EditorUI::positionWithoutOffset(GameObject* obj)
{
	CCPoint offset = this->getRelativeOffset(obj);
	return obj->getPosition() - offset;
}

// 0x222590 (object keys whose offset flips toward the snapped grid position)
bool EditorUI::isSpecialSnapObject(char const* frame)
{
	switch (atoi(ObjectToolbox::sharedState()->frameToKey(frame))) {
	case 291: case 295: case 301: case 307: case 311: case 317: case 323: case 327: case 329: case 333:
	case 339: case 345: case 351: case 355: case 364: case 367: case 372: case 484: case 493:
		return true;
	default:
		return false;
	}
}

// 0x2226b0
CCPoint EditorUI::applySpecialOffset(CCPoint offset, GameObject* obj, CCPoint snapPos)
{
	if (this->isSpecialSnapObject(obj->getFrame().c_str())) {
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

// 0x2236e0
void EditorUI::findSnapObject(CCPoint pos, float range)
{
	if (m_selectedObjects->count() == 0) {
		this->findSnapObject((CCArray*)NULL, range);
		return;
	}
	CCArray* hits = CCArray::create();
	for (unsigned int i = 0; i < m_selectedObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_selectedObjects->objectAtIndex(i);
		m_editorLayer->getObjectRect(obj); // result unused; the binary calls it twice
		if (m_editorLayer->getObjectRect(obj).containsPoint(pos))
			hits->addObject(obj);
	}
	this->findSnapObject(hits, range);
}

// 0x223370 (sets m_dragObject to the object closest to its grid position)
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
		obj->setStartPos(obj->getPosition());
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

// 0x221e30 (switch on the object key; jump table @0x6d24a4, keys 9..504)
CCPoint EditorUI::offsetForFrame(char const* frame)
{
	int key = atoi(ObjectToolbox::sharedState()->frameToKey(frame));
	switch (key) {
	case 9:
	case 365:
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
	case 503:
		return ccp(0.0f, -5.0f);
	case 124:
	case 462:
		return ccp(0.0f, 0.5f);
	case 126:
	case 464:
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
	case 235:
	case 246:
		return ccp(-7.5f, -7.5f);
	case 234:
	case 245:
		return ccp(0.0f, -7.5f);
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
		return ccp(15.0f, 0.0f);
	case 373:
		return ccp(-7.5f, 8.5f);
	case 374:
		return ccp(0.5f, 8.5f);
	case 392:
	case 393:
	case 458:
	case 459:
		return ccp(0.0f, -9.5f);
	case 450:
		return ccp(0.0f, 15.0f);
	case 468:
		return ccp(0.0f, 14.25f);
	case 475:
		return ccp(0.0f, -14.25f);
	case 504:
		return ccp(5.0f, -5.0f);
	default:
		return CCPointZero;
	}
}

// 0x21c930
CCMenuItemSpriteExtra* EditorUI::getSpriteButton(CCSprite* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale, int buttonType, CCPoint offset)
{
	// binary: ButtonSprite::create(CCSprite*, int, int, float, float, bool, char const*); the repo's overload takes a trailing (unused) font
	ButtonSprite* btnSprite = ButtonSprite::create(sprite, 32, 0, 32.0f, 1.0f, true, CCString::createWithFormat("GJ_button_%02i.png", buttonType)->getCString());
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(btnSprite, NULL, this, selector);
	btn->setScale(scale);
	btn->setOriginalScale(scale);
	if (menu)
		menu->addChild(btn);
	btnSprite->updateSpriteOffset(offset);
	return btn;
}

// 0x21ca60
CCMenuItemSpriteExtra* EditorUI::getSpriteButton(char const* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale, int buttonType, CCPoint offset)
{
	return this->getSpriteButton(CCSprite::createWithSpriteFrameName(sprite), selector, menu, scale, buttonType, offset);
}

// 0x21caf0
CCMenuItemSpriteExtra* EditorUI::getSpriteButton(char const* sprite, SEL_MenuHandler selector, CCMenu* menu, float scale)
{
	return this->getSpriteButton(sprite, selector, menu, scale, 1, CCPointZero);
}
// 0x21c890
CCMenuItemSpriteExtra* EditorUI::getButton(char const* label, int width, SEL_MenuHandler selector, CCMenu* menu)
{
	ButtonSprite* sprite = ButtonSprite::create(label, width, 0, 1.0f, false);
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(sprite, NULL, this, selector);
	if (menu)
		menu->addChild(btn);
	return btn;
}


// 0x21cdf0
CCMenuItemSpriteExtra* EditorUI::getModeBtn(char const* sprite, int tag)
{
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(sprite), NULL, this, menu_selector(EditorUI::toggleMode));
	btn->setTag(tag);
	return btn;
}

// 0x1da5b0

// 0x21ce70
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

// 0x21bd10
void EditorUI::onDeleteInfo(CCObject* sender)
{
	FLAlertLayer::create(NULL, "Delete Filters",
		"<co>Only remove certain objects.</c>\n<cy>Static:</c> Blocks, Spikes...\n<cg>Details</c>: Details, portals, triggers...\n<cl>Custom</c>: Selected object\n<cr>None:</c> Disabled",
		"OK", NULL, 300.0f)->show();
}

// 0x21e1b0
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

// 0x21d980 (delete filter "0005": 0 none, 1 details, 2 static, 3 custom key "0006")
bool EditorUI::shouldDeleteObject(GameObject* obj)
{
	if (!obj)
		return false;
	switch (GameManager::sharedState()->getIntGameVariable("0005")) {
	case 0:
		return true;
	case 1:
		return obj->getType() == Decoration;
	case 2:
		return obj->getType() == 0 || obj->getType() == unk26;
	case 3:
		return GameManager::sharedState()->getIntGameVariable("0006") == obj->getObjectKey();
	default:
		return false;
	}
}

// 0x22b3d0
bool EditorUI::tryDeleteObject(GameObject* obj, bool noUndo)
{
	if (!obj || !this->shouldDeleteObject(obj))
		return false;
	this->deleteObject(obj, noUndo);
	return true;
}

// 0x21daf0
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
		if (m_selectedObject) {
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

	if (m_selectedObject && m_selectedObjects->count() == 0) {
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

// 0x21e2a0
void EditorUI::updateDeleteMenu()
{
	m_deleteMenu->setVisible(m_editMode == kEditModeDelete);
	this->updateDeleteButtons();
}

// 0x22e320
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

// 0x21fa10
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


	btn = getSpriteButton("edit_freeRotateBtn_001.png", menu_selector(EditorUI::activateRotationControl), NULL, 0.9f);
	btn->setTag(kEditCommandRotateFree);
	btns->addObject(btn);
	m_editButtonDict->setObject(btn, CCString::createWithFormat("%i", btn->getTag())->getCString());
	btn = getSpriteButton("edit_rotateSnapBtn_001.png", menu_selector(EditorUI::transformObjectCall), NULL, 0.9f);
	btn->setTag(kEditCommandRotateSnap);
	btns->addObject(btn);
	m_editButtonDict->setObject(btn, CCString::createWithFormat("%i", btn->getTag())->getCString());

	CCPoint barPos = ccp(winSize.width * 0.5f - 5.0f, CCDirector::sharedDirector()->getScreenBottom() + m_toolbarHeight - 6.0f);
	m_editButtonBar = EditButtonBar::create(btns, barPos, 0, false);
	this->addChild(m_editButtonBar, 10);
}

// 0x22b450
void EditorUI::onDelete(CCObject* sender)
{
	CCArray* objects = m_editorLayer->objectsAtPosition(m_clickPos);
	for (unsigned int i = 0; i < objects->count(); i++) {
		if (!this->tryDeleteObject((GameObject*)objects->objectAtIndex(i), false))
			continue;
		if (m_swipeEnabled || CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed())
			continue;
		break;
	}
	this->tryUpdateTimeMarkers();
}

// 0x22b500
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
		for (unsigned int i = 0; i < objects->count(); i++)
			this->deleteObject((GameObject*)objects->objectAtIndex(i), true);
		m_editorLayer->addToUndoList(UndoObject::createWithArray(objects, kUndoCommandDeleteMulti), false);
	}
	this->updateButtons();
	this->tryUpdateTimeMarkers();
}

// 0x22e240
void EditorUI::onDeleteStartPos(CCObject* sender)
{
	this->deselectAll();
	m_editorLayer->removeAllObjectsOfType(31);
}

// 0x22e290
void EditorUI::onDeleteAll(CCObject* sender)
{
	this->deselectAll();
	m_editorLayer->removeAllObjects();
}

// 0x21ea30
void EditorUI::showMaxError()
{
	FLAlertLayer::create(NULL, "Max Objects", CCString::createWithFormat("You cannot create more than <cy>%i</c> <cg>objects</c> in a single level.", 12000)->getCString(), "OK", NULL, 300.0f)->show();
}

// 0x22dbe0
void EditorUI::onDuplicate(CCObject* sender)
{
	if (!m_selectedObject && m_selectedObjects->count() == 0)
		return;
	if (m_editorLayer->getObjectCount() > 11999) {
		this->showMaxError();
		return;
	}
	this->onCopy(NULL);
	this->onPaste(NULL);
	this->tryUpdateTimeMarkers();
	this->updateButtons();
}

// 0x22da50
void EditorUI::onPaste(CCObject* sender)
{
	CCArray* objects = m_editorLayer->createObjectsFromString(m_clipboard, true);
	m_editorLayer->addToUndoList(UndoObject::createWithArray(objects, kUndoCommandPaste), false);
	if (!objects || objects->count() == 0)
		return;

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
}

// 0x2296d0
void EditorUI::redoLastAction(CCObject* sender)
{
	m_editorLayer->redoLastAction();
	this->updateButtons();
	if (m_rotationControl->isVisible()) {
		m_selectionChanged = true;
		this->activateRotationControl(NULL);
	}
	this->tryUpdateTimeMarkers();
}

// 0x229750
void EditorUI::undoLastAction(CCObject* sender)
{
	m_editorLayer->undoLastAction();
	this->updateButtons();
	if (m_rotationControl->isVisible()) {
		m_selectionChanged = true;
		this->activateRotationControl(NULL);
	}
	this->tryUpdateTimeMarkers();
}

// 0x21e840
void EditorUI::onPause(CCObject* sender)
{
	this->onStopPlaytest(NULL);
	this->updatePlaybackBtn();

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

// 0x21f670
void EditorUI::editObject(CCObject* sender)
{
	if (!m_selectedObject || !this->editButtonUsable())
		return;

	if (m_selectedObject->getType() == SecretCoin)
		SetIDLayer::create(m_selectedObject)->show();
	else if (m_selectedObject->getObjectKey() == 31)
		LevelSettingsLayer::create(((StartPosObject*)m_selectedObject)->getSettings())->show();
	else
		ColorSelectPopup::create(m_selectedObject)->show();
}

// 0x22c710
bool EditorUI::onCreate()
{
	if (m_selectedObjectFrame == "")
		return false;

	if (m_editorLayer->getObjectCount() > 11999) {
		this->showMaxError();
	}
	else {
		if (m_selectedObject || m_selectedObjects->count() != 0)
			this->createUndoSelectObject(true);
		this->onCreateObject(m_selectedObjectFrame.c_str());
		this->tryUpdateTimeMarkers();
	}
	return true;
}

// 0x22c8f0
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
}

// 0x220700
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

// 0x220960
void EditorUI::constrainGameLayerPosition()
{
	this->constrainGameLayerPosition(-3.0f, -1.0f);
}

// 0x220a40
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

// 0x220ba0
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

// 0x2210f0
float EditorUI::xPosFromValue(float value)
{
	float xMin = this->getXMin(0);
	int sectionCount = MAX(m_editorLayer->getSectionCount(), 100);
	float scale = m_editorLayer->getGameLayer()->getScale();
	return (float)sectionCount * 100.0f * scale * value - xMin;
}
// 0x220c70
void EditorUI::updateSlider()
{
	m_positionSlider->setValue(this->valueFromXPos(m_editorLayer->getGameLayer()->getPosition().x));
}

// 0x2211a0
void EditorUI::sliderChanged(CCObject* sender)
{
	float value = ((SliderThumb*)sender)->getValue();
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	float y = m_editorLayer->getGameLayer()->getPosition().y;
	gameLayer->setPosition(ccp(-this->xPosFromValue(value), y));
	this->constrainGameLayerPosition();
}

// 0x1dce70

// 0x220ce0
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

// 0x220f00
void EditorUI::zoomGameLayer(bool zoomIn)
{
	float scale = m_editorLayer->getGameLayer()->getScale();
	if (zoomIn)
		scale += 0.1f;
	else
		scale -= 0.1f;
	scale = scale > 1.2f ? 1.2f : MAX(0.3f, scale);
	this->updateZoom(scale);
}

// 0x2209a0
void EditorUI::moveGamelayer(CCPoint offset)
{
	CCLayer* gameLayer = m_editorLayer->getGameLayer();
	gameLayer->setPosition(gameLayer->getPosition() + offset);
	this->constrainGameLayerPosition();
}
// 0x220fb0
void EditorUI::zoomOut(CCObject* sender)
{
	this->zoomGameLayer(false);
}

// 0x220fe0
void EditorUI::zoomIn(CCObject* sender)
{
	this->zoomGameLayer(true);
}

// 0x221a10
CCPoint EditorUI::getGridSnappedPos(CCPoint pos)
{
	float x = floorf(pos.x / 30.0f);
	float y = floorf(pos.y / 30.0f);
	return CCPoint((x + 0.5f) * 30.0f, (y + 0.5f) * 30.0f);
}

// 0x221ad0
CCPoint EditorUI::getTouchPoint(CCTouch* touch, CCEvent* event)
{
	CCPoint point = touch->getLocationInView();
	point = CCDirector::sharedDirector()->convertToGL(point);
	point = this->convertToWorldSpace(point);
	return point;
}

// 0x1dd460

// 0x22dca0
bool EditorUI::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (m_rotationTouchID == -1 && m_rotationControl->isVisible() && m_rotationControl->ccTouchBegan(touch, event)) {
		m_rotationTouchID = touch->getID();
		return true;
	}

	m_touchStart = this->getTouchPoint(touch, event);
	if (m_toolbarHeight > m_touchStart.y)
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

// 0x22cb00
void EditorUI::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	if (touch->getID() == m_rotationTouchID) {
		m_rotationControl->ccTouchMoved(touch, event);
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

		if (m_rotationControl->isVisible()) {
			m_rotationControl->setPosition(m_rotationControl->getPosition() + offset);
			m_pivotPoint = m_pivotPoint + offset;
		}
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

// 0x22d0e0
void EditorUI::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (touch->getID() == m_rotationTouchID) {
		m_rotationTouchID = -1;
		m_rotationControl->ccTouchEnded(touch, event);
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
			if (m_rotationControl->isVisible()) {
				m_rotationControl->setPosition(m_rotationControl->getPosition() + snapOffset);
				m_pivotPoint = m_pivotPoint + snapOffset;
			}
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
		if (2.0f > ccpDistance(m_touchStart, this->getTouchPoint(touch, event))) {
			GameObject* obj = this->getCycledObject(m_editorLayer->objectsAtPosition(end));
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
					GameObject* obj = this->getCycledObject(m_editorLayer->objectsAtPosition(local));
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
		m_dragObject->setColor(m_dragObject->getIsSelected() ? ccc3(0, 255, 0) : ccc3(255, 255, 255));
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
}

// 0x223e10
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
	btns->addObject(getCreateBtn("square_09_001.png", 4));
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
	btns->addObject(getCreateBtn("block001_01_001.png", 4));
	btns->addObject(getCreateBtn("block001_02_001.png", 4, true));
	btns->addObject(getCreateBtn("block001_03_001.png", 4, true));
	btns->addObject(getCreateBtn("block001_04_001.png", 4, true));
	btns->addObject(getCreateBtn("block001_05_001.png", 4, true));
	btns->addObject(getCreateBtn("block001_06_001.png", 4, true));
	btns->addObject(getCreateBtn("block001_07_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_01_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_02_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_03_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_04_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_05_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_06_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_07_001.png", 4, true));
	bar = EditButtonBar::create(btns, barPos, 0, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 1
	tabIcons->addObject(CCString::create("plank_01_001.png"));
	btns->addObject(getCreateBtn("plank_01_001.png", 4));
	btns->addObject(getCreateBtn("plank_01_02_001.png", 4));
	btns->addObject(getCreateBtn("plank_01_03_001.png", 4));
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
	btns->addObject(getCreateBtn("square_b_02_001.png", 4));
	btns->addObject(getCreateBtn("square_b_03_001.png", 4));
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
	tabIcons->addObject(CCString::create("blockOutline_01_001.png"));
	btns->addObject(getCreateBtn("blockOutline_01_001.png", 4));
	btns->addObject(getCreateBtn("blockOutline_02_001.png", 4));
	btns->addObject(getCreateBtn("blockOutline_03_001.png", 4));
	btns->addObject(getCreateBtn("blockOutline_04_001.png", 4));
	btns->addObject(getCreateBtn("blockOutline_05_001.png", 4));
	btns->addObject(getCreateBtn("blockOutline_06_001.png", 4));
	btns->addObject(getCreateBtn("blockOutline_07_001.png", 4));
	btns->addObject(getCreateBtn("blockOutline_08_001.png", 4));
	btns->addObject(getCreateBtn("blockOutline_09_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 2, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 3
	tabIcons->addObject(CCString::create("triangle_a_02_001.png"));
	btns->addObject(getCreateBtn("triangle_a_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_a_04_001.png", 4));
	btns->addObject(getCreateBtn("triangle_c_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_c_04_001.png", 4));
	btns->addObject(getCreateBtn("triangle_d_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_d_04_001.png", 4));
	btns->addObject(getCreateBtn("triangle_e_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_e_04_001.png", 4));
	btns->addObject(getCreateBtn("triangle_f_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_f_04_001.png", 4));
	btns->addObject(getCreateBtn("triangle_g_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_g_04_001.png", 4));
	btns->addObject(getCreateBtn("triangle_g_square_01_001.png", 4));
	btns->addObject(getCreateBtn("triangle_g_square_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_g_square_03_001.png", 4));
	btns->addObject(getCreateBtn("triangle_b_01_001.png", 4));
	btns->addObject(getCreateBtn("triangle_b_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_b_square_01_001.png", 4));
	btns->addObject(getCreateBtn("triangle_b_square_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_h_01_001.png", 4));
	btns->addObject(getCreateBtn("triangle_h_02_001.png", 4));
	btns->addObject(getCreateBtn("triangle_h_square_01_001.png", 4));
	btns->addObject(getCreateBtn("triangle_h_square_02_001.png", 4));
	btns->addObject(getCreateBtn("lighttriangle_01_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_01_04_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_02_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_02_04_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_03_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_03_04_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_04_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_04_04_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_05_02_001.png", 4, true));
	btns->addObject(getCreateBtn("lighttriangle_05_04_001.png", 4, true));
	btns->addObject(getCreateBtn("block001_slope_01_001.png", 4, true));
	btns->addObject(getCreateBtn("block001_slope_02_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_slope_01_001.png", 4, true));
	btns->addObject(getCreateBtn("block002_slope_02_001.png", 4, true));
	bar = EditButtonBar::create(btns, barPos, 3, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 4
	tabIcons->addObject(CCString::create("spike_01_001.png"));
	btns->addObject(getCreateBtn("spike_01_001.png", 4));
	btns->addObject(getCreateBtn("spike_02_001.png", 4));
	btns->addObject(getCreateBtn("spike_03_001.png", 4));
	btns->addObject(getCreateBtn("spike_04_001.png", 4));
	btns->addObject(getCreateBtn("colorSpike_01_001.png", 4, true));
	btns->addObject(getCreateBtn("colorSpike_02_001.png", 4, true));
	btns->addObject(getCreateBtn("colorSpike_03_001.png", 4, true));
	btns->addObject(getCreateBtn("colorSpike_04_001.png", 4, true));
	btns->addObject(getCreateBtn("invis_spike_01_001.png", 4));
	btns->addObject(getCreateBtn("invis_spike_02_001.png", 4));
	btns->addObject(getCreateBtn("invis_spike_03_001.png", 4));
	btns->addObject(getCreateBtn("invis_spike_04_001.png", 4));
	btns->addObject(getCreateBtn("iceSpike_01_001.png", 4));
	btns->addObject(getCreateBtn("iceSpike_02_001.png", 4));
	btns->addObject(getCreateBtn("iceSpike_03_001.png", 4));
	btns->addObject(getCreateBtn("fakeSpike_01_001.png", 4));
	btns->addObject(getCreateBtn("fakeSpike_02_001.png", 4));
	btns->addObject(getCreateBtn("fakeSpike_03_001.png", 4));
	btns->addObject(getCreateBtn("fakeSpike_04_001.png", 4));
	btns->addObject(getCreateBtn("pit_01_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_02_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_03_001.png", 4));
	btns->addObject(getCreateBtn("pit_b_01_001.png", 4));
	btns->addObject(getCreateBtn("pit_01_slope_01_001.png", 4));
	btns->addObject(getCreateBtn("pit_01_slope_02_001.png", 4));
	btns->addObject(getCreateBtn("pit_01_low_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_slope_01_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_slope_02_001.png", 4));
	btns->addObject(getCreateBtn("pit_04_low_001.png", 4));
	btns->addObject(getCreateBtn("pit_06_001.png", 4));
	btns->addObject(getCreateBtn("pit_06_2_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 4, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 5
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
	btns->addObject(getCreateBtn("portal_11_front_001.png", 4));
	btns->addObject(getCreateBtn("portal_12_front_001.png", 4));
	btns->addObject(getCreateBtn("boost_01_001.png", 4));
	btns->addObject(getCreateBtn("boost_02_001.png", 4));
	btns->addObject(getCreateBtn("boost_03_001.png", 4));
	btns->addObject(getCreateBtn("boost_04_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 5, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 6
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
	btns->addObject(getCreateBtn("d_pit06wave_01_001.png", 4));
	btns->addObject(getCreateBtn("d_pit06wave_02_001.png", 4));
	btns->addObject(getCreateBtn("d_pillar_01_001.png", 4));
	btns->addObject(getCreateBtn("d_pillar_02_001.png", 4));
	btns->addObject(getCreateBtn("d_pillar_03_001.png", 4));
	btns->addObject(getCreateBtn("d_gradient_01_001.png", 5, false));
	btns->addObject(getCreateBtn("d_gradient_02_001.png", 5, false));
	btns->addObject(getCreateBtn("d_gradient_03_001.png", 5, false));
	bar = EditButtonBar::create(btns, barPos, 6, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 7
	tabIcons->addObject(CCString::create("chain_01_001.png"));
	btns->addObject(getCreateBtn("chain_01_001.png", 4));
	btns->addObject(getCreateBtn("d_chain_02_001.png", 4));
	btns->addObject(getCreateBtn("d_02_chain_01_001.png", 4));
	btns->addObject(getCreateBtn("d_02_chain_02_001.png", 4));
	btns->addObject(getCreateBtn("d_03_chain_01_001.png", 5, false));
	btns->addObject(getCreateBtn("d_03_chain_02_001.png", 5, false));
	btns->addObject(getCreateBtn("d_cloud_03_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_04_001.png", 4));
	btns->addObject(getCreateBtn("d_cloud_05_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_06_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_01_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_02_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_03_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_04_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn_05_001.png", 4));
	btns->addObject(getCreateBtn("d_thorn2_06_001.png", 5, false));
	btns->addObject(getCreateBtn("d_thorn2_01_001.png", 5, false));
	btns->addObject(getCreateBtn("d_thorn2_02_001.png", 5, false));
	btns->addObject(getCreateBtn("d_thorn2_03_001.png", 5, false));
	btns->addObject(getCreateBtn("d_thorn2_04_001.png", 5, false));
	btns->addObject(getCreateBtn("d_thorn2_05_001.png", 5, false));
	btns->addObject(getCreateBtn("d_art_01_001.png", 4));
	btns->addObject(getCreateBtn("d_art_02_001.png", 4));
	btns->addObject(getCreateBtn("d_spikeart_01_001.png", 4));
	btns->addObject(getCreateBtn("d_spikeart_02_001.png", 4));
	btns->addObject(getCreateBtn("d_spikeart_03_001.png", 4));
	btns->addObject(getCreateBtn("d_swirve_01_001.png", 4));
	btns->addObject(getCreateBtn("d_swirve_02_001.png", 4));
	btns->addObject(getCreateBtn("d_swirve_03_001.png", 5, false));
	btns->addObject(getCreateBtn("d_swirve_04_001.png", 5, false));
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
	btns->addObject(getCreateBtn("d_link_b_01_001.png", 4));
	btns->addObject(getCreateBtn("d_link_b_02_001.png", 4));
	btns->addObject(getCreateBtn("d_link_b_03_001.png", 4));
	btns->addObject(getCreateBtn("d_link_b_04_001.png", 4));
	btns->addObject(getCreateBtn("d_link_b_05_001.png", 4));
	btns->addObject(getCreateBtn("d_link_c_01_001.png", 4));
	btns->addObject(getCreateBtn("d_link_c_02_001.png", 4));
	btns->addObject(getCreateBtn("d_link_c_03_001.png", 4));
	btns->addObject(getCreateBtn("d_link_c_04_001.png", 4));
	btns->addObject(getCreateBtn("d_link_c_05_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 7, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 8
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
	btns->addObject(getCreateBtn("d_ball_09_001.png", 4));
	btns->addObject(getCreateBtn("d_arrow_01_001.png", 4));
	btns->addObject(getCreateBtn("d_arrow_02_001.png", 4));
	btns->addObject(getCreateBtn("d_arrow_03_001.png", 4));
	btns->addObject(getCreateBtn("d_exmark_01_001.png", 4));
	btns->addObject(getCreateBtn("d_qmark_01_001.png", 4));
	btns->addObject(getCreateBtn("d_cross_01_001.png", 4));
	btns->addObject(getCreateBtn("d_circle_01_001.png", 4));
	btns->addObject(getCreateBtn("d_circle_02_001.png", 4));
	btns->addObject(getCreateBtn("d_largeSquare_01_001.png", 4));
	btns->addObject(getCreateBtn("d_largeSquare_02_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 8, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 9
	tabIcons->addObject(CCString::create("sawblade_01_001.png"));
	btns->addObject(getCreateBtn("sawblade_01_001.png", 4));
	btns->addObject(getCreateBtn("sawblade_02_001.png", 4));
	btns->addObject(getCreateBtn("sawblade_03_001.png", 4));
	btns->addObject(getCreateBtn("darkblade_01_001.png", 4));
	btns->addObject(getCreateBtn("darkblade_02_001.png", 4));
	btns->addObject(getCreateBtn("darkblade_03_001.png", 4));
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
	btns->addObject(getCreateBtn("d_rotatingBall_01_001.png", 4));
	btns->addObject(getCreateBtn("d_rotatingBall_02_001.png", 4));
	btns->addObject(getCreateBtn("d_rotatingBall_03_001.png", 4));
	btns->addObject(getCreateBtn("d_rotatingBall_04_001.png", 4));
	btns->addObject(getCreateBtn("d_geometric_01_001.png", 4));
	btns->addObject(getCreateBtn("d_geometric_02_001.png", 4));
	btns->addObject(getCreateBtn("d_geometric_03_001.png", 4));
	bar = EditButtonBar::create(btns, barPos, 9, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();

	// tab 10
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
	bar = EditButtonBar::create(btns, barPos, 10, true);
	this->addChild(bar, 10);
	m_createButtonBars->addObject(bar);
	btns->removeAllObjects();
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


// 0x223dd0
CreateMenuItem* EditorUI::getCreateBtn(char const* frame, int bgType)
{
	return this->getCreateBtn(frame, bgType, false);
}

// 0x2239e0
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
		colorSprite->setPosition(sprite->convertToNodeSpace(CCPointZero));
		colorSprite->setColor(ccc3(200, 200, 255));
	}
	ButtonSprite* btnSprite = ButtonSprite::create(sprite, 32, 0, 32.0f, 1.0f, true, bgFrame);
	CreateMenuItem* btn = CreateMenuItem::create(btnSprite, NULL, this, menu_selector(EditorUI::onCreateButton));
	btn->setObjectFrame(frame);
	btn->setScale(0.9f);
	btn->setOriginalScale(0.9f);
	m_createButtonArray->addObject(btn);
	return btn;
}

// 0x220270
void EditorUI::setupEditMenu()
{
	this->createMoveMenu();
	this->updateEditMenu();
}

// 0x21f320
void EditorUI::updateEditMenu()
{
	m_editButtonBar->setVisible(m_editMode == kEditModeEdit);
}

// 0x21ec80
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

// 0x21ede0
void EditorUI::onSelectBuildTab(CCObject* sender)
{
	this->selectBuildTab(((CCNode*)sender)->getTag());
}

// 0x21ee20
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

// 0x21f090
void EditorUI::onCreateButton(CCObject* sender)
{
	std::string frame = ((CreateMenuItem*)sender)->getObjectFrame();
	if (m_selectedObjectFrame == frame)
		m_selectedObjectFrame = "";
	else
		m_selectedObjectFrame = frame;
	this->updateCreateMenu(false);
}

// 0x21c7f0
void EditorUI::enableButton(CCMenuItemSpriteExtra* btn)
{
	((ButtonSprite*)btn->getNormalImage())->setColor(ccc3(255, 255, 255));
}

// 0x21c840
void EditorUI::disableButton(CCMenuItemSpriteExtra* btn)
{
	((ButtonSprite*)btn->getNormalImage())->setColor(ccc3(166, 166, 166));
}

// 0x21f480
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

// 0x21f370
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
// 0x21cca0
void EditorUI::toggleGuideButton()
{
	if (m_selectedObject) {
		int key = atoi(ObjectToolbox::sharedState()->frameToKey(m_selectedObject->getFrame().c_str()));
		if (key == 13 || key == 47 || key == 111 || (key >= 200 && key <= 203)) {
			m_guideToggle->setVisible(true);
			m_guideToggle->toggle(!m_selectedObject->getEditorSelected());
			return;
		}
	}

	m_guideToggle->setVisible(false);
}

// 0x21cb60 (no caller in 1.8; m_percentLabel is never created)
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

// 0x21ea00
void EditorUI::keyBackClicked()
{
	this->onPause(NULL);
}

// 0x21bc00
void EditorUI::onSettings(CCObject* sender)
{
	LevelSettingsLayer* layer = LevelSettingsLayer::create(m_editorLayer->getLevelSettings());
	layer->setEditorLayer(m_editorLayer);
	layer->setDelegate(m_editorLayer);
	layer->show();
}

// 0x21c050
void EditorUI::draw()
{
	if (m_swipeSelecting) {
		ccDrawColor4B(0, 255, 0, 255);
		ccDrawRect(m_touchStart, m_swipeEnd);
	}
}

// 0x1d9b60
// 0x2202b0
void EditorUI::colorSelectClosed(ccColor3B color)
{
	m_selectedObject->setTintColor(color);
}

// 0x1da8d0
// 0x21da80
void EditorUI::showDeleteConfirmation()
{
	FLAlertLayer::create(this, "Delete All", "Are you sure you want to <cr>Delete</c> all objects? (<cy>This action cannot be undone</c>)", "Cancel", "Yes", 300.0f)->show();
}

// 0x22e2e0
void EditorUI::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (btn2)
		this->onDeleteAll(NULL);
}

// 0x1dbc40
// 0x21bb20
void EditorUI::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

// 0x21b980
void EditorUI::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	this->ccTouchEnded(touch, event);
}

// 0x21c5f0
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

// 0x21eab0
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
// 0x22c040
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
