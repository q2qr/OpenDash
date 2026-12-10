#include "GJEffectManager.h"
#include "ColorAction.h"
#include "ColorActionSprite.h"
#include "OpacityEffectAction.h"
#include "SpawnTriggerAction.h"
#include "GroupCommandObject.h"
#include "CCMoveCNode.h"
#include "InheritanceNode.h"
#include "GameToolbox.h"
USING_NS_CC;

// inlined into GJEffectManager::create @0x3e14a0 (the dictionaries are created in init)
GJEffectManager::GJEffectManager()
{
	m_spawnDelegate = nullptr;
	m_tempArray = nullptr;
	m_clkTimer = 0.0f;
	m_playerXVelocity = 0.0f;
	m_playerYVelocity = 0.0f;
}

// 0x3dcd20
GJEffectManager::~GJEffectManager()
{
	CC_SAFE_RELEASE(m_colorActions);
	CC_SAFE_RELEASE(m_colorSprites);
	CC_SAFE_RELEASE(m_opacityActionsForGroup);
	CC_SAFE_RELEASE(m_pulseActionsForGroup);
	CC_SAFE_RELEASE(m_colorCache);
	CC_SAFE_RELEASE(m_unkDict100);
	CC_SAFE_RELEASE(m_pulseEffects);
	CC_SAFE_RELEASE(m_disabledGroups);
	CC_SAFE_RELEASE(m_moveCommands);
	CC_SAFE_RELEASE(m_lastRoundMoveCommands);
	CC_SAFE_RELEASE(m_deltaMoveActionsDict);
	CC_SAFE_RELEASE(m_finishedMoveCommands);
	CC_SAFE_RELEASE(m_tempArray);
	CC_SAFE_RELEASE(m_spawnActions);
	CC_SAFE_RELEASE(m_triggeredIDs);
	CC_SAFE_RELEASE(m_dummyNode);
	CC_SAFE_RELEASE(m_inheritedColorActions);
	CC_SAFE_RELEASE(m_inheritanceNodes);
}

