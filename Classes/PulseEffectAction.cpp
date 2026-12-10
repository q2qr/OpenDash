#include "PulseEffectAction.h"
#include "GameToolbox.h"
USING_NS_CC;

// inlined into PulseEffectAction::create @0x3df410 (the target color is left uninitialised)
PulseEffectAction::PulseEffectAction()
{
	m_fadeIn = 0.0f;
	m_hold = 0.0f;
	m_hsvValue = ccHSVValueDefault;
	m_fadeOut = 0.0f;
	m_deltaTime = 0.0f;
	m_targetID = 0;
	m_value = 0.0f;
	m_type = (PulseEffectType)0;
	m_copyColorIdx = 0;
	m_groupMainOnly = false;
	m_groupSecondaryOnly = false;
}

// 0x3df410
PulseEffectAction* PulseEffectAction::create(float fadeIn, float hold, float fadeOut, PulseEffectType type, int targetID, ccColor3B color, ccHSVValue hsv, int copyColorIdx, bool mainOnly, bool secondaryOnly)
{
	PulseEffectAction* pRet = new PulseEffectAction();
	if (pRet && pRet->init(fadeIn, hold, fadeOut, type, targetID, color, hsv, copyColorIdx, mainOnly, secondaryOnly))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3df320
bool PulseEffectAction::init(float fadeIn, float hold, float fadeOut, PulseEffectType type, int targetID, ccColor3B color, ccHSVValue hsv, int copyColorIdx, bool mainOnly, bool secondaryOnly)
{
	if (!CCNode::init())
		return false;
	m_fadeIn = fadeIn;
	m_hold = hold;
	m_fadeOut = fadeOut;
	m_targetID = targetID;
	m_targetColor = color;
	m_type = type;
	m_hsvValue = hsv;
	m_copyColorIdx = copyColorIdx;
	m_groupMainOnly = mainOnly;
	m_groupSecondaryOnly = secondaryOnly;
	return true;
}

// 0x3df5b0
bool PulseEffectAction::isFinished()
{
	return m_deltaTime >= m_fadeIn + m_hold + m_fadeOut;
}

// 0x3df5e0 (0..1 ramp up during fadeIn, 1 while holding, 1..0 during fadeOut)
float PulseEffectAction::valueForDelta(float delta, float fadeIn, float hold, float fadeOut)
{
	if (fadeIn > delta)
		return delta / fadeIn;
	if (fadeIn + hold >= delta)
		return 1.0f;
	if (fadeOut > 0.0f)
		return 1.0f - (delta - fadeIn - hold) / fadeOut;
	return 0.0f;
}

// 0x3df670
void PulseEffectAction::step(float dt)
{
	m_deltaTime += dt;
	m_value = valueForDelta(m_deltaTime, m_fadeIn, m_hold, m_fadeOut);
}

// 0x3df6e0
PulseEffectAction* PulseEffectAction::createFromString(std::string str)
{
	CCDictionary* dict = GameToolbox::stringSetupToDict(str, "_");
	if (!dict)
		return NULL;
	float fadeIn = dict->valueForKey("1")->floatValue();
	float hold = dict->valueForKey("2")->floatValue();
	float fadeOut = dict->valueForKey("3")->floatValue();
	int targetID = dict->valueForKey("5")->intValue();
	bool mainOnly = dict->valueForKey("12")->boolValue();
	bool secondaryOnly = dict->valueForKey("13")->boolValue();
	int r = dict->valueForKey("9")->intValue();
	int g = dict->valueForKey("10")->intValue();
	int b = dict->valueForKey("11")->intValue();
	int type = dict->valueForKey("6")->intValue();
	int copyColorIdx = dict->valueForKey("8")->intValue();
	ccHSVValue hsv = GameToolbox::hsvFromString(dict->valueForKey("7")->getCString(), "a");
	float deltaTime = dict->valueForKey("4")->floatValue();
	PulseEffectAction* action = PulseEffectAction::create(fadeIn, hold, fadeOut, (PulseEffectType)type, targetID, ccc3(r, g, b), hsv, copyColorIdx, mainOnly, secondaryOnly);
	action->setDeltaTime(deltaTime);
	return action;
}

// 0x3e7230 (2.011 builds this with fmt::MemoryWriter; floats use the default "%g" spec).
// GroupMainOnly / GroupSecondaryOnly are not saved.
std::string PulseEffectAction::getSaveString()
{
	std::string str;
	if (m_fadeIn > 0.0f) {
		str += "1_"; str += CCString::createWithFormat("%g", (double)m_fadeIn)->getCString(); str += "_";
	}
	if (m_hold > 0.0f) {
		str += "2_"; str += CCString::createWithFormat("%g", (double)m_hold)->getCString(); str += "_";
	}
	if (m_fadeOut > 0.0f) {
		str += "3_"; str += CCString::createWithFormat("%g", (double)m_fadeOut)->getCString(); str += "_";
	}
	if (m_targetID > 0) {
		str += "5_"; str += CCString::createWithFormat("%i", m_targetID)->getCString(); str += "_";
	}
	if (m_targetColor.r != 0) {
		str += "9_"; str += CCString::createWithFormat("%i", m_targetColor.r)->getCString(); str += "_";
	}
	if (m_targetColor.g != 0) {
		str += "10_"; str += CCString::createWithFormat("%i", m_targetColor.g)->getCString(); str += "_";
	}
	if (m_targetColor.b != 0) {
		str += "11_"; str += CCString::createWithFormat("%i", m_targetColor.b)->getCString(); str += "_";
	}
	if (m_copyColorIdx > 0) {
		str += "8_"; str += CCString::createWithFormat("%i", m_copyColorIdx)->getCString(); str += "_";
	}
	const ccHSVValue& def = ccHSVValueDefault;
	if (m_hsvValue.h != def.h || m_hsvValue.s != def.s || m_hsvValue.v != def.v
		|| m_hsvValue.absoluteSaturation != def.absoluteSaturation || m_hsvValue.absoluteBrightness != def.absoluteBrightness) {
		str += "7_"; str += GameToolbox::stringFromHSV(m_hsvValue, "a"); str += "_";
	}
	if (m_deltaTime > 0.0f) {
		str += "4_"; str += CCString::createWithFormat("%g", (double)m_deltaTime)->getCString(); str += "_";
	}
	str += "6_"; str += CCString::createWithFormat("%i", (int)m_type)->getCString();
	return str;
}
