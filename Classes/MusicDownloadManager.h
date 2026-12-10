#ifndef __MUSIC_DOWNLOAD_MANAGER_H__
#define __MUSIC_DOWNLOAD_MANAGER_H__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "GJHttpResult.h"
#include "PlatformDownloadDelegate.h"

class SongInfoObject;
class FLAlertLayerProtocol;

// values from MusicDownloadManager (onGetSongInfoCompleted / onDownloadSongCompleted); names from the message
// CustomSongWidget::updateError shows for each
enum class GJSongError {
	DownloadFailed = 0, // "Download failed. Please try again later."
	FetchInfoFailed = 1, // "Failed to fetch song info."
	NotAllowed = 2, // "Song is not allowed for use." (server answered -2)
	DownloadCanceled = 3 // "Download canceled."
};

// 1.93: every slot is empty in the binary
class MusicDownloadDelegate {
public:
	virtual void loadSongInfoFinished(SongInfoObject* object) {} // 0x00
	virtual void loadSongInfoFailed(int songID, GJSongError error) {} // 0x04
	virtual void downloadSongFinished(SongInfoObject* object) {} // 0x08
	virtual void downloadSongFailed(int songID, GJSongError error) {} // 0x0c
	virtual void songStateChanged() {} // 0x10
};

// 1.93: object size 0xfc (sharedState)
class MusicDownloadManager : public cocos2d::CCNode, public PlatformDownloadDelegate {
public:
	MusicDownloadManager();
	virtual ~MusicDownloadManager();

	static MusicDownloadManager* sharedState();
	bool init();

	void firstSetup();
	void encodeDataTo(DS_Dictionary* dict);
	void dataLoaded(DS_Dictionary* dict);

	void addMusicDownloadDelegate(MusicDownloadDelegate* delegate);
	void removeMusicDownloadDelegate(MusicDownloadDelegate* delegate);
	void loadSongInfoFinished(SongInfoObject* object);
	void loadSongInfoFailed(int songID, GJSongError error);
	void downloadSongFinished(SongInfoObject* object);
	void downloadSongFailed(int songID, GJSongError error);
	void songStateChanged();

	cocos2d::CCDictionary* responseToDict(std::string response, char const* separator);
	void addDLToActive(char const* key, cocos2d::CCObject* object);
	void addDLToActive(char const* key);
	cocos2d::CCObject* getDLObject(char const* key);
	bool isDLActive(char const* key);
	void removeDLFromActive(char const* key);

	SongInfoObject* getSongInfoObject(int songID);
	std::string pathForSong(int songID);
	bool isSongDownloaded(int songID);
	// 2.011
	cocos2d::CCArray* getAllSongs();
	void clearSong(int songID);
	void clearUnusedSongs();
	cocos2d::CCArray* getDownloadedSongs();
	void deleteSong(int songID);
	void limitDownloadedSongs();
	char const* getSongInfoKey(int songID);
	char const* getSongDownloadKey(int songID);
	bool isRunningActionForSongID(int songID);
	int getDownloadProgress(int songID);
	void stopDownload(int songID);
	void showTOS(FLAlertLayerProtocol* protocol);
	int getSongPriority();
	void incrementPriorityForSong(int songID);

	SongInfoObject* addSongObjectFromString(std::string str);
	void createSongsInfo(std::string str);
	void getSongInfo(int songID, bool force);
	void downloadSong(int songID);
	void onDownloadSongCompleted(cocos2d::extension::CCHttpClient* client, cocos2d::extension::CCHttpResponse* response);
	void onGetSongInfoCompleted(std::string response, std::string tag);

	void ProcessHttpRequest(std::string url, std::string postData, std::string tag, GJHttpType type);
	void onProcessHttpRequestCompleted(cocos2d::extension::CCHttpClient* client, cocos2d::extension::CCHttpResponse* response);
	void handleIt(bool success, std::string response, std::string tag, GJHttpType type);
	void handleItDelayed(bool success, std::string response, std::string tag, GJHttpType type);
	void handleItND(cocos2d::CCNode* sender, void* data);

	// PlatformDownloadDelegate sits at 0xe8
	cocos2d::CCDictionary* m_activeDownloads; // 0xec; download/info key -> CCHttpRequest (or a CCNode)
	cocos2d::CCArray* m_delegateHandlers; // 0xf0; MusicDelegateHandlers
	CC_SYNTHESIZE_RETAIN(cocos2d::CCDictionary*, m_downloadedSongsDict, DownloadedSongsDict); // 0xf4; "%i" songID -> SongInfoObject
	int m_songPriority; // 0xf8
};

#endif
