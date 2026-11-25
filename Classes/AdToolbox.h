#ifndef __GeometryDash__AdToolbox__
#define __GeometryDash__AdToolbox__

#include "cocos2d.h"

/**
@brief Used in GD Lite to load ads.
*/
class AdToolbox {
public:
    static void setupAds();
	static void enableBanner();
	static void disableBanner();
    static void showInterstitial();
	static void cacheInterstitial();
	static bool hasCachedInterstitial();
	static bool hasCachedInterstitial(std::string location);
	static void cacheInterstitial(std::string location);
	static void showInterstitial(std::string location);
	static bool hasCachedMoreApps();
	static void cacheMoreApps();
	static void showMoreApps();
};

#endif
