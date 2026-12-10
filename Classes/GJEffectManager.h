#ifndef __GeometryDash__GJEffectManager__
#define __GeometryDash__GJEffectManager__

#include "cocos2d.h"
#include "PulseEffectAction.h"
#include <vector>

class ColorAction;
class ColorActionSprite;
class OpacityEffectAction;
class GroupCommandObject;
class InheritanceNode;

// 2.011: vtable has only spawnGroup (no virtual destructor). GJEffectManager::updateSpawnTriggers
// calls it for every spawn trigger whose delay ran out.
class SpawnTriggerDelegate {
public:
	virtual void spawnGroup(int groupID) {}
};

// 2.011: sizeof 0x9f8 (GJEffectManager::create @0x3e14a0). Runs the 2.0 triggers: color channels
// (ColorAction / ColorActionSprite, indices 0..1100), pulse, alpha (opacity), move (GroupCommandObject),
// toggle and spawn triggers on group IDs. GJBaseGameLayer owns one.
class GJEffectManager : public cocos2d::CCNode {
	friend class LevelEditorLayer; // resetUnusedColorChannels walks m_colorActions (0xec) directly
public:
	GJEffectManager();
	virtual ~GJEffectManager();
	static GJEffectManager* create();
	virtual bool init();

	// color channels
	cocos2d::CCArray* getAllColorActions();
	cocos2d::CCArray* getAllColorSprites();
	void updateColors(cocos2d::ccColor3B color1, cocos2d::ccColor3B color2);
	void calculateBaseActiveColors();
	void addAllInheritedColorActions(cocos2d::CCArray* actions);
	bool wouldCreateLoop(InheritanceNode* node, int index);
	ColorActionSprite* getColorSprite(int index);
	float activeOpacityForIndex(int index);
	cocos2d::ccColor3B activeColorForIndex(int index);
	void setColorAction(ColorAction* action, int index);
	ColorAction* getColorAction(int index);
	bool shouldBlend(int index);
	float opacityForIndex(int index);
	cocos2d::ccColor3B colorForIndex(int index);
	void removeColorAction(int index);
	bool colorExists(int index);
	cocos2d::ccColor3B colorForEffect(cocos2d::ccColor3B color, cocos2d::ccHSVValue hsv);
	void updateColorEffects(float dt);
	void calculateInheritedColor(int index);
	void traverseInheritanceChain(InheritanceNode* node);
	void processInheritedColors();
	void processColors();
	void resetColorCache();
	static cocos2d::ccColor3B getMixedColor(cocos2d::ccColor3B color1, cocos2d::ccColor3B color2, float ratio);
	void calculateLightBGColor(cocos2d::ccColor3B color);
	const char* keyForGroupIDColor(int groupID, const cocos2d::ccColor3B& color, bool blend);

	// move triggers
	void resetMoveActions();
	GroupCommandObject* createMoveCommand(cocos2d::CCPoint offset, int groupID, float duration, int easing, bool lockX, bool lockY);
	cocos2d::CCDictionary* getLoadedMoveOffset();
	void prepareMoveActions(float dt);

	// alpha triggers
	void updateOpacityEffects(float dt);
	void updateActiveOpacityEffects();
	float opacityModForGroup(int groupID);
	OpacityEffectAction* runOpacityActionOnGroup(int groupID, float duration, float opacity);

	// pulse triggers
	void addGroupPulseEffect(PulseEffectAction* action);
	PulseEffectAction* runPulseEffect(int targetID, bool group, float fadeIn, float hold, float fadeOut, PulseEffectType type, cocos2d::ccColor3B color, cocos2d::ccHSVValue hsv, int copyColorIdx, bool mainOnly, bool secondaryOnly);
	void updatePulseEffects(float dt);
	cocos2d::ccColor3B colorForPulseEffect(const cocos2d::ccColor3B& color, PulseEffectAction* action);
	void processCopyColorPulseActions();
	void processPulseActions();
	bool hasPulseEffectForGroupID(int groupID);
	cocos2d::ccColor3B colorForGroupID(int groupID, const cocos2d::ccColor3B& color, bool mainColor);
	void removeAllPulseActions();

