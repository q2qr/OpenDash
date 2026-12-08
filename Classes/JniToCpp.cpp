#include "cocos2d.h"
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include <jni.h>
#include "AppDelegate.h"
#include "GameManager.h"
#include "GameStoreManager.h"
#include "PlayLayer.h"
#include "GooglePlayManager.h"
USING_NS_CC;

// Android JNI callbacks from com.customRobTop.JniToCpp (0x15ad90-0x15b330)

// 0x15ad90
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_didDismissInterstitial(JNIEnv* env, jobject thiz)
{
}

// 0x15ada0
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_didCloseInterstitial(JNIEnv* env, jobject thiz)
{
}

// 0x15adb0
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_didClickInterstitial(JNIEnv* env, jobject thiz)
{
}

// 0x15adc0
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_didCacheInterstitial(JNIEnv* env, jobject thiz, jstring location)
{
	std::string str = env->GetStringUTFChars(location, NULL);
	CCLog("Did cache %s", str.c_str());
	if (std::string(str) == std::string("mainMenu"))
		GameManager::sharedState()->showMainMenuAd();
}

// 0x15af80
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_showInterstitialFailed(JNIEnv* env, jobject thiz)
{
}

// 0x15af90
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_resumeSound(JNIEnv* env, jobject thiz)
{
	AppDelegate::get()->resumeSound();
}

// 0x15afc0
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_hideLoadingCircle(JNIEnv* env, jobject thiz)
{
	AppDelegate::get()->hideLoadingCircle();
}

// 1.93 @0x18a720: empty (MoreGamesManager is gone)
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_promoImageDownloaded(JNIEnv* env, jobject thiz)
{
}

// 0x15b090
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_itemPurchased(JNIEnv* env, jobject thiz, jstring item)
{
	std::string str = env->GetStringUTFChars(item, NULL);
	CCLog("ItemPurchased: %s", str.c_str());
	GameStoreManager::sharedState()->itemPurchased(str.c_str());
}

// 0x15b160
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_itemPurchaseFailed(JNIEnv* env, jobject thiz, jstring item)
{
	std::string str = env->GetStringUTFChars(item, NULL);
	CCLog("ItemPurchaseFailed: %s", str.c_str());
	GameStoreManager::sharedState()->itemPurchaseFailed(str.c_str());
}

// 0x15b230
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_itemRefunded(JNIEnv* env, jobject thiz, jstring item)
{
	std::string str = env->GetStringUTFChars(item, NULL);
	CCLog("ItemRefunded: %s", str.c_str());
	GameStoreManager::sharedState()->itemRefunded(str.c_str());
}

// 0x15b300
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_googlePlaySignedIn(JNIEnv* env, jobject thiz)
{
	GooglePlayManager::sharedState()->googlePlaySignedIn();
}

// 0x15b330
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_userDidAttemptToRateApp(JNIEnv* env, jobject thiz)
{
	GameManager::sharedState()->setDidRateGame(true);
}

// 1.93 @0x18aa00
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_videoAdShowed(JNIEnv* env, jobject thiz)
{
	GameManager::sharedState()->videoAdShowed();
}

// 1.93 @0x18aa30
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_videoAdHidden(JNIEnv* env, jobject thiz)
{
	GameManager::sharedState()->videoAdHidden();
}

// 1.93 @0x18aa60: empty
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_setupHSSAssets(JNIEnv* env, jobject thiz)
{
}

// 1.93 @0x18aa70
extern "C" JNIEXPORT void JNICALL Java_com_customRobTop_JniToCpp_everyplayRecordingStopped(JNIEnv* env, jobject thiz)
{
	CCLog("Recording stopped");
	if (GameManager::sharedState()->getPlayLayer() && GameManager::sharedState()->getPlayLayer()->getShouldRestartAfterStopped())
		GameManager::sharedState()->getPlayLayer()->startRecordingDelayed();
}

#endif
