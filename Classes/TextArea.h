#ifndef __GeometryDash__TextArea__
#define __GeometryDash__TextArea__

#include "cocos2d.h"
#include "MultilineBitmapFont.h"
#include <string>

// size 0x1f4
class TextArea : public cocos2d::CCSprite {
public:
	TextArea();

	// 1.93: the old 5-arg overload is gone; the 20.0f it forwarded is now a default argument.
	// `order` is ignored (1.93 forwards to the new create with scale 1.0).
	static TextArea* create(char const* text, float width, int order, cocos2d::CCPoint align, char const* fontFile, float lineSpace = 20.0f);
	static TextArea* create(char const* text, char const* fontFile, float scale, float width, cocos2d::CCPoint align, float lineSpace);

	bool init(char const* text, char const* fontFile, float scale, float width, cocos2d::CCPoint align, float lineSpace);

	virtual void draw();
	virtual void setOpacity(GLubyte opacity);

	void setString(char const* text);
	void hideAll();
	void showAll();
	void stopAllCharacterActions();
	void colorAllCharactersTo(cocos2d::ccColor3B color);
	float fadeIn(float duration, bool unused);
	void fadeOut(float duration);
	void fadeOutAndRemove();
	void finishFade();

	MultilineBitmapFont* m_label; // 0x1b8
	float m_width; // 0x1bc
	int m_unk1c0; // 0x1c0, only zeroed in ctor
	std::string m_fontFile; // 0x1c4
	// accessors declared in vtable order (1.93: m_order and get/setOrder removed, FontScale added)
	CC_SYNTHESIZE(float, m_lineSpace, LineSpace); // 0x1c8
	CC_SYNTHESIZE(bool, m_onTimer, OnTimer); // 0x1cc
	CC_SYNTHESIZE(cocos2d::CCPoint, m_align, Align); // 0x1d0
	CC_SYNTHESIZE(bool, m_fadeInFinished, FadeInFinished); // 0x1d8
	CC_SYNTHESIZE(float, m_fontScale, FontScale); // 0x1dc
	CC_SYNTHESIZE_READONLY(int, m_textHeight, TextHeight); // 0x1e0
	CC_SYNTHESIZE_READONLY(int, m_textWidth, TextWidth); // 0x1e4
	CC_SYNTHESIZE_READONLY(float, m_sizeWidth, SizeWidth); // 0x1e8
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_textPosition, TextPosition); // 0x1ec
};

#endif /* defined(__GeometryDash__TextArea__) */
