#include "SpawnTriggerAction.h"
#include "GameToolbox.h"
USING_NS_CC;

// inlined into SpawnTriggerAction::create @0x3e0000
SpawnTriggerAction::SpawnTriggerAction()
{
	m_finished = false;
	m_delayTime = 0.0f;
	m_deltaTime = 0.0f;
	m_targetID = 0;
}

// 0x3e0000
SpawnTriggerAction* SpawnTriggerAction::create(float delay, int targetID)
{
	SpawnTriggerAction* pRet = new SpawnTriggerAction();
	if (pRet && pRet->init(delay, targetID))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3dffa0
bool SpawnTriggerAction::init(float delay, int targetID)
{
	if (!CCNode::init())
		return false;
	m_delayTime = delay;
	m_targetID = targetID;
	return true;
}

// 0x3e00c0
void SpawnTriggerAction::step(float dt)
{
	if (m_finished)
		return;
	m_deltaTime += dt;
	m_finished = m_deltaTime >= m_delayTime;
}

// 0x3e0100
bool SpawnTriggerAction::isFinished()
{
	return m_finished;
}

// 0x3e0110 (restores the elapsed time by stepping it)
SpawnTriggerAction* SpawnTriggerAction::createFromString(std::string str)
{
	CCDictionary* dict = GameToolbox::stringSetupToDict(str, "_");
	if (!dict)
		return NULL;
	float delay = dict->valueForKey("1")->floatValue();
	float deltaTime = dict->valueForKey("2")->floatValue();
	int targetID = dict->valueForKey("3")->intValue();
	SpawnTriggerAction* action = SpawnTriggerAction::create(delay, targetID);
	action->step(deltaTime);
	return action;
}

// 0x3e6700 (2.011 builds this with fmt::MemoryWriter; floats use the default "%g" spec)
std::string SpawnTriggerAction::getSaveString()
{
	std::string str;
	if (m_delayTime > 0.0f) {
		str += "1_"; str += CCString::createWithFormat("%g", (double)m_delayTime)->getCString(); str += "_";
	}
	if (m_deltaTime > 0.0f) {
		str += "2_"; str += CCString::createWithFormat("%g", (double)m_deltaTime)->getCString(); str += "_";
	}
	str += "3_"; str += CCString::createWithFormat("%i", m_targetID)->getCString();
	return str;
}
