#include "LocalLevelManager.h"
#include "GameLevelManager.h"
#include "GJGameLevel.h"
#include <stdlib.h>
USING_NS_CC;

static LocalLevelManager* s_sharedLocalLevelManager = nullptr;

LocalLevelManager::LocalLevelManager()
{
	m_loadData = nullptr;
	m_mainLevels = nullptr;
	m_localLevels = nullptr;
}

LocalLevelManager::~LocalLevelManager()
{
	s_sharedLocalLevelManager = nullptr;
	CC_SAFE_RELEASE(m_localLevels);
	CC_SAFE_RELEASE(m_mainLevels);
	CC_SAFE_RELEASE(m_loadData);
}

LocalLevelManager* LocalLevelManager::sharedState()
{
	if (!s_sharedLocalLevelManager) {
		s_sharedLocalLevelManager = new LocalLevelManager();
		s_sharedLocalLevelManager->init();
	}
	return s_sharedLocalLevelManager;
}

bool LocalLevelManager::init()
{
	m_saveFile = "CCLocalLevels.dat";
	m_mainLevels = CCContentManager::sharedManager()->addDict("LevelData.plist", false);
	m_mainLevels->retain();
	m_loadData = CCContentManager::sharedManager()->addDict("LoadData.plist", false);
	m_loadData->retain();
	setup();
	return true;
}

std::string LocalLevelManager::getMainLevelString(int level)
{
	// 2.011: LevelData.plist stores the level strings without the gzip header
	std::string str("H4sIAAAAAAAAA");
	str.append(m_mainLevels->valueForKey(CCString::createWithFormat("%i", level)->getCString())->getCString());
	return str;
}

// 2.011 @0x364660
std::string LocalLevelManager::getLoadString(int key)
{
	return m_loadData->valueForKey(CCString::createWithFormat("%i", key)->getCString())->getCString();
}

// 2.011 @0x3651d0
void LocalLevelManager::moveLevelToTop(GJGameLevel* level)
{
	if (!level || !m_localLevels->containsObject(level))
		return;

	level->retain();
	m_localLevels->removeObject(level, true);
	m_localLevels->insertObject(level, 0);
	level->release();
	updateLevelOrder();
}

void LocalLevelManager::firstLoad()
{
	setLocalLevels(CCArray::create());
}

// 1.93: loading on top of existing levels merges them by name and revision
void LocalLevelManager::dataLoaded(DS_Dictionary* dict)
{
	CCArray* loaded = dict->getArrayForKey("LLM_01", false);
	if (!m_localLevels) {
		setLocalLevels(loaded);
	}
	else {
		int order = updateLevelOrder() + loaded->count() + 1;
		CCDictionary* groups = getLevelsInNameGroups();
		for (unsigned int i = 0; i < loaded->count(); i++) {
			GJGameLevel* level = (GJGameLevel*)loaded->objectAtIndex(i);
			level->setHasBeenModified(false);
			std::string name = level->getLevelName();
			if (name.length() == 0)
				name.assign("Unknown", 7);

			CCArray* group = (CCArray*)groups->objectForKey(name);
			if (!group) {
				group = CCArray::create();
				group->addObject(level);
				level->setOrder(order);
				groups->setObject(group, name);
				order--;
				continue;
			}

			int maxRev = 0;
			for (unsigned int j = 0; j < group->count(); j++) {
				GJGameLevel* other = (GJGameLevel*)group->objectAtIndex(j);
				if (maxRev < other->getLevelRev())
					maxRev = other->getLevelRev();
			}

			GJGameLevel* match = NULL;
			for (unsigned int j = 0; j < group->count(); j++) {
				GJGameLevel* other = (GJGameLevel*)group->objectAtIndex(j);
				if (other->getLevelRev() == level->getLevelRev()) {
					match = other;
					break;
				}
			}

			if (match) {
				if (!match->getHasBeenModified()) {
					level->handleStatsConflict(match);
					group->removeObject(match, true);
					group->addObject(level);
					continue;
				}
				group->addObject(level);
				match->setLevelRev(maxRev + 1);
			}
			else {
				bool duplicate = false;
				for (unsigned int j = 0; j < group->count(); j++) {
					GJGameLevel* other = (GJGameLevel*)group->objectAtIndex(j);
					if (level->getLevelString() == other->getLevelString()) {
						duplicate = true;
						break;
					}
				}
				if (duplicate)
					continue;
				group->addObject(level);
			}
			level->setOrder(order);
			order--;
		}

		m_localLevels->removeAllObjects();
		CCArray* keys = groups->allKeys();
		for (unsigned int i = 0; i < keys->count(); i++)
			m_localLevels->addObjectsFromArray((CCArray*)groups->objectForKey(keys->stringAtIndex(i)->getCString()));
		reorderLevels();
	}

	if (dict->getIntegerForKey("LLM_02") <= 18)
		updateLevelRevision();
}

void LocalLevelManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setArrayForKey("LLM_01", m_localLevels);
	dict->setIntegerForKey("LLM_02", 25);
}

// 1.93
CCDictionary* LocalLevelManager::getAllLevelsInDict()
{
	CCDictionary* dict = CCDictionary::create();
	for (unsigned int i = 0; i < m_localLevels->count(); i++) {
		GJGameLevel* level = (GJGameLevel*)m_localLevels->objectAtIndex(i);
		std::string name = level->getLevelName();
		if (name.c_str()[0] != '\0')
			dict->setObject(level, name);
	}
	return dict;
}

// 1.93
CCArray* LocalLevelManager::getAllLevelsWithName(std::string name)
{
	CCArray* levels = CCArray::create();
	for (unsigned int i = 0; i < m_localLevels->count(); i++) {
		GJGameLevel* level = (GJGameLevel*)m_localLevels->objectAtIndex(i);
		if (level->getLevelName() == name)
			levels->addObject(level);
	}
	return levels;
}

// 1.93
CCDictionary* LocalLevelManager::getLevelsInNameGroups()
{
	CCDictionary* groups = CCDictionary::create();
	for (unsigned int i = 0; i < m_localLevels->count(); i++) {
		GJGameLevel* level = (GJGameLevel*)m_localLevels->objectAtIndex(i);
		CCArray* group = (CCArray*)groups->objectForKey(level->getLevelName());
		if (!group) {
			group = CCArray::create();
			groups->setObject(group, level->getLevelName());
		}
		group->addObject(level);
	}
	return groups;
}

// 1.93
void LocalLevelManager::markLevelsAsUnmodified()
{
	for (unsigned int i = 0; i < m_localLevels->count(); i++)
		((GJGameLevel*)m_localLevels->objectAtIndex(i))->setHasBeenModified(false);
}

// 1.93: highest order first
static int levelCompare(const void* a, const void* b)
{
	int orderA = (*(GJGameLevel**)a)->getOrder();
	int orderB = (*(GJGameLevel**)b)->getOrder();
	return (int)((float)orderB - (float)orderA);
}

// 1.93
void LocalLevelManager::reorderLevels()
{
	if (m_localLevels->count())
		qsort(m_localLevels->data->arr, m_localLevels->data->num, sizeof(CCObject*), levelCompare);
}

// 1.93. The binary steps the index downward while comparing it unsigned against
// count, so only the first level is reached; kept as in the binary.
int LocalLevelManager::updateLevelOrder()
{
	// newest level (end of the array) gets order 0
	unsigned int i = 0;
	for (; i < m_localLevels->count(); i++)
		((GJGameLevel*)m_localLevels->objectAtIndex(m_localLevels->count() - 1 - i))->setOrder(i);
	return i;
}

// 1.93: names unnamed levels, then numbers same-name levels as revisions
void LocalLevelManager::updateLevelRevision()
{
	int unnamed = 0;
	for (unsigned int i = 0; i < m_localLevels->count(); i++) {
		GJGameLevel* level = (GJGameLevel*)m_localLevels->objectAtIndex(i);
		if (level->getLevelName() == "") {
			level->setLevelName(CCString::createWithFormat("Unnamed %i", unnamed)->getCString());
			unnamed++;
		}
	}

	CCDictionary* used = CCDictionary::create();
	for (unsigned int i = 0; i < m_localLevels->count(); i++) {
		GJGameLevel* level = (GJGameLevel*)m_localLevels->objectAtIndex(i);
		int rev = 0;
		const char* key;
		while (true) {
			key = CCString::createWithFormat("rev_%i_%s", rev, level->getLevelName().c_str())->getCString();
			if (!used->objectForKey(key))
				break;
			rev++;
		}
		used->setObject(CCNode::create(), key);
		level->setLevelRev(rev);
	}
}
