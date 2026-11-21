#include "StoreToolbox.h"
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "jni/JniHelper.h"
#endif
USING_NS_CC;

// 0x15a900 (empty in the binary)
void StoreToolbox::setupStore()
{
}

// 0x15a910 (empty in the binary)
void StoreToolbox::doICheck()
{
}

// 0x15a920
void StoreToolbox::restorePurchases()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "restorePurchases", "()V")) {
		t.env->CallStaticVoidMethod(t.classID, t.methodID);
	}
#else
	// Win32 port: no in-app billing on desktop
#endif
}

// 0x15a980
void StoreToolbox::purchaseItem(char const* item)
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "purchaseItem", "(Ljava/lang/String;)V")) {
		jstring jItem = t.env->NewStringUTF(item);
		// the binary calls a ()V-returning Java method through CallStaticObjectMethod
		t.env->CallStaticObjectMethod(t.classID, t.methodID, jItem);
	}
#else
	// Win32 port: no in-app billing on desktop
#endif
}

// 0x15aa00
bool StoreToolbox::isBillingSupported()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	JniMethodInfo t;
	if (JniHelper::getStaticMethodInfo(t, "com/customRobTop/BaseRobTopActivity", "isBillingSupported", "()Z")) {
		return t.env->CallStaticBooleanMethod(t.classID, t.methodID);
	}
	return false;
#else
	// Win32 port: no in-app billing on desktop
	return false;
#endif
}
