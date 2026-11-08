#ifndef _GJ_COMMENT_LIST_LAYER_H_
#define _GJ_COMMENT_LIST_LAYER_H_

#include "cocos2d.h"
#include "BoomListView.h"

// size 0x188 (no members of its own)
class GJCommentListLayer : public cocos2d::CCLayerColor {
public:
	static GJCommentListLayer* create(BoomListView* listView, const char* title, cocos2d::ccColor4B color, float width, float height);
	bool init(BoomListView* listView, const char* title, cocos2d::ccColor4B color, float width, float height);
};

#endif
