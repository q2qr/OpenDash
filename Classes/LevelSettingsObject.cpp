#include "LevelSettingsObject.h"
#include "ObjectToolbox.h"
USING_NS_CC;

// inlined into LevelSettingsObject::create (1.3 @0x1508c0: operator new + memset 0)
LevelSettingsObject::LevelSettingsObject()
{
	m_audioTrack = 0;
}

// 1.3 @0x1502f8
bool LevelSettingsObject::init()
{
	m_startBGColor = ccc3(40, 125, 255);
	m_startGColor = ccc3(0, 102, 255);
	m_audioTrack = 0;
	return true;
}

// 1.3 @0x1528f0
LevelSettingsObject* LevelSettingsObject::objectFromString(std::string str) {
	CCDictionary* dict = ObjectToolbox::stringSetupToDict(str);
	LevelSettingsObject* obj = LevelSettingsObject::create();

	if (dict->objectForKey("kS1")) {
		obj->setStartBGColor(ccc3(
			dict->valueForKey("kS1")->intValue(),
			dict->valueForKey("kS2")->intValue(),
			dict->valueForKey("kS3")->intValue()));
		obj->setStartGColor(ccc3(
			dict->valueForKey("kS4")->intValue(),
			dict->valueForKey("kS5")->intValue(),
			dict->valueForKey("kS6")->intValue()));
		obj->setAudioTrack(dict->valueForKey("kA1")->intValue());
	}

	return obj;
}

// 1.3 @0x15243c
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
	arr->addObject(CCString::create("kA1"));
	arr->addObject(CCString::createWithFormat("%i", m_audioTrack));

	std::string ret = "";
	for (unsigned int i = 0; i < arr->count(); i++) {
		ret.append(static_cast<CCString*>(arr->objectAtIndex(i))->getCString());
		if (i + 1 < arr->count())
			ret.append(",");
	}
	return ret;
}
