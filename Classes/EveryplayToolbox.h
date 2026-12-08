#ifndef __EVERYPLAY_TOOLBOX_H__
#define __EVERYPLAY_TOOLBOX_H__

#include "cocos2d.h"

class GJGameLevel;

class EveryplayToolbox {
public:
	static void firstSetup();
	static bool isLowEndDevice();
	static bool isEveryplaySupported();
	static bool isRecordingSupported();
	static bool isPaused();
	static bool isRecording();
	static void startRecording();
	static void stopRecording();
	static void resumeRecording();
	static void pauseRecording();
	static void playLastRecording();
	static void setMetadataFromLevel(GJGameLevel* level);
	static void showEveryplay();
};

#endif
