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
    void onDownload(CCObject* sender);
    void onBack(CCObject* sender);
    void onInfo(CCObject* sender);
    void onPrev(CCObject* sender);
    void onNext(CCObject* sender);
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