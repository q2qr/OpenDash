#include "UndoObject.h"

USING_NS_CC;

// inlined into the create functions
UndoObject::UndoObject()
{
	m_objectCopy = nullptr;
	m_command = (UndoCommand)0;
	m_objects = nullptr;
	m_isLinked = false;
}

UndoObject::~UndoObject()
{
	CC_SAFE_RELEASE(m_objectCopy);
	CC_SAFE_RELEASE(m_objects);
}

UndoObject* UndoObject::create(GameObject* obj, UndoCommand command)
{
	UndoObject* pRet = new UndoObject();
	if (pRet->init(obj, command))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

UndoObject* UndoObject::createWithArray(CCArray* objects, UndoCommand command)
{
	UndoObject* pRet = new UndoObject();
	if (pRet->init(objects, command))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

UndoObject* UndoObject::createWithTransformObjects(CCArray* objects, UndoCommand command)
{
	UndoObject* pRet = new UndoObject();
	if (pRet->initWithTransformObjects(objects, command))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

bool UndoObject::init(GameObject* obj, UndoCommand command)
{
	if (obj)
	{
		m_objectCopy = GameObjectCopy::create(obj);
		m_objectCopy->retain();
	}
	m_command = command;
	return true;
}

bool UndoObject::init(CCArray* objects, UndoCommand command)
{
	if (objects)
	{
		m_objects = CCArray::create();
		m_objects->addObjectsFromArray(objects);
		m_objects->retain();
	}
	m_command = command;
	return true;
}

bool UndoObject::initWithTransformObjects(CCArray* objects, UndoCommand command)
{
	m_objects = CCArray::create();
	for (unsigned int i = 0; i < objects->count(); i++)
		m_objects->addObject(GameObjectCopy::create(static_cast<GameObject*>(objects->objectAtIndex(i))));
	m_objects->retain();
	m_command = command;
	return true;
}

// 0x20eec0
void UndoObject::setObjects(CCArray* objects)
{
	if (m_objects != objects) {
		CC_SAFE_RETAIN(objects);
		CC_SAFE_RELEASE(m_objects);
		m_objects = objects;
	}
}
