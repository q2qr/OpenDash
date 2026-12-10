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
#include "GJRotationControl.h"
#include "GJScaleControl.h"
#include "MusicDownloadManager.h"

class CreateMenuItem;
class EditButtonBar;
class UndoObject;

// TODO: enumerator names unknown; named after the button frames whose tags carry these values
// (getModeBtn tags in EditorUI::init, compared in toggleMode/updateDeleteMenu/updateCreateMenu/updateEditMenu)
enum EditMode {
	kEditModeNone = 0, // init sets m_editMode = 0 before toggleMode(m_buildModeBtn)
	kEditModeDelete = 1, // edit_deleteBtn_001.png
	kEditModeCreate = 2, // edit_buildBtn_001.png
	kEditModeEdit = 3 // edit_editBtn_001.png
};

// TODO: enumerator names unknown; named after the createMoveMenu button frames that carry these tags.
// moveForCommand cases 13..16 are the small (+-0.5) moves.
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
	kEditCommandSmallLeft = 13, // edit_leftBtn_001.png again, sprite at 0.8 scale (one-unit move)
	kEditCommandSmallRight = 14, // edit_rightBtn_001.png again, sprite at 0.8 scale
	kEditCommandSmallUp = 15, // edit_upBtn_001.png again, sprite at 0.8 scale
	kEditCommandSmallDown = 16, // edit_downBtn_001.png again, sprite at 0.8 scale
	kEditCommandFlipX = 17, // edit_flipXBtn_001.png
	kEditCommandFlipY = 18, // edit_flipYBtn_001.png
	kEditCommandRotateCW = 19, // edit_cwBtn_001.png
	kEditCommandRotateCCW = 20, // edit_ccwBtn_001.png
	kEditCommandRotate45R = 21, // edit_rotate45rBtn_001.png (2.011)
	kEditCommandRotate45L = 22, // edit_rotate45lBtn_001.png (2.011)
	kEditCommandRotateFree = 23, // edit_freeRotateBtn_001.png (activateRotationControl)
	kEditCommandRotateSnap = 24, // edit_rotateSnapBtn_001.png (transformObjectCall -> LevelEditorLayer::rotationForSlopeNearObject)
	kEditCommandScale = 25 // edit_scaleBtn_001.png (activateScaleControl, 2.011)
};

