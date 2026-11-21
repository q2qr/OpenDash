#include "GJMoreGamesLayer.h"
#include "MoreGamesManager.h"
#include "CustomListView.h"
USING_NS_CC;

GJMoreGamesLayer::GJMoreGamesLayer()
{
	m_gamesList = NULL;
}

GJMoreGamesLayer::~GJMoreGamesLayer()
{
	for (unsigned int i = 0; i < m_gamesList->count(); i++) {
		const char* name = static_cast<CCString*>(m_gamesList->objectAtIndex(i))->getCString();
		CCTextureCache::sharedTextureCache()->removeTextureForKey(CCString::createWithFormat("promo_%s.png", name)->getCString());
	}

	if (m_gamesList)
		m_gamesList->release();
}

GJMoreGamesLayer* GJMoreGamesLayer::create()
{
	GJMoreGamesLayer* pRet = new GJMoreGamesLayer();
	if (pRet->init("RobTop Games")) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

void GJMoreGamesLayer::customSetup()
{
	MoreGamesManager::sharedState()->setHasNewGames(false);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_gamesList = MoreGamesManager::sharedState()->getMoreGamesList();
	m_gamesList->retain();
	CustomListView* listView = CustomListView::create(m_gamesList, 220.0f, 356.0f, 0, kBoomListTypeGame);
	m_listLayer->addChild(listView, 6);
}
