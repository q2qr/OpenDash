#include "SearchButton.h"
USING_NS_CC;

// inlined into create in the binary
SearchButton::SearchButton()
{
	m_label = nullptr;
	m_sprite = nullptr;
}

SearchButton* SearchButton::create(const char* bgFrame, const char* text, float scale, const char* iconFrame)
{
	SearchButton* pRet = new SearchButton();
	if (pRet && pRet->init(bgFrame, text, scale, iconFrame))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

bool SearchButton::init(const char* bgFrame, const char* text, float scale, const char* iconFrame)
{
	if (!initWithSpriteFrameName(bgFrame))
		return false;

	CCPoint offset = CCPoint(-1.0f, 1.0f);
	CCSize size = getContentSize();

	m_label = CCLabelBMFont::create(text, "bigFont.fnt");
	addChild(m_label, 1);
	m_label->setPosition(CCPoint(size.width * 0.5f + offset.x, size.height * 0.5f + offset.y));
	m_label->setScale(scale);

	if (iconFrame)
	{
		m_sprite = CCSprite::createWithSpriteFrameName(iconFrame);
		addChild(m_sprite, 1);
		m_sprite->setScale(1.1f);

		float iconWidth = m_sprite->getTextureRect().size.width * m_sprite->getScale() * 0.5f;
		float labelWidth = m_label->getContentSize().width * m_label->getScale() + 5.0f;
		float totalWidth = (iconWidth + labelWidth + 10.0f) * 0.5f;

		m_label->setPosition(CCPoint(size.width * 0.5f - totalWidth + labelWidth * 0.5f + offset.x, size.height * 0.5f + offset.y));
		m_sprite->setPosition(CCPoint(size.width * 0.5f + totalWidth - iconWidth, size.height * 0.5f));
	}

	return true;
}
