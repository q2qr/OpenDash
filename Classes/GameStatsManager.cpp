#include "GameStatsManager.h"
#include "GameManager.h"
#include "AchievementManager.h"
#include "GameToolbox.h"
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

// @0x344b10 (2.011)
GameStatsManager::~GameStatsManager()
{
	CC_SAFE_RELEASE(m_liteAchievementsDict);
	CC_SAFE_RELEASE(m_trueString);
	gGameStatsManager = NULL;
}

bool GameStatsManager::init()
{
	m_trueString = CCString::createWithFormat("%i", 1);
	m_trueString->retain();
	m_liteAchievementsDict = CCDictionary::create();
	m_liteAchievementsDict->retain();
    return true;
}

void GameStatsManager::firstSetup()
{
	setValueDict(CCDictionary::create());
	setCompletedLevels(CCDictionary::create());
	setUserCoinsDict(CCDictionary::create());
	setPendingUserCoinsDict(CCDictionary::create());
	setRandomContainer(CCDictionary::create());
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

// @0x344d50 (2.011)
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.jump05", pctCapped(value, 100000.f), false);
		break;
	}
	case 2: { // attempts
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt01", pctCapped(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt02", pctCapped(value, 500.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt03", pctCapped(value, 2000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt04", pctCapped(value, 10000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.attempt05", pctCapped(value, 20000.f), false);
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
		if (count > 0)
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demon11", pct(value, 50.f), false);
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars13", pct(value, 2500.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars14", pct(value, 3000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars15", pct(value, 3500.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.stars16", pct(value, 4000.f), false);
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks08", pct(value, 35.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks09", pct(value, 40.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.mappacks10", pct(value, 45.f), false);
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
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins21", pct(value, 105.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins22", pct(value, 110.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins23", pct(value, 115.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.coins24", pct(value, 120.f), false);
		break;
	}
	case 9: { // secret achievements
		int count = getStat(stat);
		if (count > 0)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret01", 100, false);
		float value = (float)count;
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret02", pct(value, 50.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret02b", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret03", pct(value, 200.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret03b", pct(value, 500.f), false);
		break;
	}
	case 10: { // likes
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like02", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like02b", pct(value, 500.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like03", pct(value, 1000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like04", pct(value, 2000.f), false);
		break;
	}
	case 11: { // rated difficulties
		float value = (float)getStat(stat);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff02", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff02b", pct(value, 500.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff03", pct(value, 1000.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff04", pct(value, 2000.f), false);
		break;
	}
	case 12: { // 2.011: user coins
		int count = getStat(stat);
		if (count > 0)
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins01", 100, false);
		float value = (float)count;
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins02", pct(value, 10.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins03", pct(value, 20.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins04", pct(value, 30.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins05", pct(value, 40.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins06", pct(value, 50.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins07", pct(value, 60.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins08", pct(value, 70.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins09", pct(value, 80.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins10", pct(value, 90.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins11", pct(value, 100.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins12", pct(value, 110.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins13", pct(value, 120.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins14", pct(value, 130.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins15", pct(value, 140.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins16", pct(value, 150.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins17", pct(value, 160.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins18", pct(value, 170.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins19", pct(value, 180.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins20", pct(value, 190.f), false);
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.usercoins21", pct(value, 200.f), false);
		break;
	}
	default:
		break;
	}
}

// @0x34a320 (2.011)
void GameStatsManager::dataLoaded(DS_Dictionary* dict)
{
	// a load on top of existing stats merges instead of replacing
	CCDictionary* values = dict->getDictForKey("GS_value", false);
	if (m_valueDict) {
		CCArray* keys = values->allKeys();
		for (unsigned int i = 0; i < keys->count(); i++) {
			const char* key = keys->stringAtIndex(i)->getCString();
			int stat = atoi(key);
			if (stat == 3 || stat == 7 || stat == 8)
				continue;
			int loaded = values->valueForKey(key)->intValue();
			int current = m_valueDict->valueForKey(key)->intValue();
			if (stat == 4 || stat == 5 || stat == 6 || stat == 12)
				continue;
			if (isUniqueItem(key)) {
				bool add = false;
				if (isUniqueValid(key))
					add = m_valueDict->objectForKey(key) == NULL;
				if (add) {
					m_valueDict->setObject(m_trueString, key);
					incrementStat("8");
				}
			}
			else
				m_valueDict->setObject(CCString::createWithFormat("%i", current < loaded ? loaded : current), key);
		}
	}
	else
		setValueDict(values);

	CCDictionary* userCoins = dict->getDictForKey("GS_3", false);
	if (m_userCoinsDict) {
		CCArray* keys = userCoins->allKeys();
		for (unsigned int i = 0; i < keys->count(); i++) {
			const char* key = keys->stringAtIndex(i)->getCString();
			if (!hasUserCoin(key)) {
				storeUserCoin(key);
				incrementStat("12");
			}
		}
	}
	else
		setUserCoinsDict(userCoins);

	CCDictionary* pendingCoins = dict->getDictForKey("GS_4", false);
	if (m_pendingUserCoinsDict)
		GameToolbox::mergeDictsSaveLargestInt(m_pendingUserCoinsDict, pendingCoins);
	else
		setPendingUserCoinsDict(pendingCoins);

	CCDictionary* completed = dict->getDictForKey("GS_completed", false);
	if (!m_completedLevels)
		setCompletedLevels(completed);

	CCDictionary* random = dict->getDictForKey("GS_5", false);
	if (m_randomContainer)
		GameToolbox::mergeDictsSaveLargestInt(m_randomContainer, random);
	else
		setRandomContainer(random);
}

// 1.93
bool GameStatsManager::isUniqueItem(std::string key)
{
	return key.compare(0, 7, "unique_") == 0;
}

// "unique_secret04" / "unique_secret06" (2.011), or "unique_<level 1-20>_<coin 1-3>"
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

	if (parts.size() == 2) {
		if (std::string("secret04") == parts[1])
			return true;
		return std::string("secret06") == parts[1];
	}
	if (parts.size() == 3) {
		int level = atoi(parts[1].c_str());
		int coin = atoi(parts[2].c_str());
		return (unsigned int)(level - 1) <= 19 && coin > 0 && coin <= 3;
	}
	return false;
}

// 2.011: empty
void GameStatsManager::resetPreSync()
{
}

// 2.011: empty
void GameStatsManager::restorePostSync()
{
}


void GameStatsManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("GS_value", m_valueDict);
	dict->setDictForKey("GS_completed", m_completedLevels);
	dict->setDictForKey("GS_3", m_userCoinsDict);
	dict->setDictForKey("GS_4", m_pendingUserCoinsDict);
	dict->setDictForKey("GS_5", m_randomContainer);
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
	m_valueDict->setObject(m_trueString, getUniqueItemKey(itemKey));
}

// @0x3497f0 (2.011)
void GameStatsManager::tempClear()
{
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_1"));
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_2"));
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_3"));
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_4"));
	m_valueDict->removeObjectForKey(getUniqueItemKey("0_5"));
}

// 2.011
bool GameStatsManager::hasUserCoin(char const* key)
{
	return m_userCoinsDict->objectForKey(key) != NULL;
}

// 2.011
void GameStatsManager::storeUserCoin(char const* key)
{
	m_userCoinsDict->setObject(m_trueString, key);
}

// 2.011
bool GameStatsManager::hasPendingUserCoin(char const* key)
{
	return m_pendingUserCoinsDict->objectForKey(key) != NULL;
}

// 2.011
void GameStatsManager::storePendingUserCoin(char const* key)
{
	m_pendingUserCoinsDict->setObject(m_trueString, key);
}

// 2.011: once a level's coins are verified, pending coins become real ones
void GameStatsManager::checkCoinsForLevel(GJGameLevel* level)
{
	if (level->getCoins() <= 0 || !level->getCoinsVerified())
		return;

	for (int i = 1; i != 4; i++) {
		const char* key = level->getCoinKey(i);
		if (hasPendingUserCoin(key)) {
			if (!hasUserCoin(key)) {
				storeUserCoin(key);
				incrementStat("12");
			}
			m_pendingUserCoinsDict->removeObjectForKey(key);
		}
	}
}

// 2.011
void GameStatsManager::resetUserCoins()
{
	setStat("12", 0);
	m_userCoinsDict->removeAllObjects();
	m_pendingUserCoinsDict->removeAllObjects();
}

// 2.011
void GameStatsManager::recountUserCoins(bool reset)
{
	int stat = getStat("12");
	int count = m_userCoinsDict->count();
	if (stat <= count && !reset)
		return;

	for (int i = 1; i != 22; i++) {
		const char* ach = CCString::createWithFormat("geometry.ach.usercoins%02d", i)->getCString();
		GameManager::sharedState()->resetAchievement(ach);
	}

	if (count <= 9) {
		GameManager::sharedState()->resetAchievement("geometry.ach.secret05");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret06");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret07");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret08");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret09");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret10");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret13");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret14");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret15");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret16");
		GameManager::sharedState()->resetAchievement("geometry.ach.secret17");
	}

	GameManager::sharedState()->resetAllIcons();
	AchievementManager::sharedState()->setDontNotifyAch(true);
	setStat("12", count);
	AchievementManager::sharedState()->setDontNotifyAch(false);
}

// 2.011: recount when the stat is above the stored coins, or an achievement is earned that the stat can't reach
void GameStatsManager::verifyUserCoins()
{
	int stat = getStat("12");
	if (stat > (int)m_userCoinsDict->count()) {
		recountUserCoins(false);
		return;
	}

	for (int i = 1, needed = 1, nextNeeded = 20; i != 22; i++, needed = nextNeeded, nextNeeded += 10) {
		const char* ach = CCString::createWithFormat("geometry.ach.usercoins%02d", i)->getCString();
		if (needed > stat && AchievementManager::sharedState()->isAchievementEarned(ach)) {
			recountUserCoins(true);
			return;
		}
	}
}

// 2.011: the loop body only reads the keys (logging stripped from the release build)
void GameStatsManager::logCoins()
{
	CCArray* keys = m_userCoinsDict->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++)
		keys->stringAtIndex(i)->getCString();
}

// 2.011
int GameStatsManager::getCollectedCoinsForLevel(GJGameLevel* level)
{
	int collected = 0;
	for (int i = 1; i != 4; i++) {
		if (hasUniqueItem(level->getCoinKey(i)))
			collected++;
	}
	return collected;
}

// 2.011: demon coin achievements for main levels 14, 18 and 20
void GameStatsManager::checkCoinAchievement(GJGameLevel* level)
{
	if (level->getLevelType() != GJLevelType::MainLevel)
		return;

	auto pctCapped = [](float value, float goal) {
		float p = floorf(value / goal * 100.f);
		return p < 100.f ? (int)p : 100;
	};

	switch (level->getLevelID()) {
	case 14:
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demoncoin01", pctCapped((float)getCollectedCoinsForLevel(level), 3.f), false);
		break;
	case 18:
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demoncoin02", pctCapped((float)getCollectedCoinsForLevel(level), 3.f), false);
		break;
	case 20:
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.demoncoin03", pctCapped((float)getCollectedCoinsForLevel(level), 3.f), false);
		break;
	}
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
		m_completedLevels->setObject(m_trueString, key);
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

	m_completedLevels->setObject(m_trueString, getDemonLevelKey(level->getLevelID()));
	// 2.011: only rated (10+ star) demons count
	if (level->getStars() > 9)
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

	m_completedLevels->setObject(m_trueString, getStarLevelKey(level->getLevelID()));
	// 2.011: more than 10 stars only counts for main levels
	int stars = level->getStars();
	if (stars > 10 && level->getLevelType() != GJLevelType::MainLevel)
		stars = 0;
	incrementStat("6", stars);
}

bool GameStatsManager::hasCompletedOnlineLevel(int levelID)
{
	return m_completedLevels->objectForKey(getLevelKey(levelID, true)) != NULL;
}

void GameStatsManager::markLevelAsCompletedAndClaimed(int levelID)
{
	m_completedLevels->setObject(m_trueString, getLevelKey(levelID, true));
	m_completedLevels->setObject(m_trueString, getStarLevelKey(levelID));
	m_completedLevels->setObject(m_trueString, getDemonLevelKey(levelID));
}

// 2.011
void GameStatsManager::uncompleteLevel(int levelID)
{
	m_completedLevels->removeObjectForKey(getLevelKey(levelID, true));
	m_completedLevels->removeObjectForKey(getStarLevelKey(levelID));
	m_completedLevels->removeObjectForKey(getDemonLevelKey(levelID));
}

bool GameStatsManager::hasCompletedMapPack(int packID)
{
	return m_completedLevels->objectForKey(getMapPackKey(packID)) != NULL;
}

// 2.011
int GameStatsManager::starsForMapPack(int packID)
{
	return m_randomContainer->valueForKey(getMapPackKey(packID))->intValue();
}

// 2.011
void GameStatsManager::setStarsForMapPack(int packID, int stars)
{
	m_randomContainer->setObject(CCString::createWithFormat("%i", stars), getMapPackKey(packID));
}

void GameStatsManager::completedMapPack(GJMapPack* pack)
{
	if (hasCompletedMapPack(pack->getPackID()))
		return;

	m_completedLevels->setObject(m_trueString, getMapPackKey(pack->getPackID()));
	// 2.011: packs with fewer than 3 levels give nothing; stars above 10 / coins above 2 are dropped
	if (pack->totalMaps() <= 2)
		return;

	int stars = pack->getPackStars();
	int coins = pack->getPackCoins();
	if (stars >= 11)
		stars = 0;
	if (coins >= 3)
		coins = 0;
	incrementStat("6", stars);
	incrementStat("8", coins);
	incrementStat("7");
	setStarsForMapPack(pack->getPackID(), stars);
}

// 2.011: IDs (as CCStrings) of the completed packs, from the "pack_<id>" keys
CCArray* GameStatsManager::getCompletedMapPacks()
{
	CCArray* keys = m_completedLevels->allKeys();
	CCArray* packs = CCArray::create();
	for (unsigned int i = 0; i < keys->count(); i++) {
		std::string key = std::string(keys->stringAtIndex(i)->getCString());

		// inlined split on '_' into CCStrings (a trailing empty part is dropped)
		CCArray* parts = CCArray::create();
		size_t start = 0;
		size_t end = key.find("_");
		while (true) {
			std::string part = key.substr(start, end - start);
			if (!part.empty() || start != key.length())
				parts->addObject(CCString::create(part));
			if (end == std::string::npos)
				break;
			start = end + 1;
			end = key.find("_", start);
		}

		if (parts->count() == 2) {
			if (std::string(parts->stringAtIndex(0)->getCString()) == std::string("pack"))
				packs->addObject(parts->objectAtIndex(1));
		}
	}
	return packs;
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
