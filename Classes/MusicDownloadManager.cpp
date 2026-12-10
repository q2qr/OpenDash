#include "MusicDownloadManager.h"
#include "MusicDelegateHandler.h"
#include "SongInfoObject.h"
#include "GameManager.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "FLAlertLayer.h"
#include "ServerConfig.h"
#include <stdio.h>
#include <stdlib.h>
USING_NS_CC;
USING_NS_CC_EXT;

static MusicDownloadManager* s_sharedMusicDownloadManager = nullptr;

// qsort comparator for getDownloadedSongs (unnamed-file static in the binary, 0x2e9b30): highest priority first
static int songCompare(void const* a, void const* b)
{
	SongInfoObject* songA = *(SongInfoObject**)a;
	SongInfoObject* songB = *(SongInfoObject**)b;
	int priorityA = songA->getSongPriority();
	return (int)((float)songB->getSongPriority() - (float)priorityA);
}

// inlined in sharedState (0x2ea5d0)
MusicDownloadManager::MusicDownloadManager()
{
	m_activeDownloads = nullptr;
	m_delegateHandlers = nullptr;
	m_downloadedSongsDict = nullptr;
	m_songPriority = 0;
}

// 0x2e9fc0
MusicDownloadManager::~MusicDownloadManager()
{
	s_sharedMusicDownloadManager = nullptr;
	CC_SAFE_RELEASE(m_activeDownloads);
	CC_SAFE_RELEASE(m_downloadedSongsDict);
	CC_SAFE_RELEASE(m_delegateHandlers);
}

// 0x2ea5d0
MusicDownloadManager* MusicDownloadManager::sharedState()
{
	if (!s_sharedMusicDownloadManager) {
		s_sharedMusicDownloadManager = new MusicDownloadManager();
		s_sharedMusicDownloadManager->init();
	}
	return s_sharedMusicDownloadManager;
}

// 0x2ea110
bool MusicDownloadManager::init()
{
	if (!CCNode::init())
		return false;
	m_activeDownloads = CCDictionary::create();
	m_activeDownloads->retain();
	m_delegateHandlers = CCArray::create();
	m_delegateHandlers->retain();
	return true;
}

// 0x2eba00
void MusicDownloadManager::firstSetup()
{
	if (!m_downloadedSongsDict)
		setDownloadedSongsDict(CCDictionary::create());
	m_songPriority = 0;
}

// 0x2eba60
void MusicDownloadManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("MDLM_001", m_downloadedSongsDict);
	dict->setIntegerForKey("MDLM_002", m_songPriority);
}

// 0x2ebad0
void MusicDownloadManager::dataLoaded(DS_Dictionary* dict)
{
	if (!m_downloadedSongsDict) {
		setDownloadedSongsDict(dict->getDictForKey("MDLM_001", false));
	} else {
		// keep what is already loaded, add only the songs missing from it
		CCDictionary* saved = dict->getDictForKey("MDLM_001", false);
		CCArray* keys = saved->allKeys();
		for (unsigned int i = 0; i < keys->count(); i++) {
			char const* key = keys->stringAtIndex(i)->getCString();
			if (!m_downloadedSongsDict->objectForKey(key))
				m_downloadedSongsDict->setObject(saved->objectForKey(key), key);
		}
	}

	if (m_songPriority < dict->getIntegerForKey("MDLM_002"))
		m_songPriority = dict->getIntegerForKey("MDLM_002");
}

// ---- delegates ----

// 0x2ea800
void MusicDownloadManager::addMusicDownloadDelegate(MusicDownloadDelegate* delegate)
{
	for (unsigned int i = 0; i < m_delegateHandlers->count(); i++) {
		if (static_cast<MusicDelegateHandler*>(m_delegateHandlers->objectAtIndex(i))->getDelegate() == delegate)
			return;
	}
	m_delegateHandlers->addObject(MusicDelegateHandler::create(delegate));
}

