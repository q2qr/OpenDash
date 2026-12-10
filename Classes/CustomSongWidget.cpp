#include "CustomSongWidget.h"
#include "SongInfoObject.h"
#include "SongInfoLayer.h"
#include "LevelSettingsObject.h"
#include "GJGameLevel.h"
#include "GameManager.h"
#include "GameSoundManager.h"
#include "FMODAudioEngine.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined in create (0x28a7f0)
CustomSongWidget::CustomSongWidget()
{
	m_songObject = nullptr;
	m_buttonMenu = nullptr;
	m_songLabel = nullptr;
	m_artistLabel = nullptr;
	m_songIDLabel = nullptr;
	m_errorLabel = nullptr;
	m_downloadBtn = nullptr;
	m_cancelDownloadBtn = nullptr;
	m_selectSongBtn = nullptr;
	m_getSongInfoBtn = nullptr;
	m_playbackBtn = nullptr;
	m_moreBtn = nullptr;
	m_sliderGroove = nullptr;
	m_sliderBar = nullptr;
	m_levelSettings = nullptr;
	m_showSongSelect = false;
	m_showPlayMusic = false;
	m_showDownload = false;
	m_downloadAfterInfo = false;
	m_isRobtopSong = false;
	m_songID = -1;
	m_reportSongSelect = false;
}

// 0x287f90
CustomSongWidget::~CustomSongWidget()
{
	MusicDownloadManager::sharedState()->removeMusicDownloadDelegate(this);
	CC_SAFE_RELEASE(m_songObject);
}

