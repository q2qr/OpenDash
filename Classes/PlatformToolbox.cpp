#include "PlatformToolbox.h"
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "jni/JniHelper.h"
#endif
USING_NS_CC;

// this is actually seperated into a PlatformToolbox.m file on iOS so all of this ios is useless
// The 1.71 binary is the Android build: every JNI call below is reproduced from it (class path,
// method name and signature strings as the binary has them). 2.011 deletes every local reference it made
// (DeleteLocalRef, in the order below) after each call.

std::string PlatformToolbox::getUniqueUserID()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "getUserID", "()Ljava/lang/String;"))
	{
		jstring str = (jstring)t.env->CallStaticObjectMethod(t.classID, t.methodID);
		char const* chars = t.env->GetStringUTFChars(str, NULL);
		std::string ret = chars;
		t.env->ReleaseStringUTFChars(str, chars);
		t.env->DeleteLocalRef(str);
		t.env->DeleteLocalRef(t.classID);
		return ret;
	}
	return "";
#else
	return "1"; // Win32 port: no device ID on desktop, keeps the fixed placeholder the port already used
#endif
}

std::string PlatformToolbox::getUserID()
{
	return getUniqueUserID();
}

bool PlatformToolbox::isNetworkAvailable()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "isNetworkAvailable", "()Z"))
	{
		bool ret = t.env->CallStaticBooleanMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
		return ret;
	}
	return false;
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
	return true; // Win32 port: the local server is always reachable
#else
	return false;
#endif
}

void PlatformToolbox::onNativePause()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "onNativePause", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no native pause hook on desktop
#endif
}

void PlatformToolbox::onNativeResume()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "onNativeResume", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no native resume hook on desktop
#endif
}

void PlatformToolbox::onToggleKeyboard()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "onToggleKeyboard", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no soft keyboard on desktop
#endif
}

void PlatformToolbox::setKeyboardState(bool open)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "setKeyboardState", "(Z)V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID, open);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no soft keyboard on desktop
#endif
}

void PlatformToolbox::onGameLaunch()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "onGameLaunch", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no launch hook on desktop
#endif
}

void PlatformToolbox::setBlockBackButton(bool block)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "setBlockBackButton", "(Z)V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID, block);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no system back button on desktop
#endif
}

bool PlatformToolbox::shouldResumeSound()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "shouldResumeSound", "()Z"))
	{
		bool ret = t.env->CallStaticBooleanMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
		return ret;
	}
	return false;
#else
	return true; // Win32 port: desktop always resumes sound (kept from the earlier port)
#endif
}

void PlatformToolbox::reportLoadingFinished()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "loadingFinished", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no loading-finished hook on desktop
#endif
}

void PlatformToolbox::logEvent(char const* event)
{
	// 2.011: empty
}

void PlatformToolbox::activateGameCenter()
{
}

bool PlatformToolbox::isLocalPlayerAuthenticated()
{
	return false;
}

bool PlatformToolbox::isSignedInGooglePlay()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "gameServicesIsSignedIn", "()Z"))
	{
		bool ret = t.env->CallStaticBooleanMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
		return ret;
	}
	return false;
#else
	return false; // Win32 port: no Google Play on desktop
#endif
}

void PlatformToolbox::signInGooglePlay()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "gameServicesSignIn", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no Google Play on desktop
#endif
}

void PlatformToolbox::signOutGooglePlay()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "gameServicesSignOut", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no Google Play on desktop
#endif
}

void PlatformToolbox::reportAchievementWithID(char const* id, int percent)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	if (percent > 99)
	{
		JniMethodInfo t;
		if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "unlockAchievement", "(Ljava/lang/String;)V"))
		{
			jstring jStr = t.env->NewStringUTF(id);
			t.env->CallStaticVoidMethod(t.classID, t.methodID, jStr);
			t.env->DeleteLocalRef(jStr);
			t.env->DeleteLocalRef(t.classID);
		}
	}
#else
	// Win32 port: no Google Play achievements on desktop
#endif
}

void PlatformToolbox::showAchievements()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "showAchievements", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no Google Play achievements on desktop
#endif
}

void PlatformToolbox::sendMail(char const* subject, char const* body, char const* recipient)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "sendMail", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V"))
	{
		jstring jSubject = t.env->NewStringUTF(subject);
		jstring jBody = t.env->NewStringUTF(body);
		jstring jRecipient = t.env->NewStringUTF(recipient);
		t.env->CallStaticVoidMethod(t.classID, t.methodID, jSubject, jBody, jRecipient);
		t.env->DeleteLocalRef(jSubject);
		t.env->DeleteLocalRef(jBody);
		t.env->DeleteLocalRef(jRecipient);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no mail composer on desktop
#endif
}

