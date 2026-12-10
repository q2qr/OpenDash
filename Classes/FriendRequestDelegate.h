#ifndef _FRIEND_REQUEST_DELEGATE_H
#define _FRIEND_REQUEST_DELEGATE_H

#include "cocos2d.h"
#include "GameLevelManager.h"

// vtable order from _ZTV21FriendRequestDelegate (2.011)
class FriendRequestDelegate {
public:
	virtual void loadFRequestsFinished(cocos2d::CCArray* requests, char const* key) {}
	virtual void loadFRequestsFailed(char const* key, GJErrorCode error) {}
	virtual void setupPageInfo(std::string pageInfo, char const* key) {}
	virtual void forceReloadRequests(bool sent) {}
};

#endif
