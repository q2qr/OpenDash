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
	Week = 4 // "leaderboard_week"
};

// size 0x138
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
	void selectLeaderboard(LeaderboardState state);

	void onBack(cocos2d::CCObject* sender);
	void onInfo(cocos2d::CCObject* sender);
	void onTop(cocos2d::CCObject* sender);
	void onWeek(cocos2d::CCObject* sender);
	void onGlobal(cocos2d::CCObject* sender);
	void onCreators(cocos2d::CCObject* sender);

	GJListLayer* m_list; // 0x110
	cocos2d::CCArray* m_scores; // 0x114
	LeaderboardState m_state; // 0x118
	CCMenuItemToggler* m_topTab; // 0x11c
	CCMenuItemToggler* m_globalTab; // 0x120
	CCMenuItemToggler* m_creatorsTab; // 0x124
	CCMenuItemToggler* m_weekTab; // 0x128
	CCMenuItemSpriteExtra* m_infoButton; // 0x12c
	LoadingCircle* m_loadingCircle; // 0x130
	TextArea* m_noInternet; // 0x134
};

#endif