// 0x2ea880
void MusicDownloadManager::removeMusicDownloadDelegate(MusicDownloadDelegate* delegate)
{
	for (unsigned int i = 0; i < m_delegateHandlers->count(); i++) {
		if (static_cast<MusicDelegateHandler*>(m_delegateHandlers->objectAtIndex(i))->getDelegate() == delegate) {
			m_delegateHandlers->removeObjectAtIndex(i, true);
			return;
		}
	}
}

// 0x2ea910
void MusicDownloadManager::loadSongInfoFinished(SongInfoObject* object)
{
	for (unsigned int i = 0; i < m_delegateHandlers->count(); i++)
		static_cast<MusicDelegateHandler*>(m_delegateHandlers->objectAtIndex(i))->getDelegate()->loadSongInfoFinished(object);
}

// 0x2ea980
void MusicDownloadManager::loadSongInfoFailed(int songID, GJSongError error)
{
	for (unsigned int i = 0; i < m_delegateHandlers->count(); i++)
		static_cast<MusicDelegateHandler*>(m_delegateHandlers->objectAtIndex(i))->getDelegate()->loadSongInfoFailed(songID, error);
}

// 0x2ea9f0
void MusicDownloadManager::downloadSongFinished(SongInfoObject* object)
{
	for (unsigned int i = 0; i < m_delegateHandlers->count(); i++)
		static_cast<MusicDelegateHandler*>(m_delegateHandlers->objectAtIndex(i))->getDelegate()->downloadSongFinished(object);
}

// 0x2eaa60
void MusicDownloadManager::downloadSongFailed(int songID, GJSongError error)
{
	for (unsigned int i = 0; i < m_delegateHandlers->count(); i++)
		static_cast<MusicDelegateHandler*>(m_delegateHandlers->objectAtIndex(i))->getDelegate()->downloadSongFailed(songID, error);
}

// 0x2eaad0
void MusicDownloadManager::songStateChanged()
{
	for (unsigned int i = 0; i < m_delegateHandlers->count(); i++)
		static_cast<MusicDelegateHandler*>(m_delegateHandlers->objectAtIndex(i))->getDelegate()->songStateChanged();
}

// ---- active downloads ----

// unnamed local helper in the binary (0x2ea300): like GameLevelManager's splitToCCArray, but the
// delimiter is a std::string and the search resumes after all of it (the "~|~" song separators)
static CCArray* splitToCCArray(std::string const& str, std::string const& delim)
{
	CCArray* arr = CCArray::create();
	size_t start = 0;
	size_t pos = str.find(delim, 0);
	while (true) {
		std::string part = str.substr(start, pos - start);
		if (part.size() != 0 || str.size() != start)
			arr->addObject(CCString::create(part));
		if (pos == std::string::npos)
			break;
		start = pos + delim.size();
		pos = str.find(delim, start);
	}
	return arr;
}

// 0x2eab40
CCDictionary* MusicDownloadManager::responseToDict(std::string response, char const* separator)
{
	CCDictionary* dict = CCDictionary::create();
	CCArray* parts = splitToCCArray(response, std::string(separator));
	for (unsigned int i = 0; i + 1 < parts->count(); i += 2) {
		char const* key = static_cast<CCString*>(parts->objectAtIndex(i))->getCString();
		dict->setObject(parts->objectAtIndex(i + 1), key);
	}
	return dict;
}

// 0x2ead00
void MusicDownloadManager::addDLToActive(char const* key, CCObject* object)
{
	m_activeDownloads->setObject(object, key);
}

// 0x2eadb0
void MusicDownloadManager::addDLToActive(char const* key)
{
	addDLToActive(key, CCNode::create());
}

// 0x2eadf0
CCObject* MusicDownloadManager::getDLObject(char const* key)
{
	return m_activeDownloads->objectForKey(key);
}

// 0x2eaea0
bool MusicDownloadManager::isDLActive(char const* key)
{
	return getDLObject(key) != nullptr;
}

// 0x2eaed0
void MusicDownloadManager::removeDLFromActive(char const* key)
{
	m_activeDownloads->removeObjectForKey(key);
}

// ---- songs ----

// 0x2eaf70
SongInfoObject* MusicDownloadManager::getSongInfoObject(int songID)
{
	return static_cast<SongInfoObject*>(m_downloadedSongsDict->objectForKey(CCString::createWithFormat("%i", songID)->getCString()));
}

