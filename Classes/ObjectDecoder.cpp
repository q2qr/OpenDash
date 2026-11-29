#include "ObjectDecoder.h"
USING_NS_CC;

static ObjectDecoder* s_sharedDecoder = NULL;

// 0x39ebb0
ObjectDecoder::~ObjectDecoder()
{
}

// 0x39ec60
ObjectDecoder* ObjectDecoder::sharedDecoder()
{
	if (!s_sharedDecoder) {
		s_sharedDecoder = new ObjectDecoder();
		s_sharedDecoder->m_delegate = NULL;
		s_sharedDecoder->init();
	}
	return s_sharedDecoder;
}

// 0x39ebe0
bool ObjectDecoder::init()
{
	return CCNode::init();
}

// 0x39ece0; key is the "kCEK" value stored with the encoded object
CCObject* ObjectDecoder::getDecodedObject(int key, DS_Dictionary* dict)
{
	if (m_delegate)
		return m_delegate->getDecodedObject(key, dict);
	return NULL;
}

#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
// Win32 port: the engine DLL calls ObjectDecoder through this hook (proj.win32/engine-win32.patch).
// Everywhere else the engine calls ObjectDecoder::sharedDecoder()->getDecodedObject directly, as in the binary (one .so on Android).
static CCObject* decodeObjectHook(int key, DS_Dictionary* dict)
{
	return ObjectDecoder::sharedDecoder()->getDecodedObject(key, dict);
}
static struct ObjectDecoderHook {
	ObjectDecoderHook() { DS_Dictionary::setObjectDecoder(decodeObjectHook); }
} s_objectDecoderHook;
#endif
