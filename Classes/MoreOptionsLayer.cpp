#include "MoreOptionsLayer.h"
#include "KeybindingsLayer.h"
#include "GJSongBrowser.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "GooglePlayManager.h"
#include "PlatformToolbox.h"
#include "FMODAudioEngine.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;
USING_NS_CC_EXT;

MoreOptionsLayer::~MoreOptionsLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_variables);
	CC_SAFE_RELEASE(m_values);
	if (GooglePlayManager::sharedState()->getDelegate() == this)
		GooglePlayManager::sharedState()->setDelegate(NULL);
}

MoreOptionsLayer* MoreOptionsLayer::create()
{
	MoreOptionsLayer* pRet = new MoreOptionsLayer();
	pRet->m_page = -1;
	pRet->m_toggleCount = 0;
	pRet->m_maxPage = 0;
	pRet->m_gpSignInButton = NULL;
	pRet->m_gpSignOutButton = NULL;
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool MoreOptionsLayer::init()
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
	bg->setContentSize(CCSize(400.0f, 280.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Options", "bigFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 140.0f - 16.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.8f);

	m_controlTouchID = -1;

	m_variables = CCDictionary::create();
	m_variables->retain();
	m_values = CCDictionary::create();
	m_values->retain();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	addToggle("Auto-Retry", "0026", NULL);
	addToggle("Auto-Checkpoints", "0027", "Automatically place checkpoints while in practice mode.");
	addToggle("Load songs to memory", "0019", "Songs are loaded into memory before playing. Increases load time but can improve performance.");
	addToggle("Smooth Fix", "0023", "Makes some optimizations that can reduce lag. Disable if game speed becomes inconsistent.");
	addToggle("Disable explosion shake", "0014", NULL);
	addToggle("Flip pause button", "0015", NULL);
	addToggle("Show Percentage", "0040", "Show the current percentage next to the progress bar.");
	addToggle("Increase max levels", "0042", "Increases the maximum saved levels from 20 to 100");
	addToggle("Increased Max Undo/Redo", "0013", "Increases undo limit in the level editor from 200 to 1000.");
	addToggle("Flip 2-Player Controls", "0010", "Flip which side controls which player during 2-player dual mode.");
	addToggle("Always Limit Controls", "0011", "Player 1 controls are limited to one side even when dual mode is inactive.");
	addToggle("No song limit", "0018", "Custom songs are no longer auto-removed to save space.");

	addToggle("Higher audio quality", "0022", "Switches samplerate from 24000 to 44100");

	CCArray* lastPage = objectsForPage(m_maxPage);

	CCMenuItemSpriteExtra* songsBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_savedSongsBtn_001.png"), NULL, this, menu_selector(MoreOptionsLayer::onSongBrowser));
	songsBtn->setSizeMult(1.2f);
	m_buttonMenu->addChild(songsBtn);
	songsBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 200.0f - 36.0f, winSize.height * 0.5f - 140.0f + 36.0f + 2.0f)));
	lastPage->addObject(songsBtn);
	songsBtn->setVisible(false);

	GooglePlayManager::sharedState()->setDelegate(this);

	m_gpSignInButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("gplusSignIn_001.png"), NULL, this, menu_selector(MoreOptionsLayer::onGPSignIn));
	m_gpSignOutButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("gplusSignOut_001.png"), NULL, this, menu_selector(MoreOptionsLayer::onGPSignOut));
	m_buttonMenu->addChild(m_gpSignInButton);
	m_buttonMenu->addChild(m_gpSignOutButton);
	m_gpSignInButton->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 200.0f - 54.0f, winSize.height * 0.5f + 140.0f - 23.0f)));
	m_gpSignOutButton->setPosition(m_gpSignInButton->getPosition());
	toggleGP();

	CCPoint offsetPos(winSize.width * 0.5f - 200.0f + 75.0f, winSize.height * 0.5f - 140.0f + 35.0f);

	CCLabelBMFont* offsetLabel = CCLabelBMFont::create("Music Offset (MS)", "bigFont.fnt");
	offsetLabel->setScale(0.4f);
	offsetLabel->setPosition(offsetPos + CCPoint(0.0f, 25.0f));
	m_internalLayer->addChild(offsetLabel);
	lastPage->addObject(offsetLabel);
	offsetLabel->setVisible(false);

	CCScale9Sprite* offsetBg = CCScale9Sprite::create("square02_small.png", CCRect(0.0f, 0.0f, 40.0f, 40.0f));
	offsetBg->setOpacity(100);
	offsetBg->setContentSize(CCSize(100.0f, 30.0f));
	m_internalLayer->addChild(offsetBg, -1);
	offsetBg->setPosition(offsetPos);
	lastPage->addObject(offsetBg);
	offsetBg->setVisible(false);

	m_offsetInput = CCTextInputNode::create(100.0f, 50.0f, "Offset", "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(m_offsetInput, 20);
	m_offsetInput->setDelegate(this);
	m_offsetInput->setPosition(offsetPos);
	m_offsetInput->setMaxLabelScale(0.7f);
	m_offsetInput->setMaxLabelWidth(200.0f);
	m_offsetInput->getTextField()->setVisible(false);
	m_offsetInput->setCharLimit(4);
	m_offsetInput->setAllowedChars("0123456789-");
	m_offsetInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_offsetInput->setLabelPlaceholderScale(0.5f);
	lastPage->addObject(m_offsetInput);
	m_offsetInput->setVisible(false);

	if (FMODAudioEngine::sharedEngine()->getTimeOffset() != 0)
		m_offsetInput->setString(CCString::createWithFormat("%i", FMODAudioEngine::sharedEngine()->getTimeOffset())->getCString());

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), NULL, this, menu_selector(MoreOptionsLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 200.0f + 5.0f, winSize.height * 0.5f + 140.0f - 5.0f)));

	m_prevButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), NULL, this, menu_selector(MoreOptionsLayer::onPrevPage));
	m_buttonMenu->addChild(m_prevButton);
	m_prevButton->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 20.0f, winSize.height * 0.5f)));
	m_prevButton->setSizeMult(1.5f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	m_nextButton = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(MoreOptionsLayer::onNextPage));
	m_buttonMenu->addChild(m_nextButton);
	m_nextButton->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(CCDirector::sharedDirector()->getScreenRight() - 20.0f, winSize.height * 0.5f)));
	m_nextButton->setSizeMult(1.5f);

	goToPage(0);
	return true;
}

