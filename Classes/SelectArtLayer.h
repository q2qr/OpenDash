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

// 1.93: size 0x1cc (operator new in SelectArtLayer::create @0x1d9370)
class SelectArtLayer : public FLAlertLayer {
public:
	SelectArtLayer();
	virtual ~SelectArtLayer();
	static SelectArtLayer* create(SelectArtType type);
	bool init(SelectArtType type);
	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void selectArt(cocos2d::CCObject* sender);

	cocos2d::CCArray* m_artSprites; // 0x1bc (retained)
	// declaration order = vtable order (0x27c..0x288)
	CC_SYNTHESIZE_READONLY(int, m_selected, Selected); // 0x1c0
	CC_SYNTHESIZE_READONLY(SelectArtType, m_type, Type); // 0x1c4
	CC_SYNTHESIZE(SelectArtDelegate*, m_delegate, Delegate); // 0x1c8
};

#endif /* defined(__GeometryDash__SelectArtLayer__) */
