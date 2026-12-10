#ifndef __GeometryDash__AnimatedGameObject__
#define __GeometryDash__AnimatedGameObject__

#include "GameObject.h"
#include "AnimatedSpriteDelegate.h"

class CCAnimatedSprite;

// new in 2.0 (keys 918, 919, 1327, 1328); size 0x3b0, the AnimatedSpriteDelegate vptr is at 0x3a4
class AnimatedGameObject : public GameObject, public AnimatedSpriteDelegate {
public:
	AnimatedGameObject();
	virtual ~AnimatedGameObject();
	static AnimatedGameObject* create(int key);
	bool init(int key);

	virtual void setOpacity(GLubyte opacity);
	virtual void activateObject();
	virtual void deactivateObject(bool forceHide);
	virtual void setObjectColor(cocos2d::ccColor3B const& color);
	virtual void animationFinished(char const* animation);

	void setupAnimatedSize(int key);
	void setupChildSprites();
	void updateChildSpriteColor(cocos2d::ccColor3B color);

	CCAnimatedSprite* m_animatedSprite; // 0x3a8
	cocos2d::CCSprite* m_childSprite; // 0x3ac (setupChildSprites: an empty CCSprite added to m_animatedSprite at z -1)
};

#endif
