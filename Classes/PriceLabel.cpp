#include "PriceLabel.h"
USING_NS_CC;

// 0x17af00
PriceLabel::~PriceLabel()
{
}

// 0x17b250
PriceLabel* PriceLabel::create(int price)
{
	PriceLabel* ret = new PriceLabel();
	if (ret && ret->init(price)) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return NULL;
}

// 0x17b130
bool PriceLabel::init(int price)
{
	m_label = CCLabelBMFont::create(CCString::createWithFormat("%i", price)->getCString(), "goldFont.fnt");
	addChild(m_label);

	m_coinSprite = CCSprite::createWithSpriteFrameName("spinItem_coin01_001.png");
	addChild(m_coinSprite, 20);
	m_coinSprite->setScale(0.4f);

	setContentSize(CCSize(0, m_label->getContentSize().height));
	setPrice(price);
	return true;
}

// 0x17af80
void PriceLabel::setPrice(int price)
{
	m_label->setString(CCString::createWithFormat("%i", price)->getCString());

	float labelWidth = m_label->getContentSize().width;
	float coinWidth = m_coinSprite->getTextureRect().size.width * m_coinSprite->getScale();
	float totalWidth = labelWidth + coinWidth;

	m_label->setPosition(CCPoint(-(totalWidth * 0.5f - labelWidth * 0.5f), getContentSize().height * 0.5f));
	m_coinSprite->setPosition(CCPoint((totalWidth * 0.5f - coinWidth * 0.5f) + 1.0f, getContentSize().height * 0.5f + 5.0f));
}

// 0x17b2f0
void PriceLabel::setColor(ccColor3B color)
{
	m_label->setColor(color);
	m_coinSprite->setColor(color);
}

// 0x17b340
void PriceLabel::setOpacity(float opacity)
{
	m_label->setOpacity((GLubyte)opacity);
	m_coinSprite->setOpacity((GLubyte)opacity);
}
