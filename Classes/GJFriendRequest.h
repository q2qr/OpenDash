#ifndef _GJ_FRIEND_REQUEST_H_
#define _GJ_FRIEND_REQUEST_H_

#include "cocos2d.h"

// 2.011
class GJFriendRequest : public cocos2d::CCNode {
public:
	GJFriendRequest();
	static GJFriendRequest* create();
	static GJFriendRequest* create(cocos2d::CCDictionary* dict);
	virtual bool init();

	CC_SYNTHESIZE(int, m_requestID, RequestID); // 0xe8
	CC_SYNTHESIZE(int, m_fromAccountID, FromAccountID); // 0xec
	CC_SYNTHESIZE(int, m_toAccountID, ToAccountID); // 0xf0
	CC_SYNTHESIZE(std::string, m_comment, Comment); // 0xf4
	CC_SYNTHESIZE(std::string, m_date, Date); // 0xf8
	CC_SYNTHESIZE(bool, m_isRead, IsRead); // 0xfc
};

#endif
