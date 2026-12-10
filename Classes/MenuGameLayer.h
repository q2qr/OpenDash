#ifndef _MENU_GAME_LAYER_H
#define _MENU_GAME_LAYER_H

#include "PlayerObject.h"
#include "GJGroundLayer.h"
#include "cocos2d.h"
/**
@brief The background layer of the main menu with the scrolling BG/ground and the jumping icons
*/
class MenuGameLayer : public cocos2d::CCLayer {
public:
	MenuGameLayer();
	static MenuGameLayer* create();
    bool init();
    void update(float delta);
	void tryJump(float dt);

	// 1.8
	virtual bool ccTouchBegan(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchMoved(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchEnded(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void ccTouchCancelled(cocos2d::CCTouch* pTouch, cocos2d::CCEvent* pEvent);
	virtual void registerWithTouchDispatcher();
	void destroyPlayer();
	cocos2d::ccColor3B getBGColor(int idx);
	void resetPlayer();
	void updateColor(float dt);
	void updateColors();

protected:
	bool m_playerDestroyed; // 0x118 set by destroyPlayer, raises the jump chance
	int m_colorIdx; // 0x11c getBGColor index, advanced by updateColor
	cocos2d::CCPoint m_backgroundPosition; // 0x120
	PlayerObject* m_playerObject; // 0x128
	cocos2d::CCSprite* m_bgSprite; // 0x12c
	GJGroundLayer* m_groundLayer; // 0x130
	float m_bgSpeed; // 0x134
};

#endif /* defined(_MENU_GAME_LAYER_H) */