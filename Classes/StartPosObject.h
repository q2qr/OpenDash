#ifndef _START_POS_OBJECT_H_
#define _START_POS_OBJECT_H_
#include "cocos2d.h"
#include "GameObject.h"
#include "LevelSettingsObject.h"

// sizeof == 0x2e8 (operator new in StartPosObject::create @0x206d90)
class StartPosObject : public GameObject {
public:
	StartPosObject();
	virtual ~StartPosObject();
	static StartPosObject* create();
	virtual bool init();

	virtual std::string getSaveString();

	CC_SYNTHESIZE_RETAIN(LevelSettingsObject*, m_settings, Settings); // 0x2e4
};

#endif // _START_POS_OBJECT_H_
