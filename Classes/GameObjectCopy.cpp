#include "GameObjectCopy.h"
#include "GameObject.h"

USING_NS_CC;

GameObjectCopy::~GameObjectCopy()
{
	CC_SAFE_RELEASE(m_object);
}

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

bool GameObjectCopy::init(GameObject* obj)
{
	m_object = obj;
	obj->retain();
	m_position = m_object->getPosition();
	m_rotation = m_object->getRotation();
	m_flipX = m_object->isFlipX();
	m_flipY = m_object->isFlipY();
	return true;
}

void GameObjectCopy::resetObject()
{
	m_object->setPosition(m_position);
	m_object->setRotation(m_rotation);
	m_object->setFlipX(m_flipX);
	m_object->setFlipY(m_flipY);
}
