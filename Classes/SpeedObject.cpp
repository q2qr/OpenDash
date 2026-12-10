#include "SpeedObject.h"
#include "GameObject.h"
USING_NS_CC;

// 0x227020
SpeedObject* SpeedObject::create(int speedMod, float xPos)
{
	SpeedObject* pRet = new SpeedObject();
	if (pRet->init(speedMod, xPos)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x226fc0
bool SpeedObject::init(int speedMod, float xPos)
{
	if (!CCNode::init())
		return false;

	m_speedMod = speedMod;
	m_xPos = xPos;
	return true;
}

// 0x21af10
SpeedObject::~SpeedObject()
{
	CC_SAFE_RELEASE(m_source);
}

// 0x227d60
void SpeedObject::setSource(GameObject* source)
{
	if (m_source == source)
		return;
	CC_SAFE_RETAIN(source);
	CC_SAFE_RELEASE(m_source);
	m_source = source;
}
