#ifndef __STATS_OBJECT_H__
#define __STATS_OBJECT_H__

#include "cocos2d.h"

class StatsObject : public cocos2d::CCObject {
public:
	static StatsObject* create(const char* key, int value);
	bool init(const char* key, int value);

	CC_SYNTHESIZE_READONLY(const char*, m_key, Key); // 0x18
	CC_SYNTHESIZE_READONLY(int, m_value, Value); // 0x1c
};

#endif /* __STATS_OBJECT_H__ */
