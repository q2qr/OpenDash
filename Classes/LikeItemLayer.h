#ifndef _LIKE_ITEM_LAYER_H_
#define _LIKE_ITEM_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LikeItemDelegate.h"

// size 0x1b0
class LikeItemLayer : public FLAlertLayer {
public:
	LikeItemLayer();
	virtual ~LikeItemLayer();
	static LikeItemLayer* create(LikeItemType type, int itemID);
	bool init(LikeItemType type, int itemID);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onLike(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onDislike(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void triggerLike(bool like);

	LikeItemType m_itemType; // 0x1a4
	int m_itemID; // 0x1a8
	CC_SYNTHESIZE(LikeItemDelegate*, m_delegate, Delegate); // 0x1ac
};

#endif
