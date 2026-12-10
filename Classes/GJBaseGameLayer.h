#ifndef _GJ_BASE_GAME_LAYER_H
#define _GJ_BASE_GAME_LAYER_H

#include "cocos2d.h"

class PlayerObject;
class GameObject;
class EffectGameObject;
class ColorActionSprite;
class GJEffectManager;
class LevelSettingsObject;

// common base of PlayLayer and LevelEditorLayer (new in 2.0)
// size 0x178: PlayLayer's first own member (the CCCircleWaveDelegate vptr) is at 0x178
class GJBaseGameLayer : public cocos2d::CCLayer {
public:
	// no symbol: inlined into PlayLayer::PlayLayer / LevelEditorLayer::create (0x22b0e0, 0x2b3d60)
	GJBaseGameLayer();
	virtual ~GJBaseGameLayer();

	virtual void flipGravity(PlayerObject* player, bool flip, bool instant);
	virtual float timeForXPos(float xPos);
	virtual void calculateColorValues(EffectGameObject* obj, EffectGameObject* next, int colorID, float time, ColorActionSprite* sprite, GJEffectManager* manager);

	void setupLayers();
	void createTextLayers();
	void updateLayerCapacity(std::string capacity);
	void updateLegacyLayerCapacity(int batchNode, int batchNodeAdd, int batchNodeBottom, int batchNodeAddBottom);
	std::string getCapacityString();
	cocos2d::CCNode* parentForZLayer(int zLayer, bool blending, int parentMode);

	void processColorObject(EffectGameObject* obj, int colorID, cocos2d::CCDictionary* dict, float time, GJEffectManager* manager);
	void calculateOpacityValues(EffectGameObject* obj, EffectGameObject* next, float time, GJEffectManager* manager);
	void processOpacityObject(EffectGameObject* obj, cocos2d::CCDictionary* dict, float time, GJEffectManager* manager);
	bool isGroupDisabledForObject(GameObject* obj);
	bool isGroupDisabledForObjectFull(GameObject* obj, cocos2d::CCArray* objects);
	void generateToggleData(cocos2d::CCArray* objects);

	CC_SYNTHESIZE_READONLY(cocos2d::CCLayer*, m_gameLayer, GameLayer); // 0x118
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNode, BatchNode); // 0x11c GJ_GameSheet, tag 1002
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeBottom, BatchNodeBottom); // 0x120 tag 1005
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeBottom2, BatchNodeBottom2); // 0x124 tag 1007
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAdd, BatchNodeAdd); // 0x128 tag 1004
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddBottom, BatchNodeAddBottom); // 0x12c tag 1006
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddBottom2, BatchNodeAddBottom2); // 0x130 tag 1009
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddTop, BatchNodeAddTop); // 0x134 tag 1001
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodePlayer, BatchNodePlayer); // 0x138 GJ_GameSheet02, tag 1003
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddPlayer, BatchNodeAddPlayer); // 0x13c GJ_GameSheet02, tag 1008
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddMid, BatchNodeAddMid); // 0x140 tag 1009
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeText, BatchNodeText); // 0x144 font texture (createTextLayers)
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddText, BatchNodeAddText); // 0x148
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_effectBatchNode, EffectBatchNode); // 0x14c FireSheet_01
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_effectBatchNodeAdd, EffectBatchNodeAdd); // 0x150 FireSheet_01
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddGlow, BatchNodeAddGlow); // 0x154 GJ_GameSheetGlow, tag 1010
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddBottomGlow, BatchNodeAddBottomGlow); // 0x158 tag 1012
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddBottom2Glow, BatchNodeAddBottom2Glow); // 0x15c tag 1013
	CC_SYNTHESIZE_READONLY(cocos2d::CCSpriteBatchNode*, m_batchNodeAddMidGlow, BatchNodeAddMidGlow); // 0x160 tag 1011
	CC_SYNTHESIZE_READONLY(PlayerObject*, m_player, Player); // 0x164
	CC_SYNTHESIZE_READONLY(PlayerObject*, m_player2, Player2); // 0x168
	CC_SYNTHESIZE_READONLY(LevelSettingsObject*, m_levelSettings, LevelSettings); // 0x16c
	cocos2d::CCDictionary* m_toggleGroups; // 0x170 group ID -> CCArray of toggle triggers (generateToggleData); retained
	CC_SYNTHESIZE(bool, m_toggleDataDirty, ToggleDataDirty); // 0x174
};

#endif
