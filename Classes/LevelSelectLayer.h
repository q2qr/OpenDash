#ifndef _LEVEL_SELECT_LAYER_H_
#define _LEVEL_SELECT_LAYER_H_

#include "cocos2d.h"
#include "BoomScrollLayer.h"

// size 0x13c
class GJGroundLayer;

class LevelSelectLayer : public cocos2d::CCLayer, public BoomScrollLayerDelegate, public DynamicScrollDelegate
{
public:
    LevelSelectLayer();
    virtual ~LevelSelectLayer();
    static cocos2d::CCScene* scene(int page);
    static LevelSelectLayer* create(int page);
    bool init(int page);
    void onDownload(CCObject* sender);
    void onBack(CCObject* sender);
    void onInfo(CCObject* sender);
    void onPlay(CCObject* sender);
    void onPrev(CCObject* sender);
    void onNext(CCObject* sender);
    virtual void keyBackClicked();
    virtual void keyDown(cocos2d::enumKeyCodes key);
    cocos2d::ccColor3B colorForPage(int page);
    cocos2d::ccColor3B getColorValue(int page1, int page2, float progress);
	virtual void scrollLayerMoved(cocos2d::CCPoint pos);
	virtual void updatePageWithObject(cocos2d::CCObject* page, cocos2d::CCObject* object);

	// BoomScrollLayerDelegate vtable at 0x118, DynamicScrollDelegate vtable at 0x11c
	float m_windowWidth; // 0x120
	cocos2d::CCSprite* m_background; // 0x124
	GJGroundLayer* m_ground; // 0x128 (2.011: GJGroundLayer)
    BoomScrollLayer* m_scrollLayer; // 0x12c
	int unk_0x130; // 0x130 (only zeroed in the constructor)
	int m_scrolledPage; // 0x134 (unwrapped page index set by scrollLayerMoved)
	bool m_secretCoinAdded; // 0x138 (starts as "geometry.ach.secret04" earned)
};

#endif
