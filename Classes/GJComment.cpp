#include "GJComment.h"
#include "LevelTools.h"
USING_NS_CC;

// inlined into create in the binary (0x20b900)
GJComment::GJComment()
{
	m_commentID = 0;
	m_userID = 0;
	m_likes = 0;
	m_dislikes = 0;
	m_levelID = 0;
	m_isHidden = false;
	m_accountID = 0;
	m_deleted = false;
}

GJComment* GJComment::create()
{
	GJComment* pRet = new GJComment();
	if (pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x20b9d0; the server's '~'-separated comment fields
GJComment* GJComment::create(CCDictionary* dict)
{
	// 2.011: the comment text is base64
	std::string comment = LevelTools::base64DecodeString(dict->valueForKey("2")->getCString());
	int userID = dict->valueForKey("3")->intValue();
	int likes = dict->valueForKey("4")->intValue();
	int dislikes = dict->valueForKey("5")->intValue();
	long commentID = atol(dict->valueForKey("6")->getCString());
	bool isHidden = dict->valueForKey("7")->boolValue();
	int accountID = dict->valueForKey("8")->intValue();
	std::string commentDate = dict->valueForKey("9")->getCString();

	GJComment* ret = GJComment::create();
	ret->setComment(comment);
	ret->setUserID(userID);
	ret->setLikes(likes);
	ret->setDislikes(dislikes);
	ret->setCommentID(commentID);
	ret->setIsHidden(isHidden);
	ret->setAccountID(accountID);
	ret->setCommentDate(commentDate);
	return ret;
}

bool GJComment::init()
{
	m_comment = "";
	m_commentDate = "";
	return true;
}