// 0x3e14a0
GJEffectManager* GJEffectManager::create()
{
	GJEffectManager* pRet = new GJEffectManager();
	if (pRet && pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3e5d90
bool GJEffectManager::init()
{
	if (!CCNode::init())
		return false;
	m_colorActions = CCDictionary::create();
	m_colorActions->retain();
	m_colorSprites = CCDictionary::create();
	m_colorSprites->retain();
	m_opacityActionsForGroup = CCDictionary::create();
	m_opacityActionsForGroup->retain();
	m_pulseActionsForGroup = CCDictionary::create();
	m_pulseActionsForGroup->retain();
	m_colorCache = CCDictionary::create();
	m_colorCache->retain();
	m_unkDict100 = CCDictionary::create();
	m_unkDict100->retain();
	m_pulseEffects = CCArray::create();
	m_pulseEffects->retain();
	m_disabledGroups = CCDictionary::create();
	m_disabledGroups->retain();
	m_triggeredIDs = CCDictionary::create();
	m_triggeredIDs->retain();
	m_dummyNode = CCNode::create();
	m_dummyNode->retain();
	m_moveCommands = CCArray::create();
	m_moveCommands->retain();
	m_lastRoundMoveCommands = CCArray::create();
	m_lastRoundMoveCommands->retain();
	m_deltaMoveActionsDict = CCDictionary::create();
	m_deltaMoveActionsDict->retain();
	m_finishedMoveCommands = CCArray::create();
	m_finishedMoveCommands->retain();
	m_tempArray = CCArray::create();
	m_tempArray->retain();
	m_spawnActions = CCArray::create();
	m_spawnActions->retain();
	m_inheritedColorActions = CCArray::create();
	m_inheritedColorActions->retain();
	m_inheritanceNodes = CCDictionary::create();
	m_inheritanceNodes->retain();
	m_colorSpritesForIndex.resize(1101);
	m_colorActionsForIndex.resize(1101);
	for (int i = 0; i < 1101; i++) {
		m_colorSpritesForIndex[i] = nullptr;
		m_colorActionsForIndex[i] = nullptr;
		m_pulseExistsForGroup[i] = false;
		m_opacityExistsForGroup[i] = false;
	}
	return true;
}

// 0x3e1590
CCArray* GJEffectManager::getAllColorActions()
{
	CCArray* actions = CCArray::create();
	CCDictElement* element;
	CCDICT_FOREACH(m_colorActions, element) {
		actions->addObject(element->getObject());
	}
	return actions;
}

// 0x3e15f0
CCArray* GJEffectManager::getAllColorSprites()
{
	CCArray* sprites = CCArray::create();
	CCDictElement* element;
	CCDICT_FOREACH(m_colorSprites, element) {
		sprites->addObject(element->getObject());
	}
	return sprites;
}

// 0x3e1650
void GJEffectManager::updateColors(ccColor3B color1, ccColor3B color2)
{
	CCDictElement* element;
	CCDICT_FOREACH(m_colorActions, element) {
		ColorAction* action = (ColorAction*)element->getObject();
		action->updateCustomColor(color1, color2);
	}
}

// 0x3e16d0 (each sprite's active color starts as its plain color; copying channels add their HSV)
void GJEffectManager::calculateBaseActiveColors()
{
	CCDictElement* element;
	CCDICT_FOREACH(m_colorSprites, element) {
		ColorActionSprite* sprite = (ColorActionSprite*)element->getObject();
		ColorAction* action = m_colorActionsForIndex[sprite->getTag()];
		ccColor3B color = sprite->getColor();
		if (action && !action->getIgnore() && action->getInheritColorIndex() > 0 && !action->getIgnoreCopyColor())
			color = GameToolbox::transformColor(color, action->getHSVValue());
		sprite->setActiveColor(color);
	}
}

// 0x3e1830 (the array is taken by value: a NULL argument is created locally and lost)
void GJEffectManager::addAllInheritedColorActions(CCArray* actions)
{
	CCDictElement* element;
	CCDICT_FOREACH(m_colorActions, element) {
		ColorAction* action = (ColorAction*)element->getObject();
		if (action->getInheritColorIndex() > 0) {
			if (!actions)
				actions = CCArray::create();
			actions->addObject(action);
		}
	}
}

// 0x3e18c0
bool GJEffectManager::wouldCreateLoop(InheritanceNode* node, int index)
{
	while (node->getIndex() != index) {
		if (!node->getTarget())
			return false;
		if (node->getTarget()->getIndex() == index)
			return true;
		node = node->getTarget();
	}
	return true;
}

// 0x3e1930 (creates the channel's sprite on first use)
ColorActionSprite* GJEffectManager::getColorSprite(int index)
{
	ColorActionSprite* sprite = m_colorSpritesForIndex[index];
	if (!sprite) {
		sprite = ColorActionSprite::create();
		addChild(sprite);
		m_colorSpritesForIndex[index] = sprite;
		m_colorSprites->setObject(sprite, index);
		sprite->setTag(index);
	}
	return sprite;
}

// 0x3e19d0
float GJEffectManager::activeOpacityForIndex(int index)
{
	ColorActionSprite* sprite = getColorSprite(index);
	if (!sprite)
		return 1.0f;
	return sprite->getOpacity() / 255.0f;
}

// 0x3e1a30 (1010 is black, 1011 and 0 are white)
ccColor3B GJEffectManager::activeColorForIndex(int index)
{
	if (index == 1010)
		return ccc3(0, 0, 0);
	if (index == 1011 || index == 0)
		return ccc3(255, 255, 255);
	ColorActionSprite* sprite = getColorSprite(index);
	if (!sprite)
		return ccc3(255, 255, 255);
	return sprite->getActiveColor();
}

// 0x3e1ac0
void GJEffectManager::setColorAction(ColorAction* action, int index)
{
	action->setIndex(index);
	m_colorActions->setObject(action, index);
	m_colorActionsForIndex[index] = action;
}

// 0x3e1b30 (creates a default action on first use)
ColorAction* GJEffectManager::getColorAction(int index)
{
	ColorAction* action = (ColorAction*)m_colorActions->objectForKey(index);
	if (!action) {
		action = ColorAction::create();
		setColorAction(action, index);
	}
	return action;
}

// 0x3e1ba0
bool GJEffectManager::shouldBlend(int index)
{
	return getColorAction(index)->getBlend();
}

// 0x3e1be0
float GJEffectManager::opacityForIndex(int index)
{
	ColorAction* action = getColorAction(index);
	if (!action)
		return 1.0f;
	return action->m_fromOpacity;
}

// 0x3e1c20
ccColor3B GJEffectManager::colorForIndex(int index)
{
	ColorAction* action = getColorAction(index);
	if (!action)
		return ccc3(255, 255, 255);
	return action->m_fromColor;
}

// 0x3e1ca0
void GJEffectManager::removeColorAction(int index)
{
	m_colorActions->removeObjectForKey(index);
	m_colorActionsForIndex[index] = nullptr;
}

// 0x3e1d00
bool GJEffectManager::colorExists(int index)
{
	return m_colorActionsForIndex[index] != nullptr;
}

// 0x3e1d20
void GJEffectManager::resetMoveActions()
{
	m_moveCommands->removeAllObjects();
	m_lastRoundMoveCommands->removeAllObjects();
	m_deltaMoveActionsDict->removeAllObjects();
}

// 0x3e1d80
ccColor3B GJEffectManager::colorForEffect(ccColor3B color, ccHSVValue hsv)
{
	return GameToolbox::transformColor(color, hsv);
}

// 0x3e1de0
GroupCommandObject* GJEffectManager::createMoveCommand(CCPoint offset, int groupID, float duration, int easing, bool lockX, bool lockY)
{
	if (offset.x == CCPointZero.x && offset.y == CCPointZero.y && !lockX && !lockY)
		return NULL;
	if (groupID <= 0)
		return NULL;
	GroupCommandObject* command = GroupCommandObject::create();
	command->setTargetGroupID(groupID);
	command->runMoveCommand(offset, duration, easing, lockX, lockY);
	m_moveCommands->addObject(command);
	return command;
}

// 0x3e1f00 (sums the pending move of every command per group into a CCNode's position)
CCDictionary* GJEffectManager::getLoadedMoveOffset()
{
	CCDictionary* offsets = CCDictionary::create();
	for (int i = 0; i < 2; i++) {
		CCArray* commands = i == 0 ? m_moveCommands : m_lastRoundMoveCommands;
		for (unsigned int j = 0; j < commands->count(); j++) {
			GroupCommandObject* command = (GroupCommandObject*)commands->objectAtIndex(j);
			CCNode* node = (CCNode*)offsets->objectForKey(command->getTargetGroupID());
			if (!node) {
				node = CCNode::create();
				node->setTag(command->getTargetGroupID());
				offsets->setObject(node, command->getTargetGroupID());
			}
			CCPoint offset = command->getValue();
			if (command->getLockX())
				offset.x = command->getTotalValue().x;
			if (command->getLockY())
				offset.y = command->getTotalValue().y;
			node->setPosition(node->getPosition() + offset);
			command->resetDelta();
		}
	}
	return offsets;
}

// 0x3e20f0 (channels that copy another channel get their color in calculateInheritedColor)
void GJEffectManager::updateColorEffects(float dt)
{
	CCDictElement* element;
	CCDICT_FOREACH(m_colorActions, element) {
		ColorAction* action = (ColorAction*)element->getObject();
		action->step(dt);
		ColorActionSprite* sprite = getColorSprite(action->getIndex());
		if (action->getInheritColorIndex() == 0) {
			sprite->setColor(action->getCurrentColor());
			sprite->setOpacity((GLubyte)(action->getCurrentOpacity() * 255.0f));
		}
	}
}

// 0x3e2210 (finished fades back to full opacity are dropped)
void GJEffectManager::updateOpacityEffects(float dt)
{
	CCArray* keys = m_opacityActionsForGroup->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		int key = ((CCInteger*)keys->objectAtIndex(i))->getValue();
		OpacityEffectAction* action = (OpacityEffectAction*)m_opacityActionsForGroup->objectForKey(key);
		action->step(dt);
		if (action->m_finished && action->getOpacity() >= 1.0f) {
			m_opacityActionsForGroup->removeObjectForKey(key);
			m_opacityExistsForGroup[key] = false;
		}
		else {
			m_opacityExistsForGroup[key] = true;
		}
	}
}

// 0x3e2300 (updateOpacityEffects without stepping)
void GJEffectManager::updateActiveOpacityEffects()
{
	CCArray* keys = m_opacityActionsForGroup->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		int key = ((CCInteger*)keys->objectAtIndex(i))->getValue();
		OpacityEffectAction* action = (OpacityEffectAction*)m_opacityActionsForGroup->objectForKey(key);
		if (action->m_finished && action->getOpacity() >= 1.0f) {
			m_opacityActionsForGroup->removeObjectForKey(key);
			m_opacityExistsForGroup[key] = false;
		}
		else {
			m_opacityExistsForGroup[key] = true;
		}
	}
}

