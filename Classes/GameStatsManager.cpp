#include "GameStatsManager.h"
#include "GameManager.h"
#include "GJGameLevel.h"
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

// 1.3 @0x1769c8
GameStatsManager::~GameStatsManager()
{
	gGameStatsManager = NULL;
}

bool GameStatsManager::init()
{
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

// 1.3 @0x176b7c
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
		break;
	}
	case 2: { // attempts
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt01", pctCapped(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt02", pctCapped(value, 500.f), false);
		break;
	}
	case 4: { // user levels completed
		int count = getStat(stat);
		if (count > 0)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom01", 100, false);
		float value = (float)count;
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom02", pct(value, 10.f), false);
		break;
	}
	case 5: { // demons
		int count = getStat(stat);
		if (count == 1)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon01", 100, false);
		float value = (float)count;
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon02", (int)floorf(value * 0.5f * 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon03", pct(value, 3.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon04", (int)floorf(value * 0.25f * 100.f), false);
		break;
	}
	case 6: { // stars
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars01", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars02", pct(value, 200.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars03", pct(value, 300.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars04", pct(value, 400.f), false);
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

// 1.3 @0x176980 (the 1.71 getLevelKey(int, bool) overload is inlined here)
char const* GameStatsManager::getLevelKey(GJGameLevel* level)
{
	int levelID = level->getLevelID();
	if (level->getLevelType() != GJLevelType::MainLevel)
		return CCString::createWithFormat("c_%i", levelID)->getCString();
	return CCString::createWithFormat("n_%i", levelID)->getCString();
}

char const* GameStatsManager::getDemonLevelKey(GJGameLevel* level)
{
	return CCString::createWithFormat("demon_%i", level->getLevelID())->getCString();
}

char const* GameStatsManager::getStarLevelKey(GJGameLevel* level)
{
	return CCString::createWithFormat("star_%i", level->getLevelID())->getCString();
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
	return m_completedLevels->objectForKey(getDemonLevelKey(level)) != NULL;
}

void GameStatsManager::completedDemonLevel(GJGameLevel* level)
{
	if (hasCompletedDemonLevel(level))
		return;
	if (!level->getDemon())
		return;

	m_completedLevels->setObject(CCString::createWithFormat("%i", 1), getDemonLevelKey(level));
	incrementStat("5");
}

bool GameStatsManager::hasCompletedStarLevel(GJGameLevel* level)
{
	return m_completedLevels->objectForKey(getStarLevelKey(level)) != NULL;
}

void GameStatsManager::completedStarLevel(GJGameLevel* level)
{
	if (hasCompletedStarLevel(level))
		return;
	if (level->getStars() <= 0)
		return;

	m_completedLevels->setObject(CCString::createWithFormat("%i", 1), getStarLevelKey(level));
	incrementStat("6", level->getStars());
}
