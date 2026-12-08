#ifndef __GeometryDash__LevelPage__
#define __GeometryDash__LevelPage__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "GJGameLevel.h"

class GameObject;

// set by LevelPage::onPlay, cleared by LevelSelectLayer::init, blocks LevelSelectLayer::onPlay
extern bool s_didClick;

// size 0x168. 1.93: one page object is reused for several levels (BoomScrollLayer dynamic scrolling),
// init builds the widgets and updateDynamicPage fills them in for a level.
class LevelPage : public cocos2d::CCLayer {
public:
	LevelPage();
	virtual ~LevelPage();
	static LevelPage* create(GJGameLevel* level);
	bool init(GJGameLevel* level);
	void onInfo(cocos2d::CCObject* sender);
	void onPlay(cocos2d::CCObject* sender);
	void playStep2();
	void playStep3();
	void updateDynamicPage(GJGameLevel* level);
	void addSecretCoin();
	void playCoinEffect();

	virtual void registerWithTouchDispatcher();
	virtual bool ccTouchBegan(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);

	bool m_isBusy; // 0x118
	GJGameLevel* m_level; // 0x11c
	cocos2d::CCMenu* m_levelMenu; // 0x120
	cocos2d::extension::CCScale9Sprite* m_levelDisplay; // 0x124
	cocos2d::CCLabelBMFont* m_normalProgressLabel; // 0x128
	cocos2d::CCLabelBMFont* m_practiceProgressLabel; // 0x12c
	cocos2d::CCLabelBMFont* m_nameLabel; // 0x130
	cocos2d::CCLabelBMFont* m_starsLabel; // 0x134
	float m_progressWidth; // 0x138
	cocos2d::CCSprite* m_normalProgressBar; // 0x13c
	cocos2d::CCSprite* m_practiceProgressBar; // 0x140
	cocos2d::CCSprite* m_difficultySprite; // 0x144
	cocos2d::CCSprite* m_starsIcon; // 0x148
	cocos2d::CCSize m_displaySize; // 0x14c
	cocos2d::CCArray* m_coins; // 0x154
	cocos2d::CCArray* m_tempObjects; // 0x158 (per-level nodes, removed on every update)
	cocos2d::CCArray* m_levelObjects; // 0x15c (hidden while the level is locked)
	cocos2d::CCArray* m_dynamicObjects; // 0x160 (hidden for the "Coming Soon!" page)
	GameObject* m_secretCoin; // 0x164
};

#endif /* defined(__GeometryDash__LevelPage__) */
