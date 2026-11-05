#ifndef __BOOM_LIST_LAYER_H__
#define __BOOM_LIST_LAYER_H__

#include "cocos2d.h"
#include "BoomListView.h"

class BoomListLayer : public cocos2d::CCLayerColor {
public:
	static BoomListLayer* create(BoomListView* listView, const char* title);
	bool init(BoomListView* listView, const char* title);
};

#endif /* __BOOM_LIST_LAYER_H__ */
