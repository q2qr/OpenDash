// decompiled by ItzZyann

#ifndef __MULTILINEBITMAPFONT_H__
#define __MULTILINEBITMAPFONT_H__

#include "cocos2d.h"
#include "ColoredSection.h"
#include <string>

class FontObject : public cocos2d::CCObject {
public:
	virtual ~FontObject();

	static FontObject* createWithConfigFile(const char* fontFile, float scale);
	bool initWithConfigFile(const char* fontFile, float scale);
	void parseConfigFile(const char* fontFile, float scale);
	int getFontWidth(int charId);

	int m_fontWidths[300]; // 0x18
};

class BitmapFontCache : public cocos2d::CCObject {
public:
	// inlined into sharedFontCache
	BitmapFontCache() : m_fontObjects(NULL) {}
	virtual ~BitmapFontCache();

	static BitmapFontCache* sharedFontCache();
	static void purgeSharedFontCache();
	bool init();
	FontObject* fontWithConfigFile(const char* fontFile, float scale);

	cocos2d::CCDictionary* m_fontObjects; // 0x18
};

class MultilineBitmapFont : public cocos2d::CCSprite {
public:
	MultilineBitmapFont();
	virtual ~MultilineBitmapFont();

	static MultilineBitmapFont* createWithFont(const char* fontFile, std::string text, float scale, float width, cocos2d::CCPoint align, int lineSpace, bool ignoreColorCode);
	bool initWithFont(const char* fontFile, std::string text, float scale, float width, cocos2d::CCPoint align, int lineSpace, bool ignoreColorCode);

	std::string readColorInfo(std::string text);
	std::string stringWithMaxWidth(std::string text, float maxWidth, float scale);

	virtual void setOpacity(GLubyte opacity);

	unsigned int m_fontWidths[300];      // 0x1B8
	cocos2d::CCArray* m_colorSections;   // 0x668 ColoredSection objects from readColorInfo
	cocos2d::CCArray* m_characters;      // 0x66C created/released in initWithFont, otherwise unused
	cocos2d::CCArray* m_unkArray;        // 0x670 every letter sprite of every line
	int m_unk674;                        // 0x674 written by stringWithMaxWidth, never read elsewhere
	bool m_unk678;                       // 0x678 set by stringWithMaxWidth after the first line
	int m_unk67c;                        // 0x67C only zeroed in the ctor

	CC_SYNTHESIZE_READONLY(int, m_textHeight, TextHeight); // 0x680
	CC_SYNTHESIZE_READONLY(int, m_textWidth, TextWidth); // 0x684
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_textPos, TextPos); // 0x688
	CC_SYNTHESIZE_READONLY(float, m_sizeWidth, SizeWidth); // 0x690
	CC_SYNTHESIZE(bool, m_ignoreColorCode, IgnoreColorCode); // 0x694, 2.011: skips readColorInfo
	// size 0x698 (2.011 createWithFont)
};

#endif
