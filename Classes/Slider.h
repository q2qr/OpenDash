#ifndef __GeometryDash__Slider__
#define __GeometryDash__Slider__

#include "cocos2d.h"

class Slider;

// size 0x114, no members of its own
class SliderThumb : public cocos2d::CCMenuItemImage {
public:
	virtual ~SliderThumb();
	static SliderThumb* create(cocos2d::CCNode* target, cocos2d::SEL_MenuHandler selector, const char* normal, const char* selected);
	bool init(cocos2d::CCNode* target, cocos2d::SEL_MenuHandler selector, const char* normal, const char* selected);

	float getValue();
	void setValue(float value);
};

// size 0x14c (1.93)
class SliderTouchLogic : public cocos2d::CCMenu {
public:
	virtual ~SliderTouchLogic();
	static SliderTouchLogic* create(cocos2d::CCNode* target, cocos2d::SEL_MenuHandler selector, const char* thumb, const char* thumbSelected, float scale);
	bool init(cocos2d::CCNode* target, cocos2d::SEL_MenuHandler selector, const char* thumb, const char* thumbSelected, float scale);

	void registerWithTouchDispatcher();

	bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);

	float m_length; // 0x134: 200 * scale, the thumb's travel
	CC_SYNTHESIZE_READONLY(SliderThumb*, m_thumb, Thumb); // 0x138
	CC_SYNTHESIZE(Slider*, m_sliderDelegate, SliderDelegate); // 0x13c
	CC_SYNTHESIZE(bool, m_liveDragging, LiveDragging); // 0x140
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_touchOffset, TouchOffset); // 0x144
};

// size 0x128 (1.93)
class Slider : public cocos2d::CCLayer {
public:
	Slider();
	static Slider* create(cocos2d::CCNode* target, cocos2d::SEL_MenuHandler selector);
	static Slider* create(cocos2d::CCNode* target, cocos2d::SEL_MenuHandler selector, float scale);
	static Slider* create(cocos2d::CCNode* target, cocos2d::SEL_MenuHandler selector, const char* bar, const char* groove, const char* thumb, const char* thumbSelected, float scale);
	bool init(cocos2d::CCNode* target, cocos2d::SEL_MenuHandler selector, const char* bar, const char* groove, const char* thumb, const char* thumbSelected, float scale);

	bool ccTouchBegan(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void ccTouchMoved(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);
	void ccTouchEnded(cocos2d::CCTouch* touch, cocos2d::CCEvent* event);

	SliderThumb* getThumb();
	float getValue();
	void setValue(float value);
	void updateBar();
	void setBarVisibility(bool visible);
	bool getLiveDragging();
	void setLiveDragging(bool liveDragging);
	void disableTouch();


	SliderTouchLogic* m_touchLogic; // 0x118
	cocos2d::CCSprite* m_sliderBar; // 0x11c
	float m_width; // 0x120
	float m_height; // 0x124
};

#endif
