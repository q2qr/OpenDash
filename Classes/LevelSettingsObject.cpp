#include "LevelSettingsObject.h"
#include "ObjectToolbox.h"
USING_NS_CC;

// inlined into LevelSettingsObject::create @0x1d34c0
LevelSettingsObject::LevelSettingsObject()
{
	m_startBGCustom = 0;
	m_startGCustom = 0;
	m_startLineCustom = 0;
	m_startObjCustom = 0;
	m_startTintObjCustom = 0;
	m_startMiniMode = false;
	m_startDualMode = false;
	m_twoPlayerMode = false;
	m_audioTrack = 0;
	m_tintObjectsUseBlend = true;
	m_BGIdx = 0;
	m_GIdx = 0;
	m_isLimited = false;
	m_gravityFlipped = false;
}

// 0x1cd9d0
bool LevelSettingsObject::init()
{
	m_startBGColor = ccc3(40, 125, 255);
	m_startGColor = ccc3(0, 102, 255);
	m_startLineColor = ccc3(255, 255, 255);
	m_startObjColor = ccc3(255, 255, 255);
	m_startTintObjColor = ccc3(255, 255, 255);
	m_audioTrack = 0;
	m_startMiniMode = false;
	m_startMode = 0;
	m_startSpeed = 0;
	m_BGIdx = 0;
	m_GIdx = 0;
	m_tintObjectsUseBlend = true;
	m_isLimited = false;
	return true;
}

// 1.8: 0x217520
LevelSettingsObject* LevelSettingsObject::objectFromString(std::string str) {
	return objectFromDict(ObjectToolbox::stringSetupToDict(str));
}

// 1.8: 0x215e20
LevelSettingsObject* LevelSettingsObject::objectFromDict(CCDictionary* dict) {
	LevelSettingsObject* obj = LevelSettingsObject::create();
	bool isLimited = dict->valueForKey("kA9")->boolValue();

	if (dict->objectForKey("kS1") || isLimited) {
		obj->setStartBGColor(ccc3(
			dict->valueForKey("kS1")->intValue(),
			dict->valueForKey("kS2")->intValue(),
			dict->valueForKey("kS3")->intValue()));
		obj->setStartGColor(ccc3(
			dict->valueForKey("kS4")->intValue(),
			dict->valueForKey("kS5")->intValue(),
			dict->valueForKey("kS6")->intValue()));
		obj->setAudioTrack(dict->valueForKey("kA1")->intValue());

		if (dict->objectForKey("kS7") || isLimited) {
			obj->setStartLineColor(ccc3(
				dict->valueForKey("kS7")->intValue(),
				dict->valueForKey("kS8")->intValue(),
				dict->valueForKey("kS9")->intValue()));
			obj->setStartObjColor(ccc3(
				dict->valueForKey("kS10")->intValue(),
				dict->valueForKey("kS11")->intValue(),
				dict->valueForKey("kS12")->intValue()));
			obj->setStartTintObjColor(ccc3(
				dict->valueForKey("kS13")->intValue(),
				dict->valueForKey("kS14")->intValue(),
				dict->valueForKey("kS15")->intValue()));
			obj->setStartMode(dict->valueForKey("kA2")->intValue());
			obj->setStartMiniMode(dict->valueForKey("kA3")->boolValue());
			obj->setStartDualMode(dict->valueForKey("kA8")->boolValue());
			obj->setIsLimited(dict->valueForKey("kA9")->boolValue());
			obj->setTwoPlayerMode(dict->valueForKey("kA10")->boolValue());
			obj->setGravityFlipped(dict->valueForKey("kA11")->boolValue());
			obj->setStartSpeed(dict->valueForKey("kA4")->intValue());
			obj->setStartBGCustom(dict->valueForKey("kS16")->intValue());
			obj->setStartGCustom(dict->valueForKey("kS17")->intValue());
			obj->setStartLineCustom(dict->valueForKey("kS18")->intValue());
			obj->setStartObjCustom(dict->valueForKey("kS19")->intValue());
			obj->setStartTintObjCustom(dict->valueForKey("kS20")->intValue());
			obj->setTintObjectsUseBlend(dict->valueForKey("kA5")->boolValue());
			obj->setBGIdx(dict->valueForKey("kA6")->intValue());
			obj->setGIdx(dict->valueForKey("kA7")->intValue());
		}
	}

	return obj;
}

