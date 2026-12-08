#ifndef __GeometryDash__DrawGridLayer__
#define __GeometryDash__DrawGridLayer__

#include "cocos2d.h"
#include "GameObject.h"

class LevelEditorLayer;

// 1.93: size 0x16c (operator new in DrawGridLayer::create @0x229050)
class DrawGridLayer : public cocos2d::CCLayer {
public:
	DrawGridLayer();
	virtual ~DrawGridLayer();
	static DrawGridLayer* create(cocos2d::CCNode* gameLayer, LevelEditorLayer* editorLayer);
	bool init(cocos2d::CCNode* gameLayer, LevelEditorLayer* editorLayer);
	virtual void draw();
	virtual void update(float dt);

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
	float timeForXPos(float xPos);
	void addPlayerPoint(cocos2d::CCPoint point);
	void addPlayer2Point(cocos2d::CCPoint point, bool newSegment);
	void clearPlayerPoints();

protected:
	float m_lastMusicTime; // 0x118 (-1 while the music guide is off; not set by create)
	float m_playbackTime; // 0x11c (music playback time, advanced in update; not set by create)
	float m_playbackX; // 0x120 (x position of the music guide line)
	LevelEditorLayer* m_levelEditorLayer; // 0x124
	std::string m_guidelineString; // 0x128 (last string passed to loadTimeMarkers)
	cocos2d::CCNode* m_gameLayer; // 0x12c
	cocos2d::CCArray* m_timeMarkers; // 0x130 (CCString pairs: x position, marker value)
	cocos2d::CCArray* m_effectObjects; // 0x134
	cocos2d::CCArray* m_guideObjects; // 0x138
	cocos2d::CCArray* m_speedObjects; // 0x13c
	cocos2d::CCArray* m_playerPoints; // 0x140 (NodePoints of the playtest path of player 1)
	cocos2d::CCArray* m_player2Points; // 0x144 (CCArrays of NodePoints, one per path segment of player 2)
	double m_bpmSpacing; // 0x148 (x distance between BPM lines; 1.93: nothing sets it besides create)
	float m_guidelineSpacing; // 0x150 (x units per second at the level's start speed)
	float m_slowGuidelineSpacing; // 0x154
	float m_normalGuidelineSpacing; // 0x158
	float m_fastGuidelineSpacing; // 0x15c
	float m_fasterGuidelineSpacing; // 0x160

	// 1.93: m_bpmOffset (and loadBPM) removed
	CC_SYNTHESIZE_READONLY(bool, m_timeNeedsUpdate, TimeNeedsUpdate); // 0x164
	CC_SYNTHESIZE(float, m_activeGridNodeSize, ActiveGridNodeSize); // 0x168 (30 at create; EditorUI::updateGridNodeSize sets it)
};

#endif /* defined(__GeometryDash__DrawGridLayer__) */
