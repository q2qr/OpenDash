#ifndef __GJ_SONG_BROWSER_H__
#define __GJ_SONG_BROWSER_H__

#include "cocos2d.h"
#include "GJDropDownLayer.h"
#include "FLAlertLayer.h"

class LevelSettingsObject;
class CCMenuItemSpriteExtra;

// 1.93: "Downloaded Songs" drop-down list (10 songs per page).
// Object size 0x1e0 (create). FLAlertLayerProtocol at 0x1bc.
class GJSongBrowser : public GJDropDownLayer, public FLAlertLayerProtocol {
public:
	GJSongBrowser();
	virtual ~GJSongBrowser();

	static GJSongBrowser* create(LevelSettingsObject* levelSettings);
	bool init(LevelSettingsObject* levelSettings);

	virtual void customSetup();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2);

	void loadPage(int page);
	void setupSongBrowser(cocos2d::CCArray* songs);
	void setupPageInfo(int total, int start, int perPage);
	void onNextPage(cocos2d::CCObject* sender);
	void onPrevPage(cocos2d::CCObject* sender);
	void onDeleteAll(cocos2d::CCObject* sender);

	int m_page; // 0x1c0
	CCMenuItemSpriteExtra* m_nextBtn; // 0x1c4
	CCMenuItemSpriteExtra* m_prevBtn; // 0x1c8
	cocos2d::CCLabelBMFont* m_pageLabel; // 0x1cc
	cocos2d::CCPoint m_unk1d0; // 0x1d0; TODO: constructed in create, not used by any 1.93 GJSongBrowser function
	cocos2d::CCArray* m_songs; // 0x1d8 (retained)
	LevelSettingsObject* m_levelSettings; // 0x1dc (not retained)
};

#endif
