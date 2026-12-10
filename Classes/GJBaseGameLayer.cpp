#include "GJBaseGameLayer.h"
#include "GameManager.h"
#include "GameObject.h"
#include "EffectGameObject.h"
#include "GJEffectManager.h"
#include "OpacityEffectAction.h"
USING_NS_CC;

// inlined into PlayLayer::PlayLayer (0x22b0e0) and LevelEditorLayer::create (0x2b3d60);
// neither zeroes m_gameLayer (0x118) or m_batchNodeAddPlayer (0x13c)
GJBaseGameLayer::GJBaseGameLayer()
{
	m_batchNode = nullptr;
	m_batchNodeBottom = nullptr;
	m_batchNodeBottom2 = nullptr;
	m_batchNodeAdd = nullptr;
	m_batchNodeAddBottom = nullptr;
	m_batchNodeAddBottom2 = nullptr;
	m_batchNodeAddTop = nullptr;
	m_batchNodePlayer = nullptr;
	m_batchNodeAddMid = nullptr;
	m_batchNodeText = nullptr;
	m_batchNodeAddText = nullptr;
	m_effectBatchNode = nullptr;
	m_effectBatchNodeAdd = nullptr;
	m_batchNodeAddGlow = nullptr;
	m_batchNodeAddBottomGlow = nullptr;
	m_batchNodeAddBottom2Glow = nullptr;
	m_batchNodeAddMidGlow = nullptr;
	m_player = nullptr;
	m_player2 = nullptr;
	m_levelSettings = nullptr;
	m_toggleGroups = nullptr;
	m_toggleDataDirty = false;
}

// 0x3d6f70
GJBaseGameLayer::~GJBaseGameLayer()
{
	CC_SAFE_RELEASE(m_toggleGroups);
}

// 0x3d6f30
void GJBaseGameLayer::flipGravity(PlayerObject* player, bool flip, bool instant)
{
}

// 0x3d6f40
float GJBaseGameLayer::timeForXPos(float xPos)
{
	return 0;
}

// 0x3d6f50
void GJBaseGameLayer::calculateColorValues(EffectGameObject* obj, EffectGameObject* next, int colorID, float time, ColorActionSprite* sprite, GJEffectManager* manager)
{
}

// 0x3d7060
void GJBaseGameLayer::setupLayers()
{
	CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet.png", false);
	CCTexture2D* texture2 = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet02.png", false);
	CCTexture2D* glowTexture = CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheetGlow.png", false);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };

	m_gameLayer = CCLayer::create();
	addChild(m_gameLayer, 1);

	m_toggleGroups = CCDictionary::create();
	m_toggleGroups->retain();

	m_batchNodeAddTop = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_batchNodeAddTop->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddTop, 6);
	m_batchNodeAddTop->setTag(1001);

	m_batchNode = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_gameLayer->addChild(m_batchNode, 5);
	m_batchNode->setTag(1002);

	m_batchNodeAdd = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_batchNodeAdd->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAdd, 4);
	m_batchNodeAdd->setTag(1004);

	m_batchNodePlayer = CCSpriteBatchNode::createWithTexture(texture2, 29);
	m_gameLayer->addChild(m_batchNodePlayer, 3);
	m_batchNodePlayer->setTag(1003);

	m_batchNodeAddPlayer = CCSpriteBatchNode::createWithTexture(texture2, 29);
	m_batchNodeAddPlayer->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddPlayer, 2);
	m_batchNodeAddPlayer->setTag(1008);

	m_batchNodeAddMid = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_batchNodeAddMid->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddMid, 1);
	m_batchNodeAddMid->setTag(1009);

	m_batchNodeBottom = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_gameLayer->addChild(m_batchNodeBottom, -1);
	m_batchNodeBottom->setTag(1005);

	m_batchNodeAddBottom = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_batchNodeAddBottom->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddBottom, -2);
	m_batchNodeAddBottom->setTag(1006);

	m_effectBatchNode = CCSpriteBatchNode::createWithTexture(CCTextureCache::sharedTextureCache()->addImage("FireSheet_01.png", false), 29);
	m_gameLayer->addChild(m_effectBatchNode, -5);

	m_effectBatchNodeAdd = CCSpriteBatchNode::createWithTexture(CCTextureCache::sharedTextureCache()->addImage("FireSheet_01.png", false), 29);
	m_effectBatchNodeAdd->setBlendFunc(additive);
	m_gameLayer->addChild(m_effectBatchNodeAdd, -6);

	m_batchNodeBottom2 = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_gameLayer->addChild(m_batchNodeBottom2, -7);
	m_batchNodeBottom2->setTag(1007);

	m_batchNodeAddBottom2 = CCSpriteBatchNode::createWithTexture(texture, 29);
	m_batchNodeAddBottom2->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddBottom2, -8);
	m_batchNodeAddBottom2->setTag(1009);

	m_batchNodeAddGlow = CCSpriteBatchNode::createWithTexture(glowTexture, 29);
	m_batchNodeAddGlow->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddGlow, 4);
	m_batchNodeAddGlow->setTag(1010);

	m_batchNodeAddMidGlow = CCSpriteBatchNode::createWithTexture(glowTexture, 29);
	m_batchNodeAddMidGlow->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddMidGlow, 1);
	m_batchNodeAddMidGlow->setTag(1011);

	m_batchNodeAddBottomGlow = CCSpriteBatchNode::createWithTexture(glowTexture, 29);
	m_batchNodeAddBottomGlow->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddBottomGlow, -2);
	m_batchNodeAddBottomGlow->setTag(1012);

	m_batchNodeAddBottom2Glow = CCSpriteBatchNode::createWithTexture(glowTexture, 29);
	m_batchNodeAddBottom2Glow->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddBottom2Glow, -8);
	m_batchNodeAddBottom2Glow->setTag(1013);
}

