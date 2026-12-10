#ifndef _LEADERBOARDS_LAYER_H
#define _LEADERBOARDS_LAYER_H

#include "cocos2d.h"
#include "LeaderboardManagerDelegate.h"

class GJListLayer;
class CCMenuItemToggler;
class CCMenuItemSpriteExtra;
class LoadingCircle;
class TextArea;

// values from the tabs / leaderboard keys in the binary; 0 is only used to force a reload
enum class LeaderboardState {
	Default = 0,
	Top = 1, // "leaderboard_top"
	Global = 2, // "leaderboard_global"
	Creator = 3, // "leaderboard_creator"
	Friends = 4 // "leaderboard_friends" (1.93: week)
};

// size 0x148 (2.011)
class LeaderboardsLayer : public cocos2d::CCLayer, public LeaderboardManagerDelegate {
public:
	LeaderboardsLayer();
	virtual ~LeaderboardsLayer();
	static LeaderboardsLayer* create(LeaderboardState state);
	static cocos2d::CCScene* scene(LeaderboardState state);
	bool init(LeaderboardState state);

	virtual void keyBackClicked();
	virtual void updateUserScoreFinished();
	virtual void updateUserScoreFailed();
	virtual void loadLeaderboardFinished(cocos2d::CCArray* scores, char const* key);
	virtual void loadLeaderboardFailed(char const* key);

	bool isCorrect(char const* key);
	void setupTabs();
	void setupLevelBrowser(cocos2d::CCArray* scores);
	void toggleTabButtons();
	void refreshTabs();
	void selectLeaderboard(LeaderboardState state);

	void onBack(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onTop(cocos2d::CCObject* sender);
	void onWeek(cocos2d::CCObject* sender);
	void onGlobal(cocos2d::CCObject* sender);
	void onCreators(cocos2d::CCObject* sender);

	GJListLayer* m_list; // 0x11c
	cocos2d::CCArray* m_scores; // 0x120
	LeaderboardState m_state; // 0x124
	CCMenuItemToggler* m_topTab; // 0x128
	CCMenuItemToggler* m_globalTab; // 0x12c
	CCMenuItemToggler* m_creatorsTab; // 0x130
	CCMenuItemToggler* m_friendsTab; // 0x134
	CCMenuItemSpriteExtra* m_infoButton; // 0x138
	LoadingCircle* m_loadingCircle; // 0x13c
	TextArea* m_noInternet; // 0x140
	cocos2d::CCArray* m_tabMenus; // 0x144, retained by setupTabs (never released)
};

#endif
