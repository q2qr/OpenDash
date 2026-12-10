#ifndef _START_POS_OBJECT_H_
#define _START_POS_OBJECT_H_
#include "cocos2d.h"
#include "EffectGameObject.h"
#include "LevelSettingsObject.h"

// sizeof == 0x420 (operator new in StartPosObject::create @0x32d080); derives from EffectGameObject in 2.0
class StartPosObject : public EffectGameObject {
public:
	StartPosObject();
	virtual ~StartPosObject();
	static StartPosObject* create();
	virtual bool init();

	virtual std::string getSaveString();

	CC_SYNTHESIZE_RETAIN(LevelSettingsObject*, m_settings, Settings); // 0x41c
};

#endif // _START_POS_OBJECT_H_
