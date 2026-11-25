#ifndef _SHARE_LEVEL_LAYER_H_
#define _SHARE_LEVEL_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class GJGameLevel;

// size 0x1a8
class ShareLevelLayer : public FLAlertLayer {
public:
	ShareLevelLayer();
	virtual ~ShareLevelLayer();
	static ShareLevelLayer* create(GJGameLevel* level);
	bool init(GJGameLevel* level);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onShare(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	GJGameLevel* m_level; // 0x1a4
};

#endif
