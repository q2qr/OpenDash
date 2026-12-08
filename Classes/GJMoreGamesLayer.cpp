#include "GJMoreGamesLayer.h"
#include "PlatformToolbox.h"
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

CCArray* GJMoreGamesLayer::getMoreGamesList()
{
	CCArray* list = CCArray::create();

	// split "mu_boom_mm" on "_" (inlined here in 1.93; MoreGamesManager is gone)
	std::string gamesString = "mu_boom_mm";
	CCArray* games = CCArray::create();
	size_t start = 0;
	size_t end = gamesString.find("_", start);
	while (true)
	{
		std::string token = gamesString.substr(start, end - start);
		if (token.length() != 0 || start != gamesString.length())
			games->addObject(CCString::create(token));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = gamesString.find("_", start);
	}

	for (unsigned int i = 0; i < games->count(); i++)
	{
		CCString* game = static_cast<CCString*>(games->objectAtIndex(i));
		std::string fileName;
		if (PlatformToolbox::isHD())
			fileName = CCString::createWithFormat("promo_%s-hd.png", game->getCString())->getCString();
		else
			fileName = CCString::createWithFormat("promo_%s.png", game->getCString())->getCString();

		// as in 1.8, the binary compares "gj" with "gj" here (always equal), so "gjl" is always left out
		if (std::string("gj") != std::string(game->getCString())
			&& !(std::string("gj") == std::string("gj") && std::string(game->getCString()) == std::string("gjl"))
			&& PlatformToolbox::doesFileExist(fileName.c_str()))
			list->addObject(game);
	}

	return list;
}

void GJMoreGamesLayer::customSetup()
{
	m_gamesList = getMoreGamesList();
	m_gamesList->retain();
	CustomListView* listView = CustomListView::create(m_gamesList, 220.0f, 356.0f, 0, kBoomListTypeGame);
	m_listLayer->addChild(listView, 6);

	if (m_gamesList->count() == 0)
	{
		CCSize winSize = CCDirector::sharedDirector()->getWinSize();
		CCLabelBMFont* label = CCLabelBMFont::create("Nothing here yet... sorry :(", "bigFont.fnt");
		label->setScale(0.6f);
		m_internalLayer->addChild(label, 10);
		label->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));
	}
}
