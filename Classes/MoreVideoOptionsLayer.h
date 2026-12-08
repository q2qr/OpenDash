#ifndef __MORE_VIDEO_OPTIONS_LAYER_H__
#define __MORE_VIDEO_OPTIONS_LAYER_H__

#include "cocos2d.h"
#include "FLAlertLayer.h"

class CCMenuItemSpriteExtra;

// 1.93: "Advanced Video Options", paged game-variable toggles (same layout code as MoreOptionsLayer)
class MoreVideoOptionsLayer : public FLAlertLayer {
public:
	virtual ~MoreVideoOptionsLayer();

	static MoreVideoOptionsLayer* create();
	bool init();

	virtual void keyBackClicked();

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

	void onClose(cocos2d::CCObject* sender);
	void onToggle(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onNextPage(cocos2d::CCObject* sender);

protected:
	int m_page; // 0x1bc
	int m_toggleCount; // 0x1c0
	int m_maxPage; // 0x1c4
	cocos2d::CCDictionary* m_values; // 0x1c8, string keys (page/object/layer/info)
	cocos2d::CCDictionary* m_variables; // 0x1cc, tag -> game variable key
	CCMenuItemSpriteExtra* m_prevButton; // 0x1d0
	CCMenuItemSpriteExtra* m_nextButton; // 0x1d4
};

#endif
