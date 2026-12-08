#ifndef __CUSTOM_SONG_WIDGET_H__
#define __CUSTOM_SONG_WIDGET_H__

#include "cocos2d.h"
#include "MusicDownloadManager.h"
#include "FLAlertLayer.h"
#include "SongInfoObject.h"

class LevelSettingsObject;
class CCMenuItemSpriteExtra;

// 1.93: song box (title, artist, id, download / select / playback buttons) used by the custom song screens.
// Object size 0x13c (create)
class CustomSongWidget : public cocos2d::CCNode, public MusicDownloadDelegate, public FLAlertLayerProtocol {
public:
	CustomSongWidget();
	virtual ~CustomSongWidget();

	static CustomSongWidget* create(SongInfoObject* songObject, LevelSettingsObject* levelSettings, bool showSongSelect, bool showPlayMusic, bool showDownload, bool isRobtopSong, bool hideBackground);
	bool init(SongInfoObject* songObject, LevelSettingsObject* levelSettings, bool showSongSelect, bool showPlayMusic, bool showDownload, bool isRobtopSong, bool hideBackground);

	virtual void loadSongInfoFinished(SongInfoObject* object);
	virtual void loadSongInfoFailed(int songID, GJSongError error);
	virtual void downloadSongFinished(SongInfoObject* object);
	virtual void downloadSongFailed(int songID, GJSongError error);
	virtual void songStateChanged();
	virtual void FLAlert_Clicked(FLAlertLayer* layer, bool button2);

	void onCancelDownload(cocos2d::CCObject* sender);
	void onMore(cocos2d::CCObject* sender);
	void onPlayback(cocos2d::CCObject* sender);
	void onGetSongInfo(cocos2d::CCObject* sender);
	void onSelect(cocos2d::CCObject* sender);
	void onDownload(cocos2d::CCObject* sender);

	void toggleUpdateButton(bool enabled);
	void updateSongInfo();
	void updateSongObject(SongInfoObject* songObject);
	void getSongInfoIfUnloaded();
	void downloadFailed();
	void updatePlaybackBtn();
	void updateProgressBar(int progress);
	void startMonitorDownload();
	void startDownload();
	void updateDownloadProgress(float dt);
	bool verifySongID(int songID);
	void updateError(GJSongError error);

	// MusicDownloadDelegate at 0xe8, FLAlertLayerProtocol at 0xec
	CC_SYNTHESIZE_RETAIN(SongInfoObject*, m_songObject, SongObject); // 0xf0
	cocos2d::CCMenu* m_buttonMenu; // 0xf4
	cocos2d::CCLabelBMFont* m_songLabel; // 0xf8
	cocos2d::CCLabelBMFont* m_artistLabel; // 0xfc
	cocos2d::CCLabelBMFont* m_songIDLabel; // 0x100
	cocos2d::CCLabelBMFont* m_errorLabel; // 0x104
	CCMenuItemSpriteExtra* m_downloadBtn; // 0x108
	CCMenuItemSpriteExtra* m_cancelDownloadBtn; // 0x10c
	CCMenuItemSpriteExtra* m_selectSongBtn; // 0x110
	CCMenuItemSpriteExtra* m_getSongInfoBtn; // 0x114
	CCMenuItemSpriteExtra* m_playbackBtn; // 0x118
	CCMenuItemSpriteExtra* m_moreBtn; // 0x11c
	cocos2d::CCSprite* m_sliderGroove; // 0x120
	cocos2d::CCSprite* m_sliderBar; // 0x124
	LevelSettingsObject* m_levelSettings; // 0x128 (not retained)
	bool m_showSongSelect; // 0x12c
	bool m_showPlayMusic; // 0x12d
	bool m_showDownload; // 0x12e
	bool m_downloadAfterInfo; // 0x12f; onDownload fetched the song info first, startDownload once it arrives
	bool m_isRobtopSong; // 0x130
	int m_songID; // 0x134
	CC_SYNTHESIZE(bool, m_reportSongSelect, ReportSongSelect); // 0x138; onSelect calls MusicDownloadManager::songStateChanged
};

#endif
