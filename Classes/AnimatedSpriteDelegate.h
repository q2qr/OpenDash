#ifndef __ANIMATEDSPRITEDELEGATE_H__
#define __ANIMATEDSPRITEDELEGATE_H__

// 2.011: implemented by AnimatedGameObject (AnimatedSpriteDelegate::animationFinished(char const*) is exported, empty).
// Its only virtual is slot 0: CCAnimatedSprite::animationFinished calls m_delegate->[vtable+0x0](name).
class AnimatedSpriteDelegate {
public:
	virtual void animationFinished(char const* animation) {}
};

#endif // __ANIMATEDSPRITEDELEGATE_H__
