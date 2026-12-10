#include "GroupCommandObject.h"
#include "GameToolbox.h"
USING_NS_CC;

// inlined into GroupCommandObject::create @0x3ddcf0
GroupCommandObject::GroupCommandObject()
{
	m_easing = 0;
	m_duration = 0.0f;
	m_deltaTime = 0.0f;
	m_targetGroupID = 0;
	m_isFinished = false;
	m_lastRound = false;
	m_lockX = false;
	m_lockY = false;
	m_actionX = nullptr;
	m_actionY = nullptr;
}

// 0x3dcc60
GroupCommandObject::~GroupCommandObject()
{
	CC_SAFE_RELEASE(m_actionX);
	CC_SAFE_RELEASE(m_actionY);
}

// 0x3dcaf0
bool GroupCommandObject::init()
{
	return CCNode::init();
}

// 0x3dcff0 (CCActionTween callback: key "1" tweens x, "2" tweens y; locked axes are ignored)
void GroupCommandObject::updateTweenAction(float value, const char* key)
{
	switch (atoi(key)) {
	case 1:
		if (!m_lockX) {
			m_deltaValue.x += value - m_value.x;
			m_value.x = value;
		}
		break;
	case 2:
		if (!m_lockY) {
			m_deltaValue.y += value - m_value.y;
			m_value.y = value;
		}
		break;
	}
}

// 0x3dde10
void GroupCommandObject::step(float dt)
{
	m_deltaTime += dt;
	if (m_isFinished)
		return;
	if (m_actionX) {
		m_actionX->step(dt);
		if (m_actionY)
			m_actionY->step(dt);
		if (m_actionX->isDone()) {
			m_actionX->stop();
			if (m_actionY)
				m_actionY->stop();
			m_isFinished = true;
		}
	}
	else if (m_deltaTime >= m_duration) {
		m_isFinished = true;
	}
}

// 0x3dded0
CCActionInterval* GroupCommandObject::getEasedAction(CCActionInterval* action, int easing)
{
	switch (easing) {
	case 1: return CCEaseInOut::create(action, 2.0f);
	case 2: return CCEaseIn::create(action, 2.0f);
	case 3: return CCEaseOut::create(action, 2.0f);
	case 4: return CCEaseElasticInOut::create(action, 2.0f);
	case 5: return CCEaseElasticIn::create(action, 2.0f);
	case 6: return CCEaseElasticOut::create(action, 2.0f);
	case 7: return CCEaseBounceInOut::create(action);
	case 8: return CCEaseBounceIn::create(action);
	case 9: return CCEaseBounceOut::create(action);
	case 10: return CCEaseExponentialInOut::create(action);
	case 11: return CCEaseExponentialIn::create(action);
	case 12: return CCEaseExponentialOut::create(action);
	case 13: return CCEaseSineInOut::create(action);
	case 14: return CCEaseSineIn::create(action);
	case 15: return CCEaseSineOut::create(action);
	case 16: return CCEaseBackInOut::create(action);
	case 17: return CCEaseBackIn::create(action);
	case 18: return CCEaseBackOut::create(action);
	default: return action;
	}
}

// 0x3de290
const char* GroupCommandObject::easeToText(int easing)
{
	switch (easing) {
	case 1: return "Ease In Out";
	case 2: return "Ease In";
	case 3: return "Ease Out";
	case 4: return "Elastic In Out";
	case 5: return "Elastic In";
	case 6: return "Elastic Out";
	case 7: return "Bounce In Out";
	case 8: return "Bounce In";
	case 9: return "Bounce Out";
	case 10: return "Exponential In Out";
	case 11: return "Exponential In";
	case 12: return "Exponential Out";
	case 13: return "Sine In Out";
	case 14: return "Sine In";
	case 15: return "Sine Out";
	case 16: return "Back In Out";
	case 17: return "Back In";
	case 18: return "Back Out";
	default: return "None";
	}
}

