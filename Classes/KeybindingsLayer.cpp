#include "KeybindingsLayer.h"
#include "GameManager.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

KeybindingsLayer::~KeybindingsLayer()
{
	CC_SAFE_RELEASE(m_variables);
	CC_SAFE_RELEASE(m_values);
}

KeybindingsLayer* KeybindingsLayer::create()
{
	KeybindingsLayer* pRet = new KeybindingsLayer();
	pRet->m_page = -1;
	pRet->m_pairCount = 0;
	pRet->m_maxPage = 0;
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool KeybindingsLayer::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setContentSize(CCSize(420.0f, 280.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Key Bindings", "bigFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 140.0f - 16.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.8f);

	CCLabelBMFont* note = CCLabelBMFont::create("(Customizing key bindings is not yet supported)", "goldFont.fnt");
	note->setPosition(title->getPosition() + CCPoint(0.0f, -20.0f));
	m_internalLayer->addChild(note);
	note->setScale(0.6f);

	m_controlTouchID = -1;

	m_variables = CCDictionary::create();
	m_variables->retain();
	m_values = CCDictionary::create();
	m_values->retain();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	addKeyPair("Gameplay Keys", " ")->setColor(ccGRAY);
	addKeyPair("Jump", "Space / Up");
	addKeyPair("Pause", "Escape");
	addKeyPair("Place Checkpoint", "Z");
	addKeyPair("Delete Checkpoint", "X");

	m_pairCount = 7;
	addKeyPair("Editor Keys", " ")->setColor(ccGRAY);
	addKeyPair("Build Mode", "1");
	addKeyPair("Edit Mode", "2");
	addKeyPair("Delete Mode", "3");
	addKeyPair("Swipe Modifier", "Shift");
	addKeyPair("Move Modifier", "Space");
	addKeyPair("Rotate CCW", "Q");
	addKeyPair("Rotate CW", "E");
	addKeyPair("Flip X", "Alt + Q");
	addKeyPair("Flip Y", "Alt + E");
	addKeyPair("Delete selected", "Delete");
	addKeyPair("Undo", "Ctrl + Z");
	addKeyPair("Redo", "Ctrl + Shift + Z");
	addKeyPair("Deselect", "Alt + D");
	addKeyPair("Copy", "Ctrl + C");
	addKeyPair("Paste", "Ctrl + V");
	addKeyPair("Duplicate", "Ctrl + D");
	addKeyPair("Rotate", "R");
	addKeyPair("Free Move", "F");
	addKeyPair("Swipe", "T");
	addKeyPair("Snap", "G");
	addKeyPair("Playtest", "Enter");
	addKeyPair("Playback music", "Ctrl + Enter");
	addKeyPair("Previous Build Tab", "F1");
	addKeyPair("Next Build Tab", "F2");
	addKeyPair("Next Group", "Arrow Right");
	addKeyPair("Previous Group", "Arrow Left");
	addKeyPair("Object Left", "A");
	addKeyPair("Object Right", "D");
	addKeyPair("Object Up", "W");
	addKeyPair("Object Down", "S");
	addKeyPair("Object Left small", "Shift + A");
	addKeyPair("Object Right small", "Shift + D");
	addKeyPair("Object Up small", "Shift + W");
	addKeyPair("Object Down small", "Shift + S");

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), NULL, this, menu_selector(KeybindingsLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 210.0f + 5.0f, winSize.height * 0.5f + 140.0f - 5.0f)));

	m_prevButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), NULL, this, menu_selector(KeybindingsLayer::onPrevPage));
	m_buttonMenu->addChild(m_prevButton);
	m_prevButton->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, winSize.height * 0.5f)));

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	m_nextButton = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(KeybindingsLayer::onNextPage));
	m_buttonMenu->addChild(m_nextButton);
	m_nextButton->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenRight() - 24.0f, winSize.height * 0.5f)));

	goToPage(0);
	return true;
}

