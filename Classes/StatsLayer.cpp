#include "StatsLayer.h"
#include "GameStatsManager.h"
#include "StatsObject.h"
#include "CustomListView.h"
USING_NS_CC;

StatsLayer* StatsLayer::create()
{
	StatsLayer* pRet = new StatsLayer();
	if (pRet->init("Stats")) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

void StatsLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCArray* stats = CCArray::create();
	stats->addObject(StatsObject::create("1", GameStatsManager::sharedState()->getStat("1")));
	stats->addObject(StatsObject::create("2", GameStatsManager::sharedState()->getStat("2")));
	stats->addObject(StatsObject::create("6", GameStatsManager::sharedState()->getStat("6")));
	stats->addObject(StatsObject::create("3", GameStatsManager::sharedState()->getStat("3")));
	stats->addObject(StatsObject::create("4", GameStatsManager::sharedState()->getStat("4")));
	stats->addObject(StatsObject::create("5", GameStatsManager::sharedState()->getStat("5")));
	stats->addObject(StatsObject::create("8", GameStatsManager::sharedState()->getStat("8")));
	stats->addObject(StatsObject::create("12", GameStatsManager::sharedState()->getStat("12")));

	stats->addObject(StatsObject::create("7", GameStatsManager::sharedState()->getStat("7")));
	stats->addObject(StatsObject::create("10", GameStatsManager::sharedState()->getStat("10")));
	stats->addObject(StatsObject::create("11", GameStatsManager::sharedState()->getStat("11")));
	if (GameStatsManager::sharedState()->getStat("9") > 0)
		stats->addObject(StatsObject::create("9", GameStatsManager::sharedState()->getStat("9")));

	CustomListView* listView = CustomListView::create(stats, 220.0f, 356.0f, 0, kBoomListTypeStats);
	m_listLayer->addChild(listView, 6);
	m_listLayer->setColor(ccc3(191, 114, 62));
	m_listLayer->setOpacity(255);
}
