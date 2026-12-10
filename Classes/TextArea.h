#ifndef __GeometryDash__TextArea__
#define __GeometryDash__TextArea__

#include "cocos2d.h"
#include "MultilineBitmapFont.h"
#include <string>

// size 0x1f8 (2.011 create)
class TextArea : public cocos2d::CCSprite {
public:
	TextArea();

	// 2.011: one create, text as std::string, plus the ignoreColorCode flag (both 1.93 overloads are gone)
	static TextArea* create(std::string text, char const* fontFile, float scale, float width, cocos2d::CCPoint align, float lineSpace, bool ignoreColorCode);

	bool init(std::string text, char const* fontFile, float scale, float width, cocos2d::CCPoint align, float lineSpace, bool ignoreColorCode);

	virtual void draw();
	virtual void setOpacity(GLubyte opacity);

	void setString(std::string text);
	void setIgnoreColorCode(bool ignore);
	void hideAll();
	void showAll();
	void stopAllCharacterActions();
	void colorAllCharactersTo(cocos2d::ccColor3B color);
	float fadeIn(float duration, bool unused);
	void fadeOut(float duration);
	void fadeOutAndRemove();
	void finishFade();

	bool m_ignoreColorCode; // 0x1b8, passed to MultilineBitmapFont::createWithFont
	MultilineBitmapFont* m_label; // 0x1bc
	// accessors declared in vtable order (2.011)
	CC_SYNTHESIZE(float, m_width, MaxWidth); // 0x1c0
	int m_unk1c4; // 0x1c4, only zeroed in ctor
	std::string m_fontFile; // 0x1c8
	CC_SYNTHESIZE(float, m_lineSpace, LineSpace); // 0x1cc
	CC_SYNTHESIZE(bool, m_onTimer, OnTimer); // 0x1d0
	CC_SYNTHESIZE(cocos2d::CCPoint, m_align, Align); // 0x1d4
	CC_SYNTHESIZE(bool, m_fadeInFinished, FadeInFinished); // 0x1dc
	CC_SYNTHESIZE(float, m_fontScale, FontScale); // 0x1e0
	CC_SYNTHESIZE_READONLY(int, m_textHeight, TextHeight); // 0x1e4
	CC_SYNTHESIZE_READONLY(int, m_textWidth, TextWidth); // 0x1e8
	CC_SYNTHESIZE_READONLY(float, m_sizeWidth, SizeWidth); // 0x1ec
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_textPosition, TextPosition); // 0x1f0
};

#endif /* defined(__GeometryDash__TextArea__) */
