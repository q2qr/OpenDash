#include "TutorialLayer.h"
#include "TextArea.h"
#include "AppDelegate.h"

#include "ButtonSprite.h"
USING_NS_CC;

TutorialLayer::TutorialLayer()
{
	m_pageLayer = NULL;
	m_currentPage = 0;
	m_nextBtn = NULL;
	m_exitBtn = NULL;
}

TutorialLayer* TutorialLayer::create()
{
	TutorialLayer* pRet = new TutorialLayer();
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool TutorialLayer::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	this->addChild(m_internalLayer);

	m_pageLayer = CCLayer::create();
	m_internalLayer->addChild(m_pageLayer);

	extension::CCScale9Sprite* bg = extension::CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(420.0f, 260.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("How to play", "bigFont.fnt");
	m_internalLayer->addChild(title, 20);
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f - 25.0f));
	if (title->getContentSize().width > 300.0f)
		title->setScale(300.0f / title->getContentSize().width);

	m_controlTouchID = -1;

	CCSprite* closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(closeSpr, NULL, this, menu_selector(TutorialLayer::onClose));
	closeBtn->setSizeMult(2.0f);

	m_buttonMenu = CCMenu::create(closeBtn, NULL);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f - 210.0f + 10.0f, winSize.height * 0.5f + 130.0f - 10.0f));
	m_internalLayer->addChild(m_buttonMenu, 10);

	ButtonSprite* nextSpr = ButtonSprite::create("Next", 220, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 40.0f);
	m_nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(TutorialLayer::onNext));
	m_buttonMenu->addChild(m_nextBtn);

	ButtonSprite* exitSpr = ButtonSprite::create("Exit", 220, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 40.0f);
	m_exitBtn = CCMenuItemSpriteExtra::create(exitSpr, NULL, this, menu_selector(TutorialLayer::onClose));
	m_buttonMenu->addChild(m_exitBtn);

	m_nextBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 210.0f - 52.0f, winSize.height * 0.5f - 130.0f + 50.0f)));
	m_exitBtn->setPosition(m_nextBtn->getPosition());
	m_exitBtn->setVisible(false);

	m_currentPage = 0;
	this->loadPage(1);
	return true;
}

void TutorialLayer::removeTutorialTexture()
{
	if (m_currentPage)
	{
		const char* name = CCString::createWithFormat("tutorial_%02d.png", m_currentPage)->getCString();
		CCTextureCache::sharedTextureCache()->removeTextureForKey(name);
	}
}

void TutorialLayer::onClose(CCObject* sender)
{
	this->setKeypadEnabled(false);
	m_pageLayer->removeAllChildrenWithCleanup(true);
	this->removeFromParentAndCleanup(true);
	this->removeTutorialTexture();
}

void TutorialLayer::keyBackClicked()
{
	this->onClose(NULL);
}

void TutorialLayer::loadPage(int page)
{
	m_pageLayer->removeAllChildrenWithCleanup(true);
	this->removeTutorialTexture();
	m_currentPage = page;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* image = CCSprite::create(CCString::createWithFormat("tutorial_%02d.png", page)->getCString());
	image->setAnchorPoint(ccp(0.0f, 0.0f));
	// 2.011 (AppDelegate vtable 0x5c)
	if (AppDelegate::get()->getEnableFPSTricks())
		image->setScale(2.0f);
	m_pageLayer->addChild(image);
	image->setPosition(ccp(winSize.width * 0.5f - 210.0f + 10.0f, winSize.height * 0.5f - 130.0f + 10.0f));


	std::string text = "";
	float offsetY = 0.0f;
	float scale = 0.7f;
	float lineHeight = 40.0f;

	switch (page)
	{
	case 1:
		text = "<cg>Tap</c> the screen to jump.\n<cg>Hold</c> down to keep jumping.";
		break;
	case 2:
		text = "<cg>Hold</c> to fly up.\n<cg>Release</c> to fly down.";
		break;
	case 3:
		text = "You can enter <cl>practice mode</c> from the pause menu.\nPractice mode lets you place <cg>checkpoints</c>.";
		offsetY = -13.0f;
		scale = 0.6f;
		lineHeight = 40.0f;
		break;
	case 4:
		text = "You can place checkpoints manually, or use the auto-checkpoint feature.\nTap the delete button to remove your last checkpoint.";
		offsetY = -13.0f;
		scale = 0.55f;
		lineHeight = 45.0f;
		break;
	case 5:
		text = "<cy>Jump rings</c> activate when you are on top of them.\n<cg>Tap</c> while touching a ring to perform a ring jump.";
		offsetY = -13.0f;
		scale = 0.6f;
		lineHeight = 40.0f;
		break;
	default:
		break;
	}

	TextArea* textArea = TextArea::create(text, "bigFont.fnt", 1.0f, 400.0f / scale, ccp(0.5f, 1.0f), lineHeight, false);
	textArea->setScale(scale);
	m_pageLayer->addChild(textArea);
	textArea->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f - 75.0f + offsetY));

	if (m_currentPage > 4)
	{
		m_nextBtn->setVisible(false);
		m_nextBtn->setEnabled(false);
		m_exitBtn->setVisible(true);
		m_exitBtn->setEnabled(true);
	}
	else
	{
		m_nextBtn->setVisible(true);
		m_nextBtn->setEnabled(true);
		m_exitBtn->setVisible(false);
		m_exitBtn->setEnabled(false);
	}
}

void TutorialLayer::onNext(CCObject* sender)
{
	if (m_currentPage > 4)
		this->onClose(NULL);
	else
		this->loadPage(m_currentPage + 1);
}
