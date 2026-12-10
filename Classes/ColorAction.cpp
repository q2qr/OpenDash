#include "ColorAction.h"
#include "GameToolbox.h"
USING_NS_CC;

// inlined into ColorAction::create @0x3e03b0 (the colors are left uninitialised)
ColorAction::ColorAction()
{
	m_finished = false;
	m_currentOpacity = 1.0f;
	m_hsvValue = ccHSVValueDefault;
	m_deltaTime = 0.0f;
	m_duration = 0.0f;
	m_blend = false;
	m_custom = 0;
	m_index = 0;
	m_fromOpacity = 1.0f;
	m_toOpacity = 1.0f;
	m_inheritColorIndex = 0;
	m_didProcess = false;
	m_copyOpacity = false;
	m_ignore = false;
	m_ignoreCopyColor = false;
}

// 0x3e03b0
ColorAction* ColorAction::create(ccColor3B fromColor, ccColor3B toColor, float duration, double unused, bool blend, int custom, float fromOpacity, float toOpacity)
{
	ColorAction* pRet = new ColorAction();
	if (pRet && pRet->init(fromColor, toColor, duration, unused, blend, custom, fromOpacity, toOpacity))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3e0540
ColorAction* ColorAction::create(ccColor3B fromColor, ccColor3B toColor, float duration, double unused, bool blend)
{
	return ColorAction::create(fromColor, toColor, duration, unused, blend, -1, 1.0f, 1.0f);
}

// 0x3e05c0
ColorAction* ColorAction::create(ccColor3B color, bool blend, int custom)
{
	return ColorAction::create(color, color, 0.0f, 0.0, blend, custom, 1.0f, 1.0f);
}

// 0x3e0630
ColorAction* ColorAction::create()
{
	return ColorAction::create(ccc3(255, 255, 255), ccc3(255, 255, 255), 0.0f, 0.0, false, -1, 1.0f, 1.0f);
}

// 0x3e0330
bool ColorAction::init(ccColor3B fromColor, ccColor3B toColor, float duration, double unused, bool blend, int custom, float fromOpacity, float toOpacity)
{
	m_fromColor = fromColor;
	m_toColor = toColor;
	m_duration = duration;
	m_blend = blend;
	m_custom = custom;
	m_fromOpacity = fromOpacity;
	m_index = 0;
	m_toOpacity = toOpacity;
	return true;
}

// 0x3e06a0
void ColorAction::step(float dt)
{
	if (m_finished)
		return;
	m_deltaTime += dt;
	float t = 1.0f;
	if (m_deltaTime < m_duration)
		t = m_deltaTime > 0.0f ? m_deltaTime / m_duration : 0.0f;
	if (t >= 1.0f) {
		m_currentColor = m_toColor;
		m_currentOpacity = m_toOpacity;
	}
	else if (t <= 0.0f) {
		m_currentColor = m_fromColor;
		m_currentOpacity = m_fromOpacity;
	}
	else {
		m_currentColor = GameToolbox::multipliedColorValue(m_fromColor, m_toColor, t);
		m_currentOpacity = m_fromOpacity + (m_toOpacity - m_fromOpacity) * t;
	}
	m_finished = m_deltaTime >= m_duration;
}

// 0x3e0830
void ColorAction::resetAction()
{
	m_deltaTime = 0.0f;
	m_finished = false;
}

// 0x3e0850 (custom 1/2 follow the player colors)
void ColorAction::updateCustomColor(ccColor3B color1, ccColor3B color2)
{
	if (m_custom == 1)
		m_fromColor = color1;
	else if (m_custom == 2)
		m_fromColor = color2;
}

// 0x3e08a0
void ColorAction::setupFromDict(CCDictionary* dict)
{
	if (!dict)
		return;
	m_fromColor = ccc3(dict->valueForKey("1")->intValue(), dict->valueForKey("2")->intValue(), dict->valueForKey("3")->intValue());
	m_toColor = ccc3(dict->valueForKey("11")->intValue(), dict->valueForKey("12")->intValue(), dict->valueForKey("13")->intValue());
	m_custom = dict->valueForKey("4")->intValue();
	m_duration = dict->valueForKey("16")->floatValue();
	if (m_index == 0)
		m_index = dict->valueForKey("6")->intValue();
	m_blend = dict->valueForKey("5")->boolValue();
	m_copyOpacity = dict->valueForKey("17")->boolValue();
	m_fromOpacity = 1.0f;
	if (dict->valueForKey("8")->intValue() > 0)
		m_fromOpacity = dict->valueForKey("7")->floatValue();
	m_toOpacity = dict->valueForKey("15")->floatValue();
	m_inheritColorIndex = dict->valueForKey("9")->intValue();
	m_hsvValue = GameToolbox::hsvFromString(dict->valueForKey("10")->getCString(), "a");
	m_deltaTime = dict->valueForKey("14")->floatValue();
}

// 0x3e1370
void ColorAction::setupFromString(std::string str)
{
	setupFromDict(GameToolbox::stringSetupToDict(str, "_"));
}

// 0x3e1410
ColorAction* ColorAction::getCopy()
{
	return ColorAction::create(m_fromColor, m_toColor, m_duration, 0.0, m_blend, m_custom, m_fromOpacity, m_toOpacity);
}

// 0x3e8070 (2.011 builds this with fmt::MemoryWriter; floats use the default "%g" spec)
std::string ColorAction::getSaveString()
{
	std::string str;
	str += "1_"; str += CCString::createWithFormat("%i", m_fromColor.r)->getCString();
	str += "_2_"; str += CCString::createWithFormat("%i", m_fromColor.g)->getCString();
	str += "_3_"; str += CCString::createWithFormat("%i", m_fromColor.b)->getCString();
	str += "_";
	if (m_toColor.r != 0 || m_toColor.g != 0 || m_toColor.b != 0) {
		str += "11_"; str += CCString::createWithFormat("%i", m_toColor.r)->getCString();
		str += "_12_"; str += CCString::createWithFormat("%i", m_toColor.g)->getCString();
		str += "_13_"; str += CCString::createWithFormat("%i", m_toColor.b)->getCString();
		str += "_";
	}
	if (m_custom != 0) {
		str += "4_"; str += CCString::createWithFormat("%i", m_custom)->getCString(); str += "_";
	}
	if (m_duration != 0.0f) {
		str += "16_"; str += CCString::createWithFormat("%g", (double)m_duration)->getCString(); str += "_";
	}
	str += "6_"; str += CCString::createWithFormat("%i", m_index)->getCString(); str += "_";
	if (m_blend) {
		str += "5_"; str += CCString::createWithFormat("%i", m_blend)->getCString(); str += "_";
	}
	str += "7_"; str += CCString::createWithFormat("%g", (double)m_fromOpacity)->getCString();
	str += "_15_"; str += CCString::createWithFormat("%g", (double)m_toOpacity)->getCString(); str += "_";
	if (m_copyOpacity)
		str += "17_1_";
	if (m_inheritColorIndex != 0) {
		str += "9_"; str += CCString::createWithFormat("%i", m_inheritColorIndex)->getCString(); str += "_";
	}
	const ccHSVValue& def = ccHSVValueDefault;
	if (m_hsvValue.h != def.h || m_hsvValue.s != def.s || m_hsvValue.v != def.v
		|| m_hsvValue.absoluteSaturation != def.absoluteSaturation || m_hsvValue.absoluteBrightness != def.absoluteBrightness) {
		str += "10_"; str += GameToolbox::stringFromHSV(m_hsvValue, "a"); str += "_";
	}
	if (m_deltaTime > 0.0f) {
		str += "14_"; str += CCString::createWithFormat("%g", (double)m_deltaTime)->getCString(); str += "_";
	}
	str += "8_1";
	return str;
}
