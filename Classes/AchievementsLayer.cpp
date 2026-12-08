#include "AchievementsLayer.h"
#include "AchievementManager.h"
#include "CustomListView.h"
#include "PlatformToolbox.h"
#include "GameToolbox.h"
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
	bool controller = PlatformToolbox::isControllerConnected();
	CCMenu* menu = CCMenu::create();
	float centerY = winSize.height * 0.5f;

	m_prevPageButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(controller ? "controllerBtn_DPad_Left_001.png" : "GJ_arrow_01_001.png"), NULL, this, menu_selector(AchievementsLayer::onPrevPage));
	menu->addChild(m_prevPageButton);
	m_prevPageButton->setPosition(menu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, centerY)));

	CCSprite* nextSprite;
	if (controller) {
		nextSprite = CCSprite::createWithSpriteFrameName("controllerBtn_DPad_Right_001.png");
	} else {
		nextSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
		nextSprite->setFlipX(true);
	}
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

	if (controller)
		GameToolbox::addRThumbScrollButton(m_internalLayer);
}

void AchievementsLayer::keyDown(enumKeyCodes key)
{
	switch (key) {
	case KEY_Right:
	case 0x3f6: // controller DPad right
		if (m_nextPageButton->isVisible())
			onNextPage(nullptr);
		break;
	case KEY_Left:
	case 0x3f5: // controller DPad left
		if (m_prevPageButton->isVisible())
			onPrevPage(nullptr);
		break;
	default:
		CCLayer::keyDown(key);
		break;
	}
}

void AchievementsLayer::loadPage(int page)
{
	m_currentPage = page;
	m_prevPageButton->setVisible(page > 0);

	CCArray* achievements = AchievementManager::sharedState()->getAllAchievements();

	// hidden unless earned
	const char* hidden[] = { "geometry.ach.steam01", "geometry.ach.steam02" };
	for (int h = 0; h < 2; h++) {
		if (AchievementManager::sharedState()->isAchievementEarned(hidden[h]))
			continue;
		for (unsigned int i = 0; i < achievements->count(); i++) {
			CCDictionary* dict = static_cast<CCDictionary*>(achievements->objectAtIndex(i));
			if (std::string(dict->valueForKey("identifier")->getCString()) == hidden[h]) {
				achievements->removeObjectAtIndex(i, true);
				break;
			}
		}
	}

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
