#ifndef _GJ_MAP_PACK_H
#define _GJ_MAP_PACK_H

#include "cocos2d.h"

class GJMapPack : public cocos2d::CCNode {
public:
	GJMapPack();
	virtual ~GJMapPack();
	static GJMapPack* create();
	static GJMapPack* create(cocos2d::CCDictionary* dict);
	bool init();

	void parsePackLevels(std::string levels);
	void parsePackColors(std::string color1, std::string color2);
	int completedMaps();
	int totalMaps();
	bool hasCompletedMapPack();

	cocos2d::CCArray* m_levels; // 0xe8
	CC_SYNTHESIZE(int, m_packID, PackID); // 0xec
	CC_SYNTHESIZE(int, m_packDifficulty, PackDifficulty); // 0xf0
	CC_SYNTHESIZE(int, m_packStars, PackStars); // 0xf4
	CC_SYNTHESIZE(int, m_packCoins, PackCoins); // 0xf8
	CC_SYNTHESIZE(std::string, m_packName, PackName); // 0xfc
	CC_SYNTHESIZE(std::string, m_packLevels, PackLevels); // 0x100
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_color1, Color1); // 0x104
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_color2, Color2); // 0x107
	CC_SYNTHESIZE_READONLY(int, m_M_ID, M_ID); // 0x10c
};

#endif
