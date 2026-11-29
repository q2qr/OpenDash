#include "GameStatsManager.h"
#include "GameManager.h"
#include "AchievementManager.h"
#include "GJGameLevel.h"
#include "GJMapPack.h"
USING_NS_CC;


static GameStatsManager* gGameStatsManager = NULL;

GameStatsManager* GameStatsManager::sharedState()
{
    if (!gGameStatsManager)
    {
        gGameStatsManager = new GameStatsManager();
        gGameStatsManager->init();
    }
    
    return gGameStatsManager;
}

// @0x223aa0
GameStatsManager::~GameStatsManager()
{
	CC_SAFE_RELEASE(m_liteAchievementsDict);
	gGameStatsManager = NULL;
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

// @0x223ca0
void GameStatsManager::checkAchievement(char const* stat)
{
	// progress = floor(value / goal * 100); the "capped" form only converts when below 100
	auto pct = [](float value, float goal) { return (int)floorf(value / goal * 100.f); };
	auto pctCapped = [](float value, float goal) {
		float p = floorf(value / goal * 100.f);
		return p < 100.f ? (int)p : 100;
	};

	switch (atoi(stat)) {
	case 1: { // jumps
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.jump01", pctCapped(value, 1000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.jump02", pctCapped(value, 10000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.jump03", pctCapped(value, 20000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.jump04", pctCapped(value, 50000.f), false);
		break;
	}
	case 2: { // attempts
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt01", pctCapped(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt02", pctCapped(value, 500.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt03", pctCapped(value, 2000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt04", pctCapped(value, 10000.f), false);
		break;
	}
	case 4: { // user levels completed
		int count = getStat(stat);
		if (count > 0)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom01", 100, false);
		float value = (float)count;
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom02", pct(value, 10.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom03", pct(value, 50.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom04", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom05", pct(value, 200.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom06", pct(value, 300.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom07", pct(value, 500.f), false);
		break;
	}
	case 5: { // demons
		int count = getStat(stat);
		if (count == 1)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon01", 100, false);
		float value = (float)count;
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon02", pct(value, 2.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon03", pct(value, 3.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon04", pct(value, 4.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon05", pct(value, 5.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon06", pct(value, 10.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon07", pct(value, 15.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon08", pct(value, 20.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon09", pct(value, 30.f), false);
		break;
	}
	case 6: { // stars
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars01", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars02", pct(value, 200.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars03", pct(value, 300.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars04", pct(value, 400.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars05", pct(value, 500.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars06", pct(value, 600.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars07", pct(value, 700.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars08", pct(value, 800.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars09", pct(value, 900.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars10", pct(value, 1000.f), false);
		break;
	}
	case 7: { // map packs
		int count = getStat(stat);
		if (count > 0)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks01", 100, false);
		float value = (float)count;
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks02", pct(value, 5.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks03", pct(value, 10.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks04", pct(value, 15.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks05", pct(value, 20.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks06", pct(value, 25.f), false);
		break;
	}
	case 8: { // secret coins
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins01", pct(value, 5.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins02", pct(value, 10.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins03", pct(value, 15.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins04", pct(value, 20.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins05", pct(value, 25.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins06", pct(value, 30.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins07", pct(value, 35.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins08", pct(value, 40.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins09", pct(value, 45.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins10", pct(value, 50.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins11", pct(value, 55.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins12", pct(value, 60.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins13", pct(value, 65.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins14", pct(value, 70.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins15", pct(value, 75.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins16", pct(value, 80.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins17", pct(value, 85.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins18", pct(value, 90.f), false);
		break;
	}
	case 9: { // 1.8: secret achievements
		int count = getStat(stat);
		if (count > 0)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret01", 100, false);
		float value = (float)count;
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret02", pct(value, 50.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret03", pct(value, 200.f), false);
		break;
	}
	default:
		break;
	}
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