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
// 1.3: moveObjectCall's jump table covers 1..8, transformObject handles 9..12.
enum EditCommand {
	kEditCommandLeft = 1, // edit_leftBtn_001.png
	kEditCommandRight = 2, // edit_rightBtn_001.png
	kEditCommandUp = 3, // edit_upBtn_001.png
	kEditCommandDown = 4, // edit_downBtn_001.png
	kEditCommandLeft2 = 5, // edit_leftBtn2_001.png
	kEditCommandRight2 = 6, // edit_rightBtn2_001.png
	kEditCommandUp2 = 7, // edit_upBtn2_001.png
	kEditCommandDown2 = 8, // edit_downBtn2_001.png
	kEditCommandFlipX = 9, // edit_flipXBtn_001.png
	kEditCommandFlipY = 10, // edit_flipYBtn_001.png
	kEditCommandRotateCW = 11, // edit_cwBtn_001.png
	kEditCommandRotateCCW = 12 // edit_ccwBtn_001.png
};

// 1.3: size 0x250 (operator new in EditorUI::create @0x157ec8)
// bases: CCLayer, FLAlertLayerProtocol, ColorSelectDelegate (colorSelectClosed(ColorSelectPopup*) not overridden)
// offsets below are the 1.3 ones (cocos2d-x 2.0.1 base sizes)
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
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool btn2);

	void applyOffset(GameObject* obj);
	void clickOnPosition(cocos2d::CCPoint pos);
	void colorSelectClosed(cocos2d::ccColor3B color);
	void constrainGameLayerPosition();
	void createMoveMenu();
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void deselectAll(cocos2d::CCObject* = nullptr);
	void deselectObject();
	void disableButton(CCMenuItemSpriteExtra* btn);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void editObject(cocos2d::CCObject* = nullptr);
	void enableButton(CCMenuItemSpriteExtra* btn);
	CCMenuItemSpriteExtra* getButton(char const* label, int width, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu);
	CreateMenuItem* getCreateBtn(char const* frame, int bgType);
	cocos2d::CCPoint getGridSnappedPos(cocos2d::CCPoint pos);
	CCMenuItemSpriteExtra* getModeBtn(char const* sprite, int tag);
	cocos2d::CCPoint getRelativeOffset(GameObject* obj);
	CCMenuItemSpriteExtra* getSpriteButton(char const* sprite, cocos2d::SEL_MenuHandler selector, cocos2d::CCMenu* menu, float scale);
	cocos2d::CCPoint getTouchPoint(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	float getXMin();
	void moveObject(GameObject* obj, cocos2d::CCPoint offset);
	void moveObjectCall(cocos2d::CCNode* sender);
	cocos2d::CCPoint offsetForFrame(char const* frame);
	void onCreate();
	void onCreateButton(cocos2d::CCNode* sender);
	void onCreateObject(char const* frame);
	void onDelete();
	void onDeleteAll();
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onPause(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSettings(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void redoLastAction(cocos2d::CCObject* = nullptr);
	void removeOffset(GameObject* obj);
	void resetUI();
	void selectObject(GameObject* obj);
	void selectObjectsInRect(cocos2d::CCRect rect);
	void setupCreateMenu();
	void setupDeleteMenu();
	void setupEditMenu();
	void showDeleteConfirmation();
	void showMaxError();
	void sliderChanged(SliderThumb* thumb);
	void toggleMode(cocos2d::CCNode* sender);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void toggleSwipe(cocos2d::CCObject* = nullptr);
	void transformObject(GameObject* obj, EditCommand command);
	void transformObjectCall(cocos2d::CCNode* sender);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void undoLastAction(cocos2d::CCObject* = nullptr);
	void updateCreateMenu();
	void updateDeleteMenu();
	void updateEditMenu();
	void updateSlider();
	float valueFromXPos(float x);
	float xPosFromValue(float value);
	void zoomGameLayer(bool zoomIn);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void zoomIn(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void zoomOut(cocos2d::CCObject* = nullptr);

	EditButtonBar* m_buttonBar; // 0x144 (the build bar, setupCreateMenu)
	EditButtonBar* m_editButtonBar; // 0x148 (move/transform buttons, createMoveMenu)
	Slider* m_positionSlider; // 0x14c (sliderChanged / updateSlider)
	float unk_0x120; // 0x150 (init: screenBottom + 20; not read by any EditorUI function)
	float m_editAreaBottom; // 0x154 (screen y; init: barBG y + barBG height. clickOnPosition ignores touches below it, constrainGameLayerPosition/getXMin keep the level above it)
	float m_toolbarHeight; // 0x158 (edit_barBG_001.png texture height)
	bool m_swipeEnabled; // 0x15c (toggleSwipe)
	bool m_swipeSelecting; // 0x15d (ccTouchBegan sets it on a swipe in edit mode; draw() draws m_touchStart..m_swipeEnd while set; ccTouchEnded selects that rect)
	cocos2d::CCPoint m_lastSwipeGridPos; // 0x160 (ccTouchMoved: grid-snapped touch while swiping in build/delete mode; zeroed by ccTouchEnded and onCreateObject; never read)
	cocos2d::CCArray* m_selectedObjects; // 0x180 (retained)
	cocos2d::CCMenu* m_deleteMenu; // 0x184 (empty in 1.3: setupDeleteMenu adds no buttons)
	CCMenuItemSpriteExtra* m_deleteModeBtn; // 0x188 (tag 1)
	CCMenuItemSpriteExtra* m_buildModeBtn; // 0x18c (tag 2)
	CCMenuItemSpriteExtra* m_editModeBtn; // 0x190 (tag 3)
	CCMenuItemSpriteExtra* m_swipeBtn; // 0x194
	CCMenuItemSpriteExtra* m_deselectBtn; // 0x198
	CCMenuItemSpriteExtra* m_zoomInBtn; // 0x19c
	CCMenuItemSpriteExtra* m_zoomOutBtn; // 0x1a0
	CCMenuItemSpriteExtra* m_undoBtn; // 0x1a4
	CCMenuItemSpriteExtra* m_redoBtn; // 0x1a8
	CCMenuItemSpriteExtra* m_editObjectBtn; // 0x1ac (createMoveMenu; updateEditMenu shows it for the tint triggers)
	int unk_0x180; // 0x1b0 (TODO: not touched by any 1.3 EditorUI function; zeroed by the memset in create)
	int unk_0x184; // 0x1b4 (TODO: same)
	std::string m_selectedObjectFrame; // 0x1b8 (" " = nothing selected, set by setupCreateMenu)
	cocos2d::CCArray* m_createButtonArray; // 0x1bc (every CreateMenuItem, retained)
	CC_SYNTHESIZE(EditMode, m_editMode, EditMode); // 0x1c0
	LevelEditorLayer* m_editorLayer; // 0x1c4
	cocos2d::CCPoint m_touchStart; // 0x1c8 (ccTouchBegan: touch point, world space)
	cocos2d::CCPoint m_swipeEnd; // 0x1e8 (current corner of the swipe-select rect, ccTouchMoved)
	cocos2d::CCPoint m_lastScrollPos; // 0x208 (last touch point while dragging the game layer, ccTouchMoved)
	cocos2d::CCPoint m_clickPos; // 0x228 (clickOnPosition: touch in game layer space; read by onDelete / onCreateObject)
	GameObject* m_selectedObject; // 0x248
	bool m_isScrolling; // 0x24c (set by ccTouchMoved once the touch moved >= 20 from m_touchStart; ccTouchEnded then doesn't click)
};

#endif