// 0x3d7760
void GJBaseGameLayer::updateLegacyLayerCapacity(int batchNode, int batchNodeAdd, int batchNodeBottom, int batchNodeAddBottom)
{
	batchNode = MAX(batchNode, 100);
	batchNodeAdd = MAX(batchNodeAdd, 100);
	batchNodeBottom = MAX(batchNodeBottom, 100);
	batchNodeAddBottom = MAX(batchNodeAddBottom, 100);
	m_batchNode->increaseAtlasCapacity(batchNode);
	m_batchNodeAdd->increaseAtlasCapacity(batchNodeAdd);
	m_batchNodePlayer->increaseAtlasCapacity(50);
	m_batchNodeAddPlayer->increaseAtlasCapacity(50);
	m_batchNodeBottom->increaseAtlasCapacity(batchNodeBottom);
	m_batchNodeAddBottom->increaseAtlasCapacity(batchNodeAddBottom);
	m_batchNodeBottom2->increaseAtlasCapacity(batchNodeBottom);
	m_batchNodeAddBottom2->increaseAtlasCapacity(batchNodeAddBottom);
	m_batchNodeAddGlow->increaseAtlasCapacity(batchNodeAdd >> 1);
	m_batchNodeAddBottomGlow->increaseAtlasCapacity(batchNodeAddBottom >> 1);
	m_batchNodeAddBottom2Glow->increaseAtlasCapacity(batchNodeAddBottom >> 1);
}

// 0x3d78b0
void GJBaseGameLayer::updateLayerCapacity(std::string capacity)
{
	if (capacity.length() == 0)
		return;

	// inlined split on "_" (same loop as PlayLayer's splitToCCArray helper)
	std::string str = capacity;
	CCArray* values = CCArray::create();
	size_t start = 0;
	size_t end = str.find("_", 0);
	size_t len = str.length();
	while (true) {
		std::string token = str.substr(start, end - start);
		if (token.length() != 0 || start != len)
			values->addObject(CCString::create(std::string(token.c_str())));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find("_", start);
	}

	if (values->count() < 4)
		return;
	if (values->count() < 16) {
		if (values->count() < 4)
			return;
		updateLegacyLayerCapacity(values->stringAtIndex(0)->intValue(), values->stringAtIndex(1)->intValue(), values->stringAtIndex(2)->intValue(), values->stringAtIndex(3)->intValue());
		return;
	}
	m_batchNodeAddTop->increaseAtlasCapacity(values->stringAtIndex(0)->intValue());
	m_batchNode->increaseAtlasCapacity(values->stringAtIndex(1)->intValue());
	m_batchNodeAdd->increaseAtlasCapacity(values->stringAtIndex(2)->intValue());
	m_batchNodePlayer->increaseAtlasCapacity(values->stringAtIndex(3)->intValue());
	m_batchNodeAddPlayer->increaseAtlasCapacity(values->stringAtIndex(4)->intValue());
	m_batchNodeAddMid->increaseAtlasCapacity(values->stringAtIndex(5)->intValue());
	m_batchNodeBottom->increaseAtlasCapacity(values->stringAtIndex(6)->intValue());
	m_batchNodeAddBottom->increaseAtlasCapacity(values->stringAtIndex(7)->intValue());
	m_effectBatchNode->increaseAtlasCapacity(values->stringAtIndex(8)->intValue());
	m_effectBatchNodeAdd->increaseAtlasCapacity(values->stringAtIndex(9)->intValue());
	m_batchNodeBottom2->increaseAtlasCapacity(values->stringAtIndex(10)->intValue());
	m_batchNodeAddBottom2->increaseAtlasCapacity(values->stringAtIndex(11)->intValue());
	m_batchNodeAddGlow->increaseAtlasCapacity(values->stringAtIndex(12)->intValue());
	m_batchNodeAddMidGlow->increaseAtlasCapacity(values->stringAtIndex(13)->intValue());
	m_batchNodeAddBottomGlow->increaseAtlasCapacity(values->stringAtIndex(14)->intValue());
	m_batchNodeAddBottom2Glow->increaseAtlasCapacity(values->stringAtIndex(15)->intValue());
}

