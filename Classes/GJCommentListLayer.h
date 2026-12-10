#ifndef _GJ_COMMENT_LIST_LAYER_H_
#define _GJ_COMMENT_LIST_LAYER_H_

#include "cocos2d.h"
#include "BoomListView.h"

// size 0x198 (2.011)
class GJCommentListLayer : public cocos2d::CCLayerColor {
public:
	GJCommentListLayer();
	virtual ~GJCommentListLayer();
	static GJCommentListLayer* create(BoomListView* listView, const char* title, cocos2d::ccColor4B color, float width, float height);
	bool init(BoomListView* listView, const char* title, cocos2d::ccColor4B color, float width, float height);

	CC_SYNTHESIZE_READONLY(BoomListView*, m_listView, ListView); // 0x194
};

#endif
