// decompiled by ItzZyann
#include "MultilineBitmapFont.h"
#include "ColoredSection.h"

USING_NS_CC;

MultilineBitmapFont::MultilineBitmapFont()
{
	m_colorSections = NULL;
	m_characters = NULL;
	m_unkArray = NULL;
	m_unk674 = 0;
	m_unk678 = false;
	m_unk67c = 0;
	m_textHeight = 0;
	m_textWidth = 0;
	m_sizeWidth = 0.0f;
}

MultilineBitmapFont::~MultilineBitmapFont()
{
	CC_SAFE_RELEASE(m_unkArray);
}

MultilineBitmapFont* MultilineBitmapFont::createWithFont(const char* fontFile, std::string text, float scale, float width, CCPoint align, int lineSpace)
{
	MultilineBitmapFont* pRet = new MultilineBitmapFont();
	if (pRet->initWithFont(fontFile, text, scale, width, align, lineSpace))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool MultilineBitmapFont::initWithFont(const char* fontFile, std::string text, float scale, float width, CCPoint align, int lineSpace)
{
	if (!init())
		return false;

	// TODO: 1.3 calls CCDirector::getContentScaleFactorHD() (RobTop's cocos2d-x 2.0.1: contentScaleFactor >= 1.5 ? 2 : 1),
	// which our 2.2.3 fork lacks; getContentScaleFactor() is used in its place
	float maxWidth = CCDirector::sharedDirector()->getContentScaleFactor() * width;

	m_colorSections = CCArray::create();
	m_colorSections->retain();
	m_characters = CCArray::create();
	m_characters->retain();
	m_unkArray = CCArray::create();
	m_unkArray->retain();

	FontObject* font = BitmapFontCache::sharedFontCache()->fontWithConfigFile(fontFile, scale);
	for (int i = 0; i < 300; i++)
	{
		// NOTE: the binary's getFontWidth returns an integer (eax), the repo stub returns float
		m_fontWidths[i] = font->getFontWidth(i);
	}

	text = readColorInfo(text);

	int posY = 0;
	int charIndex = 0;
	int lineCount = 0;

	while (text.length() != 0)
	{
		std::string line = stringWithMaxWidth(text, maxWidth, scale);

		CCLabelBMFont* label = CCLabelBMFont::create(line.c_str(), fontFile);
		label->setPosition(CCPoint(0, (float)posY));
		label->setScale(scale);

		m_sizeWidth = MAX(m_sizeWidth, label->getContentSize().width * label->getScale());

		label->setAnchorPoint(align);

		if (label->getAnchorPoint().x == 0.5f)
		{
			label->setAnchorPoint(CCPoint(0, label->getAnchorPoint().y));
			label->setPosition(CCPoint(roundf(label->getPosition().x - label->getContentSize().width * 0.5f), label->getPosition().y));
		}

		if (label->getAnchorPoint().y == 0.5f)
		{
			label->setAnchorPoint(CCPoint(label->getAnchorPoint().x, 0));
			label->setPosition(CCPoint(label->getPosition().x, roundf(label->getPosition().y - label->getContentSize().height * 0.5f)));
		}

		int lineLength = line.length();
		int lineEnd = charIndex + lineLength;

		while (m_colorSections->count() != 0)
		{
			ColoredSection* section = static_cast<ColoredSection*>(m_colorSections->objectAtIndex(0));

			if (section->getStartPos() < charIndex)
				break;
			if (section->getStartPos() > lineEnd)
				break;

			int startPos = section->getStartPos();
			int endPos = section->getEndPos();

			if (section->getEndPos() > lineEnd) {
				section->setStartPos(lineEnd + 1);
				endPos = lineEnd; // 1.3 binary clamps the end to this line
			}
			else
				m_colorSections->removeObjectAtIndex(0, true);

			int start = startPos - charIndex;
			int end = endPos - charIndex;
			if (start == 1)
				start = 0;

			for (int i = start; i <= end; i++)
			{
				CCSprite* letter = static_cast<CCSprite*>(label->getChildByTag(i));
				if (letter)
					letter->setColor(section->getCol());
			}
		}
		charIndex += lineLength;

		addChild(label);

		for (unsigned int i = 0; i < label->getChildrenCount(); i++)
		{
			m_unkArray->addObject(label->getChildren()->objectAtIndex(i));
		}

		text.erase(0, lineLength);
		lineCount++;
		posY -= lineSpace;
	}

	m_colorSections->release();
	m_characters->release();

	m_textHeight = (lineCount - 1) * lineSpace;
	// TODO: 1.3 binary computes (int)(maxWidth / getContentScaleFactor() + 0.0f); the +0.0f addend's origin is unclear
	m_textWidth = (int)(maxWidth / CCDirector::sharedDirector()->getContentScaleFactor() + 0.0f);

	float offsetX = 0;
	if (align.x != 0)
	{
		int w = m_textWidth;
		if (align.x != 1)
			w = w / 2;
		offsetX = -w;
	}
	m_textPos = CCPoint(-offsetX, (float)m_textHeight);

	return true;
}

std::string MultilineBitmapFont::readColorInfo(std::string text)
{
	while (true)
	{
		size_t startPos = text.find("<c");
		if (startPos == std::string::npos)
			return text;

		char colorChar = text.at(startPos + 2);
		text = text.replace(startPos, 4, "");

		size_t endPos = text.find("</c>");
		if (endPos == std::string::npos)
			CCLog("BAD!");
		text = text.replace(endPos, 4, "");

		ccColor3B col;
		if (colorChar == 'b')
			col = ccc3(74, 82, 225);
		else if (colorChar == 'g')
			col = ccc3(64, 227, 72);
		else if (colorChar == 'l')
			col = ccc3(96, 171, 239);
		else if (colorChar == 'y')
			col = ccc3(255, 255, 0);
		else if (colorChar == 'o')
			col = ccc3(255, 165, 75);
		else if (colorChar == 'r')
			col = ccc3(255, 90, 90);
		else
			col = ccc3(255, 0, 0);

		m_colorSections->addObject(ColoredSection::create(col, startPos, endPos - 1));
	}
}

std::string MultilineBitmapFont::stringWithMaxWidth(std::string text, float maxWidth, float scale)
{
	int length = text.length();
	std::string line = "";

	int i = 0;
	int width = 0;
	int lastSpaceWidth = 0;
	unsigned int spaceWidth = 0;

	while (i < length && width < maxWidth * 2)
	{
		std::string str = text;
		unsigned int charWidth = m_fontWidths[str.at(i)];
		std::string ch = str.substr(i, 1);

		if (ch == "\n")
		{
			line = line.append(" ");
			width += charWidth * scale;
			i = 1000;
			break;
		}

		// "\xE2\x80\x99" is U+2019 (right single quotation mark)
		if (ch != "\xE2\x80\x99" && ch.at(0) == ' ')
		{
			lastSpaceWidth = width;
			spaceWidth = m_fontWidths[str.at(i)] * scale;
		}

		line = line.append(ch.c_str());
		width += charWidth * scale;
		i++;
	}

	if (!m_unk678 && width < maxWidth * 2)
		m_unk674 = width / 2 - spaceWidth;
	m_unk678 = true;

	if (lastSpaceWidth / 2 > m_unk674)
		m_unk674 = lastSpaceWidth / 2;

	if (i < length)
	{
		int back = 0;
		int j = i;
		while (j > 0)
		{
			if (line.at(j - 1) == ' ')
				break;
			back++;
			j--;
			if (back > i)
				break;
		}

		if (i - back > 1)
			line = line.substr(0, line.length() - back);
	}

	return CCString::create(line)->getCString();
}

void MultilineBitmapFont::setOpacity(GLubyte opacity)
{
	for (unsigned int i = 0; i < m_unkArray->count(); i++)
	{
		static_cast<CCSprite*>(m_unkArray->objectAtIndex(i))->setOpacity(opacity);
	}
	CCSprite::setOpacity(opacity);
}

static BitmapFontCache* s_sharedFontCache = NULL;

BitmapFontCache::~BitmapFontCache()
{
	CC_SAFE_RELEASE(m_fontObjects);
}

BitmapFontCache* BitmapFontCache::sharedFontCache()
{
	if (!s_sharedFontCache)
	{
		s_sharedFontCache = new BitmapFontCache();
		s_sharedFontCache->init();
	}
	return s_sharedFontCache;
}

void BitmapFontCache::purgeSharedFontCache()
{
	CC_SAFE_RELEASE_NULL(s_sharedFontCache);
}

bool BitmapFontCache::init()
{
	m_fontObjects = CCDictionary::create();
	m_fontObjects->retain();
	return true;
}

FontObject* BitmapFontCache::fontWithConfigFile(const char* fontFile, float scale)
{
	const char* key = CCString::createWithFormat("%s%f", fontFile, scale)->getCString();

	if (m_fontObjects->objectForKey(key))
		return static_cast<FontObject*>(m_fontObjects->objectForKey(key));

	FontObject* font = FontObject::createWithConfigFile(fontFile, scale);
	m_fontObjects->setObject(font, key);
	return font;
}

FontObject::~FontObject()
{
}

FontObject* FontObject::createWithConfigFile(const char* fontFile, float scale)
{
	FontObject* pRet = new FontObject();
	if (pRet->initWithConfigFile(fontFile, scale))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool FontObject::initWithConfigFile(const char* fontFile, float scale)
{
	parseConfigFile(fontFile, scale);
	return true;
}

void FontObject::parseConfigFile(const char* fontFile, float scale)
{
	char* contents = const_cast<char*>(CCString::createWithContentsOfFile(fontFile)->getCString());
	CCArray* lines = CCArray::create();

	// the first token (the .fnt "info" line) is never added, as in the binary
	char* token = strtok(contents, "\n");
	while (token)
	{
		token = strtok(NULL, "\n");
		if (!token)
			break;
		lines->addObject(CCString::create(token));
	}

	for (unsigned int i = 0; i < lines->count(); i++)
	{
		CCString* lineStr = static_cast<CCString*>(lines->objectAtIndex(i));
		std::string charsTag = "chars";
		std::string charTag = "char";
		std::string line = lineStr->getCString();

		if (line.substr(0, charsTag.length()) != charsTag && line.substr(0, charTag.length()) == charTag)
		{
			// split on '=', first token ("char id") skipped:
			// [0] "<id> x", [3] "<width> height", [7] "<xadvance> page"
			CCArray* parts = CCArray::create();
			char* part = strtok(const_cast<char*>(lineStr->getCString()), "=");
			while (part)
			{
				part = strtok(NULL, "=");
				if (!part)
					break;
				parts->addObject(CCString::create(part));
			}

			std::string idStr = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			int id = atoi(idStr.substr(0, idStr.length() + 1 - idStr.find(" ")).c_str());
			if (id >= 300)
				id = 0;

			m_fontWidths[id] = static_cast<CCString*>(parts->objectAtIndex(3))->intValue()
				+ static_cast<CCString*>(parts->objectAtIndex(7))->intValue();
		}
	}

	// NOTE: the binary releases the autoreleased array here (over-release), kept as is
	lines->release();
}

int FontObject::getFontWidth(int charId)
{
	return m_fontWidths[charId];
}
