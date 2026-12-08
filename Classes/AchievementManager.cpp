#include "AchievementManager.h"
#include "AchievementNotifier.h"
#include "PlatformToolbox.h"
#include "GameToolbox.h"

USING_NS_CC;

AchievementManager::AchievementManager()
{
	m_allAchievementsSorted = nullptr;
	m_allAchievements = nullptr;
	unk_0xf0 = 0;
	m_reportedAchievements = nullptr;
	m_dontNotifyAch = false;
}

static AchievementManager* pAchManager = NULL;

// @0x15b940
AchievementManager::~AchievementManager()
{
	pAchManager = NULL;
	CC_SAFE_RELEASE(m_reportedAchievements);
	CC_SAFE_RELEASE(m_allAchievements);
	CC_SAFE_RELEASE(m_allAchievementsSorted);
}

AchievementManager* AchievementManager::sharedState()
{
    if (!pAchManager)
    {
        pAchManager = new AchievementManager();
        pAchManager->init();
    }
    
    return pAchManager;
}

bool AchievementManager::init()
{
	// 1.93: m_reportedAchievements is now set by firstSetup / dataLoaded
	m_allAchievements = CCContentManager::sharedManager()->addDict("AchievementsDesc.plist", false);
	m_allAchievements->retain();
	m_allAchievementsSorted = getAllAchievementsSorted();
	m_allAchievementsSorted->retain();
	return true;
}

// 1.93 (GameManager::firstLoad)
void AchievementManager::firstSetup()
{
	setReportedAchievements(CCDictionary::create());
}

// 1.93 (GameManager::dataLoaded): merges into the current dict if there is one
void AchievementManager::dataLoaded(DS_Dictionary* dict)
{
	CCDictionary* reported = dict->getDictForKey("reportedAchievements");
	if (m_reportedAchievements)
		GameToolbox::mergeDictsSaveLargestInt(m_reportedAchievements, reported);
	else
		setReportedAchievements(reported);
}

// 1.93 (GameManager::encodeDataTo)
void AchievementManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("reportedAchievements", m_reportedAchievements);
}

void AchievementManager::setup()
{

}

void AchievementManager::checkAchFromUnlock(char const* achID)
{

}

void AchievementManager::notifyAchievementWithID(char const* achID)
{
	if (!m_dontNotifyAch) {
		if (m_allAchievements->objectForKey(achID)) {
			CCDictionary* tempDict = (CCDictionary*)m_allAchievements->objectForKey(achID);
			const char* title = tempDict->valueForKey("title")->getCString();
			const char* description = tempDict->valueForKey("achievedDescription")->getCString();
			const char* icon = tempDict->valueForKey("icon")->getCString();
			AchievementNotifier::sharedState()->notifyAchievement(title, description, icon);
		}
	}
}

void AchievementManager::reportAchievementWithID(char const* achID, int percentage, bool dontNotify)
{
	if (isAchievementEarned(achID))
		return;

	if (percentForAchievement(achID) < percentage) {
		m_reportedAchievements->setObject(CCString::createWithFormat("%i", percentage), achID);
		reportPlatformAchievementWithID(achID, percentage);
	}

	if (percentage > 99 && !dontNotify)
		sharedState()->notifyAchievementWithID(achID);
}

void AchievementManager::reportPlatformAchievementWithID(char const* achID, int percentage)
{
	CCDictionary* ach = (CCDictionary*)m_allAchievements->objectForKey(achID);
	if (!ach)
		return;

	const char* googleID = ach->valueForKey("googleID")->getCString();
	if (!googleID)
		return;

	if (std::string(googleID) != std::string("")) {
		PlatformToolbox::reportAchievementWithID(googleID, percentage);
	}
}

bool AchievementManager::isAchievementEarned(char const* achID)
{
	return 99 < percentForAchievement(achID);
}

bool AchievementManager::areAchievementsEarned(CCArray* achSet)
{
	for (unsigned int i = 0; i < achSet->count(); i++) {
		if (!isAchievementEarned(((CCString*)achSet->objectAtIndex(i))->getCString()))
			return false;
	}
	return true;
}

int AchievementManager::percentForAchievement(char const* achID)
{
	return m_reportedAchievements->valueForKey(achID)->intValue();
}

int AchievementManager::percentageForCount(int count, int total)
{
	double percent = floor((float)count / (float)total * 100.0f);
	if (100.0 > percent)
		return (int)percent;
	return 100;
}

static int achievementCompare(const void* a, const void* b)
{
	CCDictionary* achA = *(CCDictionary**)a;
	CCDictionary* achB = *(CCDictionary**)b;
	float orderA = achA->valueForKey("order")->floatValue();
	float orderB = achB->valueForKey("order")->floatValue();
	return (int)(orderA * 1000.0f - orderB * 1000.0f);
}

CCArray* AchievementManager::getAllAchievementsSorted()
{
	CCArray* keys = m_allAchievements->allKeys();
	CCArray* achievements = CCArray::create();
	for (unsigned int i = 0; i < keys->count(); i++) {
		std::string key = ((CCString*)keys->objectAtIndex(i))->getCString();
		achievements->addObject(m_allAchievements->objectForKey(key));
	}

	if (achievements->count())
		qsort(achievements->data->arr, achievements->data->num, sizeof(CCObject*), achievementCompare);

	return achievements;
}

// 1.93: the list is sorted once in init
CCArray* AchievementManager::getAllAchievements()
{
	return m_allAchievementsSorted;
}

CCDictionary* AchievementManager::getAchievementsWithID(char const* achID)
{
	return (CCDictionary*)m_allAchievements->objectForKey(achID);
}

void AchievementManager::resetAchievement(char const* achID)
{
	m_reportedAchievements->removeObjectForKey(achID);
}

void AchievementManager::resetAchievements()
{
	m_reportedAchievements->removeAllObjects();
}