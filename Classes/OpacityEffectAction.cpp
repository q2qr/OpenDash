#include "OpacityEffectAction.h"
#include "GameToolbox.h"
USING_NS_CC;

// inlined into OpacityEffectAction::create @0x3dee80
OpacityEffectAction::OpacityEffectAction()
{
	m_duration = 0.0f;
	m_fromOpacity = 0.0f;
	m_toOpacity = 0.0f;
	m_finished = false;
	m_deltaTime = 0.0f;
	m_targetID = 0;
	m_opacity = 0.0f;
}

// 0x3dee80
OpacityEffectAction* OpacityEffectAction::create(float duration, float fromOpacity, float toOpacity, int targetID)
{
	OpacityEffectAction* pRet = new OpacityEffectAction();
	if (pRet && pRet->init(duration, fromOpacity, toOpacity, targetID))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3dede0
bool OpacityEffectAction::init(float duration, float fromOpacity, float toOpacity, int targetID)
{
	if (!CCNode::init())
		return false;
	m_duration = duration;
	m_fromOpacity = fromOpacity;
	m_toOpacity = toOpacity;
	m_opacity = fromOpacity;
	m_targetID = targetID;
	if (duration <= 0.0f) {
		m_opacity = toOpacity;
		m_finished = true;
	}
	return true;
}

// 0x3def70
void OpacityEffectAction::step(float dt)
{
	if (m_finished)
		return;
	m_deltaTime += dt;
	bool finished = m_deltaTime >= m_duration;
	float t = 1.0f;
	if (!finished)
		t = m_deltaTime > 0.0f ? m_deltaTime / m_duration : 0.0f;
	m_finished = finished;
	m_opacity = m_fromOpacity + (m_toOpacity - m_fromOpacity) * t;
}

// 0x3df000
OpacityEffectAction* OpacityEffectAction::createFromString(std::string str)
{
	CCDictionary* dict = GameToolbox::stringSetupToDict(str, "_");
	if (!dict)
		return NULL;
	float duration = dict->valueForKey("1")->floatValue();
	float fromOpacity = dict->valueForKey("2")->floatValue();
	float toOpacity = dict->valueForKey("3")->floatValue();
	float deltaTime = dict->valueForKey("4")->floatValue();
	int targetID = dict->valueForKey("5")->intValue();
	OpacityEffectAction* action = OpacityEffectAction::create(duration, fromOpacity, toOpacity, targetID);
	action->setDeltaTime(deltaTime);
	return action;
}

// 0x3e6bb0 (2.011 builds this with fmt::MemoryWriter; floats use the default "%g" spec)
std::string OpacityEffectAction::getSaveString()
{
	std::string str;
	if (m_duration > 0.0f) {
		str += "1_"; str += CCString::createWithFormat("%g", (double)m_duration)->getCString(); str += "_";
	}
	if (m_fromOpacity > 0.0f) {
		str += "2_"; str += CCString::createWithFormat("%g", (double)m_fromOpacity)->getCString(); str += "_";
	}
	if (m_toOpacity > 0.0f) {
		str += "3_"; str += CCString::createWithFormat("%g", (double)m_toOpacity)->getCString(); str += "_";
	}
	if (m_deltaTime > 0.0f) {
		str += "4_"; str += CCString::createWithFormat("%g", (double)m_deltaTime)->getCString(); str += "_";
	}
	str += "5_"; str += CCString::createWithFormat("%i", m_targetID)->getCString();
	return str;
}
