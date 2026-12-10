#ifndef _USER_LIST_DELEGATE_H
#define _USER_LIST_DELEGATE_H

#include "cocos2d.h"
#include "GameLevelManager.h"

// vtable order from _ZTV16UserListDelegate (2.011)
class UserListDelegate {
public:
	virtual void getUserListFinished(cocos2d::CCArray* users, UserListType type) {}
	virtual void getUserListFailed(UserListType type, GJErrorCode error) {}
	virtual void userListChanged(cocos2d::CCArray* users, UserListType type) {}
	virtual void forceReloadList(UserListType type) {}
};

#endif
