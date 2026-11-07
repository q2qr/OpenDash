#include "ObjectDecoder.h"
#include "GJGameLevel.h"
USING_NS_CC;

// GD 1.71 @0x2126c0; key is the "kCEK" value stored with the encoded object
CCObject* ObjectDecoder::getDecodedObject(int key, DS_Dictionary* dict)
{
	if (key == 4)
		return GJGameLevel::createWithCoder(dict);
	if (key == 5)
		return CCObject::createWithCoder(dict);
	return NULL;
}

// Win32 port: the engine DLL calls ObjectDecoder through this hook (one .so on Android)
static struct ObjectDecoderHook {
	ObjectDecoderHook() { DS_Dictionary::setObjectDecoder(ObjectDecoder::getDecodedObject); }
} s_objectDecoderHook;