// 0x3e23d0
float GJEffectManager::opacityModForGroup(int groupID)
{
	if (m_opacityExistsForGroup[groupID]) {
		OpacityEffectAction* action = (OpacityEffectAction*)m_opacityActionsForGroup->objectForKey(groupID);
		if (action)
			return action->getOpacity();
	}
	return 1.0f;
}

// 0x3e2440 (fades from the group's current opacity)
OpacityEffectAction* GJEffectManager::runOpacityActionOnGroup(int groupID, float duration, float opacity)
{
	OpacityEffectAction* action = OpacityEffectAction::create(duration, opacityModForGroup(groupID), opacity, groupID);
	m_opacityActionsForGroup->setObject(action, groupID);
	return action;
}

// 0x3e24c0
void GJEffectManager::addGroupPulseEffect(PulseEffectAction* action)
{
	CCArray* actions = (CCArray*)m_pulseActionsForGroup->objectForKey(action->getTargetID());
	if (!actions) {
		actions = CCArray::create();
		m_pulseActionsForGroup->setObject(actions, action->getTargetID());
	}
	m_pulseExistsForGroup[action->getTargetID()] = true;
	actions->addObject(action);
}

// 0x3e2570
PulseEffectAction* GJEffectManager::runPulseEffect(int targetID, bool group, float fadeIn, float hold, float fadeOut, PulseEffectType type, ccColor3B color, ccHSVValue hsv, int copyColorIdx, bool mainOnly, bool secondaryOnly)
{
	PulseEffectAction* action = PulseEffectAction::create(fadeIn, hold, fadeOut, type, targetID, color, hsv, copyColorIdx, mainOnly, secondaryOnly);
	if (group)
		addGroupPulseEffect(action);
	else
		m_pulseEffects->addObject(action);
	return action;
}

