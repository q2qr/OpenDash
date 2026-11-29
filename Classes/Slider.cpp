#include "Slider.h"
USING_NS_CC;

// ---------------------------------------------------------------- SliderThumb

// @0x1804e0: releases nothing, only chains to the base destructors
SliderThumb::~SliderThumb()
{
}

SliderThumb* SliderThumb::create(CCNode* target, SEL_MenuHandler selector, const char* normal, const char* selected)
{
	SliderThumb* pRet = new SliderThumb;
	if (pRet->init(target, selector, normal, selected))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool SliderThumb::init(CCNode* target, SEL_MenuHandler selector, const char* normal, const char* selected)
{
	return initWithNormalImage(normal, selected, NULL, target, selector);
}

float SliderThumb::getValue()
{
	return (getPosition().x + 100.0f) / 200.0f;
}

void SliderThumb::setValue(float value)
{
	setPosition(CCPoint(value * 200.0f - 100.0f, getPosition().y));
}

// ---------------------------------------------------------------- SliderTouchLogic

// @0x180370: releases nothing (m_thumb is a child, not retained), only chains to the base destructors
SliderTouchLogic::~SliderTouchLogic()
{
}

SliderTouchLogic* SliderTouchLogic::create(CCNode* target, SEL_MenuHandler selector, const char* thumb, const char* thumbSelected)
{
	SliderTouchLogic* pRet = new SliderTouchLogic();
	if (pRet->init(target, selector, thumb, thumbSelected))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool SliderTouchLogic::init(CCNode* target, SEL_MenuHandler selector, const char* thumb, const char* thumbSelected)
{
	if (!CCMenu::init())
		return false;

	setPosition(CCPoint(0.0f, 0.0f));
	m_liveDragging = true;

	m_thumb = SliderThumb::create(target, selector, thumb, thumbSelected);
	addChild(m_thumb);

	return true;
}

bool SliderTouchLogic::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (!CCMenu::ccTouchBegan(touch, event))
		return false;
	m_touchOffset = convertTouchToNodeSpace(touch) - m_thumb->getPosition();
	return true;
}

void SliderTouchLogic::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	CCPoint pos = convertTouchToNodeSpace(touch);
	pos = pos - m_touchOffset;

	if (pos.x < -100.0f)
		m_thumb->setPosition(CCPoint(-100.0f, 0.0f));
	else if (pos.x > 100.0f)
		m_thumb->setPosition(CCPoint(100.0f, 0.0f));
	else
		m_thumb->setPosition(CCPoint(pos.x, 0.0f));

	if (m_liveDragging)
		m_thumb->activate();

	if (m_sliderDelegate)
		m_sliderDelegate->updateBar();
}

void SliderTouchLogic::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	CCMenu::ccTouchEnded(touch, event);
}

// ---------------------------------------------------------------- Slider

Slider::Slider()
{
	m_touchLogic = NULL;
	m_sliderBar = NULL;
	m_width = 0.0f;
	m_height = 0.0f;
}

Slider* Slider::create(CCNode* target, SEL_MenuHandler selector)
{
	return Slider::create(target, selector, "sliderBar.png", "slidergroove.png", "sliderthumb.png", "sliderthumbsel.png");
}

Slider* Slider::create(CCNode* target, SEL_MenuHandler selector, const char* bar, const char* groove, const char* thumb, const char* thumbSelected)
{
	Slider* pRet = new Slider();
	if (pRet->init(target, selector, bar, groove, thumb, thumbSelected))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool Slider::init(CCNode* target, SEL_MenuHandler selector, const char* bar, const char* groove, const char* thumb, const char* thumbSelected)
{
	if (!CCLayer::init())
		return false;

	m_touchLogic = SliderTouchLogic::create(target, selector, thumb, thumbSelected);

	CCSprite* grooveSprite = CCSprite::create(groove);
	addChild(grooveSprite);
	addChild(m_touchLogic);

	m_sliderBar = CCSprite::create(bar);
	m_width = grooveSprite->getTextureRect().size.width - 4.0f;
	m_height = 8.0f;

	ccTexParams texParams = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_sliderBar->getTexture()->setTexParameters(&texParams);

	grooveSprite->addChild(m_sliderBar, -1);
	m_sliderBar->setAnchorPoint(CCPoint(0.0f, 0.0f));
	m_sliderBar->setPosition(CCPoint(2.0f, 4.0f));
	m_sliderBar->setScaleY(1.0f);

	m_touchLogic->setSliderDelegate(this);

	return true;
}

bool Slider::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	return m_touchLogic->ccTouchBegan(touch, event);
}

void Slider::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	m_touchLogic->ccTouchMoved(touch, event);
}

void Slider::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	m_touchLogic->ccTouchEnded(touch, event);
}

SliderThumb* Slider::getThumb()
{
	return m_touchLogic->getThumb();
}

float Slider::getValue()
{
	return getThumb()->getValue();
}

void Slider::setValue(float value)
{
	getThumb()->setValue(value);
	updateBar();
}

void Slider::updateBar()
{
	float value = getThumb()->getValue();
	m_sliderBar->setTextureRect(CCRect(0.0f, 0.0f, MIN(value * m_width, m_width), m_height));
}

void Slider::setBarVisibility(bool visible)
{
	m_sliderBar->setVisible(visible);
}

bool Slider::getLiveDragging()
{
	return m_touchLogic->getLiveDragging();
}

void Slider::setLiveDragging(bool liveDragging)
{
	m_touchLogic->setLiveDragging(liveDragging);
}
