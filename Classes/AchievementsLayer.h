#ifndef _ACHIEVEMENTS_LAYER_H_
#define _ACHIEVEMENTS_LAYER_H_

#include "cocos2d.h"
#include "GJDropDownLayer.h"

// 1.3: same object size as GJDropDownLayer (0x200), no members of its own and no paging
class AchievementsLayer : public GJDropDownLayer {
public:
	static AchievementsLayer* create();
	virtual void customSetup();
};

#endif /* _ACHIEVEMENTS_LAYER_H_ */
