#ifndef __GeometryDash__GJColorSetupLayer__
#define __GeometryDash__GJColorSetupLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "ColorSelectPopup.h"

class LevelSettingsObject;
class ColorChannelSprite;
class CCMenuItemSpriteExtra;

class ColorSetupDelegate {
public:
	virtual void colorSetupClosed(int colorID) {}
};

// 2.011: sizeof 0x204 (operator new in GJColorSetupLayer::create @0x3dbd10). Pages of the custom
// color channels (24 per page) of a level; picks one (closeOnSelect) or edits it in a ColorSelectPopup.
// vptrs: ColorSelectDelegate 0x1c8, FLAlertLayerProtocol 0x1cc
class GJColorSetupLayer : public FLAlertLayer, public ColorSelectDelegate, public FLAlertLayerProtocol {
public:
	GJColorSetupLayer();
	virtual ~GJColorSetupLayer();
	static GJColorSetupLayer* create(LevelSettingsObject* settings);
	bool init(LevelSettingsObject* settings);
	virtual void keyBackClicked();

	// declaration order = vtable order (0x2b4..0x2c4)
	virtual void colorSelectClosed(ColorSelectPopup* popup);
	CC_SYNTHESIZE(bool, m_closeOnSelect, CloseOnSelect); // 0x1f8
	CC_SYNTHESIZE(ColorSetupDelegate*, m_delegate, Delegate); // 0x1fc

	void onClose(cocos2d::CCObject* sender);
	void onColor(cocos2d::CCObject* sender);
	void onPage(cocos2d::CCObject* sender);
	void showPage(int page);
	void updateSpriteColor(ColorChannelSprite* sprite, cocos2d::CCLabelBMFont* label, int colorID);
	void updateSpriteColors();

	LevelSettingsObject* m_settings; // 0x1d0 (retained)
	cocos2d::CCDictionary* m_unkDict1d4; // 0x1d4 (TODO: unknown; 2.011 only creates, retains and releases it)
	cocos2d::CCDictionary* m_unkDict1d8; // 0x1d8 (TODO: unknown; 2.011 only creates, retains and releases it)
	cocos2d::CCArray* m_colorLabels; // 0x1dc (retained; never released in 2.011)
	cocos2d::CCArray* m_colorSprites; // 0x1e0 (retained; never released in 2.011)
	int m_page; // 0x1e4
	int m_colorsPerPage; // 0x1e8 (24)
	int m_pageCount; // 0x1ec (init sets 0x1046)
	CCMenuItemSpriteExtra* m_prevPageBtn; // 0x1f0 (tag 1)
	CCMenuItemSpriteExtra* m_nextPageBtn; // 0x1f4 (tag 0)
	int m_colorID; // 0x200 (picked color with closeOnSelect)
};

#endif