	// spawn / toggle triggers
	void spawnGroup(int groupID, float delay);
	void updateSpawnTriggers(float dt);
	void storeTriggeredID(int id);
	bool hasBeenTriggered(int id);
	void resetTriggeredIDs();
	void toggleGroup(int groupID, bool enable);
	bool isGroupEnabled(int groupID);
	void resetToggledGroups();
	cocos2d::CCArray* getAllDisabledGroups();

	void updateEffects(float dt);
	void resetEffects();
	void reset();
	void setupFromString(std::string str);
	std::string getSaveString();
	void loadState(std::string str);
	std::string getCurrentStateString();

	// declaration order = vtable order (0x1b0..0x1d0)
	CC_SYNTHESIZE(SpawnTriggerDelegate*, m_spawnDelegate, SpawnDelegate); // 0xe8

protected:
	cocos2d::CCDictionary* m_colorActions; // 0xec (ColorAction by color index)
	cocos2d::CCDictionary* m_colorSprites; // 0xf0 (ColorActionSprite by color index)
	cocos2d::CCDictionary* m_pulseActionsForGroup; // 0xf4 (CCArray of PulseEffectAction by group ID)
	cocos2d::CCDictionary* m_colorCache; // 0xf8 (TODO: name/contents unknown; 2.011 only clears it)
	cocos2d::CCDictionary* m_opacityActionsForGroup; // 0xfc (OpacityEffectAction by group ID)
	cocos2d::CCDictionary* m_unkDict100; // 0x100 (TODO: unknown; 2.011 only creates and releases it)
	cocos2d::CCArray* m_pulseEffects; // 0x104 (PulseEffectAction on color channels)
	cocos2d::CCArray* m_inheritedColorActions; // 0x108 (processInheritedColors' work list)
	cocos2d::CCDictionary* m_inheritanceNodes; // 0x10c (InheritanceNode by color index)
	std::vector<ColorAction*> m_colorActionsForIndex; // 0x110 (1101 entries)
	std::vector<ColorActionSprite*> m_colorSpritesForIndex; // 0x11c (1101 entries)
	bool m_pulseExistsForGroup[1101]; // 0x128
	bool m_opacityExistsForGroup[1101]; // 0x575
	int m_unk9c4; // 0x9c4 (TODO: unknown; nothing in 2.011 touches it, kept for the layout)
	cocos2d::CCArray* m_finishedMoveCommands; // 0x9c8 (prepareMoveActions' list of commands in their last round)
	cocos2d::CCArray* m_tempArray; // 0x9cc (scratch list: inheritance chain / finished spawn triggers)
	cocos2d::CCDictionary* m_disabledGroups; // 0x9d0 (toggled-off group IDs)
	cocos2d::CCDictionary* m_triggeredIDs; // 0x9d4
	cocos2d::CCArray* m_spawnActions; // 0x9d8 (SpawnTriggerAction)
	cocos2d::CCArray* m_moveCommands; // 0x9dc (GroupCommandObject)
	cocos2d::CCArray* m_lastRoundMoveCommands; // 0x9e0 (GroupCommandObject moved out of 0x9dc)
	cocos2d::CCNode* m_dummyNode; // 0x9e4 (the value stored in 0x9d0 / 0x9d4)

	CC_SYNTHESIZE_READONLY(cocos2d::CCDictionary*, m_deltaMoveActionsDict, DeltaMoveActionsDict); // 0x9e8 (CCMoveCNode by group ID)
	CC_SYNTHESIZE(float, m_clkTimer, ClkTimer); // 0x9ec
	CC_SYNTHESIZE(float, m_playerXVelocity, PlayerXVelocity); // 0x9f0
	CC_SYNTHESIZE(float, m_playerYVelocity, PlayerYVelocity); // 0x9f4
};

#endif