// 0x3e2670
void GJEffectManager::updatePulseEffects(float dt)
{
	CCArray* finished = NULL;
	for (unsigned int i = 0; i < m_pulseEffects->count(); i++) {
		PulseEffectAction* action = (PulseEffectAction*)m_pulseEffects->objectAtIndex(i);
		action->step(dt);
		if (action->isFinished()) {
			if (!finished)
				finished = CCArray::create();
			finished->addObject(action);
		}
	}
	if (finished) {
		for (unsigned int i = 0; i < finished->count(); i++)
			m_pulseEffects->removeObject(finished->objectAtIndex(i), true);
	}

	CCArray* keys = m_pulseActionsForGroup->allKeys();
	for (unsigned int k = 0; k < keys->count(); k++) {
		int key = ((CCInteger*)keys->objectAtIndex(k))->getValue();
		CCArray* actions = (CCArray*)m_pulseActionsForGroup->objectForKey(key);
		CCArray* groupFinished = NULL;
		for (unsigned int i = 0; i < actions->count(); i++) {
			PulseEffectAction* action = (PulseEffectAction*)actions->objectAtIndex(i);
			action->step(dt);
			if (action->isFinished()) {
				if (!groupFinished)
					groupFinished = CCArray::create();
				groupFinished->addObject(action);
			}
		}
		if (groupFinished) {
			for (unsigned int i = 0; i < groupFinished->count(); i++)
				actions->removeObject(groupFinished->objectAtIndex(i), true);
		}
		m_pulseExistsForGroup[key] = actions->count() != 0;
	}
}

// 0x3e28b0 (type 1 pulses towards the HSV-shifted (copied) color, type 2 towards the target color)
ccColor3B GJEffectManager::colorForPulseEffect(const ccColor3B& color, PulseEffectAction* action)
{
	float value = action->getValue();
	ccColor3B target = color;
	int type = action->getType();
	if (type == 1) {
		ccColor3B base = color;
		if (action->getCopyColorIdx() != 0)
			base = activeColorForIndex(action->getCopyColorIdx());
		target = GameToolbox::transformColor(base, action->getHSVValue());
	}
	else if (type == 2) {
		target = action->getTargetColor();
	}
	if (value == 1.0f)
		return target;
	if (value > 0.0f)
		return GameToolbox::multipliedColorValue(color, target, value);
	return color;
}

// 0x3e2a80 (two passes so copies read the colors from before this frame's copy pulses)
void GJEffectManager::processCopyColorPulseActions()
{
	CCArray* sprites = NULL;
	for (unsigned int i = 0; i < m_pulseEffects->count(); i++) {
		PulseEffectAction* action = (PulseEffectAction*)m_pulseEffects->objectAtIndex(i);
		if (action->getCopyColorIdx() == 0)
			continue;
		ColorActionSprite* sprite = getColorSprite(action->getTargetID());
		sprite->setQueuedColorChange(colorForPulseEffect(activeColorForIndex(action->getTargetID()), action));
		if (!sprites)
			sprites = CCArray::create();
		sprites->addObject(sprite);
	}
	if (sprites) {
		for (unsigned int i = 0; i < sprites->count(); i++) {
			ColorActionSprite* sprite = (ColorActionSprite*)sprites->objectAtIndex(i);
			sprite->setActiveColor(sprite->getQueuedColorChange());
		}
	}
}

// 0x3e2c20
void GJEffectManager::processPulseActions()
{
	for (unsigned int i = 0; i < m_pulseEffects->count(); i++) {
		PulseEffectAction* action = (PulseEffectAction*)m_pulseEffects->objectAtIndex(i);
		ColorActionSprite* sprite = getColorSprite(action->getTargetID());
		ColorAction* colorAction = getColorAction(action->getTargetID());
		if (action->getCopyColorIdx() == 0 && (!colorAction || colorAction->getInheritColorIndex() == 0))
			sprite->setActiveColor(colorForPulseEffect(sprite->getActiveColor(), action));
	}
}

