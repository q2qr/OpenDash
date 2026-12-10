#ifndef __GeometryDash__ObjectToolbox__
#define __GeometryDash__ObjectToolbox__

#include "cocos2d.h"
#include <map>

class ObjectToolbox : public cocos2d::CCNode {
public:
	ObjectToolbox();
	virtual ~ObjectToolbox();
	static ObjectToolbox* sharedState();
	virtual bool init();
	static char const* perspectiveBlockFrame(int key);
	cocos2d::CCArray* allKeys();

	char const* keyToFrame(char const* key);
	char const* intKeyToFrame(int key);
	char const* frameToKey(char const* frame);
	float gridNodeSizeForKey(int key);

	cocos2d::CCDictionary* m_objects;
	cocos2d::CCDictionary* m_keys;
};

#endif /* defined(__GeometryDash__ObjectToolbox__) */
