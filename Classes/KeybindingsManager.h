#ifndef __GeometryDash__KeybindingsManager__
#define __GeometryDash__KeybindingsManager__

#include "cocos2d.h"

// 1.93: enumerator names are not in the binary
// TODO(KeybindingsManager): name GJKeyGroup / GJKeyCommand values once a user is found
enum GJKeyGroup {};
enum GJKeyCommand {};

class KeybindingsManager : public cocos2d::CCNode {
public:
	virtual ~KeybindingsManager();
	static KeybindingsManager* sharedState();
	bool init();

	void firstSetup();
	void dataLoaded(DS_Dictionary* dict);
	void encodeDataTo(DS_Dictionary* dict);

	GJKeyCommand commandForKey(cocos2d::enumKeyCodes key, GJKeyGroup group, bool ctrl, bool alt, bool shift);
	GJKeyCommand commandForKeyMods(cocos2d::enumKeyCodes key, GJKeyGroup group);
	GJKeyCommand commandForKeyNoMods(cocos2d::enumKeyCodes key, GJKeyGroup group);
	cocos2d::enumKeyCodes keyForCommand(GJKeyCommand command);
	GJKeyGroup groupForCommand(GJKeyCommand command);
	cocos2d::CCDictionary* keyToCommandForGroup(GJKeyGroup group);
	cocos2d::CCDictionary* commandToKeyForGroup(GJKeyGroup group);

	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_keyToCommandDict, KeyToCommandDict); // 0xe8
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_commandToKeyDict, CommandToKeyDict); // 0xec
};

#endif /* defined(__GeometryDash__KeybindingsManager__) */
