#ifndef _USER_INFO_DELEGATE_H
#define _USER_INFO_DELEGATE_H

class GJUserScore;

// vtable order from _ZTV16UserInfoDelegate (2.011)
class UserInfoDelegate {
public:
	virtual void getUserInfoFinished(GJUserScore* score) {}
	virtual void getUserInfoFailed(int accountID) {}
	virtual void userInfoChanged(GJUserScore* score) {}
};

#endif
