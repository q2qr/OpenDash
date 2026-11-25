#ifndef _LEVEL_SELECT_LAYER_H_
#define _LEVEL_SELECT_LAYER_H_

#include "cocos2d.h"
#include "BoomScrollLayer.h"

class LevelSelectLayer : public cocos2d::CCLayer, public BoomScrollLayerDelegate
{
public:
    LevelSelectLayer();
    static cocos2d::CCScene* scene(int page);
    static LevelSelectLayer* create(int page);
    bool init(int page);
    void onDownload(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
    void onBack(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
    void onPrev(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
    void onNext(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
    virtual void keyBackClicked();
    cocos2d::ccColor3B colorForPage(int page);
    cocos2d::ccColor3B getColorValue(int page1, int page2, float progress);
	virtual void scrollLayerMoved(cocos2d::CCPoint pos);

	// BoomScrollLayerDelegate vtable at 0x10c
	float m_windowWidth; // 0x110
	cocos2d::CCSprite* m_background; // 0x114
	cocos2d::CCSprite* m_ground; // 0x118
    BoomScrollLayer* m_scrollLayer; // 0x11c
	int unk_0x120; // 0x120 (only zeroed in the constructor)
};

#endif