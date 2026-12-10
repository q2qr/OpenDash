#include "LevelSettingsObject.h"
#include "ColorAction.h"
#include "GameToolbox.h"
#include "FMODAudioEngine.h"
USING_NS_CC;

// inlined into LevelSettingsObject::create @0x2a9570
LevelSettingsObject::LevelSettingsObject()
{
	m_colorManager = nullptr;
	m_startMiniMode = false;
	m_startDualMode = false;
	m_twoPlayerMode = false;
	m_songOffset = 0.0f;
	m_fadeIn = false;
	m_fadeOut = false;
	m_BGIdx = 0;
	m_GIdx = 0;
	m_fontIdx = 0;
	m_isLimited = false;
	m_gravityFlipped = false;
	m_level = nullptr;
	m_songChanged = false;
	m_lastColorPage = 0;
	m_GLineIdx = 0;
}

// 0x296a70
LevelSettingsObject::~LevelSettingsObject()
{
	CC_SAFE_RELEASE(m_colorManager);
}

// 0x295fd0 (BG 1000, G 1001 and line 1002 get their defaults; the line blends)
bool LevelSettingsObject::init()
{
	setColorManager(GJEffectManager::create());

	ColorAction* bg = ColorAction::create();
	bg->m_fromColor = ccc3(40, 125, 255);
	m_colorManager->setColorAction(bg, 1000);

	ColorAction* ground = ColorAction::create();
	ground->m_fromColor = ccc3(0, 102, 255);
	m_colorManager->setColorAction(ground, 1001);

	// TODO: 1009 is set up with the ground color; its meaning (2.0 ground 2?) isn't named by the binary
	ColorAction* ground2 = ColorAction::create();
	ground2->m_fromColor = ccc3(0, 102, 255);
	m_colorManager->setColorAction(ground2, 1009);

	ColorAction* line = ColorAction::create();
	line->m_fromColor = ccc3(255, 255, 255);
	line->setBlend(true);
	m_colorManager->setColorAction(line, 1002);

	m_startMiniMode = false;
	m_startMode = 0;
	m_startSpeed = 0;
	m_BGIdx = 0;
	m_GIdx = 0;
	m_isLimited = false;
	return true;
}

// 0x2a9690
void LevelSettingsObject::offsetMusic()
{
	if (m_songOffset > 0.0f)
		FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(m_songOffset);
}

// 0x2ac350
LevelSettingsObject* LevelSettingsObject::objectFromString(std::string str) {
	return objectFromDict(GameToolbox::stringSetupToDict(str, ","));
}

// 0x2aab70 (2.011: "kS38" holds the whole color manager; 1.93's per-color "kS29".."kS37" still load)
LevelSettingsObject* LevelSettingsObject::objectFromDict(CCDictionary* dict) {
	LevelSettingsObject* obj = LevelSettingsObject::create();
	if (!dict)
		return obj;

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
	obj->setGLineIdx(dict->valueForKey("kA17")->intValue());
	obj->setFontIdx(dict->valueForKey("kA18")->intValue());
	obj->setIsLimited(dict->valueForKey("kA9")->boolValue());
	obj->setLastColorPage(dict->valueForKey("kS39")->intValue());

	if (obj->getIsLimited()) return obj;

	if (dict->objectForKey("kS38")) {
		obj->getColorManager()->setupFromString(dict->valueForKey("kS38")->getCString());
	} else if (dict->objectForKey("kS29")) {
		obj->getColorManager()->getColorAction(1000)->setupFromString(dict->valueForKey("kS29")->getCString());
		obj->getColorManager()->getColorAction(1001)->setupFromString(dict->valueForKey("kS30")->getCString());
		ColorAction* line = obj->getColorManager()->getColorAction(1002);
		line->setupFromString(dict->valueForKey("kS31")->getCString());
		line->setBlend(true);
		obj->getColorManager()->getColorAction(1004)->setupFromString(dict->valueForKey("kS32")->getCString());
		obj->getColorManager()->getColorAction(1)->setupFromString(dict->valueForKey("kS33")->getCString());
		obj->getColorManager()->getColorAction(2)->setupFromString(dict->valueForKey("kS34")->getCString());
		obj->getColorManager()->getColorAction(3)->setupFromString(dict->valueForKey("kS35")->getCString());
		obj->getColorManager()->getColorAction(4)->setupFromString(dict->valueForKey("kS36")->getCString());
		obj->getColorManager()->getColorAction(1003)->setupFromString(dict->valueForKey("kS37")->getCString());
	} else if (dict->objectForKey("kS1")) {
		obj->setupColorsFromLegacyMode(dict);
	}
	return obj;
}

