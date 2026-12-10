#include "StartPosObject.h"
#include "LevelSettingsObject.h"
USING_NS_CC;

// inlined into StartPosObject::create (0x32d080)
StartPosObject::StartPosObject()
{
	m_settings = nullptr;
}

// 0x32aa50
StartPosObject::~StartPosObject()
{
	CC_SAFE_RELEASE(m_settings);
}

// 0x32d080
StartPosObject* StartPosObject::create()
{
	StartPosObject* ret = new StartPosObject();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x32d300 (calls GameObject::init, not EffectGameObject::init)
bool StartPosObject::init()
{
	if (!GameObject::init("edit_eStartPosBtn_001.png"))
		return false;
	setSettings(LevelSettingsObject::create());
	m_settings->setIsLimited(true);
	return true;
}

// 0x32b990
std::string StartPosObject::getSaveString()
{
	std::string ret = GameObject::getSaveString();
	if (m_settings) {
		ret += ",";
		ret += m_settings->getSaveString();
	}
	return ret;
}
