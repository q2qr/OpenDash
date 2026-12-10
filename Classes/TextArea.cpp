// decompiled by ItzZyann
#include "TextArea.h"
USING_NS_CC;

TextArea::TextArea()
	: m_label(NULL)
	, m_width(0.0f)
	, m_unk1c0(0)
	, m_lineSpace(0.0f)
	, m_onTimer(false)
	, m_fadeInFinished(false)
	, m_fontScale(0.0f)
	, m_textHeight(0)
	, m_textWidth(0)
	, m_sizeWidth(0.0f)
{
}

// 2.011 @0x1f6fc0
TextArea* TextArea::create(std::string text, char const* fontFile, float scale, float width, CCPoint align, float lineSpace, bool ignoreColorCode)
{
	TextArea* pRet = new TextArea();
	if (pRet->init(text, fontFile, scale, width, align, lineSpace, ignoreColorCode)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

// 2.011 @0x1f6e90
bool TextArea::init(std::string text, char const* fontFile, float scale, float width, CCPoint align, float lineSpace, bool ignoreColorCode)
{
	if (!CCSprite::init())
		return false;
	m_width = width;
	m_align = align;
	m_fontFile = fontFile;
	m_fontScale = scale;
	m_lineSpace = lineSpace;
	// TODO(TextArea layout): the binary stores ignoreColorCode at 0x1b8 (the member setIgnoreColorCode writes);
	// this header still has the 1.93 layout, so the flag is dropped here
	(void)ignoreColorCode;
	// TODO(TextArea::setString(std::string)): 2.011 calls the std::string overload here
	this->setString(text.c_str());
	return true;
}

void TextArea::draw()
{
}

void TextArea::setOpacity(GLubyte opacity)
{
	CCSprite::setOpacity(opacity);
	m_label->setOpacity(opacity);
}

void TextArea::setString(char const* text)
{
	if (std::string(text) == std::string("") || !text)
		text = " ";

	if (m_label) {
		this->hideAll();
		m_label->removeAllChildrenWithCleanup(true);
		m_label->removeFromParentAndCleanup(true);
		m_label = NULL;
	}

	std::string from = "\n";
	std::string to = "\n";
	std::string str = text;
	size_t pos = 0;
	while ((pos = str.find(from, pos)) != std::string::npos) {
		str.replace(pos, from.length(), to);
		pos += to.length();
	}

	m_label = MultilineBitmapFont::createWithFont(m_fontFile.c_str(), str, m_fontScale, m_width, m_align, (int)m_lineSpace);
	m_textWidth = m_label->getTextWidth();
	m_textHeight = m_label->getTextHeight();
	m_textPosition = m_label->getTextPos();
	m_sizeWidth = m_label->getSizeWidth();

	this->setTextureRect(CCRect(0.0f, 0.0f, (float)m_textWidth, (float)m_textHeight));
	this->addChild(m_label, 1);
	// @0x17ec51: the binary builds CCPoint(roundf(w*align.x), roundf(h)*align.y) but never uses it;
	// the label is placed at m_textPosition (MultilineBitmapFont::getTextPos = (x, textHeight)).
	m_label->setPosition(m_textPosition);
}

void TextArea::hideAll()
{
	this->stopAllCharacterActions();
	this->setOpacity(0);
}

void TextArea::showAll()
{
	this->stopAllCharacterActions();
	this->setOpacity(255);
	m_fadeInFinished = true;
}

void TextArea::stopAllCharacterActions()
{
	if (!m_label->getChildren()) return;

	CCArray* lines = m_label->getChildren();
	for (unsigned int i = 0; i < lines->count(); ++i) {
		CCArray* chars = static_cast<CCNode*>(lines->objectAtIndex(i))->getChildren();
		CCObject* obj;
		CCARRAY_FOREACH(chars, obj) {
			static_cast<CCNode*>(obj)->stopAllActions();
		}
	}
}

void TextArea::colorAllCharactersTo(ccColor3B color)
{
	CCArray* lines = m_label->getChildren();
	for (unsigned int i = 0; i < lines->count(); ++i) {
		CCArray* chars = static_cast<CCNode*>(lines->objectAtIndex(i))->getChildren();
		for (unsigned int j = 0; j < chars->count(); ++j) {
			static_cast<CCSprite*>(chars->objectAtIndex(j))->setColor(color);
		}
	}
}

float TextArea::fadeIn(float duration, bool unused)
{
	this->stopAllActions();
	this->stopAllCharacterActions();
	this->setOpacity(0);
	m_fadeInFinished = false;
	this->runAction(CCSequence::create(
		CCFadeIn::create(duration),
		CCDelayTime::create(duration),
		CCCallFunc::create(this, callfunc_selector(TextArea::finishFade)),
		NULL));
	return duration;
}

void TextArea::fadeOut(float duration)
{
	this->stopAllActions();
	this->stopAllCharacterActions();
	this->runAction(CCActionTween::create(duration, "opacity", (float)this->getOpacity(), 0.0f));
}

void TextArea::fadeOutAndRemove()
{
	this->fadeOut(0.3f);
	this->runAction(CCSequence::create(
		CCDelayTime::create(0.3f),
		CCCallFunc::create(this, callfunc_selector(CCNode::removeMeAndCleanup)),
		NULL));
}

void TextArea::finishFade()
{
	m_fadeInFinished = true;
}