void MoreOptionsLayer::addToggle(const char* name, const char* gameVariable, const char* info)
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

	CCMenuItemToggler* toggler = GameToolbox::createToggleButton(name, menu_selector(MoreOptionsLayer::onToggle), enabled, m_buttonMenu,
		pos, this, layer, 0.8f, 0.5f, 130.0f, CCPoint(8.0f, 0.0f), "bigFont.fnt", false, 0);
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
		CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(infoSpr, NULL, this, menu_selector(MoreOptionsLayer::onInfo));
		infoBtn->setSizeMult(2.0f);
		infoBtn->setTag(tag);
		m_buttonMenu->addChild(infoBtn);
		infoBtn->setPosition(toggler->getPosition() + CCPoint(-18.0f, 16.0f));
		objects->addObject(infoBtn);
		infoBtn->setVisible(false);
	}
}

CCPoint MoreOptionsLayer::nextPosition(int page)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint left(winSize.width * 0.5f - 160.0f, winSize.height * 0.5f + 80.0f);
	CCPoint right(winSize.width * 0.5f + 32.0f, left.y);

	int count = countForPage(page);
	CCPoint pos = ((count + 1) & 1) ? left : right;
	if (count + 1 > 2)
		pos.y -= (int)floorf(count * 0.5f) * 48;
	return pos;
}

const char* MoreOptionsLayer::pageKey(int page)
{
	return CCString::createWithFormat("page_%i", page)->getCString();
}

int MoreOptionsLayer::countForPage(int page)
{
	return m_values->valueForKey(pageKey(page))->intValue();
}

void MoreOptionsLayer::incrementCountForPage(int page)
{
	int count = countForPage(page) + 1;
	m_values->setObject(CCString::createWithFormat("%i", count), pageKey(page));
}

const char* MoreOptionsLayer::objectKey(int page)
{
	return CCString::createWithFormat("object_%i", page)->getCString();
}