// 0x3d7ef0
void GJBaseGameLayer::createTextLayers()
{
	const char* fontTexture = GameManager::sharedState()->getFontTexture(GameManager::sharedState()->getLoadedFontIdx());

	m_batchNodeText = CCSpriteBatchNode::createWithTexture(CCTextureCache::sharedTextureCache()->addImage(fontTexture, false), 29);
	m_gameLayer->addChild(m_batchNodeText, -4);

	m_batchNodeAddText = CCSpriteBatchNode::createWithTexture(CCTextureCache::sharedTextureCache()->addImage(fontTexture, false), 29);
	ccBlendFunc additive = { GL_SRC_ALPHA, GL_ONE };
	m_batchNodeAddText->setBlendFunc(additive);
	m_gameLayer->addChild(m_batchNodeAddText, -3);
}

// 0x3d7ff0
// parentMode: 1 player layers, 2 text layers, 3 effect layers, 4 the game layer itself, 5 glow layers
CCNode* GJBaseGameLayer::parentForZLayer(int zLayer, bool blending, int parentMode)
{
	if (parentMode == 5) {
		if (zLayer <= 1)
			return m_batchNodeAddBottom2Glow;
		if (zLayer <= 3)
			return m_batchNodeAddBottomGlow;
		if (zLayer == 4)
			return m_batchNodeAddMidGlow;
		return m_batchNodeAddGlow;
	}
	if (blending) {
		if (parentMode == 2)
			return m_batchNodeAddText;
		if (parentMode == 3)
			return m_effectBatchNodeAdd;
		if (parentMode == 4)
			return m_gameLayer;
		if (parentMode == 1)
			return m_batchNodeAddPlayer;
		if (zLayer <= 1)
			return m_batchNodeAddBottom2;
		if (zLayer <= 3)
			return m_batchNodeAddBottom;
		if (zLayer == 4)
			return m_batchNodeAddMid;
		if (zLayer == 5)
			return m_batchNodeAdd;
		return m_batchNodeAddTop;
	}
	if (parentMode == 2)
		return m_batchNodeText;
	if (parentMode == 3)
		return m_effectBatchNode;
	if (parentMode == 4)
		return m_gameLayer;
	if (parentMode == 1)
		return m_batchNodePlayer;
	if (zLayer <= 1)
		return m_batchNodeBottom2;
	if (zLayer == 3)
		return m_batchNodeBottom;
	return m_batchNode;
}

// 0x3d81a0
void GJBaseGameLayer::processColorObject(EffectGameObject* obj, int colorID, CCDictionary* dict, float time, GJEffectManager* manager)
{
	EffectGameObject* prev = (EffectGameObject*)dict->objectForKey(colorID);
	if (prev)
		prev->setNextObject(obj);
	dict->setObject(obj, colorID);
}

// 0x3d8210
void GJBaseGameLayer::calculateOpacityValues(EffectGameObject* obj, EffectGameObject* next, float time, GJEffectManager* manager)
{
	float startTime = timeForXPos(obj->spawnXPosition());
	float duration = obj->getEffectDuration();
	if (next)
		time = MIN(timeForXPos(next->spawnXPosition()), time);
	float elapsed = MIN(time - startTime, duration);
	float opacity = obj->getTargetOpacity();
	float actionDuration = obj->getEffectDuration();
	OpacityEffectAction* action = manager->runOpacityActionOnGroup(obj->getTargetID(), actionDuration, opacity);
	action->step(elapsed);
}

