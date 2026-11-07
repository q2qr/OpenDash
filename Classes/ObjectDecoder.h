#ifndef __GeometryDash__ObjectDecoder__
#define __GeometryDash__ObjectDecoder__

#include "cocos2d.h"

class ObjectDecoder {
public:
	static cocos2d::CCObject* getDecodedObject(int key, DS_Dictionary* dict);
};

#endif
