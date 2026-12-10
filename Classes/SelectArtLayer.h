#ifndef __GeometryDash__SelectArtLayer__
#define __GeometryDash__SelectArtLayer__

#include "cocos2d.h"
#include "FLAlertLayer.h"

class SelectArtLayer;

// values from LevelSettingsLayer::onBGArt (0) / onGArt (1) and SelectArtLayer::init
// ("Select Background" / "Select Ground"); names follow Geode's SelectArtType
enum SelectArtType {
	kSelectArtTypeBackground = 0,
	kSelectArtTypeGround = 1
};

class SelectArtDelegate {
public:
	virtual void selectArtClosed(SelectArtLayer* layer) {}
};

// 2.011: size 0x1e0 (operator new in SelectArtLayer::create @0x2b0fd0)
class SelectArtLayer : public FLAlertLayer {
public:
	SelectArtLayer();
	virtual ~SelectArtLayer();
	static SelectArtLayer* create(SelectArtType type);
	bool init(SelectArtType type);
	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void selectArt(cocos2d::CCObject* sender);
	void onSelectCustom(cocos2d::CCObject* sender);
	void updateSelectedCustom(int custom);

	cocos2d::CCArray* m_artSprites; // 0x1c8 (retained)
	cocos2d::CCArray* m_customButtons; // 0x1cc (retained; ground only: the "1"/"2" line ButtonSprites)
	// declaration order = vtable order (0x2b4..0x2c4)
	CC_SYNTHESIZE_READONLY(int, m_selected, Selected); // 0x1d0
	CC_SYNTHESIZE_READONLY(int, m_selectedCustom, SelectedCustom); // 0x1d4 (ctor 1)
	CC_SYNTHESIZE_READONLY(SelectArtType, m_type, Type); // 0x1d8
	CC_SYNTHESIZE(SelectArtDelegate*, m_delegate, Delegate); // 0x1dc
};

#endif /* defined(__GeometryDash__SelectArtLayer__) */
