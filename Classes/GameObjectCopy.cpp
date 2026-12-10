#include "GameObjectCopy.h"
#include "GameObject.h"

USING_NS_CC;

// @0x295560
GameObjectCopy::~GameObjectCopy()
{
	CC_SAFE_RELEASE(m_object);
}

// @0x29f3c0 (size 0x30)
GameObjectCopy* GameObjectCopy::create(GameObject* obj)
{
	GameObjectCopy* pRet = new GameObjectCopy(); // value-initialized (zero-filled) like the binary
	if (pRet->init(obj))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// @0x29f330
bool GameObjectCopy::init(GameObject* obj)
{
	m_object = obj;
	obj->retain();
	m_position = m_object->getPosition();
	m_rotation = m_object->getRotation();
	m_flipX = m_object->isFlipX();
	m_flipY = m_object->isFlipY();
	m_customScale = m_object->getCustomScale();
	return true;
}

// @0x29f6a0
void GameObjectCopy::resetObject()
{
	m_object->setPosition(m_position);
	m_object->setRotation(m_rotation);
	m_object->setFlipX(m_flipX);
	m_object->setFlipY(m_flipY);
	m_object->updateCustomScale(m_customScale);
}
