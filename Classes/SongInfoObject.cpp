#include "SongInfoObject.h"
#include "MusicDownloadManager.h"
#include "GameManager.h"
#include "support/zip_support/ZipUtils.h"
USING_NS_CC;

// inlined in create (0x2ebe50)
SongInfoObject::SongInfoObject()
{
	m_songID = 0;
	m_artistID = 0;
	m_fileSize = 0;
	m_isUnloaded = false;
	m_isVerified = false;
	m_isBlocked = false;
	m_songPriority = -1;
	m_levelSettings = nullptr;
}

// 0x2ea180
SongInfoObject::~SongInfoObject()
{
}

// 0x2ebd50
bool SongInfoObject::init(int songID, std::string songName, std::string artistName, int artistID, float fileSize, std::string songYT, std::string artistYT, std::string songURL, int priority)
{
	if (!CCNode::init())
		return false;

	m_songID = songID;
	m_songName = songName;
	m_artistName = artistName;
	m_artistID = artistID;
	m_fileSize = fileSize;
	m_songYT = songYT;
	m_artistYT = artistYT;
	m_songPriority = priority;
	m_songURL = songURL;
	if (m_songPriority == -1)
		m_songPriority = MusicDownloadManager::sharedState()->getSongPriority();
	return true;
}

// 0x2ebe50
SongInfoObject* SongInfoObject::create(int songID, std::string songName, std::string artistName, int artistID, float fileSize, std::string songYT, std::string artistYT, std::string songURL, int priority)
{
	SongInfoObject* ret = new SongInfoObject();
	if (ret->init(songID, songName, artistName, artistID, fileSize, songYT, artistYT, songURL, priority)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x2ec180; keys of a getGJSongInfo / getGJLevels song entry
SongInfoObject* SongInfoObject::create(CCDictionary* dict)
{
	int songID = dict->valueForKey("1")->intValue();
	std::string songName = dict->valueForKey("2")->getCString();
	std::string artistName = dict->valueForKey("4")->getCString();
	int artistID = dict->valueForKey("3")->intValue();
	float fileSize = dict->valueForKey("5")->floatValue();
	std::string songYT = dict->valueForKey("6")->getCString();
	std::string artistYT = dict->valueForKey("7")->getCString();
	std::string songURL = dict->valueForKey("10")->getCString();
	songURL = ZipUtils::urlDecode(songURL);
	return create(songID, songName, artistName, artistID, fileSize, songYT, artistYT, songURL, -1);
}

// 0x2ed4d0
SongInfoObject* SongInfoObject::create(int songID)
{
	SongInfoObject* obj = MusicDownloadManager::sharedState()->getSongInfoObject(songID);
	if (obj)
		return obj;
	obj = create(songID, "Unknown", "", 0, 0, "", "", "", -1);
	obj->setIsUnloaded(true);
	return obj;
}

// 0x2ed780
SongInfoObject* SongInfoObject::createWithCoder(DS_Dictionary* dict)
{
	int songID = dict->getIntegerForKey("1");
	std::string songName = dict->getStringForKey("2");
	std::string artistName = dict->getStringForKey("4");
	int artistID = dict->getIntegerForKey("3");
	float fileSize = dict->getFloatForKey("5");
	std::string songYT = dict->getStringForKey("6");
	std::string artistYT = dict->getStringForKey("7");
	int priority = dict->getIntegerForKey("9");
	std::string songURL = dict->getStringForKey("10");
	return create(songID, songName, artistName, artistID, fileSize, songYT, artistYT, songURL, priority);
}

// 0x2e9b90
// 2.011 @0x3bae80: a quick save leaves out the YouTube channels and the URL
void SongInfoObject::encodeWithCoder(DS_Dictionary* dict)
{
	bool quickSave = GameManager::sharedState()->getQuickSave();
	dict->setIntegerForKey("kCEK", 6);
	dict->setIntegerForKey("1", m_songID);
	dict->setStringForKey("2", m_songName);
	dict->setStringForKey("4", m_artistName);
	dict->setIntegerForKey("3", m_artistID);
	dict->setFloatForKey("5", m_fileSize);
	if (!quickSave)
	{
		if (m_songYT.length() != 0)
			dict->setStringForKey("6", m_songYT);
		if (m_artistYT.length() != 0)
			dict->setStringForKey("7", m_artistYT);
		dict->setStringForKey("10", m_songURL);
	}
	dict->setIntegerForKey("9", m_songPriority);
}

// 0x2e9b80
bool SongInfoObject::canEncode()
{
	return true;
}
