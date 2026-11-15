#include "SongInfoLayer.h"
#include "SongObject.h"
#include "LevelTools.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

SongInfoLayer::SongInfoLayer()
{
	m_songObject = nullptr;
}

SongInfoLayer::~SongInfoLayer()
{
	CC_SAFE_RELEASE(m_songObject);
}

SongInfoLayer* SongInfoLayer::create(SongObject* songObject)
{
	SongInfoLayer* pRet = new SongInfoLayer();
	if (pRet && pRet->init(songObject))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

bool SongInfoLayer::init(SongObject* songObject)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_songObject = songObject;
	songObject->retain();
	int artist = LevelTools::artistForAudio(m_songObject->getAudioTrack());

	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(420, 260));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create(LevelTools::getAudioTitle(songObject->getAudioTrack()), "bigFont.fnt");
	m_internalLayer->addChild(title, 20);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f - 40.0f));
	if (title->getContentSize().width > 300.0f)
		title->setScale(300.0f / title->getContentSize().width);

	CCLabelBMFont* artistLabel = CCLabelBMFont::create(CCString::createWithFormat("By %s", LevelTools::nameForArtist(artist))->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(artistLabel, 20);
	artistLabel->setPosition(CCPoint(winSize.width * 0.5f, title->getPosition().y - 30.0f));
	if (artistLabel->getContentSize().width > 300.0f)
		artistLabel->setScale(300.0f / artistLabel->getContentSize().width);
	artistLabel->setScale(artistLabel->getScale() > 0.8f ? 0.8f : artistLabel->getScale());

	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(SongInfoLayer::onClose));
	closeBtn->setSizeMult(2.0f);
	m_buttonMenu = CCMenu::create(closeBtn, nullptr);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f - 210.0f + 10.0f, winSize.height * 0.5f + 130.0f - 10.0f));
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCMenuItemSpriteExtra* downloadBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Download Soundtrack", 220, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 30.0f), nullptr, this, menu_selector(SongInfoLayer::onDownload));
	m_buttonMenu->addChild(downloadBtn);
	downloadBtn->setPosition(m_buttonMenu->convertToNodeSpace(artistLabel->getPosition() + CCPoint(0.0f, -50.0f)));

	CCLabelBMFont* moreLabel = CCLabelBMFont::create(CCString::createWithFormat("More By %s", LevelTools::nameForArtist(artist))->getCString(), "bigFont.fnt");
	m_internalLayer->addChild(moreLabel, 20);
	moreLabel->setPosition(artistLabel->getPosition() + CCPoint(0.0f, -110.0f));
	moreLabel->setScale(0.5f);

	CCArray* buttons = CCArray::create();

	if (LevelTools::ngURLForArtist(artist))
	{
		CCMenuItemSpriteExtra* ngBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Newgrounds", 80, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 30.0f), nullptr, this, menu_selector(SongInfoLayer::onNG));
		m_buttonMenu->addChild(ngBtn);
		buttons->addObject(ngBtn);
	}

	if (LevelTools::ytURLForArtist(artist))
	{
		CCMenuItemSpriteExtra* ytBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("YouTube", 80, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 30.0f), nullptr, this, menu_selector(SongInfoLayer::onYT));
		m_buttonMenu->addChild(ytBtn);
		buttons->addObject(ytBtn);
	}

	if (LevelTools::fbURLForArtist(artist))
	{
		CCMenuItemSpriteExtra* fbBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Facebook", 80, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 30.0f), nullptr, this, menu_selector(SongInfoLayer::onFB));
		m_buttonMenu->addChild(fbBtn);
		buttons->addObject(fbBtn);
	}

	if (buttons->count() != 0)
		GameToolbox::alignItemsHorisontally(buttons, 20.0f, m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 130.0f + 40.0f)));

	return true;
}

void SongInfoLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void SongInfoLayer::keyBackClicked()
{
	onClose(nullptr);
}

void SongInfoLayer::onFB(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL(LevelTools::fbURLForArtist(LevelTools::artistForAudio(m_songObject->getAudioTrack())));
}

void SongInfoLayer::onYT(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL(LevelTools::ytURLForArtist(LevelTools::artistForAudio(m_songObject->getAudioTrack())));
}

void SongInfoLayer::onNG(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL(LevelTools::ngURLForArtist(LevelTools::artistForAudio(m_songObject->getAudioTrack())));
}

void SongInfoLayer::onDownload(CCObject* sender)
{
	CCApplication::sharedApplication()->openURL(LevelTools::urlForAudio(m_songObject->getAudioTrack()));
}
