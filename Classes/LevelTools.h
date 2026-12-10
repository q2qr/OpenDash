#ifndef _LEVEL_TOOLS_H_
#define _LEVEL_TOOLS_H_

#include "cocos2d.h"
#include <stdio.h>
#include "GJGameLevel.h"

class SongInfoObject;

class LevelTools
{
public:
    /**
    @brief Fetches the audio title of a song
    @param audio The number of the song you want to get the name of
     */
    static std::string getAudioTitle(int audio);
    static std::string getAudioFileName(int audio);
    static GJGameLevel* getLevel(int level, bool dontLoadString);
    static std::string getAudioString(int audio);
    static std::string nameForArtist(int artist);
    static std::string ytURLForArtist(int artist);
    static std::string ngURLForArtist(int artist);
    static std::string urlForAudio(int audio);
    static int artistForAudio(int audio);
    static std::string fbURLForArtist(int artist);
    static int getAudioBPM(int audio);
    static float offsetBPMForTrack(int audio);
    static float timeForXPos(float xPos, cocos2d::CCArray* speedObjects, int startSpeed);
    static SongInfoObject* getSongObject(int audio); // 1.93
    // 2.011
    static float xPosForTime(float time, cocos2d::CCArray* speedObjects, int startSpeed);
    static float distanceFromXPosForDuration(float xPos, float startTime, float duration, cocos2d::CCArray* speedObjects, int startSpeed);
    static bool verifyLevelIntegrity(std::string levelString, int levelID);
    static std::string base64EncodeString(std::string str);
    static std::string base64DecodeString(std::string str);
    static cocos2d::CCDictionary* createStarLevelDict();
    static cocos2d::CCDictionary* createOldStarLevelDict();
    static cocos2d::CCDictionary* createStarPackDict();
};

#endif