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
	// 2.011: each achievement gets the "icon" it unlocks from the reward dict
	CCDictionary* rewards = getAchievementRewardDict();
	CCArray* keys = m_allAchievements->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++)
	{
		const char* key = keys->stringAtIndex(i)->getCString();
		CCDictionary* achievement = static_cast<CCDictionary*>(m_allAchievements->objectForKey(std::string(key)));
		std::string icon = rewards->valueForKey(std::string(key))->getCString();
		achievement->setObject(CCString::create(std::string(icon.c_str())), std::string("icon"));
	}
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
	CCDictionary* reported = dict->getDictForKey("reportedAchievements", false);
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

// 2.011 @0x1c30c0: achievement id -> unlocked icon ("" = none)
CCDictionary* AchievementManager::getAchievementRewardDict()
{
	CCDictionary* dict = CCDictionary::create();
	dict->setObject(CCString::create(std::string("ship_11")), std::string("geometry.ach.mappacks04"));
	dict->setObject(CCString::create(std::string("color_12")), std::string("geometry.ach.custom01"));
	dict->setObject(CCString::create(std::string("color_19")), std::string("geometry.ach.level16a"));
	dict->setObject(CCString::create(std::string("color_21")), std::string("geometry.ach.level17a"));
	dict->setObject(CCString::create(std::string("color_11")), std::string("geometry.ach.level07a"));
	dict->setObject(CCString::create(std::string("color_18")), std::string("geometry.ach.level15a"));
	dict->setObject(CCString::create(std::string("color_22")), std::string("geometry.ach.level18a"));
	dict->setObject(CCString::create(std::string("color_10")), std::string("geometry.ach.level06a"));
	dict->setObject(CCString::create(std::string("bird_02")), std::string("geometry.ach.level14a"));
	dict->setObject(CCString::create(std::string("color_13")), std::string("geometry.ach.level08a"));
	dict->setObject(CCString::create(std::string("color_09")), std::string("geometry.ach.level05a"));
	dict->setObject(CCString::create(std::string("color_17")), std::string("geometry.ach.level13a"));
	dict->setObject(CCString::create(std::string("icon_46")), std::string("geometry.ach.creator01"));
	dict->setObject(CCString::create(std::string("color_08")), std::string("geometry.ach.level04a"));
	dict->setObject(CCString::create(std::string("color_15")), std::string("geometry.ach.level12a"));
	dict->setObject(CCString::create(std::string("color_26")), std::string("geometry.ach.level20a"));
	dict->setObject(CCString::create(std::string("color_07")), std::string("geometry.ach.level03a"));
	dict->setObject(CCString::create(std::string("color_14")), std::string("geometry.ach.level11a"));
	dict->setObject(CCString::create(std::string("icon_51")), std::string("geometry.ach.secret07"));
	dict->setObject(CCString::create(std::string("color_06")), std::string("geometry.ach.level02a"));
	dict->setObject(CCString::create(std::string("ship_16")), std::string("geometry.ach.coins18"));
	dict->setObject(CCString::create(std::string("color2_06")), std::string("geometry.ach.jump01"));
	dict->setObject(CCString::create(std::string("bird_06")), std::string("geometry.ach.coins13"));
	dict->setObject(CCString::create(std::string("icon_17")), std::string("geometry.ach.level10a"));
	dict->setObject(CCString::create(std::string("ball_09")), std::string("geometry.ach.stars12"));
	dict->setObject(CCString::create(std::string("color_05")), std::string("geometry.ach.level01a"));
	dict->setObject(CCString::create(std::string("color2_27")), std::string("geometry.ach.friends01"));
	dict->setObject(CCString::create(std::string("icon_41")), std::string("geometry.ach.secret02"));
	dict->setObject(CCString::create(std::string("icon_50")), std::string("geometry.ach.secret12"));
	dict->setObject(CCString::create(std::string("color2_07")), std::string("geometry.ach.attempt01"));
	dict->setObject(CCString::create(std::string("dart_10")), std::string("geometry.ach.usercoins18"));
	dict->setObject(CCString::create(std::string("icon_47")), std::string("geometry.ach.steam01"));
	dict->setObject(CCString::create(std::string("icon_53")), std::string("geometry.ach.usercoins07"));
	dict->setObject(CCString::create(std::string("color2_14")), std::string("geometry.ach.facebook"));
	dict->setObject(CCString::create(std::string("ship_21")), std::string("geometry.ach.usercoins14"));
	dict->setObject(CCString::create(std::string("robot_04")), std::string("geometry.ach.usercoins21"));
	dict->setObject(CCString::create(std::string("bird_10")), std::string("geometry.ach.mappacks07"));
	dict->setObject(CCString::create(std::string("color_16")), std::string("geometry.ach.coins06"));
	dict->setObject(CCString::create(std::string("icon_31")), std::string("geometry.ach.coins01"));
	dict->setObject(CCString::create(std::string("ball_17")), std::string("geometry.ach.usercoins10"));
	dict->setObject(CCString::create(std::string("dart_04")), std::string("geometry.ach.usercoins03"));
	dict->setObject(CCString::create(std::string("color_24")), std::string("geometry.ach.rateDiff03"));
	dict->setObject(CCString::create(std::string("ship_04")), std::string("geometry.ach.stars05"));
	dict->setObject(CCString::create(std::string("ship_17")), std::string("geometry.ach.custom08"));
	dict->setObject(CCString::create(std::string("icon_36")), std::string("geometry.ach.custom03"));
	dict->setObject(CCString::create(std::string("icon_59")), std::string("geometry.ach.demoncoin03"));
	dict->setObject(CCString::create(std::string("bird_18")), std::string("geometry.ach.coins24"));
	dict->setObject(CCString::create(std::string("bird_16")), std::string("geometry.ach.creator02"));
	dict->setObject(CCString::create(std::string("ship_08")), std::string("geometry.ach.demon07"));
	dict->setObject(CCString::create(std::string("icon_20")), std::string("geometry.ach.demon02"));
	dict->setObject(CCString::create(std::string("robot_02")), std::string("geometry.ach.secret09"));
	dict->setObject(CCString::create(std::string("bird_12")), std::string("geometry.ach.secret14"));
	dict->setObject(CCString::create(std::string("color_28")), std::string("geometry.ach.friends02"));
	dict->setObject(CCString::create(std::string("color2_22")), std::string("geometry.ach.secret04"));
	dict->setObject(CCString::create(std::string("dart_09")), std::string("geometry.ach.stars16"));
	dict->setObject(CCString::create(std::string("ship_10")), std::string("geometry.ach.mappacks02"));
	dict->setObject(CCString::create(std::string("ship_18")), std::string("geometry.ach.stars11"));
	dict->setObject(CCString::create(std::string("bird_08")), std::string("geometry.ach.coins17"));
	dict->setObject(CCString::create(std::string("icon_38")), std::string("geometry.ach.coins12"));
	dict->setObject(CCString::create(std::string("color2_08")), std::string("geometry.ach.attempt02"));
	dict->setObject(CCString::create(std::string("color2_09")), std::string("geometry.ach.like"));
	dict->setObject(CCString::create(std::string("icon_13")), std::string("geometry.ach.rate"));
	dict->setObject(CCString::create(std::string("color2_05")), std::string("geometry.ach.moreGames"));
	dict->setObject(CCString::create(std::string("ball_12")), std::string("geometry.ach.secret03b"));
	dict->setObject(CCString::create(std::string("icon_29")), std::string("geometry.ach.stars09"));
	dict->setObject(CCString::create(std::string("icon_32")), std::string("geometry.ach.coins05"));
	dict->setObject(CCString::create(std::string("icon_26")), std::string("geometry.ach.stars04"));
	dict->setObject(CCString::create(std::string("bird_17")), std::string("geometry.ach.usercoins17"));
	dict->setObject(CCString::create(std::string("bird_13")), std::string("geometry.ach.usercoins06"));
	dict->setObject(CCString::create(std::string("dart_07")), std::string("geometry.ach.usercoins13"));
	dict->setObject(CCString::create(std::string("ball_18")), std::string("geometry.ach.usercoins20"));
	dict->setObject(CCString::create(std::string("color_20")), std::string("geometry.ach.custom05"));
	dict->setObject(CCString::create(std::string("ball_07")), std::string("geometry.ach.mappacks05"));
	dict->setObject(CCString::create(std::string("icon_49")), std::string("geometry.ach.usercoins02"));
	dict->setObject(CCString::create(std::string("ship_24")), std::string("geometry.ach.coins23"));
	dict->setObject(CCString::create(std::string("ship_06")), std::string("geometry.ach.demon06"));
	dict->setObject(CCString::create(std::string("icon_19")), std::string("geometry.ach.demon01"));
	dict->setObject(CCString::create(std::string("color2_26")), std::string("geometry.ach.followCreator"));
	dict->setObject(CCString::create(std::string("icon_60")), std::string("geometry.ach.demoncoin02"));
	dict->setObject(CCString::create(std::string("")), std::string("geometry.ach.secret06"));
	dict->setObject(CCString::create(std::string("bird_07")), std::string("geometry.ach.coins16"));
	dict->setObject(CCString::create(std::string("ship_19")), std::string("geometry.ach.stars15"));
	dict->setObject(CCString::create(std::string("ship_14")), std::string("geometry.ach.coins11"));
	dict->setObject(CCString::create(std::string("icon_30")), std::string("geometry.ach.stars10"));
	dict->setObject(CCString::create(std::string("color2_15")), std::string("geometry.ach.attempt03"));
	dict->setObject(CCString::create(std::string("dart_11")), std::string("geometry.ach.mappacks10"));
	dict->setObject(CCString::create(std::string("color2_20")), std::string("geometry.ach.secret01"));
	dict->setObject(CCString::create(std::string("icon_55")), std::string("geometry.ach.secret11"));
	dict->setObject(CCString::create(std::string("dart_05")), std::string("geometry.ach.rateDiff02b"));
	dict->setObject(CCString::create(std::string("icon_58")), std::string("geometry.ach.mappacks08"));
	dict->setObject(CCString::create(std::string("icon_57")), std::string("geometry.ach.rateDiff04"));
	dict->setObject(CCString::create(std::string("bird_04")), std::string("geometry.ach.coins09"));
	dict->setObject(CCString::create(std::string("icon_28")), std::string("geometry.ach.stars08"));
	dict->setObject(CCString::create(std::string("bird_03")), std::string("geometry.ach.coins04"));
	dict->setObject(CCString::create(std::string("icon_25")), std::string("geometry.ach.stars03"));
	dict->setObject(CCString::create(std::string("ship_15")), std::string("geometry.ach.custom07"));
	dict->setObject(CCString::create(std::string("robot_03")), std::string("geometry.ach.level19b"));
	dict->setObject(CCString::create(std::string("icon_12")), std::string("geometry.ach.custom02"));
	dict->setObject(CCString::create(std::string("icon_56")), std::string("geometry.ach.coins22"));
	dict->setObject(CCString::create(std::string("icon_16")), std::string("geometry.ach.level09b"));
	dict->setObject(CCString::create(std::string("icon_52")), std::string("geometry.ach.usercoins16"));
	dict->setObject(CCString::create(std::string("ship_03")), std::string("geometry.ach.demon05"));
	dict->setObject(CCString::create(std::string("icon_14")), std::string("geometry.ach.level08b"));
	dict->setObject(CCString::create(std::string("icon_42")), std::string("geometry.ach.level16b"));
	dict->setObject(CCString::create(std::string("ship_23")), std::string("geometry.ach.usercoins09"));
	dict->setObject(CCString::create(std::string("icon_44")), std::string("geometry.ach.level17b"));
	dict->setObject(CCString::create(std::string("icon_35")), std::string("geometry.ach.level15b"));
	dict->setObject(CCString::create(std::string("ball_16")), std::string("geometry.ach.usercoins05"));
	dict->setObject(CCString::create(std::string("icon_10")), std::string("geometry.ach.level06b"));
	dict->setObject(CCString::create(std::string("icon_54")), std::string("geometry.ach.usercoins12"));
	dict->setObject(CCString::create(std::string("color2_16")), std::string("geometry.ach.level14b"));
	dict->setObject(CCString::create(std::string("icon_09")), std::string("geometry.ach.level05b"));
	dict->setObject(CCString::create(std::string("ship_09")), std::string("geometry.ach.level13b"));
	dict->setObject(CCString::create(std::string("special_02")), std::string("geometry.ach.mappacks03"));
	dict->setObject(CCString::create(std::string("icon_08")), std::string("geometry.ach.level04b"));
	dict->setObject(CCString::create(std::string("icon_27")), std::string("geometry.ach.level12b"));
	dict->setObject(CCString::create(std::string("robot_05")), std::string("geometry.ach.level20b"));
	dict->setObject(CCString::create(std::string("icon_07")), std::string("geometry.ach.level03b"));
	dict->setObject(CCString::create(std::string("color2_18")), std::string("geometry.ach.attempt04"));
	dict->setObject(CCString::create(std::string("dart_02")), std::string("geometry.ach.usercoins01"));
	dict->setObject(CCString::create(std::string("icon_06")), std::string("geometry.ach.level02b"));
	dict->setObject(CCString::create(std::string("icon_18")), std::string("geometry.ach.level10b"));
	dict->setObject(CCString::create(std::string("ship_02")), std::string("geometry.ach.level11b"));
	dict->setObject(CCString::create(std::string("icon_05")), std::string("geometry.ach.level01b"));
	dict->setObject(CCString::create(std::string("ship_12")), std::string("geometry.ach.coins15"));
	dict->setObject(CCString::create(std::string("color_27")), std::string("geometry.ach.like02b"));
	dict->setObject(CCString::create(std::string("ball_13")), std::string("geometry.ach.jump05"));
	dict->setObject(CCString::create(std::string("ball_04")), std::string("geometry.ach.coins10"));
	dict->setObject(CCString::create(std::string("icon_61")), std::string("geometry.ach.stars14"));
	dict->setObject(CCString::create(std::string("icon_11")), std::string("geometry.ach.level07b"));
	dict->setObject(CCString::create(std::string("icon_45")), std::string("geometry.ach.level18b"));
	dict->setObject(CCString::create(std::string("color2_10")), std::string("geometry.ach.rateDiff"));
	dict->setObject(CCString::create(std::string("color2_25")), std::string("geometry.ach.followCreator02"));
	dict->setObject(CCString::create(std::string("color2_11")), std::string("geometry.ach.submit"));
	dict->setObject(CCString::create(std::string("color2_19")), std::string("geometry.ach.special01"));
	dict->setObject(CCString::create(std::string("icon_39")), std::string("geometry.ach.secret03"));
	dict->setObject(CCString::create(std::string("bird_11")), std::string("geometry.ach.secret08"));
	dict->setObject(CCString::create(std::string("ship_20")), std::string("geometry.ach.secret13"));
	dict->setObject(CCString::create(std::string("bird_14")), std::string("geometry.ach.demoncoin01"));
	dict->setObject(CCString::create(std::string("ship_07")), std::string("geometry.ach.stars07"));
	dict->setObject(CCString::create(std::string("icon_34")), std::string("geometry.ach.coins08"));
	dict->setObject(CCString::create(std::string("icon_24")), std::string("geometry.ach.stars02"));
	dict->setObject(CCString::create(std::string("color2_17")), std::string("geometry.ach.coins03"));
	dict->setObject(CCString::create(std::string("bird_15")), std::string("geometry.ach.demon11"));
	dict->setObject(CCString::create(std::string("special_03")), std::string("geometry.ach.like04"));
	dict->setObject(CCString::create(std::string("ball_08")), std::string("geometry.ach.mappacks06"));
	dict->setObject(CCString::create(std::string("bird_05")), std::string("geometry.ach.jump04"));
	dict->setObject(CCString::create(std::string("color2_23")), std::string("geometry.ach.rateDiff02"));
	dict->setObject(CCString::create(std::string("ship_13")), std::string("geometry.ach.custom04"));
	dict->setObject(CCString::create(std::string("ball_14")), std::string("geometry.ach.coins21"));
	dict->setObject(CCString::create(std::string("icon_37")), std::string("geometry.ach.demon09"));
	dict->setObject(CCString::create(std::string("icon_22")), std::string("geometry.ach.demon04"));
	dict->setObject(CCString::create(std::string("ship_22")), std::string("geometry.ach.usercoins19"));
	dict->setObject(CCString::create(std::string("dart_03")), std::string("geometry.ach.attempt05"));
	dict->setObject(CCString::create(std::string("special_04")), std::string("geometry.ach.secret15"));
	dict->setObject(CCString::create(std::string("dart_06")), std::string("geometry.ach.usercoins08"));
	dict->setObject(CCString::create(std::string("color_23")), std::string("geometry.ach.like03"));
	dict->setObject(CCString::create(std::string("icon_62")), std::string("geometry.ach.secret05"));
	dict->setObject(CCString::create(std::string("icon_43")), std::string("geometry.ach.coins19"));
	dict->setObject(CCString::create(std::string("ball_11")), std::string("geometry.ach.usercoins15"));
	dict->setObject(CCString::create(std::string("ball_06")), std::string("geometry.ach.coins14"));
	dict->setObject(CCString::create(std::string("dart_12")), std::string("geometry.ach.stars13"));
	dict->setObject(CCString::create(std::string("color2_13")), std::string("geometry.ach.jump03"));
	dict->setObject(CCString::create(std::string("dart_08")), std::string("geometry.ach.secret10"));
	dict->setObject(CCString::create(std::string("ship_25")), std::string("geometry.ach.usercoins04"));
	dict->setObject(CCString::create(std::string("ball_15")), std::string("geometry.ach.mappacks09"));
	dict->setObject(CCString::create(std::string("robot_06")), std::string("geometry.ach.usercoins11"));
	dict->setObject(CCString::create(std::string("icon_33")), std::string("geometry.ach.mappacks01"));
	dict->setObject(CCString::create(std::string("icon_48")), std::string("geometry.ach.steam02"));
	dict->setObject(CCString::create(std::string("ball_03")), std::string("geometry.ach.coins07"));
	dict->setObject(CCString::create(std::string("ship_05")), std::string("geometry.ach.stars06"));
	dict->setObject(CCString::create(std::string("ball_02")), std::string("geometry.ach.coins02"));
	dict->setObject(CCString::create(std::string("icon_23")), std::string("geometry.ach.stars01"));
	dict->setObject(CCString::create(std::string("ball_10")), std::string("geometry.ach.demon10"));
	dict->setObject(CCString::create(std::string("color2_21")), std::string("geometry.ach.youtube"));
	dict->setObject(CCString::create(std::string("color2_24")), std::string("geometry.ach.like02"));
	dict->setObject(CCString::create(std::string("color2_12")), std::string("geometry.ach.jump02"));
	dict->setObject(CCString::create(std::string("icon_40")), std::string("geometry.ach.custom06"));
	dict->setObject(CCString::create(std::string("color_25")), std::string("geometry.ach.level19a"));
	dict->setObject(CCString::create(std::string("color2_28")), std::string("geometry.ach.secret02b"));
	dict->setObject(CCString::create(std::string("bird_09")), std::string("geometry.ach.coins20"));
	dict->setObject(CCString::create(std::string("ball_05")), std::string("geometry.ach.demon08"));
	dict->setObject(CCString::create(std::string("icon_15")), std::string("geometry.ach.level09a"));
	dict->setObject(CCString::create(std::string("icon_21")), std::string("geometry.ach.demon03"));
	dict->setObject(CCString::create(std::string("dart_13")), std::string("geometry.ach.secret16"));
	dict->setObject(CCString::create(std::string("icon_63")), std::string("geometry.ach.creator03"));
	dict->setObject(CCString::create(std::string("icon_64")), std::string("geometry.ach.secret17"));
	return dict;
}