// 0x1d3750
std::string LevelSettingsObject::getSaveString() {
	CCArray* arr = CCArray::create();
	arr->addObject(CCString::create("kS1"));
	arr->addObject(CCString::createWithFormat("%i", m_startBGColor.r));
	arr->addObject(CCString::create("kS2"));
	arr->addObject(CCString::createWithFormat("%i", m_startBGColor.g));
	arr->addObject(CCString::create("kS3"));
	arr->addObject(CCString::createWithFormat("%i", m_startBGColor.b));
	arr->addObject(CCString::create("kS4"));
	arr->addObject(CCString::createWithFormat("%i", m_startGColor.r));
	arr->addObject(CCString::create("kS5"));
	arr->addObject(CCString::createWithFormat("%i", m_startGColor.g));
	arr->addObject(CCString::create("kS6"));
	arr->addObject(CCString::createWithFormat("%i", m_startGColor.b));
	arr->addObject(CCString::create("kS7"));
	arr->addObject(CCString::createWithFormat("%i", m_startLineColor.r));
	arr->addObject(CCString::create("kS8"));
	arr->addObject(CCString::createWithFormat("%i", m_startLineColor.g));
	arr->addObject(CCString::create("kS9"));
	arr->addObject(CCString::createWithFormat("%i", m_startLineColor.b));
	arr->addObject(CCString::create("kS10"));
	arr->addObject(CCString::createWithFormat("%i", m_startObjColor.r));
	arr->addObject(CCString::create("kS11"));
	arr->addObject(CCString::createWithFormat("%i", m_startObjColor.g));
	arr->addObject(CCString::create("kS12"));
	arr->addObject(CCString::createWithFormat("%i", m_startObjColor.b));
	arr->addObject(CCString::create("kS13"));
	arr->addObject(CCString::createWithFormat("%i", m_startTintObjColor.r));
	arr->addObject(CCString::create("kS14"));
	arr->addObject(CCString::createWithFormat("%i", m_startTintObjColor.g));
	arr->addObject(CCString::create("kS15"));
	arr->addObject(CCString::createWithFormat("%i", m_startTintObjColor.b));
	arr->addObject(CCString::create("kA1"));
	arr->addObject(CCString::createWithFormat("%i", m_audioTrack));
	arr->addObject(CCString::create("kS16"));
	arr->addObject(CCString::createWithFormat("%i", m_startBGCustom));
	arr->addObject(CCString::create("kS17"));
	arr->addObject(CCString::createWithFormat("%i", m_startGCustom));
	arr->addObject(CCString::create("kS18"));
	arr->addObject(CCString::createWithFormat("%i", m_startLineCustom));
	arr->addObject(CCString::create("kS19"));
	arr->addObject(CCString::createWithFormat("%i", m_startObjCustom));
	arr->addObject(CCString::create("kS20"));
	arr->addObject(CCString::createWithFormat("%i", m_startTintObjCustom));
	arr->addObject(CCString::create("kA5"));
	arr->addObject(CCString::createWithFormat("%i", m_tintObjectsUseBlend));
	arr->addObject(CCString::create("kA6"));
	arr->addObject(CCString::createWithFormat("%i", m_BGIdx));
	arr->addObject(CCString::create("kA7"));
	arr->addObject(CCString::createWithFormat("%i", m_GIdx));
	arr->addObject(CCString::create("kA2"));
	arr->addObject(CCString::createWithFormat("%i", m_startMode));
	arr->addObject(CCString::create("kA3"));
	arr->addObject(CCString::createWithFormat("%i", m_startMiniMode));
	arr->addObject(CCString::create("kA8"));
	arr->addObject(CCString::createWithFormat("%i", m_startDualMode));
	arr->addObject(CCString::create("kA4"));
	arr->addObject(CCString::createWithFormat("%i", m_startSpeed));
	arr->addObject(CCString::create("kA9"));
	arr->addObject(CCString::createWithFormat("%i", m_isLimited));
	arr->addObject(CCString::create("kA10"));
	arr->addObject(CCString::createWithFormat("%i", m_twoPlayerMode));
	arr->addObject(CCString::create("kA11"));
	arr->addObject(CCString::createWithFormat("%i", m_gravityFlipped));

	std::string ret = "";
	for (unsigned int i = 0; i < arr->count(); i++) {
		ret.append(static_cast<CCString*>(arr->objectAtIndex(i))->getCString());
		if (i + 1 < arr->count())
			ret.append(",");
	}
	return ret;
}

// 0x1d35a0
void LevelSettingsObject::updateColors(ccColor3B color1, ccColor3B color2) {
	if (m_startBGCustom == 1)
		m_startBGColor = color1;
	else if (m_startBGCustom == 2)
		m_startBGColor = color2;

	if (m_startGCustom == 1)
		m_startGColor = color1;
	else if (m_startGCustom == 2)
		m_startGColor = color2;

	if (m_startLineCustom == 1)
		m_startLineColor = color1;
	else if (m_startLineCustom == 2)
		m_startLineColor = color2;

	if (m_startObjCustom == 1)
		m_startObjColor = color1;
	else if (m_startObjCustom == 2)
		m_startObjColor = color2;

	if (m_startTintObjCustom == 1)
		m_startTintObjColor = color1;
	else if (m_startTintObjCustom == 2)
		m_startTintObjColor = color2;
}
