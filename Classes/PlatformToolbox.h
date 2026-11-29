#ifndef __GeometryDash__PlatformToolbox__
#define __GeometryDash__PlatformToolbox__

#include "cocos2d.h"

/**
@brief Manages platform-specific functionality
*/
class PlatformToolbox {
public:
    static bool shouldResumeSound();
    static bool isHD();
    static bool isLocalPlayerAuthenticated();
    static void activateGameCenter();
    static bool isNetworkAvailable();
    static void logEvent(char const* event);
    static void onNativePause();
	static void onNativeResume();
	static void onGameLaunch();
	static void setBlockBackButton(bool block);
    // google play
    static bool isSignedInGooglePlay();
    static void signInGooglePlay();
	static void signOutGooglePlay();
    // achievements
    static void showAchievements();
	static void reportAchievementWithID(char const* id, int percent);
    static void openAppPage();
	static void tryShowRateDialog(std::string appID);
	static void sendMail(char const* subject, char const* body, char const* recipient);
    static void reportLoadingFinished();
	static void onToggleKeyboard();
	static void setKeyboardState(bool open);

	static std::string getUniqueUserID();
	static std::string getUserID();

	// files
	static void saveAndEncryptStringToFile(std::string data, char const* fileName, char const* path);
	static std::string loadAndDecryptFileToString(char const* fileName, char const* path);
	static bool doesFileExist(std::string path);
	static void downloadAndSavePromoImage(std::string fileName, std::string gameName);
	static cocos2d::CCSprite* spriteFromSavedFile(std::string fileName);
	static void gameDidSave();
	static void toggleFullScreen();
	static bool isLowMemoryDevice();
	static void downloadAndSaveFile(std::string url, std::string fileName);
	static std::string pathForFile(std::string fileName);
};

#endif /* defined(__GeometryDash__PlatformToolbox__) */
