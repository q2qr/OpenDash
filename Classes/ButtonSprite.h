// decompiled by ItzZyann
#ifndef __BUTTONSPRITE_H__
#define __BUTTONSPRITE_H__

#include "cocos2d.h"
#include "cocos-ext.h"

class ButtonSprite : public cocos2d::CCSprite {
public:
	ButtonSprite();

	static ButtonSprite* create(cocos2d::CCSprite* sprite, int width, int height, float scale, float customScale, bool absoluteWidth, const char* bgImage, bool useNormalSprite = false);
	static ButtonSprite* create(cocos2d::CCSprite* sprite, int width, int height, float scale, float customScale, bool absoluteWidth);
	static ButtonSprite* create(cocos2d::CCSprite* sprite);
	static ButtonSprite* create(const char* caption, int width, int height, float scale, bool absoluteWidth, const char* font, const char* bgImage, float absoluteHeight);
	static ButtonSprite* create(const char* caption, int width, int height, float scale, bool absoluteWidth, const char* font, const char* bgImage);
	static ButtonSprite* create(const char* caption, int width, int height, float scale, bool absoluteWidth);
	static ButtonSprite* create(const char* caption, float scale);
	static ButtonSprite* create(const char* caption);

	bool init(cocos2d::CCSprite* sprite, int width, int height, float scale, float customScale, bool absoluteWidth, const char* bgImage, bool useNormalSprite);
	bool init(const char* caption, int width, int height, float scale, bool absoluteWidth, const char* font, const char* bgImage, float absoluteHeight);

	void updateSpriteBGSize();
	void setString(const char* text);
	void updateBGImage(const char* bgImage);
	void setColor(cocos2d::ccColor3B color);
	// 2.011 virtual getters (vtable 0x260-0x26c)
	virtual cocos2d::CCLabelBMFont* getBtnLabel() const { return m_label; }
	virtual cocos2d::CCSprite* getBtnSprite() const;
	virtual cocos2d::CCSprite* getBGSprite() const { return m_bgSpriteNormal; }
	virtual cocos2d::extension::CCScale9Sprite* getBGImage() const { return m_bgSprite; }
	void updateSpriteOffset(cocos2d::CCPoint offset);

	int m_buttonType; // 0x1b8
	float m_width; // 0x1bc
	float m_height; // 0x1c0
	float m_customScale; // 0x1c4
	float m_absoluteHeight; // 0x1c8
	bool m_absoluteWidth; // 0x1cc
	cocos2d::CCLabelBMFont* m_label; // 0x1d0
	cocos2d::CCSprite* m_subSprite; // 0x1d4
	cocos2d::CCSprite* m_bgSpriteNormal; // 2.011 0x1d8 (getBGSprite): plain bg when created with useNormalSprite
	cocos2d::extension::CCScale9Sprite* m_bgSprite; // 0x1d8 (2.011 0x1dc, getBGImage)
	cocos2d::CCPoint m_textPositionOffset; // 0x1dc
	cocos2d::CCPoint m_spriteOffset; // 0x1e4 (1.8)
	std::string m_textStr; // 0x1ec
};

#endif