#ifndef __GeometryDash__HardStreak__
#define __GeometryDash__HardStreak__

#include "cocos2d.h"

// new in 1.93: the wave (dart) trail. sizeof == 0x130 (operator new in HardStreak::create @0x2e8940)
class HardStreak : public cocos2d::CCDrawNode {
public:
	HardStreak();
	virtual ~HardStreak();
	static HardStreak* create();
	virtual bool init();

	void firstSetup();
	void addPoint(cocos2d::CCPoint point);
	void clearBehindXPos(float x);
	void reset();
	void stopStroke();
	void resumeStroke();
	void updateStroke(float dt);
	double normalizeAngle(double angle);
	cocos2d::CCPoint quadCornerOffset(cocos2d::CCPoint from, cocos2d::CCPoint to, float width);

	cocos2d::CCArray* m_pointArray; // 0x118 PointNodes
	CC_SYNTHESIZE(cocos2d::CCPoint, m_endPoint, EndPoint); // 0x11c the player's current position
	CC_SYNTHESIZE(float, m_strokeScale, StrokeScale); // 0x124
	CC_SYNTHESIZE(float, m_strokeScaleMod, StrokeScaleMod); // 0x128 pulses with the music (PlayerObject::update)
	CC_SYNTHESIZE(bool, m_disableDual, DisableDual); // 0x12c set when the player colour is 15; no second (inner) pass
};

#endif /* defined(__GeometryDash__HardStreak__) */
