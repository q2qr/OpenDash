#include "SettingsColorObject.h"
#include "ObjectToolbox.h"
USING_NS_CC;

// inlined into SettingsColorObject::create @0x2339b0
SettingsColorObject::SettingsColorObject()
{
	m_blend = false;
	m_custom = -1;
}

// @0x2224c0
SettingsColorObject::~SettingsColorObject()
{
}

// @0x2225c0
bool SettingsColorObject::init()
{
	if (!CCNode::init()) return false;
	m_color = ccc3(255, 255, 255);
	return true;
}

// @0x234090
void SettingsColorObject::setupFromString(std::string str)
{
	setupFromDict(ObjectToolbox::stringSetupToDict(str, "_"));
}

// @0x233e00
void SettingsColorObject::setupFromDict(CCDictionary* dict)
{
	if (!dict) return;
	m_color = ccc3(
		dict->valueForKey("1")->intValue(),
		dict->valueForKey("2")->intValue(),
		dict->valueForKey("3")->intValue());
	m_custom = dict->valueForKey("4")->intValue();
	m_blend = dict->valueForKey("5")->boolValue();
}

// @0x237120 (1.93 builds this with fmt::MemoryWriter)
std::string SettingsColorObject::getSaveString()
{
	return CCString::createWithFormat("1_%i_2_%i_3_%i_4_%i_5_%i",
		m_color.r, m_color.g, m_color.b, m_custom, m_blend)->getCString();
}

// @0x233bc0
void SettingsColorObject::updateCustomColor(ccColor3B color1, ccColor3B color2)
{
	if (m_custom == 1)
		m_color = color1;
	else if (m_custom == 2)
		m_color = color2;
}
