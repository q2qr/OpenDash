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
// moveForCommand also has cases 13..16 (+-1 unit moves); no button or key uses them in 1.8.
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
	kEditCommandRotateCCW = 20, // edit_ccwBtn_001.png
	kEditCommandRotateFree = 21, // edit_freeRotateBtn_001.png (activateRotationControl)
	kEditCommandRotateSnap = 22 // edit_rotateSnapBtn_001.png (transformObjectCall -> LevelEditorLayer::rotationForSlopeNearObject)
};

// size 0x254 (operator new in EditorUI::create @0x22afe0)
// bases: CCLayer (0x118 with the keyboard/mouse delegates), FLAlertLayerProtocol (vptr 0x118), ColorSelectDelegate (vptr 0x11c),
// GJRotationControlDelegate (vptr 0x120)
class EditorUI : public cocos2d::CCLayer, public FLAlertLayerProtocol, public ColorSelectDelegate, public GJRotationControlDelegate {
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

	// primary vtable 0x21c..0x254 in this order
	virtual void keyBackClicked();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);
	virtual void keyDown(int key); // macOS virtual key codes
	virtual void keyUp(int key);
	virtual void scrollWheel(float y, float x);
	virtual void angleChangeBegin();
	virtual void angleChangeEnded();
	virtual void angleChanged(float angle);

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
	void disableButton(CCMenuItemSpriteExtra* btn);
	bool editButtonUsable();
	void editObject(cocos2d::CCObject* sender);
	void enableButton(CCMenuItemSpriteExtra* btn);
	void findSnapObject(cocos2d::CCPoint pos, float range);
	void findSnapObject(cocos2d::CCArray* objects, float range);
	void flipObjectsX(cocos2d::CCArray* objects);
	void flipObjectsY(cocos2d::CCArray* objects);
	CCMenuItemSpriteExtra* getButton(char const* label, int width, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu);
	CreateMenuItem* getCreateBtn(char const* frame, int bgType);
	CreateMenuItem* getCreateBtn(char const* frame, int bgType, bool colorOverlay);
	GameObject* getCycledObject(cocos2d::CCArray* objects);
	cocos2d::CCPoint getGridSnappedPos(cocos2d::CCPoint pos);
	cocos2d::CCPoint getGroupCenter(cocos2d::CCArray* objects);
	CCMenuItemSpriteExtra* getModeBtn(char const* sprite, int tag);
	cocos2d::CCPoint getRelativeOffset(GameObject* obj);
	cocos2d::CCArray* getSelectedObjects();
	CCMenuItemSpriteExtra* getSpriteButton(cocos2d::CCSprite* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale, int buttonType, cocos2d::CCPoint offset);
	CCMenuItemSpriteExtra* getSpriteButton(char const* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale, int buttonType, cocos2d::CCPoint offset);
	CCMenuItemSpriteExtra* getSpriteButton(char const* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale);
	cocos2d::CCPoint getTouchPoint(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	float getXMin(int x);
	bool isSpecialSnapObject(char const* frame);
	cocos2d::CCPoint moveForCommand(EditCommand command);
	void moveGamelayer(cocos2d::CCPoint offset);
	void moveObject(GameObject* obj, cocos2d::CCPoint offset);
	void moveObjectCall(EditCommand command);
	void moveObjectCall(cocos2d::CCObject* sender);
	cocos2d::CCPoint offsetForFrame(char const* frame);
	void onCopy(cocos2d::CCObject* sender);
	bool onCreate();
	void onCreateButton(cocos2d::CCObject* sender);
	void onCreateObject(char const* frame);
	void onDelete(cocos2d::CCObject* sender);
	void onDeleteAll(cocos2d::CCObject* sender);
	void onDeleteInfo(cocos2d::CCObject* sender);
	void onDeleteSelected(cocos2d::CCObject* sender);
	void onDeleteSelectedType(cocos2d::CCObject* sender);
	void onDeleteStartPos(cocos2d::CCObject* sender);
	void onDeselectAll(cocos2d::CCObject* sender);
	void onDuplicate(cocos2d::CCObject* sender);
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
	void updatePercentLabel();
	void updatePlaybackBtn();
	void updateSlider();
	void updateZoom(float scale);
	float valueFromXPos(float x);
	float xPosFromValue(float value);
	void zoomGameLayer(bool zoomIn);
	void zoomIn(cocos2d::CCObject* sender);
	void zoomOut(cocos2d::CCObject* sender);

	int m_player1TouchID; // 0x124
	int m_player2TouchID; // 0x128
	CC_SYNTHESIZE_READONLY(bool, m_musicGuideActive, MusicGuideActive); // 0x12c (TODO: no 1.8 EditorUI function sets it)
	CC_SYNTHESIZE_READONLY(UndoObject*, m_storedUndoObject, StoredUndoObject); // 0x130 (retained by the setter)
	virtual void setStoredUndoObject(UndoObject* obj);
	bool m_spaceHeld; // 0x134 (keyDown/keyUp space: the touch scrolls)
	bool m_duplicatedOnTouch; // 0x135 (ccTouchBegan alt+drag duplicated; ccTouchEnded also sets it when the drag ended where it began: no undo)
	bool m_clickedOnTouch; // 0x136 (ccTouchBegan already clicked the touched object)
	int m_rotationTouchID; // 0x138
	int m_touchID; // 0x13c
	GJRotationControl* m_rotationControl; // 0x140 (retained)
	cocos2d::CCPoint m_pivotPoint; // 0x144
	bool m_selectionChanged; // 0x14c
	cocos2d::CCDictionary* m_editButtonDict; // 0x150 (free rotate / rotate snap buttons by "%i" tag, retained)
	EditButtonBar* m_buttonBar; // 0x154 (bar of the selected build tab)
	EditButtonBar* m_editButtonBar; // 0x158 (createMoveMenu)
	Slider* m_positionSlider; // 0x15c
	float m_toolbarTop; // 0x160 (init: screenBottom + 20)
	CC_SYNTHESIZE_READONLY(float, m_editAreaBottom, LimitY); // 0x164
	float m_toolbarHeight; // 0x168
	bool m_swipeEnabled; // 0x16c (GV "0003")
	bool m_swipeSelecting; // 0x16d
	bool m_swipeOrShift; // 0x16e (ccTouchBegan: swipe enabled or shift held)
	bool m_movedOnTouch; // 0x16f
	bool m_freeMoveEnabled; // 0x170 (GV "0004")
	bool m_dragging; // 0x171
	bool m_justSelected; // 0x172
	bool m_updateTimeMarkers; // 0x173
	cocos2d::CCPoint m_lastSwipeGridPos; // 0x174
	cocos2d::CCPoint m_dragStartPos; // 0x17c
	cocos2d::CCArray* m_selectedObjects; // 0x184 (retained)
	cocos2d::CCMenu* m_deleteMenu; // 0x188
	CCMenuItemSpriteExtra* m_deleteModeBtn; // 0x18c (tag 1)
	CCMenuItemSpriteExtra* m_buildModeBtn; // 0x190 (tag 2)
	CCMenuItemSpriteExtra* m_editModeBtn; // 0x194 (tag 3)
	CCMenuItemSpriteExtra* m_swipeBtn; // 0x198
	CCMenuItemSpriteExtra* m_freeMoveBtn; // 0x19c
	CCMenuItemSpriteExtra* m_deselectBtn; // 0x1a0
	CCMenuItemSpriteExtra* m_snapBtn; // 0x1a4
	CCMenuItemSpriteExtra* m_rotateBtn; // 0x1a8
	CCMenuItemSpriteExtra* m_playbackBtn; // 0x1ac
	CCMenuItemSpriteExtra* m_playtestBtn; // 0x1b0
	CCMenuItemSpriteExtra* m_playtestStopBtn; // 0x1b4
	CCMenuItemSpriteExtra* m_undoBtn; // 0x1b8
	CCMenuItemSpriteExtra* m_redoBtn; // 0x1bc
	CCMenuItemSpriteExtra* m_editObjectBtn; // 0x1c0
	CCMenuItemSpriteExtra* m_duplicateBtn; // 0x1c4
	CCMenuItemToggler* m_guideToggle; // 0x1c8
	cocos2d::CCArray* m_createButtonBars; // 0x1cc (retained; not set by the ctor)
	cocos2d::CCMenu* m_tabsMenu; // 0x1d0
	cocos2d::CCArray* m_tabsArray; // 0x1d4 (retained)
	cocos2d::CCSprite* m_deleteTypeIcon; // 0x1d8 (icon on m_deleteTypeBtn)
	cocos2d::CCSprite* m_deleteFilterIcon; // 0x1dc (icon on m_deleteFilterCustom)
	CCMenuItemSpriteExtra* m_deleteSelectedBtn; // 0x1e0
	CCMenuItemSpriteExtra* m_deleteTypeBtn; // 0x1e4 (onDeleteSelectedType)
	CCMenuItemSpriteExtra* m_deleteFilterNone; // 0x1e8 (tag 0)
	CCMenuItemSpriteExtra* m_deleteFilterStatic; // 0x1ec (tag 2)
	CCMenuItemSpriteExtra* m_deleteFilterDetails; // 0x1f0 (tag 1)
	CCMenuItemSpriteExtra* m_deleteFilterCustom; // 0x1f4 (tag 3)
	int unk_0x1f8; // 0x1f8 (TODO: only zeroed by the ctor)
	int unk_0x1fc; // 0x1fc (TODO: only zeroed by the ctor)
	std::string m_selectedObjectFrame; // 0x200
	cocos2d::CCArray* m_createButtonArray; // 0x204 (retained)
	CC_SYNTHESIZE(EditMode, m_editMode, EditMode); // 0x208
	LevelEditorLayer* m_editorLayer; // 0x20c
	cocos2d::CCPoint m_touchStart; // 0x210
	cocos2d::CCPoint m_swipeEnd; // 0x218
	cocos2d::CCPoint m_lastTouchStart; // 0x220 (ccTouchEnded copies m_touchStart; TODO: no reader found)
	cocos2d::CCPoint m_lastTouchPos; // 0x228 (drag / scroll)
	cocos2d::CCPoint m_clickPos; // 0x230 (clickOnPosition, game layer space)
	GameObject* m_selectedObject; // 0x238
	GameObject* m_dragObject; // 0x23c
	bool m_isScrolling; // 0x240
	bool m_isDragging; // 0x241
	std::string m_clipboard; // 0x244
	cocos2d::CCLabelBMFont* m_percentLabel; // 0x248 (TODO: never created by any EditorUI function)
	int m_selectedTab; // 0x24c
	int m_selectIndex; // 0x250 (editor select index; incremented by every ccTouchEnded)
};

#endif
