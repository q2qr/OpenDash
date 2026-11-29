#ifndef _LEVEL_TOOLS_H_
#define _LEVEL_TOOLS_H_

#include "cocos2d.h"
#include <stdio.h>
#include "GJGameLevel.h"

class LevelTools
{
public:
    /**
    @brief Fetches the audio title of a song
    @param audio The number of the song you want to get the name of
     */
    static const char* getAudioTitle(int audio);
    static const char* getAudioFileName(int audio);
    static GJGameLevel* getLevel(int level);
    static std::string getAudioString(int audio);
    static const char* nameForArtist(int artist);
    static const char* ytURLForArtist(int artist);
    static const char* ngURLForArtist(int artist);
    static const char* urlForAudio(int audio);
    static int artistForAudio(int audio);
    static const char* fbURLForArtist(int artist);
    static int getAudioBPM(int audio);
    static float offsetBPMForTrack(int audio);
    static float timeForXPos(float xPos, cocos2d::CCArray* speedObjects, int startSpeed);
};

#endif