// 0x3e2d20 (a copying channel takes its parent's active color/opacity, blended from its own
// color while its duration runs, then its HSV and the channel pulses)
void GJEffectManager::calculateInheritedColor(int index)
{
	ColorAction* action = getColorAction(index);
	if (!action)
		return;
	if (!action->getDidProcess() && action->getInheritColorIndex() != 0) {
		ColorActionSprite* parent = getColorSprite(action->getInheritColorIndex());
		ColorActionSprite* sprite = getColorSprite(action->getIndex());
		ccColor3B color = parent->getActiveColor();
		float opacity = parent->getOpacity();
		if (action->getDuration() > 0.0f) {
			float deltaTime = action->getDeltaTime();
			if (action->getDuration() > deltaTime) {
				float t = deltaTime / action->getDuration();
				t = t < 1.0f ? (t > 0.0f ? t : 0.0f) : 1.0f;
				color = GameToolbox::multipliedColorValue(action->getFromColor(), color, t);
				opacity = 255.0f * ((opacity / 255.0f) * t + action->getFromOpacity() * (1.0f - t));
			}
		}
		color = GameToolbox::transformColor(color, action->getHSVValue());
		for (unsigned int i = 0; i < m_pulseEffects->count(); i++) {
			PulseEffectAction* pulse = (PulseEffectAction*)m_pulseEffects->objectAtIndex(i);
			if (pulse->getTargetID() == action->getIndex() && pulse->getCopyColorIdx() == 0)
				color = colorForPulseEffect(color, pulse);
		}
		sprite->setActiveColor(color);
		sprite->setColor(color);
		if (action->getCopyOpacity())
			sprite->setOpacity((GLubyte)(int)(action->getCurrentOpacity() * opacity));
		else
			sprite->setOpacity((GLubyte)(int)(action->getCurrentOpacity() * 255.0f));
	}
	action->setDidProcess(true);
}

// 0x3e3150 (walks to the chain's root, then resolves it from the root down)
void GJEffectManager::traverseInheritanceChain(InheritanceNode* node)
{
	while (node) {
		m_tempArray->addObject(node);
		node = node->getTarget();
	}
	for (int i = (int)m_tempArray->count() - 1; i != -1; i--) {
		InheritanceNode* chainNode = (InheritanceNode*)m_tempArray->objectAtIndex(i);
		calculateInheritedColor(chainNode->getIndex());
	}
	m_tempArray->removeAllObjects();
}

// 0x3e31f0 (builds the copy-color graph; a copy that would loop is flagged with IgnoreCopyColor)
void GJEffectManager::processInheritedColors()
{
	m_inheritedColorActions->removeAllObjects();
	addAllInheritedColorActions(m_inheritedColorActions);
	if (m_inheritedColorActions->count() == 0)
		return;
	m_inheritanceNodes->removeAllObjects();
	for (unsigned int i = 0; i < m_inheritedColorActions->count(); i++) {
		ColorAction* action = (ColorAction*)m_inheritedColorActions->objectAtIndex(i);
		if (action->getIgnore())
			continue;
		action->setDidProcess(false);
		action->setIgnoreCopyColor(false);
		int parentIndex = action->getInheritColorIndex();
		int index = action->getIndex();
		InheritanceNode* node = (InheritanceNode*)m_inheritanceNodes->objectForKey(index);
		if (!node) {
			node = InheritanceNode::create(index, NULL);
			m_inheritanceNodes->setObject(node, index);
		}
		InheritanceNode* parent = (InheritanceNode*)m_inheritanceNodes->objectForKey(parentIndex);
		if (!parent) {
			parent = InheritanceNode::create(parentIndex, NULL);
			m_inheritanceNodes->setObject(parent, parentIndex);
		}
		if (wouldCreateLoop(parent, index)) {
			action->setIgnoreCopyColor(true);
		}
		else if (!node->getTarget()) {
			node->setTarget(parent);
			parent->setIsStart(false);
		}
	}

	CCArray* starts = CCArray::create();
	CCArray* keys = m_inheritanceNodes->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		int key = ((CCInteger*)keys->objectAtIndex(i))->getValue();
		InheritanceNode* node = (InheritanceNode*)m_inheritanceNodes->objectForKey(key);
		if (node->getIsStart())
			starts->addObject(node);
	}
	for (unsigned int i = 0; i < starts->count(); i++)
		traverseInheritanceChain((InheritanceNode*)starts->objectAtIndex(i));
}

// 0x3e34e0
void GJEffectManager::processColors()
{
	calculateBaseActiveColors();
	processPulseActions();
	processInheritedColors();
	processCopyColorPulseActions();
}

// 0x3e3530
bool GJEffectManager::hasPulseEffectForGroupID(int groupID)
{
	CCArray* actions = (CCArray*)m_pulseActionsForGroup->objectForKey(groupID);
	return actions && actions->count() != 0;
}

// 0x3e3580 (pulses limited to main/secondary only apply to that color of the group's objects)
ccColor3B GJEffectManager::colorForGroupID(int groupID, const ccColor3B& color, bool mainColor)
{
	if (!m_pulseExistsForGroup[groupID])
		return color;
	ccColor3B result = color;
	CCArray* actions = (CCArray*)m_pulseActionsForGroup->objectForKey(groupID);
	CCObject* obj;
	CCARRAY_FOREACH(actions, obj) {
		PulseEffectAction* action = (PulseEffectAction*)obj;
		if ((!action->getGroupMainOnly() && !action->getGroupSecondaryOnly())
			|| (action->getGroupMainOnly() && mainColor)
			|| (action->getGroupSecondaryOnly() && !mainColor))
			result = colorForPulseEffect(result, action);
	}
	return result;
}

