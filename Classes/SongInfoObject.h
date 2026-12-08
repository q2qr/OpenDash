#ifndef __SONG_INFO_OBJECT_H__
#define __SONG_INFO_OBJECT_H__

#include "cocos2d.h"

class LevelSettingsObject;

// 1.93: custom (newgrounds) song info. Object size 0x114 (create)
class SongInfoObject : public cocos2d::CCNode {
public:
	SongInfoObject();
	virtual ~SongInfoObject();

	static SongInfoObject* create(int songID);
	static SongInfoObject* create(cocos2d::CCDictionary* dict);
	static SongInfoObject* create(int songID, std::string songName, std::string artistName, int artistID, float fileSize, std::string songYT, std::string artistYT, std::string songURL, int priority);
	static SongInfoObject* createWithCoder(DS_Dictionary* dict);
	bool init(int songID, std::string songName, std::string artistName, int artistID, float fileSize, std::string songYT, std::string artistYT, std::string songURL, int priority);

	virtual void encodeWithCoder(DS_Dictionary* dict);
	virtual bool canEncode();

	CC_SYNTHESIZE(int, m_songID, SongID); // 0xe8
	CC_SYNTHESIZE(std::string, m_songName, SongName); // 0xec
	CC_SYNTHESIZE(std::string, m_artistName, ArtistName); // 0xf0
	CC_SYNTHESIZE(std::string, m_songYT, SongYT); // 0xf4
	CC_SYNTHESIZE(std::string, m_artistYT, ArtistYT); // 0xf8
	CC_SYNTHESIZE(std::string, m_songURL, SongURL); // 0xfc
	CC_SYNTHESIZE(int, m_artistID, ArtistID); // 0x100
	CC_SYNTHESIZE(float, m_fileSize, FileSize); // 0x104
	CC_SYNTHESIZE(bool, m_isUnloaded, IsUnloaded); // 0x108
	CC_SYNTHESIZE(bool, m_isVerified, IsVerified); // 0x109
	CC_SYNTHESIZE(bool, m_isBlocked, IsBlocked); // 0x10a
	CC_SYNTHESIZE(int, m_songPriority, SongPriority); // 0x10c
	CC_SYNTHESIZE(LevelSettingsObject*, m_levelSettings, LevelSettings); // 0x110 (not retained)
};

#endif
