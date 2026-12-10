#include "GJScaleControl.h"
#include "GameObject.h"
#include "Slider.h"
USING_NS_CC;

// getDelegate/setDelegate (0x2b6320/0x2b6330): CC_SYNTHESIZE in the header

// inlined into create in the binary (0x2cf2c0); 0x128 is left to init
GJScaleControl::GJScaleControl()
{
	m_slider = NULL;
	m_touchID = -1;
	m_value = 0.0f;
	m_snapToOne = false;
	m_delegate = NULL;
}

// 0x2b64c0
GJScaleControl::~GJScaleControl()
{
}

// 0x2cf2c0
GJScaleControl* GJScaleControl::create()
{
	GJScaleControl* ret = new GJScaleControl();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x2b6ac0
bool GJScaleControl::init()
{
	if (!CCLayer::init())
		return false;

	setTouchEnabled(true);
	// the binary passes a zero CCPoint from .bss (GOT+0xc160, also used as EditorUI's default point)
	setAnchorPoint(CCPointZero);

	m_slider = Slider::create(this, menu_selector(GJScaleControl::sliderChanged), "sliderBar.png", "slidergroove_02.png", "GJ_moveBtn.png", "GJ_moveSBtn.png", 1.0f);
	m_slider->setBarVisibility(false);
	addChild(m_slider, 2);
	// TODO(Slider::disableTouch): needed here
	// m_slider->disableTouch();
	m_touchID = -1;

	m_scaleLabel = CCLabelBMFont::create("Scale:", "bigFont.fnt");
	addChild(m_scaleLabel);
	m_scaleLabel->setPosition(ccp(0.0f, 30.0f));
	return true;
}

// 0x2b6530
void GJScaleControl::sliderChanged(CCObject* sender)
{
	// TODO: 2.011 reads the thumb value and drops it
	((SliderThumb*)sender)->getValue();
}

// 0x2d4360
bool GJScaleControl::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (m_touchID != -1)
		return false;
	if (!m_slider->ccTouchBegan(touch, event))
		return false;
	m_touchID = touch->getID();
	m_value = scaleFromValue(m_slider->getValue());
	if (m_delegate)
		m_delegate->scaleChangeBegin();
	return true;
}

// 0x2d4500
void GJScaleControl::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	if (m_touchID != touch->getID())
		return;
	m_slider->ccTouchMoved(touch, event);
	float scale = scaleFromValue(m_slider->getValue());
	if (m_snapToOne && scale > 0.97f && scale < 1.03f) {
		scale = 1.0f;
		m_slider->setValue(valueFromScale(1.0f));
	}
	if (m_delegate)
		m_delegate->scaleChanged(scale);
	m_value = scale;
	updateLabel(scale);
}

// 0x2cf400
void GJScaleControl::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (m_touchID != touch->getID())
		return;
	m_slider->ccTouchEnded(touch, event);
	finishTouch();
}

// 0x2b6400
void GJScaleControl::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	ccTouchEnded(touch, event);
}

// 0x2cf3b0
void GJScaleControl::finishTouch()
{
	if (m_touchID == -1)
		return;
	m_touchID = -1;
	if (m_delegate)
		m_delegate->scaleChangeEnded();
}

// 0x2d4610
void GJScaleControl::loadValues(GameObject* object, CCArray* objects)
{
	float scale;
	if (objects && objects->count()) {
		float maxScale = -1.0f;
		float minScale = -1.0f; // TODO: 2.011 tracks the smallest scale too and never uses it
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			if (maxScale == -1.0f || maxScale <= obj->getCustomScale())
				maxScale = obj->getCustomScale();
			if (minScale == -1.0f || obj->getCustomScale() <= minScale)
				minScale = obj->getCustomScale();
			obj->setEditorCustomScale(obj->getCustomScale());
		}
		for (unsigned int i = 0; i < objects->count(); i++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(i);
			obj->setEditorCustomScale(obj->getEditorCustomScale() / maxScale);
		}
		m_slider->setValue(valueFromScale(maxScale));
		scale = maxScale;
		m_snapToOne = true;
	}
	else if (object) {
		scale = object->getCustomScale();
		m_slider->setValue(valueFromScale(scale));
		m_snapToOne = true;
	}
	else {
		scale = 1.0f;
	}
	updateLabel(scale);
}

// 0x2d4300
float GJScaleControl::scaleFromValue(float value)
{
	return CCString::createWithFormat("%.02f", value * 1.5f + 0.5f)->floatValue();
}

// 0x2d4420
float GJScaleControl::valueFromScale(float scale)
{
	return (scale - 0.5f) / 1.5f;
}

// 0x2d4460
void GJScaleControl::updateLabel(float scale)
{
	m_scaleLabel->setString(CCString::createWithFormat("Scale: %.02f", scale)->getCString());
	m_scaleLabel->limitLabelWidth(100.0f, 0.0f, 0.0f);
}
