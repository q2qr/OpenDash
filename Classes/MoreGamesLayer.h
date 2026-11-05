#ifndef __MORE_GAMES_LAYER_H__
#define __MORE_GAMES_LAYER_H__

#include "cocos2d.h"
#include "SlideInLayer.h"
#include "BoomListLayer.h"

class MoreGamesLayer : public SlideInLayer {
public:
	MoreGamesLayer();
	virtual ~MoreGamesLayer();
	static MoreGamesLayer* create();
	virtual void customSetup();
	void updateListBGColor(cocos2d::ccColor3B color);

	BoomListLayer* m_listLayer; // 0x1b0
	cocos2d::CCArray* m_gamesList; // 0x1b4
};

#endif /* __MORE_GAMES_LAYER_H__ */