CCLabelBMFont* KeybindingsLayer::addKeyPair(const char* name, const char* key)
{
	int page = 0;
	float pageF = floorf((float)(m_pairCount++ / 7));
	if (pageF > 0.0f)
		page = (int)pageF;
	m_maxPage = MAX(m_maxPage, page);

	CCLayer* layer = layerForPage(page);
	CCPoint pos = nextPosition(page);

	CCLayerColor* row = CCLayerColor::create(ccc4(0, 0, 0, (m_pairCount & 1) ? 100 : 50), 360.0f, 30.0f);
	layer->addChild(row, -1);
	row->setPosition(pos + CCPoint(-180.0f, -15.0f));

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(name, "bigFont.fnt");
	nameLabel->setAnchorPoint(CCPoint(0.0f, 0.5f));
	layer->addChild(nameLabel);
	nameLabel->setPosition(pos + CCPoint(-170.0f, 0.0f));
	nameLabel->limitLabelWidth(260.0f, 0.5f, 0.0f);

	CCLabelBMFont* keyLabel = CCLabelBMFont::create(key, "goldFont.fnt");
	keyLabel->setAnchorPoint(CCPoint(1.0f, 0.5f));
	layer->addChild(keyLabel);
	keyLabel->setPosition(pos + CCPoint(170.0f, 0.0f));
	keyLabel->limitLabelWidth(100.0f, 0.6f, 0.0f);

	incrementCountForPage(page);
	return nameLabel;
}

CCPoint KeybindingsLayer::nextPosition(int page)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint pos(winSize.width * 0.5f, winSize.height * 0.5f + 100.0f);
	pos.y -= (countForPage(page) + 1) * 30;
	return pos;
}

const char* KeybindingsLayer::pageKey(int page)
{
	return CCString::createWithFormat("page_%i", page)->getCString();
}

int KeybindingsLayer::countForPage(int page)
{
	return m_values->valueForKey(pageKey(page))->intValue();
}

void KeybindingsLayer::incrementCountForPage(int page)
{
	int count = countForPage(page) + 1;
	m_values->setObject(CCString::createWithFormat("%i", count), pageKey(page));
}

const char* KeybindingsLayer::objectKey(int page)
{
	return CCString::createWithFormat("object_%i", page)->getCString();
}

CCArray* KeybindingsLayer::objectsForPage(int page)
{
	CCArray* objects = (CCArray*)m_values->objectForKey(objectKey(page));
	if (!objects)
	{
		objects = CCArray::create();
		m_values->setObject(objects, objectKey(page));
	}
	return objects;
}

const char* KeybindingsLayer::layerKey(int page)
{
	return CCString::createWithFormat("layer_%i", page)->getCString();
}

CCLayer* KeybindingsLayer::layerForPage(int page)
{
	CCLayer* layer = (CCLayer*)m_values->objectForKey(layerKey(page));
	if (!layer)
	{
		layer = CCLayer::create();
		m_internalLayer->addChild(layer);
		m_values->setObject(layer, layerKey(page));
		layer->setVisible(false);
	}
	return layer;
}

const char* KeybindingsLayer::infoKey(int tag)
{
	return CCString::createWithFormat("info_%i", tag)->getCString();
}

void KeybindingsLayer::goToPage(int page)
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

void KeybindingsLayer::onPrevPage(CCObject* sender)
{
	goToPage(m_page - 1);
}

void KeybindingsLayer::onNextPage(CCObject* sender)
{
	goToPage(m_page + 1);
}

void KeybindingsLayer::onToggle(CCObject* sender)
{
	CCString* key = (CCString*)m_variables->objectForKey(((CCNode*)sender)->getTag());
	if (!key)
		return;
	GameManager::sharedState()->toggleGameVariable(key->getCString());
}

void KeybindingsLayer::onInfo(CCObject* sender)
{
	const char* text = m_values->valueForKey(infoKey(((CCNode*)sender)->getTag()))->getCString();
	FLAlertLayer::create(NULL, "Info", text, "OK", NULL, 300.0f)->show();
}

void KeybindingsLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void KeybindingsLayer::keyBackClicked()
{
	onClose(NULL);
}
