#ifndef __GJ_MESSAGE_CELL_H__
#define __GJ_MESSAGE_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"
#include "FLAlertLayer.h"
#include "UploadActionDelegate.h"
#include "UploadActionPopup.h"

class GJUserMessage;
class CCMenuItemToggler;

// size 0x174 (2.011); bases in vtable order
class GJMessageCell : public TableViewCell, public FLAlertLayerProtocol, public UploadPopupDelegate, public UploadActionDelegate {
public:
	GJMessageCell(const char* identifier, float width, float height);
	virtual ~GJMessageCell();

	virtual bool init();
	virtual void draw();

	// primary vtable order 0x248..0x254
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);
	virtual void uploadActionFinished(int id, int type);
	virtual void uploadActionFailed(int id, int type);
	virtual void onClosePopup(UploadActionPopup* popup);

	void loadFromMessage(GJUserMessage* message);
	void markAsRead();
	void onDeleteMessage(cocos2d::CCObject* sender);
	void onToggle(cocos2d::CCObject* sender);
	void onViewMessage(cocos2d::CCObject* sender);
	void onViewProfile(cocos2d::CCObject* sender);
	void updateBGColor(int index);
	void updateToggle();

	GJUserMessage* m_message; // 0x168, retained
	UploadActionPopup* m_uploadPopup; // 0x16c
	CCMenuItemToggler* m_toggler; // 0x170
};

#endif /* __GJ_MESSAGE_CELL_H__ */