// 0x28a7f0
CustomSongWidget* CustomSongWidget::create(SongInfoObject* songObject, LevelSettingsObject* levelSettings, bool showSongSelect, bool showPlayMusic, bool showDownload, bool isRobtopSong, bool hideBackground)
{
	CustomSongWidget* ret = new CustomSongWidget();
	if (ret->init(songObject, levelSettings, showSongSelect, showPlayMusic, showDownload, isRobtopSong, hideBackground)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x289ca0
bool CustomSongWidget::init(SongInfoObject* songObject, LevelSettingsObject* levelSettings, bool showSongSelect, bool showPlayMusic, bool showDownload, bool isRobtopSong, bool hideBackground)
{
	if (!CCNode::init())
		return false;

	setSongObject(songObject);
	m_levelSettings = levelSettings;
	m_showPlayMusic = showPlayMusic;
	m_showSongSelect = showSongSelect;
	m_showDownload = showDownload;
	m_isRobtopSong = isRobtopSong;

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(300, 90));
	addChild(bg, -1);
	if (hideBackground)
		bg->setVisible(false);

	m_buttonMenu = CCMenu::create();
	addChild(m_buttonMenu);
	if (CCDirector::sharedDirector()->getTouchDispatcher()->getForcePrio())
		m_buttonMenu->setTouchPriority(CCDirector::sharedDirector()->getTouchDispatcher()->getTargetPrio() - 1);

	m_songLabel = CCLabelBMFont::create("Song Title", "bigFont.fnt");
	m_artistLabel = CCLabelBMFont::create("Artist Name", "goldFont.fnt");
	m_songIDLabel = CCLabelBMFont::create("Song ID", "bigFont.fnt");
	m_errorLabel = CCLabelBMFont::create("Error", "bigFont.fnt");
	m_errorLabel->setColor(ccc3(255, 50, 25));
	m_errorLabel->setVisible(false);
	addChild(m_songLabel);
	addChild(m_artistLabel);
	addChild(m_songIDLabel);
	addChild(m_errorLabel);

	m_songLabel->setAnchorPoint(CCPoint(0, 0.5f));
	m_songLabel->setPosition(CCPoint(-140, 29));
	m_artistLabel->setAnchorPoint(CCPoint(0, 0.5f));
	m_artistLabel->setPosition(m_songLabel->getPosition() + CCPoint(1, -24));
	m_errorLabel->setAnchorPoint(CCPoint(0, 0.5f));
	m_errorLabel->setPosition(m_artistLabel->getPosition() + CCPoint(1, -21));
	m_songIDLabel->setPosition(CCPoint(0, -32));
	m_songIDLabel->setScale(0.5f);

	m_downloadBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_downloadBtn_001.png"), nullptr, this, menu_selector(CustomSongWidget::onDownload));
	m_buttonMenu->addChild(m_downloadBtn);
	m_downloadBtn->setSizeMult(1.1f);
	m_downloadBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(127, -20)));

	m_cancelDownloadBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_cancelDownloadBtn_001.png"), nullptr, this, menu_selector(CustomSongWidget::onCancelDownload));
	m_buttonMenu->addChild(m_cancelDownloadBtn);
	m_cancelDownloadBtn->setSizeMult(1.1f);
	m_cancelDownloadBtn->setPosition(m_downloadBtn->getPosition());

	m_selectSongBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_selectSongBtn_001.png"), nullptr, this, menu_selector(CustomSongWidget::onSelect));
	m_buttonMenu->addChild(m_selectSongBtn);
	m_selectSongBtn->setSizeMult(1.1f);
	m_selectSongBtn->setPosition(m_downloadBtn->getPosition());

	m_getSongInfoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_getSongInfoBtn_001.png"), nullptr, this, menu_selector(CustomSongWidget::onGetSongInfo));
	m_buttonMenu->addChild(m_getSongInfoBtn);
	m_getSongInfoBtn->setSizeMult(1.1f);
	m_getSongInfoBtn->setPosition(m_downloadBtn->getPosition());

	m_playbackBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_playMusicBtn_001.png"), nullptr, this, menu_selector(CustomSongWidget::onPlayback));
	m_buttonMenu->addChild(m_playbackBtn);
	m_playbackBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(127, 21)));

	m_moreBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("More", 220, 0, 0.6f, false, "bigFont.fnt", "GJ_button_01.png", 25.0f), nullptr, this, menu_selector(CustomSongWidget::onMore));
	m_buttonMenu->addChild(m_moreBtn);
	m_moreBtn->setSizeMult(1.1f);
	m_moreBtn->setScale(0.7f);
	m_moreBtn->setOriginalScale(0.7f);

	m_sliderGroove = CCSprite::create("slidergroove.png");
	addChild(m_sliderGroove, 3);
	m_sliderBar = CCSprite::create("sliderBar.png");
	ccTexParams params = { GL_LINEAR, GL_LINEAR, GL_REPEAT, GL_REPEAT };
	m_sliderBar->getTexture()->setTexParameters(&params);
	m_sliderGroove->addChild(m_sliderBar, -1);
	m_sliderBar->setAnchorPoint(CCPoint(0, 0));
	m_sliderBar->setPosition(CCPoint(2, 4));
	m_sliderGroove->setPosition(CCPoint(-34, m_errorLabel->getPosition().y));
	updateProgressBar(0);
	m_sliderGroove->setVisible(false);

	if (songObject)
		updateSongObject(songObject);
	else
		updateSongInfo();

	MusicDownloadManager::sharedState()->addMusicDownloadDelegate(this);
	if (m_songID != -1 && MusicDownloadManager::sharedState()->isRunningActionForSongID(m_songID))
		startMonitorDownload();
	updatePlaybackBtn();
	return true;
}

// 0x287f20
void CustomSongWidget::onCancelDownload(CCObject* sender)
{
	MusicDownloadManager::sharedState()->stopDownload(m_songID);
	downloadSongFailed(m_songID, GJSongError::DownloadCanceled);
}

// 0x2880d0
void CustomSongWidget::onMore(CCObject* sender)
{
	if (!m_songObject)
		return;

	if (m_isRobtopSong) {
		SongInfoLayer::create(m_songObject->getSongID())->show();
		return;
	}

	std::string songURL = "";
	if (m_songObject->getSongYT().length() > 1)
		songURL = CCString::createWithFormat("https://www.youtube.com/watch?v=%s", m_songObject->getSongYT().c_str())->getCString();
	else
		songURL = CCString::createWithFormat("http://www.newgrounds.com/audio/listen/%i", m_songObject->getSongID())->getCString();

	std::string artistURL = "";
	if (m_songObject->getArtistYT().length() > 1)
		artistURL = CCString::createWithFormat("https://www.youtube.com/channel/%s"
, m_songObject->getArtistYT().c_str())->getCString();

	std::string ngURL = CCString::createWithFormat("http://%s.newgrounds.com/audio", m_songObject->getArtistName().c_str())->getCString();

	SongInfoLayer::create(m_songObject->getSongName(), m_songObject->getArtistName(), songURL, ngURL, artistURL, "")->show();
}

