#ifndef __SPRITEANIMATIONMANAGER_H__
#define __SPRITEANIMATIONMANAGER_H__

#include "cocos2d.h"
#include "CCAnimatedSprite.h"

// size 0x10c (operator new(0x10c) in createWithOwner @0x1f5210)
class SpriteAnimationManager : public cocos2d::CCNode {
public:
	SpriteAnimationManager();
	virtual ~SpriteAnimationManager();

	static SpriteAnimationManager* createWithOwner(CCAnimatedSprite* owner, std::string type);
	static void createAnimations(std::string type);

	bool initWithOwner(CCAnimatedSprite* owner, std::string type);
	void loadAnimations(std::string type);
	void storeAnimation(cocos2d::CCAnimate* animation, cocos2d::CCAnimate* action, std::string name, int prio, spriteMode mode, cocos2d::CCSpriteFrame* firstFrame);
	void storeSoundForAnimation(cocos2d::CCString* sound, std::string name, float delay);
	void playSound(std::string sound);
	void playSoundForAnimation(std::string name);
	void overridePrio();
	int getPrio(std::string name);
	int getAnimType(std::string name);
	void queueAnimation(std::string name);
	void executeAnimation(std::string name);
	void runQueuedAnimation();
	void finishAnimation(std::string name);
	void runAnimation(std::string name);
	void resetAnimState();
	void doCleanup();
	void animationFinished();
	void stopAnimations();
	void offsetCurrentAnimation(float offset);
	void updateAnimationSpeed(float speed);

	CCAnimatedSprite* m_owner; // 0xe8
	cocos2d::CCDictionary* m_priorities; // 0xec
	cocos2d::CCDictionary* m_animTypes; // 0xf0
	cocos2d::CCDictionary* m_sounds; // 0xf4
	std::string m_queuedAnimation; // 0xf8
	float m_speed; // 0xfc (updateAnimationSpeed)
	// the bare CCAnimate per animation (the frame itself for singleFrame animations)
	cocos2d::CCDictionary* m_animateContainer; // 0x100
	// the action that is run (CCAnimate, CCRepeatForever or CCSequence) plus the "<name>_first" frames
	CC_SYNTHESIZE(cocos2d::CCDictionary*, m_animationContainer, AnimationContainer); // 0x104
	CC_SYNTHESIZE(std::string, m_activeAnimation, ActiveAnimation); // 0x108
};

#endif // __SPRITEANIMATIONMANAGER_H__
