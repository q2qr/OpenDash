#include "MoreVideoOptionsLayer.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;
USING_NS_CC_EXT;

MoreVideoOptionsLayer::~MoreVideoOptionsLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_variables);
	CC_SAFE_RELEASE(m_values);
}

MoreVideoOptionsLayer* MoreVideoOptionsLayer::create()
{
	MoreVideoOptionsLayer* pRet = new MoreVideoOptionsLayer();
	pRet->m_page = -1;
	pRet->m_toggleCount = 0;
	pRet->m_maxPage = 0;
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool MoreVideoOptionsLayer::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setContentSize(CCSize(360.0f, 260.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Advanced Video Options", "bigFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f - 16.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.6f);

	m_controlTouchID = -1;

	m_variables = CCDictionary::create();
	m_variables->retain();
	m_values = CCDictionary::create();
	m_values->retain();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	addToggle("Smooth Fix", "0023", "Makes some assumptions that can reduce lag on fast systems. Disable if game speed becomes inconsistent.");

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), NULL, this, menu_selector(MoreVideoOptionsLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 180.0f + 5.0f, winSize.height * 0.5f + 130.0f - 5.0f)));

	m_prevButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), NULL, this, menu_selector(MoreVideoOptionsLayer::onPrevPage));
	m_buttonMenu->addChild(m_prevButton);
	m_prevButton->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, winSize.height * 0.5f)));

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	m_nextButton = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(MoreVideoOptionsLayer::onNextPage));
	m_buttonMenu->addChild(m_nextButton);
	m_nextButton->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenRight() - 24.0f, winSize.height * 0.5f)));

	goToPage(0);
	return true;
}

void MoreVideoOptionsLayer::addToggle(const char* name, const char* gameVariable, const char* info)
{
	int page = 0;
	float pageF = floorf((float)(m_toggleCount++ / 10));
	if (pageF > 0.0f)
		page = (int)pageF;
	m_maxPage = MAX(m_maxPage, page);

	int tag = atoi(gameVariable);
	bool enabled = GameManager::sharedState()->getGameVariable(gameVariable);
	m_variables->setObject(CCString::create(gameVariable), tag);

	CCPoint pos = nextPosition(page);
	CCLayer* layer = layerForPage(page);

	CCMenuItemToggler* toggler = GameToolbox::createToggleButton(name, menu_selector(MoreVideoOptionsLayer::onToggle), enabled, m_buttonMenu,
		pos, this, layer, 0.8f, 0.5f, 110.0f, CCPoint(8.0f, 0.0f), "bigFont.fnt", false, 0);
	toggler->setTag(tag);
	toggler->setSizeMult(1.0f);

	incrementCountForPage(page);
	CCArray* objects = objectsForPage(page);
	objects->addObject(toggler);
	toggler->setVisible(false);
	layer->setVisible(false);

	if (info)
	{
		m_values->setObject(CCString::create(info), infoKey(tag));

		CCSprite* infoSpr = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
		infoSpr->setScale(0.5f);
		CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(infoSpr, NULL, this, menu_selector(MoreVideoOptionsLayer::onInfo));
		infoBtn->setSizeMult(2.0f);
		infoBtn->setTag(tag);
		m_buttonMenu->addChild(infoBtn);
		infoBtn->setPosition(toggler->getPosition() + CCPoint(-18.0f, 16.0f));
		objects->addObject(infoBtn);
		infoBtn->setVisible(false);
	}
}

CCPoint MoreVideoOptionsLayer::nextPosition(int page)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint left(winSize.width * 0.5f - 135.0f, winSize.height * 0.5f + 60.0f);
	CCPoint right(winSize.width * 0.5f + 35.0f, left.y);

	int count = countForPage(page);
	CCPoint pos = ((count + 1) & 1) ? left : right;
	if (count + 1 > 2)
		pos.y -= (int)floorf(count * 0.5f) * 48;
	return pos;
}

const char* MoreVideoOptionsLayer::pageKey(int page)
{
	return CCString::createWithFormat("page_%i", page)->getCString();
}

int MoreVideoOptionsLayer::countForPage(int page)
{
	return m_values->valueForKey(pageKey(page))->intValue();
}

