#include "GJUserMessage.h"
#include "LevelTools.h"
#include "support/zip_support/ZipUtils.h"

USING_NS_CC;

// ctor inlined into create() @0x3176b0
GJUserMessage::GJUserMessage()
{
	m_messageID = 0;
	m_accountID = 0;
	m_userID = 0;
	m_subject = "";
	m_body = "";
	m_userName = "";
	m_date = "";
	m_isRead = false;
	m_isSender = false;
	m_isToggled = false;
}

// 2.011 @0x3176b0
GJUserMessage* GJUserMessage::create()
{
	GJUserMessage* pRet = new GJUserMessage();
	if (pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 2.011 @0x2f9000
bool GJUserMessage::init()
{
	CCNode::init();
	return true;
}

// 2.011 @0x317790
GJUserMessage* GJUserMessage::create(CCDictionary* dict)
{
	int messageID = dict->valueForKey("1")->intValue();
	int accountID = dict->valueForKey("2")->intValue();
	int userID = dict->valueForKey("3")->intValue();
	std::string subject = LevelTools::base64DecodeString(dict->valueForKey("4")->getCString());
	std::string body = dict->valueForKey("5")->getCString();
	body = ZipUtils::base64DecodeEnc(body, "14251");
	bool isRead = dict->valueForKey("8")->boolValue();
	bool isSender = dict->valueForKey("9")->boolValue();
	std::string date = dict->valueForKey("7")->getCString();
	std::string userName = dict->valueForKey("6")->getCString();

	GJUserMessage* message = GJUserMessage::create();
	message->setMessageID(messageID);
	message->setAccountID(accountID);
	message->setUserID(userID);
	message->setUserName(userName);
	message->setSubject(subject);
	message->setBody(body);
	message->setIsRead(isRead);
	message->setDate(date);
	message->setIsSender(isSender);
	return message;
}