// 2.011: size 0x2a0 (operator new in EditorUI::create @0x2d3f60)
// bases: CCLayer (0x118 with the keyboard/mouse delegates), FLAlertLayerProtocol (vptr 0x118), ColorSelectDelegate (vptr 0x11c),
// GJRotationControlDelegate (vptr 0x120), GJScaleControlDelegate (vptr 0x124), MusicDownloadDelegate (vptr 0x128)
class EditorUI : public cocos2d::CCLayer, public FLAlertLayerProtocol, public ColorSelectDelegate, public GJRotationControlDelegate,
	public GJScaleControlDelegate, public MusicDownloadDelegate {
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

	// primary vtable 0x21c..0x264 in this order (keyMenuClicked at 0x220 is CCLayer's)
	virtual void keyBackClicked();
	virtual void keyDown(cocos2d::enumKeyCodes key); // Windows virtual key codes
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);
	virtual void songStateChanged();
	virtual void keyUp(cocos2d::enumKeyCodes key);
	virtual void scrollWheel(float y, float x);
	virtual void angleChangeBegin();
	virtual void angleChangeEnded();
	virtual void angleChanged(float angle);
	virtual void scaleChangeBegin();
	virtual void scaleChangeEnded();
	virtual void scaleChanged(float scale);

	void activateScaleControl(cocos2d::CCObject* sender);
	void addSnapPosition(cocos2d::CCPoint pos);
	cocos2d::CCArray* createCustomItems();
	void deactivateScaleControl();
	void deselectTargetPortals();
	void disableButton(CreateMenuItem* btn);
	void enableButton(CreateMenuItem* btn);
	CreateMenuItem* getCreateMenuItemButton(cocos2d::CCSprite* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale, int buttonType, cocos2d::CCPoint offset);
	cocos2d::CCPoint getGroupCenter(cocos2d::CCArray* objects, bool ignoreGroupParent);
	CreateMenuItem* menuItemFromObjectString(std::string str, int key);
	void onDeleteCustomItem(cocos2d::CCObject* sender);
	void onNewCustomItem(cocos2d::CCObject* sender);
	void orderDownCustomItem(cocos2d::CCObject* sender);
	void orderUpCustomItem(cocos2d::CCObject* sender);
	bool positionIsInSnapped(cocos2d::CCPoint pos);
	void recreateButtonTabs();
	void reloadCustomItems();
	void repositionObjectsToCenter(cocos2d::CCArray* objects, cocos2d::CCPoint pos, bool ignoreGroupParent);
	void scaleObjects(cocos2d::CCArray* objects, float scale, cocos2d::CCPoint pivot);
	void showMaxCoinError();
	void showUI(bool show);
	void toggleObjectInfoLabel();
	void updateObjectInfoLabel();
	void updateScaleControl();

	void activateRotationControl(cocos2d::CCObject* sender);
	void applyOffset(GameObject* obj);
	cocos2d::CCPoint applySpecialOffset(cocos2d::CCPoint offset, GameObject* obj, cocos2d::CCPoint snapPos);
	void changeSelectedObjects(cocos2d::CCArray* objects);
	void clickOnPosition(cocos2d::CCPoint pos);
	void colorSelectClosed(cocos2d::ccColor3B color);
	void constrainGameLayerPosition(float x, float y);
	void constrainGameLayerPosition();
	void createMoveMenu();
	void createUndoSelectObject(bool redo);
	void deactivateRotationControl();
	void deleteObject(GameObject* obj, bool noUndo);
	void deselectAll();
	void deselectObject();
	void deselectObject(GameObject* obj);
	bool editButtonUsable();
	void editObject(cocos2d::CCObject* sender);
	void findSnapObject(cocos2d::CCPoint pos, float range);
	void findSnapObject(cocos2d::CCArray* objects, float range);
	void flipObjectsX(cocos2d::CCArray* objects);
	void flipObjectsY(cocos2d::CCArray* objects);
	CCMenuItemSpriteExtra* getButton(char const* label, int width, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu);
	std::string copyObjects(cocos2d::CCArray* objects);
	void editGroup(cocos2d::CCObject* sender);
	CreateMenuItem* getCreateBtn(int key, int bgType);
	GameObject* getCycledObject(cocos2d::CCArray* objects, bool unk);
	cocos2d::CCPoint getLimitedPosition(cocos2d::CCPoint pos);
	cocos2d::CCPoint getGridSnappedPos(cocos2d::CCPoint pos);
	CCMenuItemSpriteExtra* getModeBtn(char const* sprite, int tag);
	cocos2d::CCPoint getRelativeOffset(GameObject* obj);
	cocos2d::CCArray* getSelectedObjects();
	CCMenuItemSpriteExtra* getSpriteButton(cocos2d::CCSprite* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale, int buttonType, cocos2d::CCPoint offset);
	CCMenuItemSpriteExtra* getSpriteButton(char const* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale, int buttonType, cocos2d::CCPoint offset);
	CCMenuItemSpriteExtra* getSpriteButton(char const* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale);
	cocos2d::CCPoint getTouchPoint(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	float getXMin(int x);
	bool isSpecialSnapObject(int key);
	cocos2d::CCPoint moveForCommand(EditCommand command);
	void moveGamelayer(cocos2d::CCPoint offset);
	void moveObject(GameObject* obj, cocos2d::CCPoint offset);
	void moveObjectCall(EditCommand command);
	void moveObjectCall(cocos2d::CCObject* sender);
	cocos2d::CCPoint offsetForKey(int key);
	void onCopy(cocos2d::CCObject* sender);
	bool onCreate();
	void onCreateButton(cocos2d::CCObject* sender);
	GameObject* onCreateObject(int key);
	void onDelete(cocos2d::CCObject* sender);
	void onDeleteAll(cocos2d::CCObject* sender);
	void onDeleteInfo(cocos2d::CCObject* sender);
	void onDeleteSelected(cocos2d::CCObject* sender);
	void onDeleteSelectedType(cocos2d::CCObject* sender);
	void onDeleteStartPos(cocos2d::CCObject* sender);
	void onDeselectAll(cocos2d::CCObject* sender);
	void onDuplicate(cocos2d::CCObject* sender);
	void onGroupDown(cocos2d::CCObject* sender);
	void onGroupUp(cocos2d::CCObject* sender);
	void onPaste(cocos2d::CCObject* sender);
	void onPause(cocos2d::CCObject* sender);
	void onPlayback(cocos2d::CCObject* sender);
	void onPlaytest(cocos2d::CCObject* sender);
	void onSelectBuildTab(cocos2d::CCObject* sender);
	void onSettings(cocos2d::CCObject* sender);
	void onStopPlaytest(cocos2d::CCObject* sender);
	void onToggleGuide(cocos2d::CCObject* sender);
	void onUpdateDeleteFilter(cocos2d::CCObject* sender);
	void playerTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void playerTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void playtestStopped();
	cocos2d::CCArray* pasteObjects(std::string str);
	cocos2d::CCPoint positionWithoutOffset(GameObject* obj);
	void redoLastAction(cocos2d::CCObject* sender);
	void removeOffset(GameObject* obj);
	void resetUI();
	void rotateObjects(cocos2d::CCArray* objects, float angle, cocos2d::CCPoint pivot);
	float rotationforCommand(EditCommand command);
	void selectBuildTab(int tab);
	void selectObject(GameObject* obj);
	void selectObjects(cocos2d::CCArray* objects);
	void selectObjectsInRect(cocos2d::CCRect rect);
	void setupCreateMenu();
	void setupDeleteMenu();
	void setupEditMenu();
	bool shouldDeleteObject(GameObject* obj);
	bool shouldSnap(GameObject* obj);
	void showDeleteConfirmation();
	void showMaxError();
	void sliderChanged(cocos2d::CCObject* sender);
	void toggleDuplicateButton();
	void toggleEditObjectButton();
	void toggleEnableRotate(cocos2d::CCObject* sender);
	void toggleFreeMove(cocos2d::CCObject* sender);
	void toggleGuideButton();
	void toggleMode(cocos2d::CCObject* sender);
	void toggleSnap(cocos2d::CCObject* sender);
	void toggleSpecialEditButtons();
	void toggleSwipe(cocos2d::CCObject* sender);
	void transformObject(GameObject* obj, EditCommand command, bool noOffset);
	void transformObjectCall(EditCommand command);
	void transformObjectCall(cocos2d::CCObject* sender);
	bool tryDeleteObject(GameObject* obj, bool noUndo);
	void tryUpdateTimeMarkers();
	void undoLastAction(cocos2d::CCObject* sender);
	void updateButtons();
	void updateCreateMenu(bool goToSelected);
	void updateDeleteButtons();
	void updateDeleteMenu();
	void updateEditMenu();
	void updateGridNodeSize();
	void updateGridNodeSize(int key);
	void updateGroupIDLabel();
	void updatePercentLabel();
	void updatePlaybackBtn();
	void updateSlider();
	void updateZoom(float scale);
	float valueFromXPos(float x);
	float xPosFromValue(float value);
	void zoomGameLayer(bool zoomIn);
	void zoomIn(cocos2d::CCObject* sender);
	void zoomOut(cocos2d::CCObject* sender);

	EditButtonBar* m_customTabBar; // 0x12c (setupCreateMenu: bar of custom items; reloadCustomItems reloads it)
	bool m_errorAlertShown; // 0x130 (showMaxError / showMaxCoinError set it; FLAlert_Clicked clears it)
	cocos2d::CCArray* m_uiItems; // 0x134 (retained; init collects the toolbar nodes showUI toggles)
	float m_gridSize; // 0x138 (ObjectToolbox::gridNodeSizeForKey, sent to DrawGridLayer::setActiveGridNodeSize)
	int m_player1TouchID; // 0x13c
	int m_player2TouchID; // 0x140
	CC_SYNTHESIZE_READONLY(bool, m_musicGuideActive, MusicGuideActive); // 0x144 (TODO: no EditorUI function sets it)
	CC_SYNTHESIZE_READONLY(UndoObject*, m_storedUndoObject, StoredUndoObject); // 0x148 (retained by the setter)
	virtual void setStoredUndoObject(UndoObject* obj);
	bool m_spaceHeld; // 0x14c (keyDown/keyUp space: the touch scrolls)
	bool m_duplicatedOnTouch; // 0x14d (ccTouchBegan alt+drag duplicated; ccTouchEnded also sets it when the drag ended where it began: no undo)
	bool m_clickedOnTouch; // 0x14e (ccTouchBegan already clicked the touched object)
	bool m_rotateSnapActive; // 0x14f (transformObjectCall sets it around transformObject for kEditCommandRotateSnap)
	int m_rotationTouchID; // 0x150
	int m_scaleTouchID; // 0x154
	int m_touchID; // 0x158
	cocos2d::CCLabelBMFont* m_objectInfoLabel; // 0x15c (updateObjectInfoLabel / toggleObjectInfoLabel)
	GJRotationControl* m_rotationControl; // 0x160 (retained)
	cocos2d::CCPoint m_pivotPoint; // 0x164
	bool m_selectionChanged; // 0x16c
	GJScaleControl* m_scaleControl; // 0x170 (retained)
	cocos2d::CCDictionary* m_editButtonDict; // 0x174 (free rotate / rotate snap buttons by "%i" tag, retained)
	EditButtonBar* m_buttonBar; // 0x178 (bar of the selected build tab)
	EditButtonBar* m_editButtonBar; // 0x17c (createMoveMenu)
	Slider* m_positionSlider; // 0x180
	float m_toolbarTop; // 0x184 (init: screenBottom + 20)
	CC_SYNTHESIZE_READONLY(float, m_editAreaBottom, LimitY); // 0x188
	float m_toolbarHeight; // 0x18c
	bool m_swipeEnabled; // 0x190 (GV "0003")
	bool m_swipeSelecting; // 0x191
	bool m_swipeOrShift; // 0x192 (ccTouchBegan: swipe enabled or shift held)
	bool m_movedOnTouch; // 0x193
	bool m_freeMoveEnabled; // 0x194 (GV "0004")
	bool m_dragging; // 0x195
	bool m_justSelected; // 0x196
	bool m_updateTimeMarkers; // 0x197
	cocos2d::CCPoint m_lastSwipeGridPos; // 0x198
	cocos2d::CCArray* m_snapPositions; // 0x1a0 (retained; addSnapPosition / positionIsInSnapped)
	cocos2d::CCPoint m_dragStartPos; // 0x1a4
	cocos2d::CCArray* m_selectedObjects; // 0x1ac (retained)
	cocos2d::CCMenu* m_deleteMenu; // 0x1b0
	cocos2d::CCArray* m_customItemButtons; // 0x1b4 (retained, created by the first createCustomItems)
	CCMenuItemSpriteExtra* m_deleteModeBtn; // 0x1b8 (tag 1)
	CCMenuItemSpriteExtra* m_buildModeBtn; // 0x1bc (tag 2)
	CCMenuItemSpriteExtra* m_editModeBtn; // 0x1c0 (tag 3)
	CCMenuItemSpriteExtra* m_swipeBtn; // 0x1c4
	CCMenuItemSpriteExtra* m_freeMoveBtn; // 0x1c8
	CCMenuItemSpriteExtra* m_deselectBtn; // 0x1cc
	CCMenuItemSpriteExtra* m_snapBtn; // 0x1d0
	CCMenuItemSpriteExtra* m_rotateBtn; // 0x1d4
	CCMenuItemSpriteExtra* m_playbackBtn; // 0x1d8
	CCMenuItemSpriteExtra* m_playtestBtn; // 0x1dc
	CCMenuItemSpriteExtra* m_playtestStopBtn; // 0x1e0
	CCMenuItemSpriteExtra* m_trashBtn; // 0x1e4 (GJ_trashBtn_001.png, onDeleteSelected)
	CCMenuItemSpriteExtra* m_undoBtn; // 0x1e8
	CCMenuItemSpriteExtra* m_redoBtn; // 0x1ec
	CCMenuItemSpriteExtra* m_editObjectBtn; // 0x1f0
	CCMenuItemSpriteExtra* m_editGroupBtn; // 0x1f4 (GJ_groupIDBtn_001.png; not set by the ctor)
	CCMenuItemSpriteExtra* m_duplicateBtn; // 0x1f8
	CCMenuItemSpriteExtra* m_copyBtn; // 0x1fc (not set by the ctor)
	CCMenuItemSpriteExtra* m_pasteBtn; // 0x200 (not set by the ctor)
	CCMenuItemToggler* m_guideToggle; // 0x204
	cocos2d::CCArray* m_createButtonBars; // 0x208 (retained; not set by the ctor)
	cocos2d::CCMenu* m_tabsMenu; // 0x20c
	cocos2d::CCArray* m_tabsArray; // 0x210 (retained)
	cocos2d::CCSprite* m_deleteTypeIcon; // 0x214 (icon on m_deleteTypeBtn)
	cocos2d::CCSprite* m_deleteFilterIcon; // 0x218 (icon on m_deleteFilterCustom)
	CCMenuItemSpriteExtra* m_deleteSelectedBtn; // 0x21c
	CCMenuItemSpriteExtra* m_deleteTypeBtn; // 0x220 (onDeleteSelectedType)
	CCMenuItemSpriteExtra* m_deleteFilterNone; // 0x224 (tag 0)
	CCMenuItemSpriteExtra* m_deleteFilterStatic; // 0x228 (tag 2)
	CCMenuItemSpriteExtra* m_deleteFilterDetails; // 0x22c (tag 1)
	CCMenuItemSpriteExtra* m_deleteFilterCustom; // 0x230 (tag 3)
	cocos2d::CCLabelBMFont* m_groupIDLabel; // 0x234 (updateGroupIDLabel)
	CCMenuItemSpriteExtra* m_groupUpBtn; // 0x238 (onGroupUp)
	CCMenuItemSpriteExtra* m_groupDownBtn; // 0x23c (onGroupDown)
	int unk_0x240; // 0x240 (TODO: only zeroed by the ctor)
	int unk_0x244; // 0x244 (TODO: only zeroed by the ctor)
	int m_selectedObjectKey; // 0x248 (1.93: object key; was the frame string)
	cocos2d::CCArray* m_createButtonArray; // 0x24c (retained)
	cocos2d::CCArray* m_customObjectButtons; // 0x250 (retained; createCustomItems fills it)
	CC_SYNTHESIZE(EditMode, m_editMode, EditMode); // 0x254
	LevelEditorLayer* m_editorLayer; // 0x258
	cocos2d::CCPoint m_touchStart; // 0x25c
	cocos2d::CCPoint m_swipeEnd; // 0x264
	cocos2d::CCPoint m_lastTouchStart; // 0x26c (ccTouchEnded copies m_touchStart; TODO: no reader found)
	cocos2d::CCPoint m_lastTouchPos; // 0x274 (drag / scroll)
	cocos2d::CCPoint m_clickPos; // 0x27c (clickOnPosition, game layer space)
	GameObject* m_selectedObject; // 0x284
	GameObject* m_dragObject; // 0x288
	bool m_isScrolling; // 0x28c
	bool m_isDragging; // 0x28d
	std::string m_clipboard; // 0x290
	cocos2d::CCLabelBMFont* m_percentLabel; // 0x294 (TODO: never created by any EditorUI function)
	int m_selectedTab; // 0x298
	int m_selectIndex; // 0x29c (editor select index; incremented by every ccTouchEnded)
};

#endif
