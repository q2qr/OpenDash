#ifndef __MORE_OPTIONS_LAYER_H__
#define __MORE_OPTIONS_LAYER_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GooglePlayDelegate.h"
#include "RT_COCOS/CCTextInputNode.h"

class CCMenuItemSpriteExtra;

// 1.93: paged list of game-variable toggles, music offset input, GP sign in/out
class MoreOptionsLayer : public FLAlertLayer, public TextInputDelegate, public GooglePlayDelegate {
public:
	virtual ~MoreOptionsLayer();

	static MoreOptionsLayer* create();
	bool init();

	virtual void keyBackClicked();
	virtual void textInputShouldOffset(CCTextInputNode* input, float offset);
	virtual void textInputReturn(CCTextInputNode* input);
	virtual void googlePlaySignedIn();

	void addToggle(const char* name, const char* gameVariable, const char* info);
	cocos2d::CCPoint nextPosition(int page);
	const char* pageKey(int page);
	int countForPage(int page);
	void incrementCountForPage(int page);
	const char* objectKey(int page);
	cocos2d::CCArray* objectsForPage(int page);
	const char* layerKey(int page);
	cocos2d::CCLayer* layerForPage(int page);
	const char* infoKey(int tag);
	void goToPage(int page);
	void toggleGP();

	void onClose(cocos2d::CCObject* sender);
	void onToggle(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onNextPage(cocos2d::CCObject* sender);
	void onSongBrowser(cocos2d::CCObject* sender);
	void onKeybindings(cocos2d::CCObject* sender);
	void onGPSignIn(cocos2d::CCObject* sender);
	void onGPSignOut(cocos2d::CCObject* sender);

protected:
	int m_page; // 0x1c4
	int m_toggleCount; // 0x1c8
	int m_maxPage; // 0x1cc
	cocos2d::CCDictionary* m_values; // 0x1d0, string keys (page/object/layer/info)
	cocos2d::CCDictionary* m_variables; // 0x1d4, tag -> game variable key
	CCMenuItemSpriteExtra* m_prevButton; // 0x1d8
	CCMenuItemSpriteExtra* m_nextButton; // 0x1dc
	CCTextInputNode* m_offsetInput; // 0x1e0
	CCMenuItemSpriteExtra* m_gpSignInButton; // 0x1e4
	CCMenuItemSpriteExtra* m_gpSignOutButton; // 0x1e8
};

#endif
