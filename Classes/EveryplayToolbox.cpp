#include "EveryplayToolbox.h"
#include "GJGameLevel.h"
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "jni/JniHelper.h"
#endif
USING_NS_CC;

// 1.93: Everyplay (gameplay recording) SDK bridge; JNI on Android, nothing on other platforms

void EveryplayToolbox::firstSetup()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "setupEveryplay", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#endif
}

bool EveryplayToolbox::isLowEndDevice()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "isLowEndDevice", "()Z"))
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID);
#endif
	return false;
}

bool EveryplayToolbox::isEveryplaySupported()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "isEveryplaySupported", "()Z"))
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID);
#endif
	return false;
}

bool EveryplayToolbox::isRecordingSupported()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "isRecordingSupported", "()Z"))
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID);
#endif
	return false;
}

bool EveryplayToolbox::isPaused()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "isRecordingPaused", "()Z"))
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID);
#endif
	return false;
}

bool EveryplayToolbox::isRecording()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "isRecording", "()Z"))
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID);
#endif
	return false;
}

void EveryplayToolbox::startRecording()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "startRecording", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#endif
}

void EveryplayToolbox::stopRecording()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "stopRecording", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#endif
}

void EveryplayToolbox::resumeRecording()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "resumeRecording", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#endif
}

void EveryplayToolbox::pauseRecording()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "pauseRecording", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#endif
}

void EveryplayToolbox::playLastRecording()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "playLastRecording", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#endif
}

void EveryplayToolbox::setMetadataFromLevel(GJGameLevel* level)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "setEveryplayMetadata", "(Ljava/lang/String;Ljava/lang/String;)V"))
	{
		jstring levelID = t.env->NewStringUTF(CCString::createWithFormat("%i", level->getLevelID())->getCString());
		jstring levelName = t.env->NewStringUTF(level->getLevelName().c_str());
		t.env->CallStaticVoidMethod(t.classID, t.methodID, levelID, levelName);
	}
#endif
}

void EveryplayToolbox::showEveryplay()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "showEveryplay", "()V"))
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
#endif
}
