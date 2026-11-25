#include "AdToolbox.h"
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "jni/JniHelper.h"
#endif
USING_NS_CC;

void AdToolbox::setupAds()
{
}

void AdToolbox::enableBanner()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "enableBanner", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#else
	// Win32 port: no ads on desktop
#endif
}

void AdToolbox::disableBanner()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "disableBanner", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#else
	// Win32 port: no ads on desktop
#endif
}

void AdToolbox::showInterstitial()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "showInterstitial", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#else
	// Win32 port: no ads on desktop
#endif
}

void AdToolbox::cacheInterstitial()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "cacheInterstitial", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#else
	// Win32 port: no ads on desktop
#endif
}

bool AdToolbox::hasCachedInterstitial()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "hasCachedInterstitial", "()Z"))
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID);
	return false;
#else
	return false; // Win32 port: no ads on desktop
#endif
}

bool AdToolbox::hasCachedMoreApps()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "hasCachedMoreApps", "()Z"))
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID) != 0;
	return false;
#else
	return false; // Win32 port: no ads on desktop
#endif
}

bool AdToolbox::hasCachedInterstitial(std::string location)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "hasCachedInterstitial", "(Ljava/lang/String;)Z"))
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID, t.env->NewStringUTF(location.c_str())) != 0;
	return false;
#else
	return false; // Win32 port: no ads on desktop
#endif
}

void AdToolbox::cacheMoreApps()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "cacheMoreApps", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#else
	// Win32 port: no ads on desktop
#endif
}

void AdToolbox::showMoreApps()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "showMoreApps", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#else
	// Win32 port: no ads on desktop
#endif
}

void AdToolbox::cacheInterstitial(std::string location)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "cacheInterstitial", "(Ljava/lang/String;)V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID, t.env->NewStringUTF(location.c_str()));
#else
	// Win32 port: no ads on desktop
#endif
}

void AdToolbox::showInterstitial(std::string location)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "showInterstitial", "(Ljava/lang/String;)V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID, t.env->NewStringUTF(location.c_str()));
#else
	// Win32 port: no ads on desktop
#endif
}
