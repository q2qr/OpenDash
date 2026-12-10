#include "ConfigureHSVWidget.h"
#include "Slider.h"
#include "GameToolbox.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into ConfigureHSVWidget::create @0x3fb8c0
ConfigureHSVWidget::ConfigureHSVWidget()
{
	m_isMixed = false;
}

// 0x3fa680
ConfigureHSVWidget::~ConfigureHSVWidget()
{
}

// 0x3fb8c0
ConfigureHSVWidget* ConfigureHSVWidget::create(ccHSVValue hsv, bool hideBG)
{
	ConfigureHSVWidget* pRet = new ConfigureHSVWidget();
	if (pRet && pRet->init(hsv, hideBG))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3fae40
bool ConfigureHSVWidget::init(ccHSVValue hsv, bool hideBG)
{
	if (!CCNode::init())
		return false;

	m_hsvValue = hsv;

	if (!hideBG) {
		CCScale9Sprite* bg = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
		bg->setOpacity(75);
		bg->setContentSize(CCSize(270, 160));
		addChild(bg, -1);
	}

	m_hueLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	addChild(m_hueLabel);
	m_hueLabel->setScale(0.5f);
	m_hueLabel->setPosition(CCPoint(0, 66));

	m_hueSlider = Slider::create(this, menu_selector(ConfigureHSVWidget::sliderChanged));
	m_hueSlider->setBarVisibility(false);
	addChild(m_hueSlider);
	m_hueSlider->setPosition(m_hueLabel->getPosition() + CCPoint(0, -25));
	m_hueSlider->getThumb()->setTag(1);
	m_hueSlider->setValue((180.f + m_hsvValue.h) / 360.f);

	m_saturationLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	addChild(m_saturationLabel);
	m_saturationLabel->setScale(0.5f);
	m_saturationLabel->setPosition(CCPoint(0, m_hueLabel->getPosition().y - 50.f));

	m_saturationSlider = Slider::create(this, menu_selector(ConfigureHSVWidget::sliderChanged));
	m_saturationSlider->setBarVisibility(false);
	addChild(m_saturationSlider);
	m_saturationSlider->setPosition(m_saturationLabel->getPosition() + CCPoint(0, -25));
	m_saturationSlider->getThumb()->setTag(2);
	if (m_hsvValue.absoluteSaturation)
		m_saturationSlider->setValue((1.f + m_hsvValue.s) * 0.5f);
	else
		m_saturationSlider->setValue(m_hsvValue.s * 0.5f);

	m_brightnessLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	addChild(m_brightnessLabel);
	m_brightnessLabel->setScale(0.5f);
	m_brightnessLabel->setPosition(CCPoint(0, m_saturationLabel->getPosition().y - 50.f));

	m_brightnessSlider = Slider::create(this, menu_selector(ConfigureHSVWidget::sliderChanged));
	m_brightnessSlider->setBarVisibility(false);
	addChild(m_brightnessSlider);
	m_brightnessSlider->setPosition(m_brightnessLabel->getPosition() + CCPoint(0, -25));
	m_brightnessSlider->getThumb()->setTag(3);
	if (m_hsvValue.absoluteBrightness)
		m_brightnessSlider->setValue((1.f + m_hsvValue.v) * 0.5f);
	else
		m_brightnessSlider->setValue(m_hsvValue.v * 0.5f);

	CCMenu* menu = CCMenu::create();
	addChild(menu);
	if (CCDirector::sharedDirector()->getTouchDispatcher()->getForcePrio())
		menu->setTouchPriority(CCDirector::sharedDirector()->getTouchDispatcher()->getTargetPrio() - 1);

	CCPoint toggleOffset(-95, 0);
	GameToolbox::createToggleButton(" ", menu_selector(ConfigureHSVWidget::onToggleSConst), m_hsvValue.absoluteSaturation, menu,
		m_saturationLabel->getPosition() + toggleOffset, this, this, 0.6f, 0.4f, 150.f, CCPoint(0, 1), "bigFont.fnt", true, 0);
	GameToolbox::createToggleButton(" ", menu_selector(ConfigureHSVWidget::onToggleVConst), m_hsvValue.absoluteBrightness, menu,
		m_brightnessLabel->getPosition() + toggleOffset, this, this, 0.6f, 0.4f, 150.f, CCPoint(0, 1), "bigFont.fnt", true, 0);

	if (m_hsvValue.h == -0.001f) {
		onResetHSV(NULL);
		m_hueLabel->setString("Hue: Mixed");
		m_saturationLabel->setString("Saturation: Mixed");
		m_brightnessLabel->setString("Brightness: Mixed");
		m_isMixed = true;
	}
	else {
		updateLabels();
	}

	CCMenuItemSpriteExtra* resetBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_resetBtn_001.png"), NULL, this, menu_selector(ConfigureHSVWidget::onResetHSV));
	menu->addChild(resetBtn);
	resetBtn->setPosition(menu->convertToNodeSpace(CCPoint(119, 64)));

	return true;
}

// 0x3fa810
void ConfigureHSVWidget::updateLabels()
{
	std::string hue = "Hue: ";
	if (m_hsvValue.h > 0)
		hue.append("+", 1);
	const char* str = CCString::createWithFormat("%i", (int)m_hsvValue.h)->getCString();
	hue.append(str, strlen(str));
	m_hueLabel->setString(hue.c_str());

	std::string saturation = "Saturation: ";
	if (!m_hsvValue.absoluteSaturation)
		saturation.append("x", 1);
	else if (m_hsvValue.s > 0)
		saturation.append("+", 1);
	str = CCString::createWithFormat("%.02f", m_hsvValue.s)->getCString();
	saturation.append(str, strlen(str));
	m_saturationLabel->setString(saturation.c_str());

	std::string brightness = "Brightness: ";
	if (!m_hsvValue.absoluteBrightness)
		brightness.append("x", 1);
	else if (m_hsvValue.v > 0)
		brightness.append("+", 1);
	str = CCString::createWithFormat("%.02f", m_hsvValue.v)->getCString();
	brightness.append(str, strlen(str));
	m_brightnessLabel->setString(brightness.c_str());

	m_isMixed = false;
}

// 0x3fab80
void ConfigureHSVWidget::onResetHSV(CCObject* sender)
{
	m_hsvValue = ccHSVValueDefault;
	m_hueSlider->setValue(0.5f);
	m_saturationSlider->setValue(0.5f);
	m_brightnessSlider->setValue(0.5f);
	updateLabels();
}

// 0x3faca0
void ConfigureHSVWidget::onToggleSConst(CCObject* sender)
{
	m_hsvValue.absoluteSaturation ^= 1;
	m_saturationSlider->setValue(0.5f);
	m_hsvValue.s = m_hsvValue.absoluteSaturation ? 0.f : 1.f;
	updateLabels();
}

// 0x3fac30
void ConfigureHSVWidget::onToggleVConst(CCObject* sender)
{
	m_hsvValue.absoluteBrightness ^= 1;
	m_brightnessSlider->setValue(0.5f);
	m_hsvValue.v = m_hsvValue.absoluteBrightness ? 0.f : 1.f;
	updateLabels();
}

// 0x3fad10
void ConfigureHSVWidget::sliderChanged(CCObject* sender)
{
	float value = ((SliderThumb*)sender)->getValue();
	switch (((CCNode*)sender)->getTag()) {
	case 1:
		m_hsvValue.h = (int)(value * 360.f - 180.f);
		break;
	case 2:
		m_hsvValue.s = CCString::createWithFormat("%0.2f", value)->floatValue() * 2.f;
		if (m_hsvValue.absoluteSaturation)
			m_hsvValue.s -= 1.f;
		break;
	case 3:
		m_hsvValue.v = CCString::createWithFormat("%0.2f", value)->floatValue() * 2.f;
		if (m_hsvValue.absoluteBrightness)
			m_hsvValue.v -= 1.f;
		break;
	}
	updateLabels();
}