void MoreVideoOptionsLayer::incrementCountForPage(int page)
{
	int count = countForPage(page) + 1;
	m_values->setObject(CCString::createWithFormat("%i", count), pageKey(page));
}

const char* MoreVideoOptionsLayer::objectKey(int page)
{
	return CCString::createWithFormat("object_%i", page)->getCString();
}

CCArray* MoreVideoOptionsLayer::objectsForPage(int page)
{
	CCArray* objects = (CCArray*)m_values->objectForKey(objectKey(page));
	if (!objects)
	{
		objects = CCArray::create();
		m_values->setObject(objects, objectKey(page));
	}
	return objects;
}

const char* MoreVideoOptionsLayer::layerKey(int page)
{
	return CCString::createWithFormat("layer_%i", page)->getCString();
}

CCLayer* MoreVideoOptionsLayer::layerForPage(int page)
{
	CCLayer* layer = (CCLayer*)m_values->objectForKey(layerKey(page));
	if (!layer)
	{
		layer = CCLayer::create();
		m_internalLayer->addChild(layer);
		m_values->setObject(layer, layerKey(page));
	}
	return layer;
}

const char* MoreVideoOptionsLayer::infoKey(int tag)
{
	return CCString::createWithFormat("info_%i", tag)->getCString();
}

void MoreVideoOptionsLayer::onInfo(CCObject* sender)
{
	const char* text = m_values->valueForKey(infoKey(((CCNode*)sender)->getTag()))->getCString();
	FLAlertLayer::create(NULL, "Info", text, "OK", NULL, 300.0f)->show();
}

void MoreVideoOptionsLayer::goToPage(int page)
{
	if (m_maxPage < page)
		page = 0;
	if (page < 0)
		page = m_maxPage;
	if (m_page == page)
		return;

	CCArray* objects = (CCArray*)m_values->objectForKey(objectKey(m_page));
	if (objects)
	{
		for (unsigned int i = 0; i < objects->count(); i++)
			((CCNode*)objects->objectAtIndex(i))->setVisible(false);
	}
	CCNode* layer = (CCNode*)m_values->objectForKey(layerKey(m_page));
	if (layer)
		layer->setVisible(false);

	objects = (CCArray*)m_values->objectForKey(objectKey(page));
	if (objects)
	{
		for (unsigned int i = 0; i < objects->count(); i++)
			((CCNode*)objects->objectAtIndex(i))->setVisible(true);
	}
	layer = (CCNode*)m_values->objectForKey(layerKey(page));
	if (layer)
		layer->setVisible(true);

	m_page = page;
	m_prevButton->setVisible(page > 0);
	m_nextButton->setVisible(m_page < m_maxPage);
}
void MoreVideoOptionsLayer::onPrevPage(CCObject* sender)
{
	goToPage(m_page - 1);
}

void MoreVideoOptionsLayer::onNextPage(CCObject* sender)
{
	goToPage(m_page + 1);
}

void MoreVideoOptionsLayer::onToggle(CCObject* sender)
{
	CCString* key = (CCString*)m_variables->objectForKey(((CCNode*)sender)->getTag());
	if (!key)
		return;

	GameManager::sharedState()->toggleGameVariable(key->getCString());

	if (std::string("0028") == key->getCString())
		PlatformToolbox::toggleMouseControl(!GameManager::sharedState()->getGameVariable("0028"));
	else if (std::string("0030") == key->getCString())
		PlatformToolbox::toggleVerticalSync(GameManager::sharedState()->getGameVariable("0030"));
	else if (std::string("0031") == key->getCString())
		PlatformToolbox::toggleCallGLFinish(GameManager::sharedState()->getGameVariable("0031"));
	else if (std::string("0032") == key->getCString())
		PlatformToolbox::toggleForceTimer(GameManager::sharedState()->getGameVariable("0032"));
	else if (std::string("0023") == key->getCString())
		PlatformToolbox::toggleSmoothFix(GameManager::sharedState()->getGameVariable("0023"));
}

void MoreVideoOptionsLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void MoreVideoOptionsLayer::keyBackClicked()
{
	onClose(NULL);
}
