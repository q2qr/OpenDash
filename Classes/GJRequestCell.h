#ifndef __GJ_REQUEST_CELL_H__
#define __GJ_REQUEST_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"
#include "FLAlertLayer.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"

class GJUserScore;
class CCMenuItemToggler;

// size 0x174 (2.011); bases in vtable order
class GJRequestCell : public TableViewCell, public FLAlertLayerProtocol, public UploadPopupDelegate, public UploadActionDelegate {
public:
	GJRequestCell(const char* identifier, float width, float height);
	virtual ~GJRequestCell();

	virtual bool init();
	virtual void draw();

	// primary vtable order 0x248..0x254
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void onClosePopup(UploadActionPopup* popup);

	void loadFromScore(GJUserScore* score);
	void markAsRead();
	void onDeleteRequest(cocos2d::CCObject* sender);
	void onToggle(cocos2d::CCObject* sender);
	void onViewFriendRequest(cocos2d::CCObject* sender);
	void onViewProfile(cocos2d::CCObject* sender);
	void updateBGColor(int index);
	void updateToggle();

	GJUserScore* m_userScore; // 0x168, retained
	UploadActionPopup* m_uploadPopup; // 0x16c
	CCMenuItemToggler* m_toggler; // 0x170
};

#endif /* __GJ_REQUEST_CELL_H__ */