// 0x2887f0
void CustomSongWidget::onPlayback(CCObject* sender)
{
	if (!m_songObject)
		return;

	std::string path = MusicDownloadManager::sharedState()->pathForSong(m_songObject->getSongID());
	// another song is playing: stop it first
	if (FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
		if (!FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying(path))
			GameSoundManager::sharedManager()->stopBackgroundMusic();
	}

	if (FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying()) {
		GameSoundManager::sharedManager()->stopBackgroundMusic();
	} else if (m_songObject) {
		std::string songPath = MusicDownloadManager::sharedState()->pathForSong(m_songObject->getSongID());
		GameSoundManager::sharedManager()->playBackgroundMusic(songPath.c_str(), false, false);
	}
	MusicDownloadManager::sharedState()->songStateChanged();
}

// 0x288af0
void CustomSongWidget::toggleUpdateButton(bool enabled)
{
	m_getSongInfoBtn->setColor(enabled ? ccc3(255, 255, 255) : ccc3(166, 166, 166));
	m_getSongInfoBtn->setEnabled(enabled);
}

// 0x288b80
void CustomSongWidget::onGetSongInfo(CCObject* sender)
{
	if (!m_songObject)
		return;
	m_errorLabel->setVisible(false);
	MusicDownloadManager::sharedState()->getSongInfo(m_songID, false);
	toggleUpdateButton(false);
}

// 0x288c10
void CustomSongWidget::updateSongInfo()
{
	if (m_songObject) {
		m_songLabel->setString(m_songObject->getSongName().c_str());
		char const* artist = "";
		if (m_songObject->getArtistName().length() != 0)
			artist = CCString::createWithFormat("By: %s", m_songObject->getArtistName().c_str())->getCString();
		m_artistLabel->setString(artist);

		if (m_isRobtopSong) {
			m_songIDLabel->setString("");
		} else {
			char const* info;
			if (m_songObject->getIsUnloaded())
				info = CCString::createWithFormat("SongID: %i", m_songObject->getSongID())->getCString();
			else
				info = CCString::createWithFormat("SongID: %i  Size: %.02fMB", m_songObject->getSongID(), m_songObject->getFileSize())->getCString();
			m_songIDLabel->setString(info);
		}
	} else {
		m_songLabel->setString("No song loaded");
		m_artistLabel->setString("");
		m_songIDLabel->setString("");
	}

	if (!m_songObject) {
		m_downloadBtn->setVisible(false);
		m_cancelDownloadBtn->setVisible(false);
		m_selectSongBtn->setVisible(false);
		m_playbackBtn->setVisible(false);
		m_sliderGroove->setVisible(false);
		m_getSongInfoBtn->setVisible(false);
	} else {
		int songID = m_songObject->getSongID();
		if (MusicDownloadManager::sharedState()->isSongDownloaded(songID)) {
			m_downloadBtn->setVisible(false);
			m_cancelDownloadBtn->setVisible(false);
			m_getSongInfoBtn->setVisible(m_songObject->getIsUnloaded() ? m_showDownload : false);

			if (m_showSongSelect && m_levelSettings) {
				m_selectSongBtn->setVisible(true);
				CCSprite* sprite = static_cast<CCSprite*>(m_selectSongBtn->getNormalImage());
				char const* frame;
				if (songID == m_levelSettings->getLevel()->getSongID()) {
					m_selectSongBtn->setEnabled(false);
					frame = "GJ_selectSongOnBtn_001.png";
				} else {
					m_selectSongBtn->setEnabled(true);
					frame = "GJ_selectSongBtn_001.png";
				}
				sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frame));
			} else {
				m_selectSongBtn->setVisible(false);
			}
			m_playbackBtn->setVisible(m_showPlayMusic);
			m_sliderGroove->setVisible(false);
		} else {
			m_selectSongBtn->setVisible(false);
			m_playbackBtn->setVisible(false);
			if (m_isRobtopSong) {
				m_downloadBtn->setVisible(false);
				m_cancelDownloadBtn->setVisible(false);
				m_getSongInfoBtn->setVisible(false);
			} else {
				bool updateEnabled;
				if (MusicDownloadManager::sharedState()->isRunningActionForSongID(m_songID) || m_downloadAfterInfo) {
					m_downloadBtn->setVisible(false);
					m_cancelDownloadBtn->setVisible(m_songObject->getIsUnloaded() ? false : m_showDownload);
					updateEnabled = false;
				} else {
					m_downloadBtn->setVisible(m_songObject->getIsUnloaded() ? false : m_showDownload);
					m_cancelDownloadBtn->setVisible(false);
					updateEnabled = true;
				}
				m_getSongInfoBtn->setVisible(m_songObject->getIsUnloaded() ? m_showDownload : false);
				toggleUpdateButton(updateEnabled);
			}
		}
	}

	m_songLabel->limitLabelWidth(240.0f, 0.8f, 0.0f);
	m_artistLabel->limitLabelWidth(175.0f, 0.8f, 0.0f);
	m_songIDLabel->limitLabelWidth(300.0f, 0.4f, 0.0f);

	// "More" sits right after the artist name
	CCPoint artistPos = convertToWorldSpace(m_artistLabel->getPosition());
	CCPoint pos = artistPos + CCPoint(m_artistLabel->getScaleX() * m_artistLabel->getContentSize().width + 35.0f, -2.0f);
	m_moreBtn->setPosition(m_moreBtn->getParent()->convertToNodeSpace(pos));
	bool showMore = false;
	if (m_songObject && !m_songObject->getIsUnloaded())
		showMore = true;
	m_moreBtn->setVisible(showMore);
}

