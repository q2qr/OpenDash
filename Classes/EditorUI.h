#ifndef __GeometryDash__EditorUI__
#define __GeometryDash__EditorUI__

#include "cocos2d.h"
#include "ButtonSprite.h"
#include "LevelEditorLayer.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "Slider.h"
#include "FLAlertLayer.h"
#include "ColorSelectPopup.h"

class CreateMenuItem;
class EditButtonBar;

// TODO: enumerator names unknown; named after the button frames whose tags carry these values
// (getModeBtn tags in EditorUI::init, compared in toggleMode/updateDeleteMenu/updateCreateMenu/updateEditMenu)
enum EditMode {
	kEditModeNone = 0, // init sets m_editMode = 0 before toggleMode(m_buildModeBtn)
	kEditModeDelete = 1, // edit_deleteBtn_001.png
	kEditModeCreate = 2, // edit_buildBtn_001.png
	kEditModeEdit = 3 // edit_editBtn_001.png
};

// TODO: enumerator names unknown; named after the createMoveMenu button frames that carry these tags.
// moveObjectCall's jump table also has distinct cases for 13..16 (no button uses them in 1.71).
enum EditCommand {
	kEditCommandLeft = 1, // edit_leftBtn_001.png
	kEditCommandRight = 2, // edit_rightBtn_001.png
	kEditCommandUp = 3, // edit_upBtn_001.png
	kEditCommandDown = 4, // edit_downBtn_001.png
	kEditCommandLeft2 = 5, // edit_leftBtn2_001.png
	kEditCommandRight2 = 6, // edit_rightBtn2_001.png
	kEditCommandUp2 = 7, // edit_upBtn2_001.png
	kEditCommandDown2 = 8, // edit_downBtn2_001.png
	kEditCommandLeft3 = 9, // edit_leftBtn3_001.png
	kEditCommandRight3 = 10, // edit_rightBtn3_001.png
	kEditCommandUp3 = 11, // edit_upBtn3_001.png
	kEditCommandDown3 = 12, // edit_downBtn3_001.png
	kEditCommandFlipX = 17, // edit_flipXBtn_001.png
	kEditCommandFlipY = 18, // edit_flipYBtn_001.png
	kEditCommandRotateCW = 19, // edit_cwBtn_001.png
	kEditCommandRotateCCW = 20 // edit_ccwBtn_001.png
};

// size 0x1cc (operator new in EditorUI::create @0x1e3a90)
// bases: CCLayer, FLAlertLayerProtocol (vptr 0x10c), ColorSelectDelegate (vptr 0x110, colorSelectClosed(ColorSelectPopup*) not overridden)
class EditorUI : public cocos2d::CCLayer, public FLAlertLayerProtocol, public ColorSelectDelegate {
public:
	EditorUI();
	virtual ~EditorUI();
	static EditorUI* create(LevelEditorLayer* editorLayer);
	bool init(LevelEditorLayer* editorLayer);

	virtual void draw();
	virtual bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void ccTouchCancelled(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	virtual void registerWithTouchDispatcher();
	virtual void keyBackClicked();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);