// 0x3de050
void GroupCommandObject::runMoveCommand(CCPoint offset, float duration, int easing, bool lockX, bool lockY)
{
	m_target = offset;
	m_easing = easing;
	m_duration = duration;
	m_lockX = lockX;
	m_lockY = lockY;
	if (offset.x == CCPointZero.x && offset.y == CCPointZero.y && !lockX && !lockY) {
		m_isFinished = true;
		m_lastRound = true;
		return;
	}
	if (offset.x != 0.0f && !lockX) {
		m_actionX = CCActionTween::create(duration, "1", 0.0f, offset.x);
		m_actionX = getEasedAction(m_actionX, easing);
		m_actionX->startWithTarget(this);
		m_actionX->retain();
	}
	if (offset.y != 0.0f && !lockY) {
		CCActionInterval* action = getEasedAction(CCActionTween::create(duration, "2", 0.0f, offset.y), easing);
		action->startWithTarget(this);
		action->retain();
		if (!m_actionX)
			m_actionX = action;
		else
			m_actionY = action;
	}
}

// 0x3de250
void GroupCommandObject::resetDelta()
{
	m_deltaValue = CCPointZero;
}

// 0x3de350
GroupCommandObject* GroupCommandObject::createFromString(std::string str)
{
	CCDictionary* dict = GameToolbox::stringSetupToDict(str, "_");
	if (!dict)
		return NULL;
	int targetGroupID = dict->valueForKey("1")->intValue();
	bool finished = dict->valueForKey("2")->boolValue();
	int easing = dict->valueForKey("3")->intValue();
	float duration = dict->valueForKey("4")->floatValue();
	float deltaTime = dict->valueForKey("5")->floatValue();
	float x = dict->valueForKey("6")->floatValue();
	float y = dict->valueForKey("7")->floatValue();
	float deltaX = dict->valueForKey("8")->floatValue();
	float deltaY = dict->valueForKey("9")->floatValue();
	bool lockX = dict->valueForKey("10")->boolValue();
	bool lockY = dict->valueForKey("11")->boolValue();
	float totalX = dict->valueForKey("12")->floatValue();
	float totalY = dict->valueForKey("13")->floatValue();

	GroupCommandObject* obj = GroupCommandObject::create();
	obj->setTargetGroupID(targetGroupID);
	obj->setTotalValue(CCPoint(totalX, totalY));
	if (finished) {
		obj->setTarget(CCPoint(x, y));
		obj->setValue(CCPoint(x, y));
		obj->setIsFinished(true);
		return obj;
	}
	// replays the elapsed time to restore the tween state
	obj->runMoveCommand(CCPoint(x, y), duration, easing, lockX, lockY);
	obj->step(0.0f);
	obj->step(deltaTime);
	obj->setDeltaValue(CCPoint(deltaX, deltaY));
	return obj;
}

// 0x3e9560 (2.011 builds this with fmt::MemoryWriter; floats use the default "%g" spec)
std::string GroupCommandObject::getSaveString()
{
	std::string str;
	if (m_isFinished) {
		str += "2_"; str += CCString::createWithFormat("%i", m_isFinished)->getCString(); str += "_";
	}
	if (m_easing > 0) {
		str += "3_"; str += CCString::createWithFormat("%i", m_easing)->getCString(); str += "_";
	}
	if (m_duration > 0.0f) {
		str += "4_"; str += CCString::createWithFormat("%g", (double)m_duration)->getCString(); str += "_";
	}
	if (m_deltaTime > 0.0f) {
		str += "5_"; str += CCString::createWithFormat("%g", (double)m_deltaTime)->getCString(); str += "_";
	}
	if (m_target.x != 0.0f) {
		str += "6_"; str += CCString::createWithFormat("%g", (double)m_target.x)->getCString(); str += "_";
	}
	if (m_target.y != 0.0f) {
		str += "7_"; str += CCString::createWithFormat("%g", (double)m_target.y)->getCString(); str += "_";
	}
	if (m_deltaValue.x != 0.0f) {
		str += "8_"; str += CCString::createWithFormat("%g", (double)m_deltaValue.x)->getCString(); str += "_";
	}
	if (m_deltaValue.y != 0.0f) {
		str += "9_"; str += CCString::createWithFormat("%g", (double)m_deltaValue.y)->getCString(); str += "_";
	}
	if (m_lockX) {
		str += "10_1_12_"; str += CCString::createWithFormat("%g", (double)m_totalValue.x)->getCString(); str += "_";
	}
	if (m_lockY) {
		str += "11_1_13_"; str += CCString::createWithFormat("%g", (double)m_totalValue.y)->getCString(); str += "_";
	}
	str += "1_"; str += CCString::createWithFormat("%i", m_targetGroupID)->getCString();
	return str;
}
