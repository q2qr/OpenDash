#include "GJUserScore.h"
#include "GJAccountManager.h"
#include "GameManager.h"
USING_NS_CC;

// inlined into create in the binary (2.011 @0x313ae0; 0x110 userCoins is not zeroed there)
GJUserScore::GJUserScore()
{
	m_scoreType = (GJScoreType)0;
	m_userID = 0;
	m_accountID = 0;
	m_stars = 0;
	m_demons = 0;
	m_rank = 0;
	m_levels = 0;
	m_coins = 0;
	m_icon = 0;
	m_color1 = 0;
	m_color2 = 0;
	m_special = 0;
	m_iconType = 0;
	m_messageSetting = 0;
	m_friendReqSetting = 0;
	m_ytUsername = "";
	m_accIcon = 1;
	m_ship = 1;
	m_ball = 1;
	m_bird = 1;
	m_dart = 1;
	m_robot = 1;
	m_streak = 1;
	m_glow = false;
	m_globalRank = 0;
	m_friendStatus = GJFriendStatus::None;
	m_newMessages = 0;
	m_newRequests = 0;
	m_newFriends = 0;
	m_isNewRelation = false;
	m_isToggled = false;
	m_dateString = "";
}

GJUserScore::~GJUserScore()
{
}

GJUserScore* GJUserScore::create()
{
	GJUserScore* pRet = new GJUserScore();
	if (pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

GJUserScore* GJUserScore::create(CCDictionary* dict)
{
	std::string userName = dict->valueForKey("1")->getCString();
	std::string userUDID = dict->valueForKey("7")->getCString();
	int userID = dict->valueForKey("2")->intValue();
	int stars = dict->valueForKey("3")->intValue();
	int demons = dict->valueForKey("4")->intValue();
	int rank = dict->valueForKey("6")->intValue();
	int levels = dict->valueForKey("8")->intValue();
	int coins = dict->valueForKey("13")->intValue();
	int icon = dict->valueForKey("9")->intValue();
	int color1 = dict->valueForKey("10")->intValue();
	int color2 = dict->valueForKey("11")->intValue();
	int iconType = dict->valueForKey("14")->intValue();
	int special = dict->valueForKey("15")->intValue();
	int accountID = dict->valueForKey("16")->intValue();
	int userCoins = dict->valueForKey("17")->intValue();
	bool isNewRelation = dict->valueForKey("41")->boolValue();
	int messageSetting = dict->valueForKey("18")->intValue();

	GJUserScore* score = GJUserScore::create();
	score->setUserName(userName);
	score->setUserUDID(userUDID);
	score->setUserID(userID);
	score->setStars(stars);
	score->setDemons(demons);
	score->setRank(rank);
	score->setLevels(levels);
	score->setCoins(coins);
	score->setUserCoins(userCoins);
	score->setIconType(iconType);
	score->setSpecial(special);
	score->setAccountID(accountID);
	score->setIcon(icon);
	score->setColor1(color1);
	score->setColor2(color2);
	score->setIsNewRelation(isNewRelation);
	score->setMessageSetting(messageSetting);

	// 2.011: "29" marks a full user info response
	if (dict->valueForKey("29")->boolValue()) {
		int friendReqSetting = dict->valueForKey("19")->intValue();
		std::string ytUsername = dict->valueForKey("20")->getCString();
		int accIcon = dict->valueForKey("21")->intValue();
		int ship = dict->valueForKey("22")->intValue();
		int ball = dict->valueForKey("23")->intValue();
		int bird = dict->valueForKey("24")->intValue();
		int dart = dict->valueForKey("25")->intValue();
		int robot = dict->valueForKey("26")->intValue();
		int streak = dict->valueForKey("27")->intValue();
		bool glow = dict->valueForKey("28")->boolValue();
		int globalRank = dict->valueForKey("30")->intValue();
		int friendStatus = dict->valueForKey("31")->intValue();
		int newMessages = dict->valueForKey("38")->intValue();
		int newRequests = dict->valueForKey("39")->intValue();
		int newFriends = dict->valueForKey("40")->intValue();

		score->setFriendReqSetting(friendReqSetting);
		score->setYtUsername(ytUsername);
		score->setAccIcon(accIcon);
		score->setShip(ship);
		score->setBall(ball);
		score->setBird(bird);
		score->setDart(dart);
		score->setRobot(robot);
		score->setStreak(streak);
		score->setGlow(glow);
		score->setGlobalRank(globalRank);
		score->setFriendStatus((GJFriendStatus)friendStatus);
		score->setNewMessages(newMessages);
		score->setNewRequests(newRequests);
		score->setNewFriends(newFriends);
	}
	return score;
}

bool GJUserScore::init()
{
	m_userName = "";
	m_icon = 1;
	m_color1 = 0;
	m_color2 = 3;
	m_iconType = 0;
	m_accountID = 0; // 2.011
	return true;
}

// 1.93: same account, or (no account match) same device
bool GJUserScore::isCurrentUser()
{
	int accountID = GJAccountManager::sharedState()->getAccountID();
	if (accountID && accountID == m_accountID)
		return true;
	return GameManager::sharedState()->getPlayerUDID() == m_userUDID;
}

// 2.011 @0x316570: keeps the larger of each stat
void GJUserScore::mergeWithScore(GJUserScore* other)
{
	m_stars = m_stars < other->getStars() ? other->getStars() : m_stars;
	m_demons = m_demons < other->getDemons() ? other->getDemons() : m_demons;
	m_coins = m_coins < other->getCoins() ? other->getCoins() : m_coins;
	m_levels = m_levels < other->getLevels() ? other->getLevels() : m_levels;
}
