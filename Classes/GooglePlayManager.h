#ifndef _GOOGLE_PLAY_MANAGER_H_
#define _GOOGLE_PLAY_MANAGER_H_
#include "cocos2d.h"
#include "GooglePlayDelegate.h"

class GooglePlayManager : public cocos2d::CCNode {
public:
	GooglePlayManager() : m_delegate(NULL), m_delegate2(NULL) {} // inlined into sharedState (0x183670)
	~GooglePlayManager();
	static GooglePlayManager* sharedState();
	bool init();

	void googlePlaySignedIn();

	CC_SYNTHESIZE(GooglePlayDelegate*, m_delegate, Delegate); // 0xe8
	CC_SYNTHESIZE(GooglePlayDelegate*, m_delegate2, Delegate2); // 0xec
};

#endif
