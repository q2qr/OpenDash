#ifndef _LEVEL_COMMENT_DELEGATE_H
#define _LEVEL_COMMENT_DELEGATE_H

#include "cocos2d.h"

// vtable order from _ZTV20LevelCommentDelegate
class LevelCommentDelegate {
public:
	virtual void loadCommentsFinished(cocos2d::CCArray* comments, char const* key) {}
	virtual void loadCommentsFailed(char const* key) {}
	virtual void updateUserScoreFinished() {}
	virtual void setupPageInfo(std::string pageInfo, char const* key) {}
};

#endif
