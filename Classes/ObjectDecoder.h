#ifndef __GeometryDash__ObjectDecoder__
#define __GeometryDash__ObjectDecoder__

#include "cocos2d.h"

class ObjectDecoderDelegate {
public:
	// 0x2a5ff0
	virtual cocos2d::CCObject* getDecodedObject(int key, DS_Dictionary* dict) { return NULL; }
};

// sizeof == 0xec (operator new in ObjectDecoder::sharedDecoder @0x39ec60)
class ObjectDecoder : public cocos2d::CCNode {
public:
	virtual ~ObjectDecoder();
	static ObjectDecoder* sharedDecoder();
	bool init();

	cocos2d::CCObject* getDecodedObject(int key, DS_Dictionary* dict);

	CC_SYNTHESIZE(ObjectDecoderDelegate*, m_delegate, Delegate); // 0xe8
};

#endif
