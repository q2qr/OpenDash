#include "GJObjectDecoder.h"
#include "GJGameLevel.h"
#include "SongInfoObject.h"
USING_NS_CC;

static GJObjectDecoder* s_sharedGJDecoder = NULL;

// 0x2a6000
GJObjectDecoder::~GJObjectDecoder()
{
}

// 0x2a6120
GJObjectDecoder* GJObjectDecoder::sharedDecoder()
{
	if (!s_sharedGJDecoder) {
		s_sharedGJDecoder = new GJObjectDecoder();
		s_sharedGJDecoder->init();
	}
	return s_sharedGJDecoder;
}

// 0x2a60a0
bool GJObjectDecoder::init()
{
	return CCNode::init();
}

// 0x2e8480; key is the "kCEK" value stored with the encoded object
CCObject* GJObjectDecoder::getDecodedObject(int key, DS_Dictionary* dict)
{
	if (key == 4)
		return GJGameLevel::createWithCoder(dict);
	if (key == 5)
		return CCObject::createWithCoder(dict);
	if (key == 6)
		return SongInfoObject::createWithCoder(dict);
	return NULL;
}
