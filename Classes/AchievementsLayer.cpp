#include "AchievementsLayer.h"
#include "AchievementManager.h"
#include "CustomListView.h"
USING_NS_CC;

AchievementsLayer::AchievementsLayer()
{
	m_currentPage = 0;
	m_nextPageButton = NULL;
	m_prevPageButton = NULL;
	m_pageLabel = NULL;
}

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
	CCMenu* menu = CCMenu::create();
	float centerY = winSize.height * 0.5f;

	m_prevPageButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), NULL, this, menu_selector(AchievementsLayer::onPrevPage));
	menu->addChild(m_prevPageButton);
	m_prevPageButton->setPosition(menu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, centerY)));

	CCSprite* nextSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSprite->setFlipX(true);
	m_nextPageButton = CCMenuItemSpriteExtra::create(nextSprite, NULL, this, menu_selector(AchievementsLayer::onNextPage));
	menu->addChild(m_nextPageButton);
	m_nextPageButton->setPosition(menu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenRight() - 24.0f, centerY)));

	m_internalLayer->addChild(menu, 10);

	m_pageLabel = CCLabelBMFont::create(" ", "goldFont.fnt");
	m_internalLayer->addChild(m_pageLabel);
	float top = CCDirector::sharedDirector()->getScreenTop();
	float right = CCDirector::sharedDirector()->getScreenRight();
	m_pageLabel->setPosition(ccp(right - 7.0f, top - 4.0f));
	m_pageLabel->setAnchorPoint(ccp(1.0f, 1.0f));
	m_pageLabel->setScale(0.6f);

	loadPage(0);
}

void AchievementsLayer::loadPage(int page)
{
	m_currentPage = page;
	m_prevPageButton->setVisible(page > 0);

	CCArray* achievements = AchievementManager::sharedState()->getAllAchievements();
	CCArray* pageArray = CCArray::create();
	int start = page * 10;
	int total = achievements->count();

	if (achievements && achievements->count()) {
		unsigned int index = start;
		for (int i = 10; i != 0; i--) {
			if (index > achievements->count() - 1)
				break;
			pageArray->addObject(achievements->objectAtIndex(index));
			index++;
		}
	}

	m_nextPageButton->setVisible(start + pageArray->count() < achievements->count());

	setupPageInfo(total, start, 10);
	setupLevelBrowser(pageArray);
}

void AchievementsLayer::onNextPage(CCObject* sender)
{
	loadPage(m_currentPage + 1);
}

void AchievementsLayer::onPrevPage(CCObject* sender)
{
	loadPage(m_currentPage - 1);
}

void AchievementsLayer::setupLevelBrowser(CCArray* achievements)
{
	m_listLayer->removeChildByTag(9, true);

	CustomListView* listView = CustomListView::create(achievements, 220.0f, 356.0f, 0, kBoomListTypeAchievement);
	listView->setTag(9);
	m_listLayer->addChild(listView, 6);
}

void AchievementsLayer::setupPageInfo(int total, int start, int perPage)
{
	m_prevPageButton->setVisible(start != 0);

	int end = start + perPage;
	m_nextPageButton->setVisible(end < total);

	m_pageLabel->setString(CCString::createWithFormat("%i to %i of %i", start + 1, end <= total ? end : total, total)->getCString());
}
