// decompiled by ItzZyann
#include "TextArea.h"
USING_NS_CC;

TextArea::TextArea()
	: m_label(NULL)
	, m_width(0.0f)
	, m_unk1c0(0)
	, m_order(0)
	, m_lineSpace(0.0f)
	, m_onTimer(false)
	, m_fadeInFinished(false)
	, m_textHeight(0)
	, m_textWidth(0)
	, m_sizeWidth(0.0f)
{
}

TextArea* TextArea::create(char const* text, float width, int order, CCPoint align, char const* fontFile, float lineSpace)
{
	TextArea* pRet = new TextArea();
	if (pRet->init(text, width, order, align, fontFile, lineSpace)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

TextArea* TextArea::create(char const* text, float width, int order, CCPoint align, char const* fontFile)
{
	return TextArea::create(text, width, order, align, fontFile, 20.0f);
}

bool TextArea::init(char const* text, float width, int order, CCPoint align, char const* fontFile, float lineSpace)
{
	// binary ignores the result of CCSprite::init
	CCSprite::init();
	m_order = order;
	m_width = width;
	m_align = align;
	m_fontFile = fontFile;
	m_lineSpace = lineSpace;
	this->setString(text);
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

	std::string from = "\\n"; // literal backslash-n (1.3 and 1.71 binaries)
	std::string to = "\n";
	std::string str = text;
	size_t pos = 0;
	while ((pos = str.find(from, pos)) != std::string::npos) {
		str.replace(pos, from.length(), to);
		pos += to.length();
	}

	m_label = MultilineBitmapFont::createWithFont(m_fontFile.c_str(), str, 1.0f, m_width, m_align, (int)m_lineSpace);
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
