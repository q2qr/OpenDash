#ifndef __GeometryDash__DrawGridLayer__
#define __GeometryDash__DrawGridLayer__

#include "cocos2d.h"
#include "GameObject.h"

// 1.3: size 0x158 (operator new in DrawGridLayer::create @0x151164); offsets below are the 1.3 ones
class DrawGridLayer : public cocos2d::CCLayer {
public:
	DrawGridLayer();
	virtual ~DrawGridLayer();
	static DrawGridLayer* create(cocos2d::CCNode* gameLayer);
	bool init(cocos2d::CCNode* gameLayer);
	virtual void draw();

	void addToEffects(GameObject* obj);
	void removeFromEffects(GameObject* obj);
	void loadTimeMarkers(std::string str);
	void loadMarkers(std::string str);
	void loadBPM(float bpm);

protected:
	cocos2d::CCNode* m_gameLayer; // 0x13c
	cocos2d::CCArray* m_timeMarkers; // 0x140 (CCString pairs: x position, marker value)
	cocos2d::CCArray* m_effectObjects; // 0x144
	double m_bpmSpacing; // 0x148 (x distance between BPM lines, set by loadBPM)
	float m_guidelineSpacing; // 0x150 (x units per second; init sets 311.5801)
};

#endif /* defined(__GeometryDash__DrawGridLayer__) */
