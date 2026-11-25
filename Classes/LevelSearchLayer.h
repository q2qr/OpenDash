#ifndef _LEVEL_SEARCH_LAYER_H_
#define _LEVEL_SEARCH_LAYER_H_

#include "cocos2d.h"
#include "GJSearchObject.h"
#include "RT_COCOS/CCTextInputNode.h"

class LevelSearchLayer : public cocos2d::CCLayer, public TextInputDelegate {
public:
	LevelSearchLayer();
	virtual ~LevelSearchLayer();
	static cocos2d::CCScene* scene();
	CREATE_FUNC(LevelSearchLayer);
	virtual bool init();

	virtual void keyBackClicked();
	// declared in this order to match the primary vtable (0x210, 0x214, 0x218)
	virtual void textInputOpened(CCTextInputNode* input);
	virtual void textInputClosed(CCTextInputNode* input);
	virtual void textChanged(CCTextInputNode* input);

	void updateSearchLabel(const char* text);
	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onBack(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onSearch(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onMostRecent(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onTrending(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onMostLikes(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onMostDownloaded(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void toggleStar(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void toggleDifficulty(cocos2d::CCNode* sender);
	void toggleDifficultyNum(int diff, bool on);
	void toggleTime(cocos2d::CCNode* sender);
	void toggleTimeNum(int time, bool on);
	const char* getDiffKey(int diff);
	const char* getTimeKey(int time);
	bool checkDiff(int diff);
	bool checkTime(int time);
	std::string getSearchDiffKey();
	std::string getLevelLenKey();

	CCTextInputNode* m_searchInput; // 0x114
	cocos2d::CCSprite* m_starSprite; // 0x118
	cocos2d::CCArray* m_difficultySprites; // 0x11c
	cocos2d::CCArray* m_lengthLabels; // 0x120
	cocos2d::CCDictionary* m_filterDict; // 0x124
};

#endif
