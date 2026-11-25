#include "AchievementsLayer.h"
#include "AchievementManager.h"
#include "CustomListView.h"
USING_NS_CC;

AchievementsLayer* AchievementsLayer::create()
{
	AchievementsLayer* pRet = new AchievementsLayer();
	if (pRet->init("Achievements")) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

void AchievementsLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CustomListView* listView = CustomListView::create(AchievementManager::sharedState()->getAllAchievements(), 220.0f, 356.0f, 0, kBoomListTypeAchievement);
	m_listLayer->addChild(listView, 6);
	m_listLayer->setColor(ccc3(191, 114, 62));
	m_listLayer->setOpacity(255);
}
