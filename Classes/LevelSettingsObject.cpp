#include "LevelSettingsObject.h"
#include "ObjectToolbox.h"
#include "FMODAudioEngine.h"
USING_NS_CC;

// inlined into LevelSettingsObject::create @0x22d760
LevelSettingsObject::LevelSettingsObject()
{
	m_backgroundColor = nullptr;
	m_groundColor = nullptr;
	m_lineColor = nullptr;
	m_objectColor = nullptr;
	m_DLineColor = nullptr;
	m_customColor01 = nullptr;
	m_customColor02 = nullptr;
	m_customColor03 = nullptr;
	m_customColor04 = nullptr;
	m_startMiniMode = false;
	m_startDualMode = false;
	m_twoPlayerMode = false;
	m_songOffset = 0.0f;
	m_fadeIn = false;
	m_fadeOut = false;
	m_BGIdx = 0;
	m_GIdx = 0;
	m_isLimited = false;
	m_gravityFlipped = false;
	m_level = nullptr;
	m_songChanged = false;
}

// @0x223aa0
LevelSettingsObject::~LevelSettingsObject()
{
	CC_SAFE_RELEASE(m_backgroundColor);
	CC_SAFE_RELEASE(m_groundColor);
	CC_SAFE_RELEASE(m_lineColor);
	CC_SAFE_RELEASE(m_objectColor);
	CC_SAFE_RELEASE(m_DLineColor);
	CC_SAFE_RELEASE(m_customColor01);
	CC_SAFE_RELEASE(m_customColor02);
	CC_SAFE_RELEASE(m_customColor03);
	CC_SAFE_RELEASE(m_customColor04);
}

// @0x233a40
bool LevelSettingsObject::init()
{
	SettingsColorObject* bg = SettingsColorObject::create();
	bg->setColor(ccc3(40, 125, 255));
	setBackgroundColor(bg);
	SettingsColorObject* ground = SettingsColorObject::create();
	ground->setColor(ccc3(0, 102, 255));
	setGroundColor(ground);
	setLineColor(SettingsColorObject::create());
	setObjectColor(SettingsColorObject::create());
	setCustomColor01(SettingsColorObject::create());
	setCustomColor02(SettingsColorObject::create());
	setCustomColor03(SettingsColorObject::create());
	setCustomColor04(SettingsColorObject::create());
	setDLineColor(SettingsColorObject::create());
	m_startMiniMode = false;
	m_startMode = 0;
	m_startSpeed = 0;
	m_BGIdx = 0;
	m_GIdx = 0;
	m_isLimited = false;
	return true;
}

// @0x22d8b0
void LevelSettingsObject::offsetMusic()
{
	if (m_songOffset > 0.0f)
		FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(m_songOffset);
}

// @0x2354c0
LevelSettingsObject* LevelSettingsObject::objectFromString(std::string str) {
	return objectFromDict(ObjectToolbox::stringSetupToDict(str, ","));
}

// @0x234130
LevelSettingsObject* LevelSettingsObject::objectFromDict(CCDictionary* dict) {
	LevelSettingsObject* obj = LevelSettingsObject::create();

	obj->setSongOffset(dict->valueForKey("kA13")->floatValue());
	obj->setSongString(dict->valueForKey("kA14")->getCString());
	obj->setFadeIn(dict->valueForKey("kA15")->boolValue());
	obj->setFadeOut(dict->valueForKey("kA16")->boolValue());
	obj->setStartMode(dict->valueForKey("kA2")->intValue());
	obj->setStartMiniMode(dict->valueForKey("kA3")->boolValue());
	obj->setStartDualMode(dict->valueForKey("kA8")->boolValue());
	obj->setTwoPlayerMode(dict->valueForKey("kA10")->boolValue());
	obj->setGravityFlipped(dict->valueForKey("kA11")->boolValue());
	obj->setStartSpeed(dict->valueForKey("kA4")->intValue());
	obj->setBGIdx(dict->valueForKey("kA6")->intValue());
	obj->setGIdx(dict->valueForKey("kA7")->intValue());
	obj->setIsLimited(dict->valueForKey("kA9")->boolValue());

	if (obj->getIsLimited()) return obj;

	if (dict->objectForKey("kS29")) {
		obj->getBackgroundColor()->setupFromString(dict->valueForKey("kS29")->getCString());
		obj->getGroundColor()->setupFromString(dict->valueForKey("kS30")->getCString());
		obj->getLineColor()->setupFromString(dict->valueForKey("kS31")->getCString());
		obj->getObjectColor()->setupFromString(dict->valueForKey("kS32")->getCString());
		obj->getCustomColor01()->setupFromString(dict->valueForKey("kS33")->getCString());
		obj->getCustomColor02()->setupFromString(dict->valueForKey("kS34")->getCString());
		obj->getCustomColor03()->setupFromString(dict->valueForKey("kS35")->getCString());
		obj->getCustomColor04()->setupFromString(dict->valueForKey("kS36")->getCString());
		obj->getDLineColor()->setupFromString(dict->valueForKey("kS37")->getCString());
	} else if (dict->objectForKey("kS1")) {
		obj->setupColorsFromLegacyMode(dict);
	}
	return obj;
}

