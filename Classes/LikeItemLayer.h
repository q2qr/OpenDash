#ifndef _LIKE_ITEM_LAYER_H_
#define _LIKE_ITEM_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "LikeItemDelegate.h"

// size 0x1d8 (2.011)
class LikeItemLayer : public FLAlertLayer {
public:
	LikeItemLayer();
	virtual ~LikeItemLayer();
	static LikeItemLayer* create(LikeItemType type, int itemID, int accountID);
	bool init(LikeItemType type, int itemID, int accountID);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onLike(cocos2d::CCObject* sender);
	void onDislike(cocos2d::CCObject* sender);
	void triggerLike(bool like);

	LikeItemType m_itemType; // 0x1c8
	int m_itemID; // 0x1cc
	int m_accountID; // 0x1d0, passed to likeItem
	CC_SYNTHESIZE(LikeItemDelegate*, m_delegate, Delegate); // 0x1d4
};

#endif
