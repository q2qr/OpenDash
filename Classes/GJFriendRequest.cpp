#include "GJFriendRequest.h"
#include "LevelTools.h"

USING_NS_CC;

// ctor inlined into create() @0x316780
GJFriendRequest::GJFriendRequest()
{
	m_requestID = 0;
	m_fromAccountID = 0;
	m_toAccountID = 0;
	m_comment = "";
	m_date = "";
	m_isRead = false;
}

// 2.011 @0x316780
GJFriendRequest* GJFriendRequest::create()
{
	GJFriendRequest* pRet = new GJFriendRequest();
	if (pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 2.011 @0x2f9030
bool GJFriendRequest::init()
{
	CCNode::init();
	return true;
}

// 2.011 @0x316840
GJFriendRequest* GJFriendRequest::create(CCDictionary* dict)
{
	int requestID = dict->valueForKey("32")->intValue();
	int fromAccountID = dict->valueForKey("33")->intValue();
	int toAccountID = dict->valueForKey("34")->intValue();
	std::string comment = LevelTools::base64DecodeString(dict->valueForKey("35")->getCString());
	std::string date = dict->valueForKey("37")->getCString();
	// TODO: the binary tests the CString pointer of "36" against NULL (setne), so this is always true; check what was meant
	const char* isRead = dict->valueForKey("36")->getCString();

	GJFriendRequest* request = GJFriendRequest::create();
	request->setRequestID(requestID);
	request->setFromAccountID(fromAccountID);
	request->setToAccountID(toAccountID);
	request->setComment(comment);
	request->setDate(date);
	request->setIsRead(isRead != NULL);
	return request;
}
