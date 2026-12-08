#ifndef __COMMENT_CELL_H__
#define __COMMENT_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"
#include "LikeItemDelegate.h"
#include "FLAlertLayer.h"

class GJComment;

// size 0x164
class CommentCell : public TableViewCell, public LikeItemDelegate, public FLAlertLayerProtocol {
public:
	CommentCell(const char* identifier, float width, float height);
	virtual ~CommentCell();

	virtual bool init();
	virtual void draw();

	virtual void likedItem(LikeItemType type, int itemID, bool like);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void loadFromComment(GJComment* comment);
	void updateBGColor(int index);
	void updateLabelValues();
	void incrementLikes();
	void incrementDislikes();
	void onLike(cocos2d::CCObject* sender);
	void onUnhide(cocos2d::CCObject* sender);
	void onConfirmDelete(cocos2d::CCObject* sender);
	void onDelete();
	void onConfirmMore(cocos2d::CCObject* sender);
	void onMore();

	cocos2d::CCSprite* m_likeSprite; // 0x158
	cocos2d::CCLabelBMFont* m_likeLabel; // 0x15c
	GJComment* m_comment; // 0x160
};

#endif /* __COMMENT_CELL_H__ */
