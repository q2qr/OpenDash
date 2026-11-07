#include "SpeedObject.h"
USING_NS_CC;

// 0x001a6630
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

// 0x001a65d0
bool SpeedObject::init(int speedMod, float xPos)
{
	if (!CCNode::init())
		return false;

	m_speedMod = speedMod;
	m_xPos = xPos;
	return true;
}