// 0x2eb030
std::string MusicDownloadManager::pathForSong(int songID)
{
	std::string path = "";
	if (GameManager::sharedState()->getGameVariable("0033")) {
		path = CCFileUtils::sharedFileUtils()->getWritablePath2();
		path.append("Resources\\");
	} else {
		path = CCFileUtils::sharedFileUtils()->getWritablePath();
	}
	path += CCString::createWithFormat("%i.mp3", songID)->getCString();
	return path;
}

// 0x2eb210
bool MusicDownloadManager::isSongDownloaded(int songID)
{
	return CCFileUtils::sharedFileUtils()->isFileExist(pathForSong(songID).c_str());
}

// 0x2eb330; downloaded songs, highest priority first
CCArray* MusicDownloadManager::getDownloadedSongs()
{
	CCArray* songs = CCArray::create();
	CCDictElement* element = nullptr;
	CCDICT_FOREACH(m_downloadedSongsDict, element) {
		SongInfoObject* song = static_cast<SongInfoObject*>(element->getObject());
		if (isSongDownloaded(song->getSongID()))
			songs->addObject(song);
	}
	if (songs->count() > 1)
		qsort(songs->data->arr, songs->data->num, sizeof(CCObject*), songCompare);
	return songs;
}

// 0x2eb400
void MusicDownloadManager::deleteSong(int songID)
{
	std::string path = pathForSong(songID);
	remove(path.c_str());
}

// 0x2eb4a0; keeps the 50 highest-priority songs on disk
void MusicDownloadManager::limitDownloadedSongs()
{
	CCArray* songs = getDownloadedSongs();
	while (songs->count() > 50) {
		deleteSong(static_cast<SongInfoObject*>(songs->lastObject())->getSongID());
		songs->removeLastObject(true);
	}
}

// 0x2eb510
char const* MusicDownloadManager::getSongInfoKey(int songID)
{
	return CCString::createWithFormat("i_%i", songID)->getCString();
}

// 0x2eb550
char const* MusicDownloadManager::getSongDownloadKey(int songID)
{
	return CCString::createWithFormat("d_%i", songID)->getCString();
}

// 0x2eb590
bool MusicDownloadManager::isRunningActionForSongID(int songID)
{
	if (isDLActive(getSongInfoKey(songID)))
		return true;
	return isDLActive(getSongDownloadKey(songID));
}

// 0x2eb610; -1 when the song is not downloading
int MusicDownloadManager::getDownloadProgress(int songID)
{
	CCHttpRequest* request = static_cast<CCHttpRequest*>(getDLObject(getSongDownloadKey(songID)));
	if (!request)
		return -1;
	return request->getDownloadProgress();
}

// 0x2eb670
void MusicDownloadManager::stopDownload(int songID)
{
	char const* key = getSongDownloadKey(songID);
	CCHttpRequest* request = static_cast<CCHttpRequest*>(getDLObject(key));
	if (request)
		request->setShouldCancel(true);
	removeDLFromActive(key);
}

// 0x2eb6e0
void MusicDownloadManager::showTOS(FLAlertLayerProtocol* protocol)
{
	FLAlertLayer* alert = FLAlertLayer::create(protocol, "Terms of Use",
		"Important notification - Terms of use. The custom songs are available to you via a third party website, Newgrounds.com. "
		"These songs are created by artists/musicians who use newgrounds.com as a platform for distributing their music/songs. "
		"The songs are subject to Creative Commons licensing terms which are accessible on Newgrounds.com. "
		"By downloading a song you accept the licensing terms and any other relevant terms designated by Newgrounds. "
		"RobTop is not the provider of the songs and not a party to the licensing agreement. "
		"RobTop does not handle or store any of the audio files which you may decide to download from Newgrounds.com. "
		"RobTop undertakes no responsibility whatsoever in connection with your download and use of the songs. "
		"Some songs available on Newgrounds.com may not be permitted to use in Geometry Dash and RobTop reserves the right to "
		"block specific songs if RobTop Games deems such measure to be appropriate. "
		"By clicking the 'I Accept button' you acknowledge and approve of the above stated terms of use.",
		"Cancel", "I Accept", 400.0f, true, 280.0f);
	alert->setTag(1);
	alert->show();
}