// 0x3e3760
void GJEffectManager::removeAllPulseActions()
{
	m_pulseEffects->removeAllObjects();
	m_pulseActionsForGroup->removeAllObjects();
	m_colorCache->removeAllObjects();
	for (int i = 0; i < 1101; i++)
		m_pulseExistsForGroup[i] = false;
	resetColorCache();
}

// 0x3e37d0
void GJEffectManager::resetColorCache()
{
	m_colorCache->removeAllObjects();
}

// 0x3e3800
void GJEffectManager::spawnGroup(int groupID, float delay)
{
	if (groupID > 0)
		m_spawnActions->addObject(SpawnTriggerAction::create(delay, groupID));
}

// 0x3e3850
void GJEffectManager::updateSpawnTriggers(float dt)
{
	CCObject* obj;
	CCARRAY_FOREACH(m_spawnActions, obj) {
		SpawnTriggerAction* action = (SpawnTriggerAction*)obj;
		action->step(dt);
		if (action->isFinished())
			m_tempArray->addObject(action);
	}
	CCARRAY_FOREACH(m_tempArray, obj) {
		SpawnTriggerAction* action = (SpawnTriggerAction*)obj;
		if (m_spawnDelegate)
			m_spawnDelegate->spawnGroup(action->getTargetID());
		m_spawnActions->removeObject(action, true);
	}
	m_tempArray->removeAllObjects();
}

// 0x3e3980
void GJEffectManager::updateEffects(float dt)
{
	updateColorEffects(dt);
	updatePulseEffects(dt);
	updateOpacityEffects(dt);
	updateSpawnTriggers(dt);
}

// 0x3e39f0
void GJEffectManager::storeTriggeredID(int id)
{
	m_triggeredIDs->setObject(m_dummyNode, id);
}

// 0x3e3a30
bool GJEffectManager::hasBeenTriggered(int id)
{
	return m_triggeredIDs->objectForKey(id) != NULL;
}

// 0x3e3a70
void GJEffectManager::resetTriggeredIDs()
{
	m_triggeredIDs->removeAllObjects();
}

// 0x3e3aa0
void GJEffectManager::toggleGroup(int groupID, bool enable)
{
	if (enable)
		m_disabledGroups->removeObjectForKey(groupID);
	else if (!m_disabledGroups->objectForKey(groupID))
		m_disabledGroups->setObject(m_dummyNode, groupID);
}

// 0x3e3b20
bool GJEffectManager::isGroupEnabled(int groupID)
{
	return m_disabledGroups->objectForKey(groupID) == NULL;
}

// 0x3e3b60
void GJEffectManager::resetToggledGroups()
{
	m_disabledGroups->removeAllObjects();
}

// 0x3e3b90
void GJEffectManager::resetEffects()
{
	removeAllPulseActions();
	m_opacityActionsForGroup->removeAllObjects();
	for (int i = 0; i < 1101; i++)
		m_opacityExistsForGroup[i] = false;
	resetToggledGroups();
	resetTriggeredIDs();
	m_spawnActions->removeAllObjects();
}

// 0x3e3c00
void GJEffectManager::reset()
{
	m_colorActions->removeAllObjects();
	for (int i = 0; i < 1101; i++)
		m_colorActionsForIndex[i] = nullptr;
	CCDictElement* element;
	CCDICT_FOREACH(m_colorSprites, element) {
		ColorActionSprite* sprite = (ColorActionSprite*)element->getObject();
		sprite->setColor(ccWHITE);
		sprite->setActiveColor(ccWHITE);
		sprite->setOpacity(255);
	}
	resetEffects();
	resetMoveActions();
}

// 0x3e3cd0
CCArray* GJEffectManager::getAllDisabledGroups()
{
	return m_disabledGroups->allKeys();
}

// 0x3e3d00 (color1 * ratio + color2 * (1 - ratio), clamped to 0..255)
ccColor3B GJEffectManager::getMixedColor(ccColor3B color1, ccColor3B color2, float ratio)
{
	float r = color1.r * ratio + color2.r * (1.0f - ratio);
	float g = color1.g * ratio + color2.g * (1.0f - ratio);
	float b = color1.b * ratio + color2.b * (1.0f - ratio);
	ccColor3B color;
	color.r = r > 255.0f ? 255 : (r > 0.0f ? (int)r : 0);
	color.g = g > 255.0f ? 255 : (g > 0.0f ? (int)g : 0);
	color.b = b > 255.0f ? 255 : (b > 0.0f ? (int)b : 0);
	return color;
}

// 0x3e3df0 (channel 1007 = a lighter version of the background; dark backgrounds mix in the given color)
void GJEffectManager::calculateLightBGColor(ccColor3B color)
{
	ccColor3B bg = activeColorForIndex(1000);
	ccColor3B light = GameToolbox::transformColor(bg, 0.0f, -0.2f, 0.2f);
	float brightness = (float)(bg.r + bg.g + bg.b);
	if (brightness < 150.0f)
		light = getMixedColor(light, color, brightness / 150.0f);
	getColorSprite(1007)->setActiveColor(light);
}