	void applyOffset(GameObject* obj);
	void clickOnPosition(cocos2d::CCPoint pos);
	void colorSelectClosed(cocos2d::ccColor3B color);
	void constrainGameLayerPosition();
	void createMoveMenu();
	void deselectAll(cocos2d::CCObject* sender);
	void deselectObject();
	void disableButton(CCMenuItemSpriteExtra* btn);
	void editObject(cocos2d::CCObject* sender);
	void enableButton(CCMenuItemSpriteExtra* btn);
	CCMenuItemSpriteExtra* getButton(char const* label, int width, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu);
	CreateMenuItem* getCreateBtn(char const* frame, int bgType);
	CreateMenuItem* getCreateBtn(char const* frame, int bgType, bool colorOverlay);
	cocos2d::CCPoint getGridSnappedPos(cocos2d::CCPoint pos);
	CCMenuItemSpriteExtra* getModeBtn(char const* sprite, int tag);
	cocos2d::CCPoint getRelativeOffset(GameObject* obj);
	CCMenuItemSpriteExtra* getSpriteButton(char const* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale);
	cocos2d::CCPoint getTouchPoint(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	float getXMin();
	void moveObject(GameObject* obj, cocos2d::CCPoint offset);
	void moveObjectCall(cocos2d::CCObject* sender);
	cocos2d::CCPoint offsetForFrame(char const* frame);
	void onCopy(cocos2d::CCObject* sender);
	bool onCreate(); // returns false when no object frame is selected (clickOnPosition then picks the frame under the touch)
	void onCreateButton(cocos2d::CCObject* sender);
	void onCreateObject(char const* frame);
	void onDelete(cocos2d::CCObject* sender);
	void onDeleteAll(cocos2d::CCObject* sender);
	void onDeleteSelected(cocos2d::CCObject* sender);
	void onDeleteStartPos(cocos2d::CCObject* sender);
	void onDuplicate(cocos2d::CCObject* sender);
	void onPaste(cocos2d::CCObject* sender);
	void onPause(cocos2d::CCObject* sender);
	void onSelectBuildTab(cocos2d::CCObject* sender);
	void onSettings(cocos2d::CCObject* sender);
	void onToggleGuide(cocos2d::CCObject* sender);
	void redoLastAction(cocos2d::CCObject* sender);
	void removeOffset(GameObject* obj);
	void resetUI();
	void selectBuildTab(int tab);
	void selectObject(GameObject* obj);
	void selectObjectsInRect(cocos2d::CCRect rect);
	void setupCreateMenu();
	void setupDeleteMenu();
	void setupEditMenu();
	void showDeleteConfirmation();
	void showMaxError();
	void sliderChanged(cocos2d::CCObject* sender);
	void toggleDuplicateButton();
	void toggleEditObjectButton();
	void toggleGuideButton();
	void toggleMode(cocos2d::CCObject* sender);
	void toggleSwipe(cocos2d::CCObject* sender);
	void transformObject(GameObject* obj, EditCommand command);
	void transformObjectCall(cocos2d::CCObject* sender);
	void undoLastAction(cocos2d::CCObject* sender);
	void updateButtons();
	void updateCreateMenu(bool goToSelected);
	void updateDeleteMenu();
	void updateEditMenu();
	void updatePercentLabel();
	void updateSlider();
	float valueFromXPos(float x);
	float xPosFromValue(float value);
	void zoomGameLayer(bool zoomIn);
	void zoomIn(cocos2d::CCObject* sender);
	void zoomOut(cocos2d::CCObject* sender);

	EditButtonBar* m_buttonBar; // 0x114 (bar of the selected build tab, set by selectBuildTab)
	EditButtonBar* m_editButtonBar; // 0x118 (move/transform buttons, createMoveMenu)
	Slider* m_positionSlider; // 0x11c (sliderChanged / updateSlider)
	float unk_0x120; // 0x120 (init: screenBottom + 20; not read by any EditorUI function)
	float m_editAreaBottom; // 0x124 (screen y; init: barBG y + barBG height + 20. clickOnPosition ignores touches below it, constrainGameLayerPosition/getXMin keep the level above it)
	float m_toolbarHeight; // 0x128 (edit_barBG_001.png texture height)
	bool m_swipeEnabled; // 0x12c (toggleSwipe)
	bool m_swipeSelecting; // 0x12d (ccTouchBegan sets it on a swipe in edit mode; draw() draws m_touchStart..m_swipeEnd while set; ccTouchEnded selects that rect)
	bool m_updateTimeMarkers; // 0x12e (moveObject sets it when a speed object (keys 200-203) moved; moveObjectCall then calls DrawGridLayer::updateTimeMarkers; not set by the ctor)
	cocos2d::CCPoint m_lastSwipeGridPos; // 0x130 (ccTouchMoved: grid-snapped touch while swiping in build/delete mode; zeroed by ccTouchEnded and onCreateObject; never read in 1.71)
	cocos2d::CCArray* m_selectedObjects; // 0x138 (retained)
	cocos2d::CCMenu* m_deleteMenu; // 0x13c
	CCMenuItemSpriteExtra* m_deleteModeBtn; // 0x140 (tag 1)
	CCMenuItemSpriteExtra* m_buildModeBtn; // 0x144 (tag 2)
	CCMenuItemSpriteExtra* m_editModeBtn; // 0x148 (tag 3)
	CCMenuItemSpriteExtra* m_swipeBtn; // 0x14c
	CCMenuItemSpriteExtra* m_deselectBtn; // 0x150
	CCMenuItemSpriteExtra* m_zoomInBtn; // 0x154
	CCMenuItemSpriteExtra* m_zoomOutBtn; // 0x158
	CCMenuItemSpriteExtra* m_undoBtn; // 0x15c
	CCMenuItemSpriteExtra* m_redoBtn; // 0x160
	CCMenuItemSpriteExtra* m_editObjectBtn; // 0x164
	CCMenuItemSpriteExtra* m_duplicateBtn; // 0x168 (GJ_copyBtn_001.png -> onDuplicate)
	CCMenuItemSpriteExtra* m_deleteSelectedBtn; // 0x16c
	CCMenuItemToggler* m_guideToggle; // 0x170
	cocos2d::CCArray* m_createButtonBars; // 0x174 (one EditButtonBar per build tab, retained; not set by the ctor)
	cocos2d::CCMenu* m_tabsMenu; // 0x178 (not set by the ctor)
	cocos2d::CCArray* m_tabsArray; // 0x17c (build tab CCMenuItemTogglers, retained; not set by the ctor)
	int unk_0x180; // 0x180 (TODO: only zeroed by the ctor)
	int unk_0x184; // 0x184 (TODO: only zeroed by the ctor)
	std::string m_selectedObjectFrame; // 0x188
	cocos2d::CCArray* m_createButtonArray; // 0x18c (every CreateMenuItem, retained)
	CC_SYNTHESIZE(EditMode, m_editMode, EditMode); // 0x190
	LevelEditorLayer* m_editorLayer; // 0x194
	cocos2d::CCPoint m_touchStart; // 0x198 (ccTouchBegan: touch point, world space)
	cocos2d::CCPoint m_swipeEnd; // 0x1a0 (current corner of the swipe-select rect, ccTouchMoved)
	cocos2d::CCPoint m_lastScrollPos; // 0x1a8 (last touch point while dragging the game layer, ccTouchMoved)
	cocos2d::CCPoint m_clickPos; // 0x1b0 (clickOnPosition: touch in game layer space; read by onDelete / onCreateObject)
	GameObject* m_selectedObject; // 0x1b8
	bool m_isScrolling; // 0x1bc (set by ccTouchMoved once the touch moved >= 20 from m_touchStart; ccTouchEnded then doesn't click)
	std::string m_clipboard; // 0x1c0 (onCopy writes, onPaste reads)
	cocos2d::CCLabelBMFont* m_percentLabel; // 0x1c4 (updatePercentLabel; TODO: never created by any 1.71 EditorUI function)
	int m_selectedTab; // 0x1c8
};

#endif
