#include "GJComment.h"
USING_NS_CC;

// inlined into create in the binary (0x20b900)
GJComment::GJComment()
{
	m_commentID = 0;
	m_userID = 0;
	m_likes = 0;
	m_dislikes = 0;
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
	std::string comment = dict->valueForKey("2")->getCString();
	int userID = dict->valueForKey("3")->intValue();
	int likes = dict->valueForKey("4")->intValue();
	int dislikes = dict->valueForKey("5")->intValue();
	int commentID = dict->valueForKey("6")->intValue();

	GJComment* ret = GJComment::create();
	ret->setComment(comment);
	ret->setUserID(userID);
	ret->setLikes(likes);
	ret->setDislikes(dislikes);
	ret->setCommentID(commentID);
	return ret;
}

bool GJComment::init()
{
	m_comment = "";
	return true;
}