// 0x2894b0
void CustomSongWidget::onSelect(CCObject* sender)
{
	if (!m_songObject)
		return;
	if (m_levelSettings)
		m_levelSettings->getLevel()->setSongID(m_songObject->getSongID());
	updateSongInfo();
	if (m_reportSongSelect)
		MusicDownloadManager::sharedState()->songStateChanged();
}

// 0x289550
void CustomSongWidget::updateSongObject(SongInfoObject* songObject)
{
	setSongObject(songObject);
	if (songObject)
		m_songID = songObject->getSongID();
	else
		m_songID = -1;
	updateSongInfo();
}

// 0x2895c0
void CustomSongWidget::getSongInfoIfUnloaded()
{
	if (m_songObject && m_songObject->getIsUnloaded()) {
		m_songObject->setSongName("Loading");
		updateSongInfo();
		onGetSongInfo(nullptr);
	}
}

// 0x2896b0
void CustomSongWidget::downloadFailed()
{
	m_sliderGroove->setVisible(false);
	unschedule(schedule_selector(CustomSongWidget::updateDownloadProgress));
	m_downloadAfterInfo = false;
	updateSongInfo();
}

// 0x289720
void CustomSongWidget::updatePlaybackBtn()
{
	if (!m_songObject)
		return;
	CCSprite* sprite = static_cast<CCSprite*>(m_playbackBtn->getNormalImage());
	std::string path = MusicDownloadManager::sharedState()->pathForSong(m_songObject->getSongID());
	bool playing = FMODAudioEngine::sharedEngine()->isBackgroundMusicPlaying(path);
	sprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(playing ? "GJ_stopMusicBtn_001.png" : "GJ_playMusicBtn_001.png"));
}

// 0x289850
void CustomSongWidget::songStateChanged()
{
	updateSongInfo();
	updatePlaybackBtn();
}

// 0x289890
void CustomSongWidget::updateProgressBar(int progress)
{
	float width = m_sliderGroove->getTextureRect().size.width - 4.0f;
	float value = MIN(progress / 100.0f * width, width);
	m_sliderBar->setTextureRect(CCRect(0, 0, value, 8));
}

