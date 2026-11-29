#ifndef _GJ_OBJECT_DECODER_H_
#define _GJ_OBJECT_DECODER_H_
#include "cocos2d.h"
#include "ObjectDecoder.h"

// sizeof == 0xec (operator new in GJObjectDecoder::sharedDecoder @0x2a6120); create value-initialises it
class GJObjectDecoder : public cocos2d::CCNode, public ObjectDecoderDelegate {
public:
	virtual ~GJObjectDecoder();
	static GJObjectDecoder* sharedDecoder();
	bool init();

	virtual cocos2d::CCObject* getDecodedObject(int key, DS_Dictionary* dict);
};

#endif // _GJ_OBJECT_DECODER_H_
