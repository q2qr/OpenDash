#include "CheckpointObject.h"
USING_NS_CC;

// 1.3 @0x138fdc
CheckpointObject::~CheckpointObject()
{
	CC_SAFE_RELEASE(m_object);
}

// 1.3 @0x138f78
CheckpointObject* CheckpointObject::create()
{
	CheckpointObject* ret = new CheckpointObject();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 1.3 @0x138ed0 (returns true without calling CCNode::init)
bool CheckpointObject::init()
{
	return true;
}

// 1.3 @0x138ed4
GameObject* CheckpointObject::getObject()
{
	return m_object;
}

// 1.3 @0x138f4c
void CheckpointObject::setObject(GameObject* obj)
{
	if (m_object != obj) {
		if (obj)
			obj->retain();
		if (m_object)
			m_object->release();
		m_object = obj;
	}
}
