#include "GJSpriteColor.h"
USING_NS_CC;

// inlined into GJSpriteColor::create @0x272850
GJSpriteColor::GJSpriteColor()
{
	m_customColorMode = 0;
	m_defaultColorMode = 0;
	m_hsvValue = ccHSVValueDefault;
	m_customOpacityMod = 1.0f;
	m_enableHSV = false;
	m_baseOpacityMod = 1.0f;
	m_customBlend = false;
	m_customColor = ccc3(255, 255, 255);
}

// 0x272850
GJSpriteColor* GJSpriteColor::create()
{
	GJSpriteColor* pRet = new GJSpriteColor();
	if (pRet && pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x26a680
bool GJSpriteColor::init()
{
	return CCNode::init();
}

// 0x272950
int GJSpriteColor::getColorMode()
{
	if (m_defaultColorMode != m_customColorMode && m_customColorMode != 0)
		return m_customColorMode;
	return m_defaultColorMode;
}

// 0x2730a0 (a negative mode becomes 1011)
void GJSpriteColor::setDefaultColorMode(int mode)
{
	if (mode < 0)
		mode = 1011;
	m_defaultColorMode = mode;
	m_customColorMode = 0;
}

// 0x2782c0
void GJSpriteColor::setCustomColorMode(int mode)
{
	if (mode < 0)
		mode = 1011;
	m_customColorMode = mode;
}

// 0x278230
void GJSpriteColor::resetCustomColorMode()
{
	setDefaultColorMode(m_defaultColorMode);
}