// 0x289950
void CustomSongWidget::startMonitorDownload()
{
	updateProgressBar(0);
	m_sliderGroove->setVisible(true);
	unschedule(schedule_selector(CustomSongWidget::updateDownloadProgress));
	schedule(schedule_selector(CustomSongWidget::updateDownloadProgress), 1.0f / 30.0f);
}

// 0x2899e0
void CustomSongWidget::startDownload()
{
	m_downloadAfterInfo = false;
	MusicDownloadManager::sharedState()->downloadSong(m_songID);
	startMonitorDownload();
}

// 0x289a40
void CustomSongWidget::onDownload(CCObject* sender)
{
	m_errorLabel->setVisible(false);
	if (!m_songObject)
		return;

	// the terms of use are accepted once (FLAlert_Clicked sets 0016)
	if (!GameManager::sharedState()->getGameVariable("0016")) {
		MusicDownloadManager::sharedState()->showTOS(this);
		return;
	}

	m_sliderGroove->setVisible(true);
	m_downloadBtn->setVisible(false);
	m_cancelDownloadBtn->setVisible(true);
	if (m_songObject->getIsVerified()) {
		startDownload();
		return;
	}
	m_downloadAfterInfo = true;
	MusicDownloadManager::sharedState()->getSongInfo(m_songID, true);
}

// 0x289b70
void CustomSongWidget::FLAlert_Clicked(FLAlertLayer* layer, bool button2)
{
	if (layer->getTag() == 1 && button2) {
		GameManager::sharedState()->setGameVariable("0016", true);
		onDownload(nullptr);
	}
}

// 0x289c00
void CustomSongWidget::updateDownloadProgress(float dt)
{
	int progress = MusicDownloadManager::sharedState()->getDownloadProgress(m_songObject->getSongID());
	if (progress == -1 || !m_songObject) {
		unschedule(schedule_selector(CustomSongWidget::updateDownloadProgress));
		updateSongInfo();
		return;
	}
	updateProgressBar(progress);
}

// 0x28a990
bool CustomSongWidget::verifySongID(int songID)
{
	return m_songID == songID && m_songID != -1;
}

// 0x28a9c0
void CustomSongWidget::downloadSongFinished(SongInfoObject* object)
{
	if (!verifySongID(object->getSongID()))
		return;
	m_errorLabel->setVisible(true);
	m_errorLabel->setColor(ccc3(0, 255, 0));
	m_errorLabel->setString("Download Complete");
	m_errorLabel->limitLabelWidth(230.0f, 0.4f, 0.0f);
}

// 0x28aa80
void CustomSongWidget::loadSongInfoFinished(SongInfoObject* object)
{
	if (!verifySongID(object->getSongID()))
		return;
	updateSongObject(object);
	if (m_downloadAfterInfo)
		startDownload();
	runAction(CCSequence::create(CCDelayTime::create(0), CCCallFunc::create(this, callfunc_selector(CustomSongWidget::updateSongInfo)), nullptr));
}

// 0x28ab40
void CustomSongWidget::updateError(GJSongError error)
{
	m_errorLabel->setVisible(true);
	m_errorLabel->setColor(ccc3(255, 50, 25));
	switch (error) {
	case GJSongError::NotAllowed:
		m_errorLabel->setString("Song is not allowed for use.");
		break;
	case GJSongError::DownloadCanceled:
		m_errorLabel->setString("Download canceled.");
		break;
	case GJSongError::FetchInfoFailed:
		m_errorLabel->setString("Failed to fetch song info.");
		break;
	default:
		m_errorLabel->setString("Download failed. Please try again later.");
		break;
	}
	m_errorLabel->limitLabelWidth(230.0f, 0.4f, 0.0f);
}

// 0x28ac80
void CustomSongWidget::downloadSongFailed(int songID, GJSongError error)
{
	if (!verifySongID(songID))
		return;
	updateError(error);
	downloadFailed();
}

// 0x28acf0
void CustomSongWidget::loadSongInfoFailed(int songID, GJSongError error)
{
	if (!verifySongID(songID))
		return;
	updateError(error);
	downloadFailed();
}