void PlatformToolbox::tryShowRateDialog(std::string appID)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "tryShowRateDialog", "(Ljava/lang/String;)V"))
	{
		jstring jStr = t.env->NewStringUTF(appID.c_str());
		t.env->CallStaticVoidMethod(t.classID, t.methodID, jStr);
		t.env->DeleteLocalRef(jStr);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no rate dialog on desktop
#endif
}

void PlatformToolbox::openAppPage()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "openAppPage", "()V"))
	{
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no store page on desktop
#endif
}

void PlatformToolbox::saveAndEncryptStringToFile(std::string data, char const* fileName, char const* path)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	std::string fullPath = "";
	fullPath += path;
	fullPath += fileName;
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/SimpleCrypto", "saveAndEncryptStringToFile", "(Ljava/lang/String;Ljava/lang/String;)V"))
	{
		jstring jData = t.env->NewStringUTF(data.c_str());
		jstring jPath = t.env->NewStringUTF(fullPath.c_str());
		t.env->CallStaticVoidMethod(t.classID, t.methodID, jData, jPath);
		t.env->DeleteLocalRef(jData);
		t.env->DeleteLocalRef(jPath);
		t.env->DeleteLocalRef(t.classID);
	}
#else
	// Win32 port: no encrypted file storage on desktop
#endif
}

std::string PlatformToolbox::loadAndDecryptFileToString(char const* fileName, char const* path)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	std::string fullPath = "";
	fullPath += path;
	fullPath += fileName;
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/SimpleCrypto", "loadAndDecryptFileToString", "(Ljava/lang/String;)Ljava/lang/String;"))
	{
		jstring jPath = t.env->NewStringUTF(fullPath.c_str());
		jstring str = (jstring)t.env->CallStaticObjectMethod(t.classID, t.methodID, jPath);
		char const* chars = t.env->GetStringUTFChars(str, NULL);
		std::string ret = chars;
		t.env->ReleaseStringUTFChars(str, chars);
		t.env->DeleteLocalRef(jPath);
		t.env->DeleteLocalRef(str);
		t.env->DeleteLocalRef(t.classID);
		return ret;
	}
	return "";
#else
	return ""; // Win32 port: no encrypted file storage on desktop
#endif
}

bool PlatformToolbox::isHD()
{
	return false;
}

bool PlatformToolbox::doesFileExist(std::string path)
{
	return CCFileUtils::sharedFileUtils()->isFileExist(path.c_str());
}

void PlatformToolbox::downloadAndSavePromoImage(std::string fileName, std::string gameName)
{
	// 2.011: empty
}

CCSprite* PlatformToolbox::spriteFromSavedFile(std::string fileName)
{
	if (isHD())
	{
		std::string str = fileName.c_str();
		std::string from = ".png";
		std::string to = "-hd.png";
		size_t pos = 0;
		while ((pos = str.find(from, pos)) != std::string::npos)
		{
			str.replace(pos, from.length(), to);
			pos += to.length();
		}
		fileName = str;
	}

	CCSprite* sprite = CCSprite::create(fileName.c_str());
	if (sprite)
		return sprite;

	std::string savedPath = "/data/data/com.robtopx.geometryjump/";
	savedPath += fileName;
	return CCSprite::create(savedPath.c_str());
}

// in the Android binary these are empty stubs (the PC build implements the window/cursor ones)
void PlatformToolbox::gameDidSave()
{
}

bool PlatformToolbox::isLowMemoryDevice()
{
	return false;
}

void PlatformToolbox::toggleFullScreen(bool fullscreen) {}
void PlatformToolbox::resizeWindow(float width, float height) {}
void PlatformToolbox::refreshWindow() {}

CCSize PlatformToolbox::getDisplaySize()
{
	return CCSize(CCPoint(0.0f, 0.0f));
}

void PlatformToolbox::platformShutdown() {}
void PlatformToolbox::updateMouseControl() {}
void PlatformToolbox::toggleMouseControl(bool enable) {}

bool PlatformToolbox::isControllerConnected()
{
	return false;
}

void PlatformToolbox::updateWindowedSize(float width, float height) {}

std::string PlatformToolbox::getRawPath(char const* path)
{
	return "";
}

void PlatformToolbox::toggleCPUSleepMode(bool enable) {}
void PlatformToolbox::toggleVerticalSync(bool enable) {}
void PlatformToolbox::toggleCallGLFinish(bool enable) {}
void PlatformToolbox::toggleForceTimer(bool enable) {}

void PlatformToolbox::toggleSmoothFix(bool enable)
{
	CCDirector::sharedDirector()->setSmoothFix(enable);
}

void PlatformToolbox::hideCursor() {}
void PlatformToolbox::showCursor() {}
