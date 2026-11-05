#ifndef _LEVEL_MANAGER_DELEGATE_H
#define _LEVEL_MANAGER_DELEGATE_H

#include "cocos2d.h"

class LevelManagerDelegate {
public:
	virtual void loadLevelsFinished(cocos2d::CCArray* levels, char const* key) {}
	virtual void loadLevelsFailed(char const* key) {}
	virtual void setupPageInfo(std::string pageInfo, char const* key) {}
};

#endif
