#ifndef __GeometryDash__ObjectToolbox__
#define __GeometryDash__ObjectToolbox__

#include "cocos2d.h"

class ObjectToolbox : public cocos2d::CCNode {
public:
	ObjectToolbox();
	virtual ~ObjectToolbox();
	static ObjectToolbox* sharedState();
	virtual bool init();
    static cocos2d::CCDictionary* stringSetupToDict(std::string str);

	char const* keyToFrame(char const* key);
	char const* intKeyToFrame(int key);
	char const* frameToKey(char const* frame);
	// TODO: static vs member is not visible in the binary (no callers, args unused)
	float gridNodeSizeForKey(int key);

	cocos2d::CCDictionary* m_objects;
	cocos2d::CCDictionary* m_keys;
};

#endif /* defined(__GeometryDash__ObjectToolbox__) */
