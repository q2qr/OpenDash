#ifndef __GJ_OPTIONS_LAYER_H__
#define __GJ_OPTIONS_LAYER_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"

class CCMenuItemSpriteExtra;

// 2.011: paged list of game-variable toggles (new in 2.0; base of EditorOptionsLayer). size 0x1e4
class GJOptionsLayer : public FLAlertLayer {
public:
	GJOptionsLayer();
	virtual ~GJOptionsLayer();

	static GJOptionsLayer* create();
	bool init();

	virtual void keyBackClicked();
	// vtable 0x2b4, 0x2b8 (after FLAlertLayer's virtuals)
	virtual void setupOptions();
	virtual void onClose(cocos2d::CCObject* sender);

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

	void onToggle(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onNextPage(cocos2d::CCObject* sender);

protected:
	int m_page; // 0x1c8
	int m_toggleCount; // 0x1cc
	int m_maxPage; // 0x1d0
	cocos2d::CCDictionary* m_values; // 0x1d4, string keys (page/object/layer/info)
	cocos2d::CCDictionary* m_variables; // 0x1d8, tag -> game variable key
	CCMenuItemSpriteExtra* m_prevButton; // 0x1dc
	CCMenuItemSpriteExtra* m_nextButton; // 0x1e0
};

#endif
