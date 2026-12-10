#include "KeybindingsManager.h"
USING_NS_CC;

static KeybindingsManager* s_sharedKeybindingsManager = NULL;

KeybindingsManager::~KeybindingsManager()
{
	s_sharedKeybindingsManager = NULL;
	CC_SAFE_RELEASE(m_keyToCommandDict);
	CC_SAFE_RELEASE(m_commandToKeyDict);
}

KeybindingsManager* KeybindingsManager::sharedState()
{
	if (!s_sharedKeybindingsManager) {
		// inlined ctor
		s_sharedKeybindingsManager = new KeybindingsManager();
		s_sharedKeybindingsManager->m_keyToCommandDict = NULL;
		s_sharedKeybindingsManager->m_commandToKeyDict = NULL;
		s_sharedKeybindingsManager->init();
	}
	return s_sharedKeybindingsManager;
}

bool KeybindingsManager::init()
{
	return true;
}

void KeybindingsManager::firstSetup()
{
	setKeyToCommandDict(CCDictionary::create());
	setCommandToKeyDict(CCDictionary::create());
}

void KeybindingsManager::dataLoaded(DS_Dictionary* dict)
{
	setKeyToCommandDict(dict->getDictForKey("KBM_001", false));
	setCommandToKeyDict(dict->getDictForKey("KBM_002", false));
}

void KeybindingsManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("KBM_001", m_keyToCommandDict);
	dict->setDictForKey("KBM_002", m_commandToKeyDict);
}

// 1.93 body ignores group and modifiers: only key 0x20 maps to command 1
GJKeyCommand KeybindingsManager::commandForKey(enumKeyCodes key, GJKeyGroup group, bool ctrl, bool alt, bool shift)
{
	return (GJKeyCommand)(key == 0x20);
}

GJKeyCommand KeybindingsManager::commandForKeyMods(enumKeyCodes key, GJKeyGroup group)
{
	bool shift = CCDirector::sharedDirector()->getKeyboardDispatcher()->getShiftKeyPressed();
	bool alt = CCDirector::sharedDirector()->getKeyboardDispatcher()->getAltKeyPressed();
	bool ctrl = CCDirector::sharedDirector()->getKeyboardDispatcher()->getControlKeyPressed();
	return commandForKey(key, group, ctrl, alt, shift);
}

GJKeyCommand KeybindingsManager::commandForKeyNoMods(enumKeyCodes key, GJKeyGroup group)
{
	return commandForKey(key, group, false, false, false);
}

enumKeyCodes KeybindingsManager::keyForCommand(GJKeyCommand command)
{
	return (enumKeyCodes)0;
}

GJKeyGroup KeybindingsManager::groupForCommand(GJKeyCommand command)
{
	switch (command) {
	case 0: return (GJKeyGroup)0;
	case 1:
	case 2:
	case 3: return (GJKeyGroup)1;
	default: return (GJKeyGroup)2;
	}
}

CCDictionary* KeybindingsManager::keyToCommandForGroup(GJKeyGroup group)
{
	const char* key = CCString::createWithFormat("%i", group)->getCString();
	CCDictionary* dict = (CCDictionary*)m_keyToCommandDict->objectForKey(key);
	if (!dict) {
		dict = CCDictionary::create();
		m_keyToCommandDict->setObject(dict, key);
	}
	return dict;
}

CCDictionary* KeybindingsManager::commandToKeyForGroup(GJKeyGroup group)
{
	const char* key = CCString::createWithFormat("%i", group)->getCString();
	CCDictionary* dict = (CCDictionary*)m_commandToKeyDict->objectForKey(key);
	if (!dict) {
		dict = CCDictionary::create();
		m_commandToKeyDict->setObject(dict, key);
	}
	return dict;
}
