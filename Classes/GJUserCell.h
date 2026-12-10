#ifndef __GJ_USER_CELL_H__
#define __GJ_USER_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"
#include "FLAlertLayer.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"

class GJUserScore;

// size 0x170 (2.011); bases in vtable order
class GJUserCell : public TableViewCell, public FLAlertLayerProtocol, public UploadPopupDelegate, public UploadActionDelegate {
public:
	GJUserCell(const char* identifier, float width, float height);
	virtual ~GJUserCell();

	virtual bool init();
	virtual void draw();

	// primary vtable order 0x248..0x254
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void onClosePopup(UploadActionPopup* popup);

	void loadFromScore(GJUserScore* score);
	void onCancelFriendRequest(cocos2d::CCObject* sender);
	void onRemoveFriend(cocos2d::CCObject* sender);
	void onSendMessage(cocos2d::CCObject* sender);
	void onUnblockUser(cocos2d::CCObject* sender);
	void onViewFriendRequest(cocos2d::CCObject* sender);
	void onViewProfile(cocos2d::CCObject* sender);
	void updateBGColor(int index);

	GJUserScore* m_userScore; // 0x168, retained
	UploadActionPopup* m_uploadPopup; // 0x16c
};

#endif /* __GJ_USER_CELL_H__ */
