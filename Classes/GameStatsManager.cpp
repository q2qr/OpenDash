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
	setValueDict(CCDictionary::create());
	setCompletedLevels(CCDictionary::create());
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.custom08", pct(value, 1000.f), false);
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon10", pct(value, 40.f), false);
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars11", pct(value, 1500.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars12", pct(value, 2000.f), false);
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks07", pct(value, 30.f), false);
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins19", pct(value, 95.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins20", pct(value, 100.f), false);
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
	case 10: { // 1.93: likes
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like02", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like03", pct(value, 1000.f), false);
		break;
	}
	case 11: { // 1.93: rated difficulties
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff02", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff03", pct(value, 1000.f), false);
		break;
	}
	default:
		break;
	}
}

void GameStatsManager::dataLoaded(DS_Dictionary* dict)
{
	// 1.93: a load on top of existing stats merges instead of replacing
	CCDictionary* values = dict->getDictForKey("GS_value");
	if (m_valueDict) {
		CCArray* keys = values->allKeys();
		for (unsigned int i = 0; i < keys->count(); i++) {
			const char* key = keys->stringAtIndex(i)->getCString();
			int stat = atoi(key);
			if (stat == 3 || stat == 7 || stat == 8)
				continue;
			int loaded = values->valueForKey(key)->intValue();
			int current = m_valueDict->valueForKey(key)->intValue();
			if (stat == 5)
				unk_0xec = loaded;
			else if (stat == 6)
				unk_0xe8 = loaded;
			else if (stat == 4)
				unk_0xf0 = loaded;
			else if (isUniqueItem(key)) {
				bool add = false;
				if (isUniqueValid(key))
					add = m_valueDict->objectForKey(key) == NULL;
				if (add) {
					m_valueDict->setObject(CCString::createWithFormat("%i", 1), key);
					incrementStat("8");
				}
			}
			else
				m_valueDict->setObject(CCString::createWithFormat("%i", current < loaded ? loaded : current), key);
		}
	}
	else
		setValueDict(values);

	CCDictionary* completed = dict->getDictForKey("GS_completed");
	if (!m_completedLevels)
		setCompletedLevels(completed);
}

// 1.93
bool GameStatsManager::isUniqueItem(std::string key)
{
	return key.compare(0, 7, "unique_") == 0;
}

// 1.93: "unique_secret04", or "unique_<level 1-18>_<coin 1-3>"
bool GameStatsManager::isUniqueValid(std::string key)
{
	// inlined split on '_' (a trailing empty part is dropped)
	std::vector<std::string> parts;
	size_t start = 0;
	size_t end = key.find("_");
	while (true) {
		std::string part = key.substr(start, end - start);
		if (!part.empty() || start != key.length())
			parts.push_back(part);
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = key.find("_", start);
	}

	if (parts.size() == 2)
		return std::string("secret04") == parts[1];
	if (parts.size() == 3) {
		int level = atoi(parts[1].c_str());
		int coin = atoi(parts[2].c_str());
		return (unsigned int)(level - 1) <= 17 && coin > 0 && coin <= 3;
	}
	return false;
}

// 1.93
void GameStatsManager::resetPreSync()
{
	unk_0xe8 = 0;
	unk_0xec = 0;
	unk_0xf0 = 0;
}

// 1.93
void GameStatsManager::restorePostSync()
{
	AchievementManager::sharedState()->setDontNotifyAch(true);
	setStatIfHigher("6", unk_0xe8);
	setStatIfHigher("5", unk_0xec);
	setStatIfHigher("4", unk_0xf0);
	AchievementManager::sharedState()->setDontNotifyAch(false);
	resetPreSync();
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