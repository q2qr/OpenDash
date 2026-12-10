#ifndef _GJ_USER_MESSAGE_H_
#define _GJ_USER_MESSAGE_H_

#include "cocos2d.h"

// 2.011
class GJUserMessage : public cocos2d::CCNode {
public:
	GJUserMessage();
	static GJUserMessage* create();
	static GJUserMessage* create(cocos2d::CCDictionary* dict);
	virtual bool init();

	CC_SYNTHESIZE(int, m_messageID, MessageID); // 0xe8
	CC_SYNTHESIZE(int, m_accountID, AccountID); // 0xec
	CC_SYNTHESIZE(int, m_userID, UserID); // 0xf0
	CC_SYNTHESIZE(std::string, m_subject, Subject); // 0xf4
	CC_SYNTHESIZE(std::string, m_body, Body); // 0xf8
	CC_SYNTHESIZE(std::string, m_userName, UserName); // 0xfc
	CC_SYNTHESIZE(std::string, m_date, Date); // 0x100
	CC_SYNTHESIZE(bool, m_isRead, IsRead); // 0x104
	CC_SYNTHESIZE(bool, m_isSender, IsSender); // 0x105
	CC_SYNTHESIZE(bool, m_isToggled, IsToggled); // 0x106
};

#endif
