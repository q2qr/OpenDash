#ifndef __GeometryDash__LevelBrowserLayer__
#define __GeometryDash__LevelBrowserLayer__

#include "cocos2d.h"
#include "GJSearchObject.h"
#include "LevelManagerDelegate.h"

class TextArea;
class GJListLayer;
class CCMenuItemSpriteExtra;
class LoadingCircle;

// size 0x13c
class LevelBrowserLayer : public cocos2d::CCLayer, public LevelManagerDelegate {
public:
	LevelBrowserLayer();
	virtual ~LevelBrowserLayer();
	static cocos2d::CCScene* scene(GJSearchObject* searchObject);
	static LevelBrowserLayer* create(GJSearchObject* searchObject);
	bool init(GJSearchObject* searchObject);

	virtual void keyBackClicked();
	virtual void loadLevelsFinished(cocos2d::CCArray* levels, char const* key);
	virtual void loadLevelsFailed(char const* key);
	virtual void setupPageInfo(std::string pageInfo, char const* key);

	void setSearchObject(GJSearchObject* searchObject);
	bool isCorrect(char const* key);
	void loadPage(GJSearchObject* searchObject);
	void setupLevelBrowser(cocos2d::CCArray* levels);
	void updateLevelsLabel();

	void onBack(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onNextPage(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onPrevPage(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	// 0x10c: LevelManagerDelegate
	TextArea* m_noInternet; // 0x110
	GJListLayer* m_list; // 0x114
	CCMenuItemSpriteExtra* m_nextBtn; // 0x118
	CCMenuItemSpriteExtra* m_prevBtn; // 0x11c
	cocos2d::CCArray* m_levels; // 0x120
	GJSearchObject* m_searchObject; // 0x124
	cocos2d::CCLabelBMFont* m_countText; // 0x128
	int m_itemCount; // 0x12c
	int m_offset; // 0x130
	int m_perPage; // 0x134
	LoadingCircle* m_circle; // 0x138
};

#endif
