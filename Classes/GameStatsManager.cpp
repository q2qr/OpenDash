#include "GameStatsManager.h"
#include "GameManager.h"
#include "AchievementManager.h"
#include "GJGameLevel.h"
#include "GJMapPack.h"
USING_NS_CC;


GameStatsManager* GameStatsManager::sharedState()
{
    static GameStatsManager* gGameStatsManager = NULL;
    if (!gGameStatsManager)
    {
        gGameStatsManager = new GameStatsManager();
        gGameStatsManager->init();
    }
    
    return gGameStatsManager;
}

bool GameStatsManager::init()
{
	m_liteAchievementsDict = CCDictionary::create();
	m_liteAchievementsDict->retain();
    return true;
}

void GameStatsManager::firstSetup()
{
	m_valueDict = CCDictionary::create();
	m_valueDict->retain();

	m_completedLevels = CCDictionary::create();
	m_completedLevels->retain();
}

int GameStatsManager::getStat(const char *stat)
{
	return m_valueDict->valueForKey(stat)->intValue();
}

void GameStatsManager::setStat(char const* stat, int value)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", value), stat);
	checkAchievement(stat);
}

void GameStatsManager::setStatIfHigher(char const* stat, int value)
{
	if (getStat(stat) < value)
		setStat(stat, value);
}

void GameStatsManager::incrementStat(char const* stat)
{
	incrementStat(stat, 1);
}

void GameStatsManager::incrementStat(char const* stat, int amount)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", getStat(stat) + amount), stat);
	checkAchievement(stat);

	int statID = atoi(stat);
	if (statID == 5 || statID == 6)
		GameManager::sharedState()->setPlayerScoreValid(false);
}

void GameStatsManager::checkAchievement(char const* stat)
{
	// TODO: 4836-byte function (0x223ca0) not decompiled yet
}

void GameStatsManager::dataLoaded(DS_Dictionary* dict)
{
	m_valueDict = dict->getDictForKey("GS_value");
	m_valueDict->retain();

	m_completedLevels = dict->getDictForKey("GS_completed");
	m_completedLevels->retain();
}


void GameStatsManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("GS_value", m_valueDict);
	dict->setDictForKey("GS_completed", m_completedLevels);
}

char const* GameStatsManager::getUniqueItemKey(char const* itemKey)
{
	return CCString::createWithFormat("unique_%s", itemKey)->getCString();
}

bool GameStatsManager::hasUniqueItem(char const* itemKey)
{
	return m_valueDict->objectForKey(getUniqueItemKey(itemKey)) != NULL;
}

void GameStatsManager::storeUniqueItem(char const* itemKey)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", 1), getUniqueItemKey(itemKey));
}

// @0x226000
void GameStatsManager::tempClear()
{
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_1"));
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_2"));
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_3"));
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_4"));
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_5"));
}

char const* GameStatsManager::getLevelKey(int levelID, bool notMainLevel)
{
	if (notMainLevel)
		return CCString::createWithFormat("c_%i", levelID)->getCString();
	return CCString::createWithFormat("n_%i", levelID)->getCString();
}

char const* GameStatsManager::getLevelKey(GJGameLevel* level)
{
	return getLevelKey(level->getLevelID(), level->getLevelType() != GJLevelType::MainLevel);
}

char const* GameStatsManager::getDemonLevelKey(int levelID)
{
	return CCString::createWithFormat("demon_%i", levelID)->getCString();
}

char const* GameStatsManager::getStarLevelKey(int levelID)
{
	return CCString::createWithFormat("star_%i", levelID)->getCString();
}

char const* GameStatsManager::getMapPackKey(int packID)
{
	return CCString::createWithFormat("pack_%i", packID)->getCString();
}

bool GameStatsManager::hasCompletedLevel(GJGameLevel* level)
{
	return m_completedLevels->objectForKey(getLevelKey(level)) != NULL;
}

void GameStatsManager::completedLevel(GJGameLevel* level)
{
	const char* key = getLevelKey(level);
	if (!hasCompletedLevel(level)) {
		m_completedLevels->setObject(CCString::createWithFormat("%i", 1), key);
		if (level->getLevelType() == GJLevelType::MainLevel)
			incrementStat("3");
		else
			incrementStat("4");
	}

	if (level->getDemon())
		completedDemonLevel(level);

	if (level->getStars() > 0)
		completedStarLevel(level);
}

bool GameStatsManager::hasCompletedDemonLevel(GJGameLevel* level)
{
	return m_completedLevels->objectForKey(getDemonLevelKey(level->getLevelID())) != NULL;
}

void GameStatsManager::completedDemonLevel(GJGameLevel* level)
{
	if (hasCompletedDemonLevel(level))
		return;
	if (!level->getDemon())
		return;

	m_completedLevels->setObject(CCString::createWithFormat("%i", 1), getDemonLevelKey(level->getLevelID()));
	incrementStat("5");
}

bool GameStatsManager::hasCompletedStarLevel(GJGameLevel* level)
{
	return m_completedLevels->objectForKey(getStarLevelKey(level->getLevelID())) != NULL;
}

void GameStatsManager::completedStarLevel(GJGameLevel* level)
{
	if (hasCompletedStarLevel(level))
		return;
	if (level->getStars() <= 0)
		return;

	m_completedLevels->setObject(CCString::createWithFormat("%i", 1), getStarLevelKey(level->getLevelID()));
	incrementStat("6", level->getStars());
}

bool GameStatsManager::hasCompletedOnlineLevel(int levelID)
{
	return m_completedLevels->objectForKey(getLevelKey(levelID, true)) != NULL;
}

void GameStatsManager::markLevelAsCompletedAndClaimed(int levelID)
{
	m_completedLevels->setObject(CCString::createWithFormat("%i", 1), getLevelKey(levelID, true));
	m_completedLevels->setObject(CCString::createWithFormat("%i", 1), getStarLevelKey(levelID));
	m_completedLevels->setObject(CCString::createWithFormat("%i", 1), getDemonLevelKey(levelID));
}

bool GameStatsManager::hasCompletedMapPack(int packID)
{
	return m_completedLevels->objectForKey(getMapPackKey(packID)) != NULL;
}

void GameStatsManager::completedMapPack(GJMapPack* pack)
{
	if (hasCompletedMapPack(pack->getPackID()))
		return;

	m_completedLevels->setObject(CCString::createWithFormat("%i", 1), getMapPackKey(pack->getPackID()));
	incrementStat("6", pack->getPackStars());
	incrementStat("8", pack->getPackCoins());
	incrementStat("7");
}

bool GameStatsManager::isLiteUnlockable(std::string achID)
{
	return m_liteAchievementsDict->valueForKey(achID)->boolValue();
}

CCArray* GameStatsManager::getLiteAchievements()
{
	CCArray* achievements = CCArray::create();
	CCArray* keys = m_liteAchievementsDict->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		std::string key = ((CCString*)keys->objectAtIndex(i))->getCString();
		achievements->addObject(AchievementManager::sharedState()->getAchievementsWithID(key.c_str()));
	}
	return achievements;
}