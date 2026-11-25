#ifndef __GeometryDash__CCCounterLabel__
#define __GeometryDash__CCCounterLabel__

#include "cocos2d.h"

// The 1.71 binary only distinguishes value 2 (updateString prints count / 100 as "%.2f");
// every other value prints "%i". No 1.71 code calls CCCounterLabel::create, so no other values are known.
// TODO: real enumerator names/values.
enum FormatterType {};

// size 0x154
class CCCounterLabel : public cocos2d::CCLabelBMFont {
public:
	CCCounterLabel();
	static CCCounterLabel* create(const char* str, const char* fntFile, int count, FormatterType formatType);
	bool init(const char* str, const char* fntFile, int count, FormatterType formatType);

	void setupFormatter(FormatterType formatType);
	void enableCounter();
	void disableCounter();
	void updateCounter(float dt); // 1.3: updateCounter(double); float here to match the SEL_SCHEDULE type it is scheduled through (Win32 port)
	void calculateStepSize();
	void updateString();
	void fastUpdateCounter();

	int getTargetCount();
	void setTargetCount(int count);

	int m_stepSize; // 0x13c
	bool m_counterEnabled; // 0x140
	FormatterType m_formatType; // 0x144
	bool m_unk148; // 0x148, zeroed in the ctor, otherwise unused in 1.71
	int m_targetCount; // 0x14c
	CC_SYNTHESIZE_READONLY(int, m_currentCount, CurrentCount); // 0x150
};

#endif