// @0x22d900 (reads the 1.8 "kS1".."kS28" color keys)
void LevelSettingsObject::setupColorsFromLegacyMode(CCDictionary* dict) {
	ccColor3B bg = ccc3(255, 255, 255);
	ccColor3B ground = ccc3(255, 255, 255);
	ccColor3B line = ccc3(255, 255, 255);
	ccColor3B object = ccc3(255, 255, 255);
	ccColor3B color01 = ccc3(255, 255, 255);
	ccColor3B color02 = ccc3(255, 255, 255);
	ccColor3B color03 = ccc3(255, 255, 255);
	ccColor3B color04 = ccc3(255, 255, 255);

	bg = ccc3(dict->valueForKey("kS1")->intValue(), dict->valueForKey("kS2")->intValue(), dict->valueForKey("kS3")->intValue());
	ground = ccc3(dict->valueForKey("kS4")->intValue(), dict->valueForKey("kS5")->intValue(), dict->valueForKey("kS6")->intValue());
	if (dict->objectForKey("kS7")) {
		line = ccc3(dict->valueForKey("kS7")->intValue(), dict->valueForKey("kS8")->intValue(), dict->valueForKey("kS9")->intValue());
		object = ccc3(dict->valueForKey("kS10")->intValue(), dict->valueForKey("kS11")->intValue(), dict->valueForKey("kS12")->intValue());
		color01 = ccc3(dict->valueForKey("kS13")->intValue(), dict->valueForKey("kS14")->intValue(), dict->valueForKey("kS15")->intValue());
		color02 = ccc3(dict->valueForKey("kS21")->intValue(), dict->valueForKey("kS22")->intValue(), dict->valueForKey("kS23")->intValue());
		color03 = ccc3(dict->valueForKey("kS24")->intValue(), dict->valueForKey("kS25")->intValue(), dict->valueForKey("kS26")->intValue());
	}
	int bgCustom = dict->valueForKey("kS16")->intValue();
	int groundCustom = dict->valueForKey("kS17")->intValue();
	int lineCustom = dict->valueForKey("kS18")->intValue();
	int objectCustom = dict->valueForKey("kS19")->intValue();
	dict->valueForKey("kS27")->intValue(); // read but unused in 1.93
	int color01Custom = dict->valueForKey("kS20")->intValue();
	int color02Custom = dict->valueForKey("kS28")->intValue();
	bool color01Blend = dict->valueForKey("kA5")->boolValue();
	bool color03Blend = dict->valueForKey("kA12")->boolValue();

	m_backgroundColor->setColor(bg);
	m_backgroundColor->setCustom(bgCustom);
	m_groundColor->setColor(ground);
	m_groundColor->setCustom(groundCustom);
	m_lineColor->setColor(line);
	m_lineColor->setCustom(lineCustom);
	m_objectColor->setColor(object);
	m_objectColor->setCustom(objectCustom);
	m_customColor01->setColor(color01);
	m_customColor01->setCustom(color01Custom);
	m_customColor01->setBlend(color01Blend);
	m_customColor02->setColor(color02);
	m_customColor02->setCustom(color02Custom);
	m_customColor03->setColor(color03);
	m_customColor03->setBlend(color03Blend);
	m_customColor04->setColor(color04);
}

// @0x237a20 (1.93 builds this with fmt::MemoryWriter; floats use the default "%g" spec)
std::string LevelSettingsObject::getSaveString() {
	std::string str;
	if (!m_isLimited) {
		str += "kS29,"; str += m_backgroundColor->getSaveString();
		str += ",kS30,"; str += m_groundColor->getSaveString();
		str += ",kS31,"; str += m_lineColor->getSaveString();
		str += ",kS32,"; str += m_objectColor->getSaveString();
		str += ",kS33,"; str += m_customColor01->getSaveString();
		str += ",kS34,"; str += m_customColor02->getSaveString();
		str += ",kS35,"; str += m_customColor03->getSaveString();
		str += ",kS36,"; str += m_customColor04->getSaveString();
		str += ",kS37,"; str += m_DLineColor->getSaveString();
		str += ",kA13,"; str += CCString::createWithFormat("%g", (double)m_songOffset)->getCString();
		str += ",kA15,"; str += CCString::createWithFormat("%i", m_fadeIn)->getCString();
		str += ",kA16,"; str += CCString::createWithFormat("%i", m_fadeOut)->getCString();
		str += ",kA14,"; str += m_songString;
		str += ",kA6,"; str += CCString::createWithFormat("%i", m_BGIdx)->getCString();
		str += ",kA7,"; str += CCString::createWithFormat("%i", m_GIdx)->getCString();
		str += ",";
	}
	str += "kA2,"; str += CCString::createWithFormat("%i", m_startMode)->getCString();
	str += ",kA3,"; str += CCString::createWithFormat("%i", m_startMiniMode)->getCString();
	str += ",kA8,"; str += CCString::createWithFormat("%i", m_startDualMode)->getCString();
	str += ",kA4,"; str += CCString::createWithFormat("%i", m_startSpeed)->getCString();
	str += ",kA9,"; str += CCString::createWithFormat("%i", m_isLimited)->getCString();
	str += ",kA10,"; str += CCString::createWithFormat("%i", m_twoPlayerMode)->getCString();
	str += ",kA11,"; str += CCString::createWithFormat("%i", m_gravityFlipped)->getCString();
	return str;
}

// @0x233c10
void LevelSettingsObject::updateColors(ccColor3B color1, ccColor3B color2) {
	m_backgroundColor->updateCustomColor(color1, color2);
	m_groundColor->updateCustomColor(color1, color2);
	m_lineColor->updateCustomColor(color1, color2);
	m_objectColor->updateCustomColor(color1, color2);
	m_customColor01->updateCustomColor(color1, color2);
	m_customColor02->updateCustomColor(color1, color2);
	m_customColor03->updateCustomColor(color1, color2);
	m_customColor04->updateCustomColor(color1, color2);
	m_DLineColor->updateCustomColor(color1, color2);
}
