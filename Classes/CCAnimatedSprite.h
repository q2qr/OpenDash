#ifndef __CCANIMATEDSPRITE_H__
#define __CCANIMATEDSPRITE_H__

#include "cocos2d.h"
#include "AnimatedSpriteDelegate.h"

class SpriteAnimationManager;
class CCPartAnimSprite;

// Values from the binary: SpriteAnimationManager::loadAnimations stores (usesParts ? 2 : 1),
// switchToMode(1) shows m_normalSprite and anything else m_animatedSprite, loadType leaves it at 0.
enum spriteMode {
	kSpriteModeNone = 0,
	kSpriteModeNormal = 1,
	kSpriteModeAnimated = 2
};

// size 0x1dc (operator new(0x1dc) in createWithType @0x1d6380)
class CCAnimatedSprite : public cocos2d::CCSprite {
public:
	CCAnimatedSprite();
	virtual ~CCAnimatedSprite();

	static CCAnimatedSprite* createWithType(char const* type);
	bool initWithType(char const* type);
	void loadType(char const* type);
	void cleanupSprite();
	void switchToMode(spriteMode mode);
	void runAnimation(std::string name);
	void runAnimationForced(std::string name);
	void willPlayAnimation();
	void tweenToAnimation(std::string name, float duration);
	void tweenToAnimationFinished();
	void setColor(cocos2d::ccColor3B color);

	virtual void setOpacity(GLubyte opacity);

	// vtable 0x260..0x298, in this order
	virtual void animationFinished(char const* animation);
	virtual void animationFinishedO(cocos2d::CCObject* animation);

protected:
	std::string m_type; // 0x1b8
	CC_SYNTHESIZE_READONLY(std::string, m_activeTween, ActiveTween); // 0x1bc
	CC_SYNTHESIZE_READONLY(SpriteAnimationManager*, m_animManager, AnimManager); // 0x1c0
	CC_SYNTHESIZE(cocos2d::CCSprite*, m_sprite, Sprite); // 0x1c4
	CC_SYNTHESIZE(cocos2d::CCSprite*, m_normalSprite, NormalSprite); // 0x1c8
	CC_SYNTHESIZE(CCPartAnimSprite*, m_animatedSprite, AnimatedSprite); // 0x1cc
	CC_SYNTHESIZE_READONLY(spriteMode, m_activeSpriteMode, ActiveSpriteMode); // 0x1d0
	CC_SYNTHESIZE(std::string, m_defaultAnimation, DefaultAnimation); // 0x1d4
	CC_SYNTHESIZE(AnimatedSpriteDelegate*, m_delegate, Delegate); // 0x1d8
};

#endif // __CCANIMATEDSPRITE_H__
