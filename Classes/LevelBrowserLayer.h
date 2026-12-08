#ifndef __GeometryDash__LevelBrowserLayer__
#define __GeometryDash__LevelBrowserLayer__

#include "cocos2d.h"
#include "GJSearchObject.h"
#include "LevelManagerDelegate.h"
#include "FLAlertLayer.h"

class TextArea;
class GJListLayer;
class CCMenuItemSpriteExtra;
class LoadingCircle;

// size 0x14c
class LevelBrowserLayer : public cocos2d::CCLayer, public LevelManagerDelegate, public FLAlertLayerProtocol {
public:
	LevelBrowserLayer();
	virtual ~LevelBrowserLayer();
	static cocos2d::CCScene* scene(GJSearchObject* searchObject);
	static LevelBrowserLayer* create(GJSearchObject* searchObject);
	bool init(GJSearchObject* searchObject);

	virtual void keyBackClicked();
	virtual void keyDown(cocos2d::enumKeyCodes key);
	virtual void loadLevelsFinished(cocos2d::CCArray* levels, char const* key);
	virtual void loadLevelsFailed(char const* key);
	virtual void setupPageInfo(std::string pageInfo, char const* key);
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void setSearchObject(GJSearchObject* searchObject);
	bool isCorrect(char const* key);
	void loadPage(GJSearchObject* searchObject);
	void setupLevelBrowser(cocos2d::CCArray* levels);
	void updateLevelsLabel();

	void onNew(cocos2d::CCObject* sender);
	void onMyOnlineLevels(cocos2d::CCObject* sender);
	void onBack(cocos2d::CCObject* sender);
	void onNextPage(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onDeleteAll(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);

	// 0x118: LevelManagerDelegate, 0x11c: FLAlertLayerProtocol
	TextArea* m_noInternet; // 0x120
	GJListLayer* m_list; // 0x124
	CCMenuItemSpriteExtra* m_nextBtn; // 0x128
	CCMenuItemSpriteExtra* m_prevBtn; // 0x12c
	cocos2d::CCArray* m_levels; // 0x130
	GJSearchObject* m_searchObject; // 0x134
	cocos2d::CCLabelBMFont* m_countText; // 0x138
	int m_itemCount; // 0x13c
	int m_offset; // 0x140
	int m_perPage; // 0x144
	LoadingCircle* m_circle; // 0x148
};

#endif