// 0x2eb770; hands out increasing priorities (most recently used song = highest)
int MusicDownloadManager::getSongPriority()
{
	return ++m_songPriority;
}

// 0x2eb790
void MusicDownloadManager::incrementPriorityForSong(int songID)
{
	SongInfoObject* song = getSongInfoObject(songID);
	if (song)
		song->setSongPriority(getSongPriority());
}

// 0x2eca40; one "~|~"-separated song entry -> SongInfoObject stored in the downloaded songs dict
SongInfoObject* MusicDownloadManager::addSongObjectFromString(std::string str)
{
	CCDictionary* dict = responseToDict(str, "~|~");
	SongInfoObject* song = SongInfoObject::create(dict);
	if (song->getSongID() <= 0)
		return nullptr;
	song->setIsVerified(!dict->valueForKey("8")->boolValue());
	m_downloadedSongsDict->setObject(song, CCString::createWithFormat("%i", song->getSongID())->getCString());
	return song;
}

// 0x2ecc30; "~:~"-separated list of song entries (getGJLevels response)
void MusicDownloadManager::createSongsInfo(std::string str)
{
	CCArray* songs = splitToCCArray(str, std::string("~:~"));
	for (unsigned int i = 0; i < songs->count(); i++)
		addSongObjectFromString(songs->stringAtIndex(i)->getCString());
}

// 0x2ee3c0
void MusicDownloadManager::getSongInfo(int songID, bool force)
{
	SongInfoObject* song = getSongInfoObject(songID);
	if (song && (song->getIsVerified() || !force)) {
		loadSongInfoFinished(song);
		return;
	}

	char const* key = getSongInfoKey(songID);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	std::string postData = CCString::createWithFormat("songID=%i&secret=%s", songID, secret)->getCString();
	std::string tag = CCString::createWithFormat("%i", songID)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJSongInfo.php", postData, tag, GJHttpType::GetSongInfo);
}

// 0x2ece20
void MusicDownloadManager::onGetSongInfoCompleted(std::string response, std::string tag)
{
	int songID = atoi(tag.c_str());
	removeDLFromActive(getSongInfoKey(songID));

	if (std::string("-1") == response) {
		loadSongInfoFailed(songID, GJSongError::FetchInfoFailed);
		return;
	}
	if (std::string("-2") == response) {
		loadSongInfoFailed(songID, GJSongError::NotAllowed);
		return;
	}
	SongInfoObject* song = addSongObjectFromString(response);
	if (!song) {
		loadSongInfoFailed(songID, GJSongError::FetchInfoFailed);
		return;
	}
	loadSongInfoFinished(song);
}

// 0x2edc90; the song file comes straight from the song's URL (newgrounds when it has none)
void MusicDownloadManager::downloadSong(int songID)
{
	char const* key = getSongDownloadKey(songID);
	if (isDLActive(key))
		return;

	std::string url = "";
	SongInfoObject* song = MusicDownloadManager::sharedState()->getSongInfoObject(songID);
	if (song)
		url = song->getSongURL();
	if (url.empty())
		url = CCString::createWithFormat("http://www.newgrounds.com/audio/download/%i", songID)->getCString();
	std::string fileName = CCString::createWithFormat("%i.mp3", songID)->getCString(); // unused

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(url.c_str());
	request->setRequestType(CCHttpRequest::kHttpGet);
	request->setResponseCallback(this, httpresponse_selector(MusicDownloadManager::onDownloadSongCompleted));
	request->setTag(CCString::createWithFormat("%i", songID)->getCString());
	CCHttpClient::getInstance()->send(request);
	request->release();
	addDLToActive(key, request);
}

