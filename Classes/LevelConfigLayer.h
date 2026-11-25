#ifndef _LEVEL_CONFIG_LAYER_H_
#define _LEVEL_CONFIG_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

// 1.3 only (opened by LevelInfoLayer::onStars). size 0x1d8 in the 1.3 binary (operator new in create)
class LevelConfigLayer : public FLAlertLayer {
public:
	LevelConfigLayer();
	virtual ~LevelConfigLayer();
	static LevelConfigLayer* create(int levelID);
	bool init(int levelID);

	virtual void keyBackClicked();

	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onClose(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onDown(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSetStars(cocos2d::CCObject* = nullptr);
	// Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onUp(cocos2d::CCObject* = nullptr);
	void updateStars();

	cocos2d::CCLabelBMFont* m_starsLabel; // 0x1cc (1.3 offset)
	int m_levelID; // 0x1d0
	int m_stars; // 0x1d4
};

#endif
