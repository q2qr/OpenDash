#ifndef __COMMENT_CELL_H__
#define __COMMENT_CELL_H__

#include "cocos2d.h"
#include "CCTableViewCell.h"
#include "LikeItemDelegate.h"

class GJComment;

// size 0x164
class CommentCell : public CCTableViewCell, public LikeItemDelegate {
public:
	CommentCell(const char* identifier, float width, float height);
	virtual ~CommentCell();

	virtual bool init();
	virtual void draw();

	virtual void likedItem(LikeItemType type, int itemID, bool like);

	void loadFromComment(GJComment* comment);
	void updateBGColor(int index);
	void updateLabelValues();
	void incrementLikes();
	void incrementDislikes();
	void onLike(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	cocos2d::CCSprite* m_likeSprite; // 0x158
	cocos2d::CCLabelBMFont* m_likeLabel; // 0x15c
	GJComment* m_comment; // 0x160
};

#endif /* __COMMENT_CELL_H__ */
