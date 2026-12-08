#ifndef __GeometryDash__GJMoreGamesLayer__
#define __GeometryDash__GJMoreGamesLayer__

#include "cocos2d.h"
#include "GJDropDownLayer.h"

class GJMoreGamesLayer : public GJDropDownLayer {
public:
	GJMoreGamesLayer();
	virtual ~GJMoreGamesLayer();
	static GJMoreGamesLayer* create();
	virtual void customSetup();
	cocos2d::CCArray* getMoreGamesList();

	cocos2d::CCArray* m_gamesList; // 0x1bc
};

#endif /* defined(__GeometryDash__GJMoreGamesLayer__) */