// static helper inlined from 0x3dd3b0 (same loop as CreateGuidelinesLayer's splitToCCArray);
// drops only a trailing empty token
static CCArray* splitToCCArray(const std::string& str, const char* sep)
{
	CCArray* arr = CCArray::create();
	size_t start = 0;
	size_t end = str.find(sep, 0);
	while (true) {
		std::string token = str.substr(start, end - start);
		if (!token.empty() || str.size() != start)
			arr->addObject(CCString::create(token));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find(sep, start);
	}
	return arr;
}

// 0x3e3f10 ("|"-separated ColorAction save strings, see getSaveString)
void GJEffectManager::setupFromString(std::string str)
{
	CCArray* parts = splitToCCArray(str, "|");
	for (unsigned int i = 0; i < parts->count(); i++) {
		std::string part = parts->stringAtIndex(i)->getCString();
		ColorAction* action = ColorAction::create();
		action->setupFromString(part);
		setColorAction(action, action->getIndex());
	}
}

// 0x3e9260 (only channels that differ from a default white channel are saved)
std::string GJEffectManager::getSaveString()
{
	std::string str;
	CCDictElement* element;
	CCDICT_FOREACH(m_colorActions, element) {
		ColorAction* action = (ColorAction*)element->getObject();
		if (action->getIndex() > 999
			|| action->m_fromColor.r != 255 || action->m_fromColor.g != 255 || action->m_fromColor.b != 255
			|| action->getBlend() || action->m_fromOpacity != 1.0f
			|| action->getInheritColorIndex() != 0 || action->getCustom() > 0) {
			str += action->getSaveString();
			str += "|";
		}
	}
	return str;
}

// 0x3e40c0 (the "#"-separated sections written by getCurrentStateString)
void GJEffectManager::loadState(std::string str)
{
	reset();
	CCArray* sections = splitToCCArray(str, "#");
	if (sections->count() <= 8)
		return;

	std::string colorString = sections->stringAtIndex(0)->getCString();
	CCArray* parts = splitToCCArray(colorString, "|");
	for (unsigned int i = 0; i < parts->count(); i++) {
		std::string part = parts->stringAtIndex(i)->getCString();
		ColorAction* action = ColorAction::create();
		action->setupFromString(part);
		setColorAction(action, action->getIndex());
	}

	std::string pulseString = sections->stringAtIndex(1)->getCString();
	parts = splitToCCArray(pulseString, "|");
	for (unsigned int i = 0; i < parts->count(); i++) {
		PulseEffectAction* action = PulseEffectAction::createFromString(parts->stringAtIndex(i)->getCString());
		if (action)
			m_pulseEffects->addObject(action);
	}

	std::string groupPulseString = sections->stringAtIndex(2)->getCString();
	parts = splitToCCArray(groupPulseString, "|");
	for (unsigned int i = 0; i < parts->count(); i++) {
		PulseEffectAction* action = PulseEffectAction::createFromString(parts->stringAtIndex(i)->getCString());
		if (action)
			addGroupPulseEffect(action);
	}

	std::string opacityString = sections->stringAtIndex(3)->getCString();
	parts = splitToCCArray(opacityString, "|");
	for (unsigned int i = 0; i < parts->count(); i++) {
		OpacityEffectAction* action = OpacityEffectAction::createFromString(parts->stringAtIndex(i)->getCString());
		if (action)
			m_opacityActionsForGroup->setObject(action, action->getTargetID());
	}

	std::string toggleString = sections->stringAtIndex(4)->getCString();
	parts = splitToCCArray(toggleString, "|");
	for (unsigned int i = 0; i < parts->count(); i++)
		toggleGroup(parts->stringAtIndex(i)->intValue(), false);

	std::string triggeredString = sections->stringAtIndex(5)->getCString();
	parts = splitToCCArray(triggeredString, "|");
	for (unsigned int i = 0; i < parts->count(); i++)
		storeTriggeredID(parts->stringAtIndex(i)->intValue());

	std::string spawnString = sections->stringAtIndex(6)->getCString();
	parts = splitToCCArray(spawnString, "|");
	for (unsigned int i = 0; i < parts->count(); i++) {
		SpawnTriggerAction* action = SpawnTriggerAction::createFromString(parts->stringAtIndex(i)->getCString());
		if (action)
			m_spawnActions->addObject(action);
	}

	std::string moveString = sections->stringAtIndex(7)->getCString();
	parts = splitToCCArray(moveString, "|");
	for (unsigned int i = 0; i < parts->count(); i++) {
		GroupCommandObject* command = GroupCommandObject::createFromString(parts->stringAtIndex(i)->getCString());
		if (command)
			m_moveCommands->addObject(command);
	}

	std::string lastRoundString = sections->stringAtIndex(8)->getCString();
	parts = splitToCCArray(lastRoundString, "|");
	for (unsigned int i = 0; i < parts->count(); i++) {
		GroupCommandObject* command = GroupCommandObject::createFromString(parts->stringAtIndex(i)->getCString());
		if (command)
			m_lastRoundMoveCommands->addObject(command);
	}
}

