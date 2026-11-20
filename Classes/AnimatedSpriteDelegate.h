#ifndef __ANIMATEDSPRITEDELEGATE_H__
#define __ANIMATEDSPRITEDELEGATE_H__

// No vtable/typeinfo for this class is exported in 1.71 (nothing implements it).
// Its only virtual is slot 0: CCAnimatedSprite::animationFinished calls m_delegate->[vtable+0x0](name).
class AnimatedSpriteDelegate {
public:
	virtual void animationFinished(char const* animation) {}
};

#endif // __ANIMATEDSPRITEDELEGATE_H__
