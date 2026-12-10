#ifndef __CCPARTANIMSPRITE_H__
#define __CCPARTANIMSPRITE_H__

#include "cocos2d.h"
#include "SpriteDescription.h"

// size 0x1d0 (operator new(0x1d0) in createWithAnimDesc)
class CCPartAnimSprite : public cocos2d::CCSprite {
public:
	CCPartAnimSprite();
	virtual ~CCPartAnimSprite();

	static CCPartAnimSprite* createWithAnimDesc(char const* file, cocos2d::CCTexture2D* texture);
	bool initWithAnimDesc(char const* file, cocos2d::CCTexture2D* texture);

	virtual void setScaleX(float scaleX);
	virtual void setScaleY(float scaleY);
	virtual void setScale(float scale);
	virtual void setBlendFunc(cocos2d::ccBlendFunc blendFunc);
	virtual void setDisplayFrame(cocos2d::CCSpriteFrame* frame);
	virtual bool isFrameDisplayed(cocos2d::CCSpriteFrame* frame);
	virtual cocos2d::CCSpriteFrame* displayFrame();
	virtual void setOpacity(GLubyte opacity);
	void tweenSpriteTo(frameValues values, float duration);
	void tweenToFrame(cocos2d::CCSpriteFrame* frame, float duration);
	// vtable 0x24c. The binary returns the array BY VALUE: it copies *m_spriteParts (CCArray copy ctor).
	virtual cocos2d::CCArray* getSpriteContainer() const;

	// non-virtual in the binary (by-value ccColor3B, not in the vtable)
	void setColor(cocos2d::ccColor3B color);
	void setFlipX(bool flipX);
	void setFlipY(bool flipY);

	cocos2d::CCSprite* getSpriteForKey(char const* key);
	void changeTextureOfID(char const* id, char const* frame);
	int countParts();
	void dirtify();
	void transformSprite(frameValues values);

	cocos2d::CCDictionary* m_spritePartIDs; // 0x1b8 customID -> CCSpritePart
	cocos2d::CCSpriteFrame* m_spriteFrame; // 0x1bc actually a CCString (frame name), see setDisplayFrame
	bool m_hasChanged; // 0x1c0
	cocos2d::CCSize unk_0x1c4; // 0x1c4 only constructed
	cocos2d::CCArray* m_spriteParts; // 0x1cc
};

#endif // __CCPARTANIMSPRITE_H__
