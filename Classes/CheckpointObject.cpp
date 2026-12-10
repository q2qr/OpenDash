#include "CheckpointObject.h"
USING_NS_CC;

// inlined into CheckpointObject::create (0x226830)
CheckpointObject::CheckpointObject()
{
	m_object = nullptr;
	m_playerCheck01 = nullptr;
	m_playerCheck02 = nullptr;
	m_dualMode = false;
	m_isFlipped = false;
	m_activeEnterEffect = (EnterEffect)0;
	m_portalObject = nullptr;
	m_timeStamp = 0.0;
}

// 0x1d3f10
CheckpointObject::~CheckpointObject()
{
	CC_SAFE_RELEASE(m_object);
	CC_SAFE_RELEASE(m_playerCheck01);
	CC_SAFE_RELEASE(m_playerCheck02);
}

// 0x1e0fb0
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

// 0x1d3de0
bool CheckpointObject::init()
{
	return CCNode::init();
}

// 0x226e40 (2.011)
ColorAction* CheckpointObject::getColorAction(ColorAction* action, ccColor3B color)
{
	if (action && action->getDuration() != 0) {
		float remaining = action->getDuration() - action->getDeltaTime();
		if (0 < remaining)
			return ColorAction::create(color, action->getToColor(), remaining, m_timeStamp, action->getBlend());
	}
	// 2.011 still reads action->getBlend() here even when action is null (the null test jumps straight to this call)
	return ColorAction::create(color, color, 0, 0.0, action->getBlend());
}

// 0x1e1170
GameObject* CheckpointObject::getObject()
{
	return m_object;
}

// 0x1e1100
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
