#ifndef _GJ_COMMENT_H_
#define _GJ_COMMENT_H_

#include "cocos2d.h"

class GJComment : public cocos2d::CCNode {
public:
	GJComment();
	static GJComment* create();
	static GJComment* create(cocos2d::CCDictionary* dict);
	bool init();

	CC_SYNTHESIZE(std::string, m_comment, Comment);
	CC_SYNTHESIZE(std::string, m_userName, UserName);
	CC_SYNTHESIZE(int, m_commentID, CommentID);
	CC_SYNTHESIZE(int, m_userID, UserID);
	CC_SYNTHESIZE(int, m_likes, Likes);
	CC_SYNTHESIZE(int, m_dislikes, Dislikes);
};

#endif