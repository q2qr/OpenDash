#ifndef _MENU_GAME_LAYER_H
#define _MENU_GAME_LAYER_H

#include "PlayerObject.h"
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
	void tryJump(float = 0.0f); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

protected:
	cocos2d::CCPoint m_backgroundPosition; // 0x10c
	PlayerObject* m_playerObject; // 0x114
    cocos2d::CCSprite* m_bgSprite; // 0x118
    cocos2d::CCSprite* m_groundSprite; // 0x11c
    cocos2d::CCLayer* m_groundLayer; // 0x120
	float m_groundSpeed; // 0x124
    float m_bgSpeed; // 0x128
};

#endif /* defined(_MENU_GAME_LAYER_H) */