#ifndef _MESSAGE_LIST_DELEGATE_H
#define _MESSAGE_LIST_DELEGATE_H

#include "cocos2d.h"
#include "GameLevelManager.h"

// vtable order from _ZTV19MessageListDelegate (2.011)
class MessageListDelegate {
public:
	virtual void loadMessagesFinished(cocos2d::CCArray* messages, char const* key) {}
	virtual void loadMessagesFailed(char const* key, GJErrorCode error) {}
	virtual void forceReloadMessages(bool sent) {}
	virtual void setupPageInfo(std::string pageInfo, char const* key) {}
};

#endif
