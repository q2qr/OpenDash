#include "GJMapPack.h"
#include "GameLevelManager.h"
#include "GameStatsManager.h"
USING_NS_CC;

// running id handed out in init (static in the binary)
static int s_mapPackCount = 0;

// inlined into create in the binary
GJMapPack::GJMapPack()
{
	m_levels = nullptr;
	m_packID = 0;
	m_packDifficulty = 0;
	m_packStars = 0;
	m_packCoins = 0;
	m_M_ID = 0;
}

GJMapPack::~GJMapPack()
{
	CC_SAFE_RELEASE(m_levels);
}

GJMapPack* GJMapPack::create()
{
	GJMapPack* pRet = new GJMapPack();
	if (pRet && pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

GJMapPack* GJMapPack::create(CCDictionary* dict)
{
	int packID = dict->valueForKey("1")->intValue();
	std::string name = dict->valueForKey("2")->getCString();
	std::string levels = dict->valueForKey("3")->getCString();
	int stars = dict->valueForKey("4")->intValue();
	int coins = dict->valueForKey("5")->intValue();
	int difficulty = dict->valueForKey("6")->intValue();
	std::string color1 = dict->valueForKey("7")->getCString();
	std::string color2 = dict->valueForKey("8")->getCString();

	GJMapPack* pack = GJMapPack::create();
	pack->setPackID(packID);
	pack->setPackName(name);
	pack->setPackStars(stars);
	pack->setPackCoins(coins);
	pack->setPackDifficulty(difficulty);
	pack->setPackLevels(levels);
	pack->parsePackLevels(levels);
	pack->parsePackColors(color1, color2);
	return pack;
}

bool GJMapPack::init()
{
	m_packName = "";
	m_levels = nullptr;
	m_M_ID = s_mapPackCount++;
	m_packStars = 0;
	m_packCoins = 0;
	m_packID = 0;
	return true;
}

void GJMapPack::parsePackLevels(std::string levels)
{
	CC_SAFE_RELEASE(m_levels);
	m_levels = splitToCCArray(levels, ",");
	m_levels->retain();
}

void GJMapPack::parsePackColors(std::string color1, std::string color2)
{
	CCArray* parts1 = splitToCCArray(color1, ",");
	CCArray* parts2 = splitToCCArray(color2, ",");

	m_color1 = ccc3(255, 255, 255);
	m_color2 = ccc3(255, 255, 255);

	if (parts1->count() > 2) {
		m_color1.r = static_cast<CCString*>(parts1->objectAtIndex(0))->intValue();
		m_color1.g = static_cast<CCString*>(parts1->objectAtIndex(1))->intValue();
		m_color1.b = static_cast<CCString*>(parts1->objectAtIndex(2))->intValue();
	}
	if (parts2->count() > 2) {
		m_color2.r = static_cast<CCString*>(parts2->objectAtIndex(0))->intValue();
		m_color2.g = static_cast<CCString*>(parts2->objectAtIndex(1))->intValue();
		m_color2.b = static_cast<CCString*>(parts2->objectAtIndex(2))->intValue();
	}
}

int GJMapPack::completedMaps()
{
	int completed = 0;
	if (!m_levels)
		return completed;
	for (unsigned int i = 0; i < m_levels->count(); i++) {
		int levelID = static_cast<CCString*>(m_levels->objectAtIndex(i))->intValue();
		// TODO(GameStatsManager::hasCompletedOnlineLevel): needed here
		// if (GameStatsManager::sharedState()->hasCompletedOnlineLevel(levelID))
		//	completed++;
		(void)levelID;
	}
	return completed;
}

int GJMapPack::totalMaps()
{
	if (!m_levels)
		return 0;
	return m_levels->count();
}

bool GJMapPack::hasCompletedMapPack()
{
	if (totalMaps() == 0)
		return false;
	return completedMaps() >= totalMaps();
}