CCArray* MoreOptionsLayer::objectsForPage(int page)
{
	CCArray* objects = (CCArray*)m_values->objectForKey(objectKey(page));
	if (!objects)
	{
		objects = CCArray::create();
		m_values->setObject(objects, objectKey(page));
	}
	return objects;
}

const char* MoreOptionsLayer::layerKey(int page)
{
	return CCString::createWithFormat("layer_%i", page)->getCString();
}

CCLayer* MoreOptionsLayer::layerForPage(int page)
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

const char* MoreOptionsLayer::infoKey(int tag)
{
	return CCString::createWithFormat("info_%i", tag)->getCString();
}

void MoreOptionsLayer::onInfo(CCObject* sender)
{
	const char* text = m_values->valueForKey(infoKey(((CCNode*)sender)->getTag()))->getCString();
	FLAlertLayer::create(NULL, "Info", text, "OK", NULL, 300.0f)->show();
}

void MoreOptionsLayer::goToPage(int page)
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
	m_offsetInput->setTouchEnabled(m_offsetInput->isVisible());
}

void MoreOptionsLayer::onPrevPage(CCObject* sender)
{
	goToPage(m_page - 1);
}

void MoreOptionsLayer::onNextPage(CCObject* sender)
{
	goToPage(m_page + 1);
}

void MoreOptionsLayer::onToggle(CCObject* sender)
{
	CCString* key = (CCString*)m_variables->objectForKey(((CCNode*)sender)->getTag());
	if (!key)
		return;

	GameManager::sharedState()->toggleGameVariable(key->getCString());

	if (std::string("0028") == key->getCString())
		PlatformToolbox::toggleMouseControl(!GameManager::sharedState()->getGameVariable("0028"));
	else if (std::string("0023") == key->getCString())
		PlatformToolbox::toggleSmoothFix(GameManager::sharedState()->getGameVariable("0023"));
	else if (std::string("0031") == key->getCString())
		PlatformToolbox::toggleCallGLFinish(GameManager::sharedState()->getGameVariable("0031"));
	else if (std::string("0032") == key->getCString())
		PlatformToolbox::toggleForceTimer(GameManager::sharedState()->getGameVariable("0032"));
	else if (std::string("0034") == key->getCString())
	{
		if (GameManager::sharedState()->getGameVariable("0034"))
			PlatformToolbox::activateGameCenter();
	}
}

void MoreOptionsLayer::onSongBrowser(CCObject* sender)
{
	GJSongBrowser* browser = GJSongBrowser::create(NULL);
	CCDirector::sharedDirector()->getRunningScene()->addChild(browser, 106);
	browser->showLayer(false);
}

void MoreOptionsLayer::onKeybindings(CCObject* sender)
{
	KeybindingsLayer::create()->show();
}

void MoreOptionsLayer::toggleGP()
{
	bool signedIn = PlatformToolbox::isSignedInGooglePlay();
	m_gpSignInButton->setVisible(!signedIn);
	m_gpSignOutButton->setVisible(signedIn);
}

void MoreOptionsLayer::googlePlaySignedIn()
{
	toggleGP();
}

void MoreOptionsLayer::onGPSignIn(CCObject* sender)
{
	if (!PlatformToolbox::isSignedInGooglePlay())
		PlatformToolbox::signInGooglePlay();
	else
		toggleGP();
}

void MoreOptionsLayer::onGPSignOut(CCObject* sender)
{
	if (PlatformToolbox::isSignedInGooglePlay())
	{
		PlatformToolbox::signOutGooglePlay();
		GameManager::sharedState()->setDidSyncAchievements(false);
		m_gpSignInButton->setVisible(true);
		m_gpSignOutButton->setVisible(false);
	}
	else
	{
		toggleGP();
	}
}

void MoreOptionsLayer::textInputShouldOffset(CCTextInputNode* input, float offset)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0.0f, offset)));
}

void MoreOptionsLayer::textInputReturn(CCTextInputNode* input)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, CCPoint(0.0f, 0.0f)));
}

void MoreOptionsLayer::onClose(CCObject* sender)
{
	m_offsetInput->onClickTrackNode(false);
	FMODAudioEngine::sharedEngine()->setTimeOffset(atoi(m_offsetInput->getString().c_str()));
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void MoreOptionsLayer::keyBackClicked()
{
	onClose(NULL);
}