// 0x2a96e0 (reads the 1.8 "kS1".."kS28" color keys into the color manager's channels)
void LevelSettingsObject::setupColorsFromLegacyMode(CCDictionary* dict) {
	ccColor3B bg = ccc3(255, 255, 255);
	ccColor3B ground = ccc3(255, 255, 255);
	ccColor3B line = ccc3(255, 255, 255);
	ccColor3B object = ccc3(255, 255, 255);
	ccColor3B color01 = ccc3(255, 255, 255);
	ccColor3B color02 = ccc3(255, 255, 255);
	ccColor3B color03 = ccc3(255, 255, 255);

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
	int color01Custom = dict->valueForKey("kS20")->intValue();
	int color02Custom = dict->valueForKey("kS28")->intValue();
	bool color01Blend = dict->valueForKey("kA5")->boolValue();
	bool color03Blend = dict->valueForKey("kA12")->boolValue();

	ColorAction* action = m_colorManager->getColorAction(1000);
	action->m_fromColor = bg;
	action->setCustom(bgCustom);
	action = m_colorManager->getColorAction(1001);
	action->m_fromColor = ground;
	action->setCustom(groundCustom);
	action = m_colorManager->getColorAction(1002);
	action->m_fromColor = line;
	action->setCustom(lineCustom);
	action->setBlend(true);
	action = m_colorManager->getColorAction(1004);
	action->m_fromColor = object;
	action->setCustom(objectCustom);
	action = m_colorManager->getColorAction(1);
	action->m_fromColor = color01;
	action->setCustom(color01Custom);
	action->setBlend(color01Blend);
	action = m_colorManager->getColorAction(2);
	action->m_fromColor = color02;
	action->setCustom(color02Custom);
	action = m_colorManager->getColorAction(3);
	action->m_fromColor = color03;
	action->setBlend(color03Blend);
	action = m_colorManager->getColorAction(4);
	action->m_fromColor = ccc3(255, 255, 255);
}

// 0x2b41d0 (2.011 builds this with fmt::MemoryWriter; floats use the default "%g" spec)
std::string LevelSettingsObject::getSaveString() {
	std::string str;
	if (!m_isLimited) {
		str += "kS38,"; str += m_colorManager->getSaveString();
		str += ",kA13,"; str += CCString::createWithFormat("%g", (double)m_songOffset)->getCString();
		str += ",kA15,"; str += CCString::createWithFormat("%i", m_fadeIn)->getCString();
		str += ",kA16,"; str += CCString::createWithFormat("%i", m_fadeOut)->getCString();
		str += ",kA14,"; str += m_songString;
		str += ",kA6,"; str += CCString::createWithFormat("%i", m_BGIdx)->getCString();
		str += ",kA7,"; str += CCString::createWithFormat("%i", m_GIdx)->getCString();
		str += ",kA17,"; str += CCString::createWithFormat("%i", m_GLineIdx)->getCString();
		str += ",kA18,"; str += CCString::createWithFormat("%i", m_fontIdx)->getCString();
		str += ",kS39,"; str += CCString::createWithFormat("%i", m_lastColorPage)->getCString();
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