// 0x3e54d0 (steps every move command and adds its delta to the group's CCMoveCNode;
// locked axes follow the player's velocity instead)
void GJEffectManager::prepareMoveActions(float dt)
{
	m_deltaMoveActionsDict->removeAllObjects();
	m_finishedMoveCommands->removeAllObjects();
	for (unsigned int i = 0; i < m_moveCommands->count(); i++) {
		GroupCommandObject* command = (GroupCommandObject*)m_moveCommands->objectAtIndex(i);
		CCMoveCNode* node = (CCMoveCNode*)m_deltaMoveActionsDict->objectForKey(command->getTargetGroupID());
		if (!node) {
			node = CCMoveCNode::create();
			node->setTag(command->getTargetGroupID());
			m_deltaMoveActionsDict->setObject(node, command->getTargetGroupID());
			node->setObjType((CCObjectType)0);
		}
		if (!command->getLastRound()) {
			command->step(dt);
			CCPoint delta = command->getDeltaValue();
			if (command->getLockX())
				delta.x = m_playerXVelocity;
			if (command->getLockY()) {
				delta.y = m_playerYVelocity;
				node->setObjType(CCObjectType::GameObject); // TODO: 13 marks a node whose y follows the player; meaning of the reuse unclear
			}
			command->setTotalValue(command->getTotalValue() + delta);
			node->m_moveOffsetX += delta.x;
			node->m_moveOffsetY += delta.y;
		}
		command->resetDelta();
		if (command->getLastRound())
			m_finishedMoveCommands->addObject(command);
		else if (command->getIsFinished())
			command->setLastRound(true);
	}
	for (unsigned int i = 0; i < m_finishedMoveCommands->count(); i++) {
		CCObject* command = m_finishedMoveCommands->objectAtIndex(i);
		m_lastRoundMoveCommands->addObject(command);
		m_moveCommands->removeObject(command, true);
	}
}

// 0x3e6030 (never called in 2.011)
const char* GJEffectManager::keyForGroupIDColor(int groupID, const ccColor3B& color, bool blend)
{
	// Win32 port: the binary returns the c_str() of a local fmt::MemoryWriter after destroying it (a dangling
	// pointer); an autoreleased CCString keeps the same text alive instead
	return CCString::createWithFormat("%i_%i%i%i_%i", groupID, color.r, color.g, color.b, blend)->getCString();
}

// 0x3ea3b0 (2.011 builds this with fmt::MemoryWriter): 9 "#"-terminated sections of "|"-terminated
// entries: colors, channel pulses, group pulses, alpha, disabled groups, triggered IDs, spawns,
// move commands, last-round move commands
std::string GJEffectManager::getCurrentStateString()
{
	std::string str;
	CCDictElement* element;
	CCObject* obj;

	CCDICT_FOREACH(m_colorActions, element) {
		str += ((ColorAction*)element->getObject())->getSaveString();
		str += "|";
	}
	str += "#";

	CCARRAY_FOREACH(m_pulseEffects, obj) {
		str += ((PulseEffectAction*)obj)->getSaveString();
		str += "|";
	}
	str += "#";

	CCDICT_FOREACH(m_pulseActionsForGroup, element) {
		CCArray* actions = (CCArray*)element->getObject();
		for (unsigned int i = 0; i < actions->count(); i++) {
			str += ((PulseEffectAction*)actions->objectAtIndex(i))->getSaveString();
			str += "|";
		}
	}
	str += "#";

	CCDICT_FOREACH(m_opacityActionsForGroup, element) {
		str += ((OpacityEffectAction*)element->getObject())->getSaveString();
		str += "|";
	}
	str += "#";

	CCArray* keys = m_disabledGroups->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		str += CCString::createWithFormat("%i", ((CCInteger*)keys->objectAtIndex(i))->getValue())->getCString();
		str += "|";
	}
	str += "#";

	keys = m_triggeredIDs->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		str += CCString::createWithFormat("%i", ((CCInteger*)keys->objectAtIndex(i))->getValue())->getCString();
		str += "|";
	}
	str += "#";

	CCARRAY_FOREACH(m_spawnActions, obj) {
		str += ((SpawnTriggerAction*)obj)->getSaveString();
		str += "|";
	}
	str += "#";

	CCARRAY_FOREACH(m_moveCommands, obj) {
		str += ((GroupCommandObject*)obj)->getSaveString();
		str += "|";
	}
	str += "#";

	CCARRAY_FOREACH(m_lastRoundMoveCommands, obj) {
		str += ((GroupCommandObject*)obj)->getSaveString();
		str += "|";
	}
	str += "#";
	return str;
}
