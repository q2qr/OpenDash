#ifndef __GeometryDash__DrawGridLayer__
#define __GeometryDash__DrawGridLayer__

#include "cocos2d.h"
#include "GameObject.h"

class LevelEditorLayer;
class EffectGameObject;

// 2.011: size 0x180 (operator new in DrawGridLayer::create @0x29f9f0; ctor inlined there)
class DrawGridLayer : public cocos2d::CCLayer {
public:
	DrawGridLayer();
	virtual ~DrawGridLayer();
	static DrawGridLayer* create(cocos2d::CCNode* gameLayer, LevelEditorLayer* editorLayer);
	bool init(cocos2d::CCNode* gameLayer, LevelEditorLayer* editorLayer);
	virtual void draw();
	virtual void update(float dt);

	void addToEffects(EffectGameObject* obj);
	void removeFromEffects(EffectGameObject* obj);
	void addToGuides(GameObject* obj);
	void removeFromGuides(GameObject* obj);
	void addToSpeedObjects(GameObject* obj);
	void removeFromSpeedObjects(GameObject* obj);
	void sortSpeedObjects();
	cocos2d::CCPoint getPortalMinMax(GameObject* obj);
	float xPosForTime(float time);
	void loadTimeMarkers(std::string str);
	void updateTimeMarkers();
	float timeForXPos(float xPos);
	void addPlayerPoint(cocos2d::CCPoint point);
	void addPlayer2Point(cocos2d::CCPoint point, bool newSegment);
	void clearPlayerPoints();

protected:
	cocos2d::CCPoint* m_gridLinePoints; // 0x118 (new[400], zeroed; draw batches grid, other song marker and effect lines here)
	cocos2d::CCPoint* m_markerPoints09; // 0x11c (new[100], zeroed; draw batches the 0.9 song marker lines here)
	cocos2d::CCPoint* m_markerPoints10; // 0x120 (new[100], zeroed; draw batches the 1.0 song marker lines here)
	float m_lastMusicTime; // 0x124 (-1 while the music guide is off; not set by create)
	float m_playbackTime; // 0x128 (music playback time, advanced in update; not set by create)
	CC_SYNTHESIZE_READONLY(float, m_playbackX, LastMusicX); // 0x12c (x position of the music guide line)
	CC_SYNTHESIZE(bool, m_effectSortDirty, EffectSortDirty); // 0x130 (LevelEditorLayer::objectMoved sets it)
	LevelEditorLayer* m_levelEditorLayer; // 0x134
	std::string m_guidelineString; // 0x138 (last string passed to loadTimeMarkers)
	cocos2d::CCNode* m_gameLayer; // 0x13c
	cocos2d::CCArray* m_timeMarkers; // 0x140 (CCString pairs: x position, marker value)
	cocos2d::CCArray* m_effectObjects; // 0x144
	cocos2d::CCArray* m_guideObjects; // 0x148
	cocos2d::CCArray* m_speedObjects; // 0x14c (the speed portal GameObjects)
	cocos2d::CCArray* m_speedObjectsData; // 0x150 (a SpeedObject per speed portal, for LevelTools::timeForXPos)
	cocos2d::CCArray* m_playerPoints; // 0x154 (NodePoints of the playtest path of player 1)
	cocos2d::CCArray* m_player2Points; // 0x158 (CCArrays of NodePoints, one per path segment of player 2)
	double m_bpmSpacing; // 0x15c (x distance between BPM lines; nothing sets it besides create)
	float m_guidelineSpacing; // 0x164 (x units per second at the level's start speed)
	float m_slowGuidelineSpacing; // 0x168
	float m_normalGuidelineSpacing; // 0x16c
	float m_fastGuidelineSpacing; // 0x170
	float m_fasterGuidelineSpacing; // 0x174
	CC_SYNTHESIZE_READONLY(bool, m_timeNeedsUpdate, TimeNeedsUpdate); // 0x178
	CC_SYNTHESIZE(float, m_activeGridNodeSize, ActiveGridNodeSize); // 0x17c (30 at create; EditorUI::updateGridNodeSize sets it)
};

#endif /* defined(__GeometryDash__DrawGridLayer__) */
