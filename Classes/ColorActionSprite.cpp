#include "ColorActionSprite.h"
USING_NS_CC;

// 0x3ded30
ColorActionSprite* ColorActionSprite::create()
{
	ColorActionSprite* pRet = new ColorActionSprite();
	if (pRet && pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3dca60
bool ColorActionSprite::init()
{
	if (!CCSprite::init())
		return false;
	m_activeColor = ccc3(255, 255, 255);
	return true;
}
