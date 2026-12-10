#ifndef __COMMENT_CELL_H__
#define __COMMENT_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"
#include "LikeItemDelegate.h"
#include "FLAlertLayer.h"

class GJComment;

// size 0x174 (2.011)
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
	void onUndelete();
	void onViewProfile(cocos2d::CCObject* sender);

	cocos2d::CCSprite* m_likeSprite; // 0x164
	cocos2d::CCLabelBMFont* m_likeLabel; // 0x168
	GJComment* m_comment; // 0x16c
	bool m_accountComment; // 0x170, levelID == 0 && accountID > 0 (set in loadFromComment)
};

#endif /* __COMMENT_CELL_H__ */
