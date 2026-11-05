#include "MoreGamesLayer.h"
#include "MoreGamesManager.h"
#include "CustomListView.h"
USING_NS_CC;

MoreGamesLayer::MoreGamesLayer()
{
	m_listLayer = NULL;
	m_gamesList = NULL;
}

MoreGamesLayer::~MoreGamesLayer()
{
	// TODO: the binary has no NULL check around this loop; it is only needed while
	// MoreGamesManager::getMoreGamesList is missing (m_gamesList stays NULL)
	if (m_gamesList) {
		for (unsigned int i = 0; i < m_gamesList->count(); i++) {
			const char* name = static_cast<CCString*>(m_gamesList->objectAtIndex(i))->getCString();
			CCTextureCache::sharedTextureCache()->removeTextureForKey(CCString::createWithFormat("promo_%s.png", name)->getCString());
		}
	}

	if (m_gamesList)
		m_gamesList->release();
}

MoreGamesLayer* MoreGamesLayer::create()
{
	MoreGamesLayer* pRet = new MoreGamesLayer();
	if (pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

void MoreGamesLayer::customSetup()
{
	MoreGamesManager::sharedState()->setHasNewGames(false);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	// TODO(MoreGamesManager::getMoreGamesList): needed here; binary:
	// m_gamesList = MoreGamesManager::sharedState()->getMoreGamesList();
	// m_gamesList->retain();
	// CustomListView* listView = CustomListView::create(m_gamesList, 280.0f, 300.0f, 0, kBoomListTypeGame);
	// m_listLayer = BoomListLayer::create(listView, "RobTop Games:");
	// m_listLayer->setPosition(ccp((winSize.width - 300.0f) * 0.5f, (winSize.height - 280.0f) * 0.5f));
	// m_mainLayer->addChild(m_listLayer);
}

void MoreGamesLayer::updateListBGColor(ccColor3B color)
{
	m_listLayer->setColor(color);
}
