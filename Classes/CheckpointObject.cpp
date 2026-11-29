#include "CheckpointObject.h"
USING_NS_CC;

// inlined into CheckpointObject::create (0x1d6ac0)
CheckpointObject::CheckpointObject()
{
	m_object = nullptr;
	m_playerCheck01 = nullptr;
	m_playerCheck02 = nullptr;
	m_dualMode = false;
	m_isFlipped = false;
	m_bgColorAction = nullptr;
	m_lineColorAction = nullptr;
	m_objColorAction = nullptr;
	m_gColorAction = nullptr;
	m_tintObjColorAction = nullptr;
	m_activeEnterEffect = (EnterEffect)0;
	m_portalObject = nullptr;
	m_tintObjectsUseBlend = false;
	m_timeStamp = 0.0;
}

// 0x1cb5e0
CheckpointObject::~CheckpointObject()
{
	CC_SAFE_RELEASE(m_object);
	CC_SAFE_RELEASE(m_bgColorAction);
	CC_SAFE_RELEASE(m_lineColorAction);
	CC_SAFE_RELEASE(m_objColorAction);
	CC_SAFE_RELEASE(m_gColorAction);
	CC_SAFE_RELEASE(m_playerCheck01);
	CC_SAFE_RELEASE(m_playerCheck02);
	// the binary does not release m_tintObjColorAction
}

// 0x1d6ac0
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

// 0x1cb4b0
bool CheckpointObject::init()
{
	return CCNode::init();
}

// 0x1d6e90
ColorAction* CheckpointObject::getColorAction(ColorAction* action, ccColor3B color)
{
	if (action && action->getDuration() != 0) {
		float remaining = (float)((double)action->getDuration() - (m_timeStamp - action->getTimeStamp()));
		if (0 < remaining)
			return ColorAction::create(color, action->getToColor(), remaining, m_timeStamp);
	}
	return ColorAction::create(color, color, 0, 0.0);
}

// 0x1d6c60
GameObject* CheckpointObject::getObject()
{
	return m_object;
}

// 0x1d6bf0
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
