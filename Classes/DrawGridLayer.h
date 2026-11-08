#ifndef __GeometryDash__DrawGridLayer__
#define __GeometryDash__DrawGridLayer__

#include "cocos2d.h"
#include "GameObject.h"

class LevelEditorLayer;

// size 0x14c (operator new in DrawGridLayer::create @0x1d0310)
class DrawGridLayer : public cocos2d::CCLayer {
public:
	DrawGridLayer();
	virtual ~DrawGridLayer();
	static DrawGridLayer* create(cocos2d::CCNode* gameLayer, LevelEditorLayer* editorLayer);
	bool init(cocos2d::CCNode* gameLayer, LevelEditorLayer* editorLayer);
	virtual void draw();

	void addToEffects(GameObject* obj);
	void removeFromEffects(GameObject* obj);
	void addToGuides(GameObject* obj);
	void removeFromGuides(GameObject* obj);
	void addToSpeedObjects(GameObject* obj);
	void removeFromSpeedObjects(GameObject* obj);
	void sortSpeedObjects();
	cocos2d::CCPoint getPortalMinMax(GameObject* obj);
	float xPosForTime(float time);
	void loadTimeMarkers(std::string str);
	void updateTimeMarkers();
	void loadBPM(float bpm);

protected:
	LevelEditorLayer* m_levelEditorLayer; // 0x10c
	std::string m_guidelineString; // 0x110 (last string passed to loadTimeMarkers)
	cocos2d::CCNode* m_gameLayer; // 0x114
	cocos2d::CCArray* m_timeMarkers; // 0x118 (CCString pairs: x position, marker value)
	cocos2d::CCArray* m_effectObjects; // 0x11c
	cocos2d::CCArray* m_guideObjects; // 0x120
	cocos2d::CCArray* m_speedObjects; // 0x124
	double m_bpmSpacing; // 0x128 (x distance between BPM lines, set by loadBPM)
	float m_guidelineSpacing; // 0x130 (x units per second at the level's start speed)
	float m_slowGuidelineSpacing; // 0x134
	float m_normalGuidelineSpacing; // 0x138
	float m_fastGuidelineSpacing; // 0x13c
	float m_fasterGuidelineSpacing; // 0x140

	CC_SYNTHESIZE(float, m_bpmOffset, BpmOffset); // 0x144
	CC_SYNTHESIZE(bool, m_blockTimeMarkers, BlockTimeMarkers); // 0x148
};

#endif /* defined(__GeometryDash__DrawGridLayer__) */
