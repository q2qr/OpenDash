#ifndef _NUMBER_INPUT_LAYER_H_
#define _NUMBER_INPUT_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class NumberInputLayer;
class CCMenuItemSpriteExtra;

class NumberInputDelegate {
public:
	virtual void numberInputClosed(NumberInputLayer* layer) {}
};

// size 0x1bc
class NumberInputLayer : public FLAlertLayer {
public:
	NumberInputLayer();
	virtual ~NumberInputLayer();
	static NumberInputLayer* create();
	bool init();

	virtual void keyBackClicked();
	virtual void registerWithTouchDispatcher();

	void onClose(cocos2d::CCObject* sender);
	void onDone(cocos2d::CCObject* sender);
	void onNumber(cocos2d::CCObject* sender);
	void inputNumber(int number);
	void deleteLast();
	void updateNumberState();

	cocos2d::CCLabelBMFont* m_numberLabel; // 0x1a4
	CCMenuItemSpriteExtra* m_doneButton; // 0x1a8
	CC_SYNTHESIZE(int, m_minNumbers, MinNumbers); // 0x1ac
	CC_SYNTHESIZE(int, m_maxNumbers, MaxNumbers); // 0x1b0
	CC_SYNTHESIZE_READONLY(std::string, m_numberString, NumberString); // 0x1b4
	CC_SYNTHESIZE(NumberInputDelegate*, m_delegate, Delegate); // 0x1b8
};

#endif
