#ifndef _LEVEL_SEARCH_LAYER_H_
#define _LEVEL_SEARCH_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"
#include "GJSearchObject.h"
#include "RT_COCOS/CCTextInputNode.h"

class LevelSearchLayer : public cocos2d::CCLayer, public TextInputDelegate, public FLAlertLayerProtocol {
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
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked);

	void updateSearchLabel(const char* text);
	void onClose(cocos2d::CCObject* sender);
	void onBack(cocos2d::CCObject* sender);
	void onSearch(cocos2d::CCObject* sender);
	void onSearchUser(cocos2d::CCObject* sender);
	void onLatestStars(cocos2d::CCObject* sender);
	void onFollowed(cocos2d::CCObject* sender);
	void onFriends(cocos2d::CCObject* sender);
	void onMoreOptions(cocos2d::CCObject* sender);
	void onStarAward(cocos2d::CCObject* sender);
	void onMostRecent(cocos2d::CCObject* sender);
	void onMagic(cocos2d::CCObject* sender);
	void onTrending(cocos2d::CCObject* sender);
	void onMostLikes(cocos2d::CCObject* sender);
	void onMostDownloaded(cocos2d::CCObject* sender);
	void confirmClearFilters(cocos2d::CCObject* sender);
	void clearFilters();
	void toggleStar(cocos2d::CCObject* sender);
	void toggleDifficulty(cocos2d::CCObject* sender);
	void toggleDifficultyNum(int diff, bool on);
	void toggleTime(cocos2d::CCObject* sender);
	void toggleTimeNum(int time, bool on);
	const char* getDiffKey(int diff);
	const char* getTimeKey(int time);
	bool checkDiff(int diff);
	bool checkTime(int time);
	std::string getSearchDiffKey();
	std::string getLevelLenKey();
	GJSearchObject* getSearchObject(SearchType type, std::string string);

	CCTextInputNode* m_searchInput; // 0x120
	cocos2d::CCSprite* m_starSprite; // 0x124
	cocos2d::CCArray* m_difficultySprites; // 0x128
	cocos2d::CCArray* m_lengthLabels; // 0x12c
	cocos2d::CCDictionary* m_filterDict; // 0x130
};

#endif
