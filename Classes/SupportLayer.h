#ifndef __SUPPORT_LAYER_H__
#define __SUPPORT_LAYER_H__

#include "cocos2d.h"
#include "GJDropDownLayer.h"

class SupportLayer : public GJDropDownLayer {
public:
	static SupportLayer* create();

	virtual void customSetup();
	virtual void exitLayer(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	void onEmail(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onRobTop(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onCocos2d(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
};

#endif