// 0x2eb800
void MusicDownloadManager::onDownloadSongCompleted(CCHttpClient* client, CCHttpResponse* response)
{
	CCHttpRequest* request = response->getHttpRequest();
	int songID = atoi(request->getTag());
	removeDLFromActive(getSongDownloadKey(songID));

	if (!response->isSucceed()) {
		downloadSongFailed(songID, request->getShouldCancel() ? GJSongError::DownloadCanceled : GJSongError::DownloadFailed);
		return;
	}

	std::string path = pathForSong(songID);
	FILE* file = fopen(path.c_str(), "wb");
	if (!file) {
		downloadSongFailed(songID, GJSongError::DownloadFailed);
		return;
	}
	std::vector<char>* data = response->getResponseData();
	fwrite(data->data(), 1, data->size(), file);
	fclose(file);

	SongInfoObject* song = getSongInfoObject(songID);
	if (song)
		song->setSongPriority(getSongPriority());
	if (!GameManager::sharedState()->getGameVariable("0018"))
		limitDownloadedSongs();
	downloadSongFinished(song);
}

// ---- http ----

// 0x2ee0a0
void MusicDownloadManager::ProcessHttpRequest(std::string url, std::string postData, std::string tag, GJHttpType type)
{
	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(url.c_str());
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, httpresponse_selector(MusicDownloadManager::onProcessHttpRequestCompleted));
	request->setRequestData(postData.c_str(), strlen(postData.c_str()));
	request->setTag(tag.c_str());
	request->setType((int)type);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

// 0x2ed370
void MusicDownloadManager::onProcessHttpRequestCompleted(CCHttpClient* client, CCHttpResponse* response)
{
	CCHttpRequest* request = response->getHttpRequest();
	char const* tag = request->getTag();
	GJHttpType type = (GJHttpType)request->getType();
	// the binary always passes true; failed requests are turned into "-1" by GameToolbox::getResponse
	handleIt(true, GameToolbox::getResponse(response), tag, type);
}

// 0x2ed110
void MusicDownloadManager::handleIt(bool success, std::string response, std::string tag, GJHttpType type)
{
	if (!success)
		response = "-1";
	if (type == GJHttpType::GetSongInfo)
		onGetSongInfoCompleted(response, tag);
}

// 0x2ea690; not called anywhere in the 1.93 binary
void MusicDownloadManager::handleItDelayed(bool success, std::string response, std::string tag, GJHttpType type)
{
	// the binary passes true here, not `success`
	GJHttpResult* result = GJHttpResult::create(true, response, tag, type);
	result->retain();
	m_pActionManager->addAction(CCSequence::create(CCDelayTime::create(0.1f),
		CCCallFuncND::create(this, callfuncND_selector(MusicDownloadManager::handleItND), result), nullptr), this, false);
}

// 0x2ed240
void MusicDownloadManager::handleItND(CCNode* sender, void* data)
{
	GJHttpResult* result = static_cast<GJHttpResult*>(data);
	handleIt(result->getSuccess(), result->getResult(), result->getRequestTag(), result->getType());
	result->release();
}

// 2.011 @0x3bc040
CCArray* MusicDownloadManager::getAllSongs()
{
	CCArray* songs = CCArray::create();
	CCDictElement* element;
	CCDICT_FOREACH(m_downloadedSongsDict, element) {
		songs->addObject(element->getObject());
	}
	return songs;
}

// 2.011 @0x3bc0a0: only forgets the song info, the file stays
void MusicDownloadManager::clearSong(int songID)
{
	m_downloadedSongsDict->removeObjectForKey(CCString::createWithFormat("%i", songID)->getCString());
}

// 2.011 @0x3bc850: forgets the info of songs that are neither downloaded nor used by a saved/local level
void MusicDownloadManager::clearUnusedSongs()
{
	CCDictionary* usedSongs = GameLevelManager::sharedState()->getAllUsedSongIDs();
	CCArray* songs = getAllSongs();
	for (unsigned int i = 0; i < songs->count(); i++) {
		SongInfoObject* song = static_cast<SongInfoObject*>(songs->objectAtIndex(i));
		if (isSongDownloaded(song->getSongID()))
			continue;
		if (usedSongs->objectForKey(song->getSongID()))
			continue;
		clearSong(song->getSongID());
	}
}
