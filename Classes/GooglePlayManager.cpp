#include "GooglePlayManager.h"
USING_NS_CC;

static GooglePlayManager* gGPM = NULL;

GooglePlayManager::~GooglePlayManager()
{
	gGPM = NULL;
}

GooglePlayManager* GooglePlayManager::sharedState()
{
	if (!gGPM)
	{
		gGPM = new GooglePlayManager();
		gGPM->init();
	}

	return gGPM;
}

bool GooglePlayManager::init()
{
	return true;
}

void GooglePlayManager::googlePlaySignedIn()
{
	CCLog("Google Play Signed In");
	if (m_delegate)
		m_delegate->googlePlaySignedIn();
	if (m_delegate2)
		m_delegate2->googlePlaySignedIn();
}
