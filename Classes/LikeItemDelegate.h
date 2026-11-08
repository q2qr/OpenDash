#ifndef _LIKE_ITEM_DELEGATE_H
#define _LIKE_ITEM_DELEGATE_H

#include "GameLevelManager.h"

class LikeItemDelegate {
public:
	virtual void likedItem(LikeItemType type, int itemID, bool like) {}
};

#endif