// 0x3d8360
void GJBaseGameLayer::processOpacityObject(EffectGameObject* obj, CCDictionary* dict, float time, GJEffectManager* manager)
{
	EffectGameObject* prev = (EffectGameObject*)dict->objectForKey(obj->getTargetID());
	if (prev)
		calculateOpacityValues(prev, obj, time, manager);
	dict->setObject(obj, obj->getTargetID());
}

// 0x3d83f0
bool GJBaseGameLayer::isGroupDisabledForObject(GameObject* obj)
{
	if (obj->getGroupCount() <= 0)
		return false;
	float xPos = obj->spawnXPosition();
	for (int i = 0; i < obj->getGroupCount(); i++) {
		CCArray* toggles = (CCArray*)m_toggleGroups->objectForKey(obj->getGroupID(i));
		if (!toggles)
			continue;
		int count = toggles->count();
		if (count <= 0)
			continue;
		bool enabled = true;
		for (int j = 0; j < count; j++) {
			EffectGameObject* toggle = (EffectGameObject*)toggles->objectAtIndex(j);
			if (!(xPos >= toggle->spawnXPosition()))
				break;
			enabled = toggle->getEnableGroup();
		}
		if (!enabled)
			return true;
	}
	return false;
}

// 0x3d8510
bool GJBaseGameLayer::isGroupDisabledForObjectFull(GameObject* obj, CCArray* objects)
{
	if (!objects)
		return false;
	float xPos = obj->spawnXPosition();
	for (int i = 0; i < obj->getGroupCount(); i++) {
		int groupID = obj->getGroupID(i);
		int count = objects->count();
		if (count <= 0)
			continue;
		bool enabled = true;
		for (int j = 0; j < count; j++) {
			EffectGameObject* toggle = (EffectGameObject*)objects->objectAtIndex(j);
			bool triggered = toggle->getTouchTriggered() || toggle->getSpawnedByTrigger();
			if (xPos >= toggle->spawnXPosition() || triggered) {
				if (groupID != toggle->getTargetID())
					continue;
				if (triggered) {
					if (!toggle->hasBeenActivated())
						continue;
				}
				else if (isGroupDisabledForObjectFull(toggle, objects)) {
					continue;
				}
				enabled = toggle->getEnableGroup();
			}
			else if (toggle->spawnXPosition() - 30 > xPos) {
				break;
			}
		}
		if (!enabled)
			return true;
	}
	return false;
}

// 0x3d86d0
void GJBaseGameLayer::generateToggleData(CCArray* objects)
{
	if (m_toggleGroups) {
		CCDictElement* element;
		CCDICT_FOREACH(m_toggleGroups, element) {
			((CCArray*)element->getObject())->removeAllObjects();
		}
	}
	int count = objects->count();
	for (int i = 0; i < count; i++) {
		EffectGameObject* obj = (EffectGameObject*)objects->objectAtIndex(i);
		if (obj->getTouchTriggered() || obj->getSpawnedByTrigger()) {
			if (!obj->hasBeenActivated())
				continue;
		}
		else if (isGroupDisabledForObjectFull(obj, objects)) {
			continue;
		}
		int targetID = obj->getTargetID();
		CCArray* toggles = (CCArray*)m_toggleGroups->objectForKey(targetID);
		if (!toggles) {
			toggles = CCArray::create();
			m_toggleGroups->setObject(toggles, targetID);
		}
		if (toggles->count() == 0 || ((EffectGameObject*)toggles->lastObject())->getEnableGroup() != obj->getEnableGroup())
			toggles->addObject(obj);
	}
	m_toggleDataDirty = false;
}

// 0x3d8890
// 2.011 builds the string with fmt::MemoryWriter (int << "_" << int ...); the project has no fmt, same text
std::string GJBaseGameLayer::getCapacityString()
{
	CCSpriteBatchNode* nodes[] = {
		m_batchNodeAddTop, m_batchNode, m_batchNodeAdd, m_batchNodePlayer,
		m_batchNodeAddPlayer, m_batchNodeAddMid, m_batchNodeBottom, m_batchNodeAddBottom,
		m_effectBatchNode, m_effectBatchNodeAdd, m_batchNodeBottom2, m_batchNodeAddBottom2,
		m_batchNodeAddGlow, m_batchNodeAddMidGlow, m_batchNodeAddBottomGlow, m_batchNodeAddBottom2Glow,
	};
	std::string str;
	for (int i = 0; i < 16; i++) {
		if (i != 0)
			str += "_";
		str += CCString::createWithFormat("%i", MIN((int)nodes[i]->getAtlasCapacity(), 999))->getCString();
	}
	return str;
}
