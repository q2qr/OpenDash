#include "GJUserScore.h"
#include "GJAccountManager.h"
#include "GameManager.h"
USING_NS_CC;

// inlined into create in the binary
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

	GJUserScore* score = GJUserScore::create();
	score->setUserName(userName);
	score->setUserUDID(userUDID);
	score->setUserID(userID);
	score->setStars(stars);
	score->setDemons(demons);
	score->setRank(rank);
	score->setLevels(levels);
	score->setCoins(coins);
	score->setIconType(iconType);
	score->setSpecial(special);
	score->setAccountID(accountID);
	score->setIcon(icon);
	score->setColor1(color1);
	score->setColor2(color2);
	return score;
}

bool GJUserScore::init()
{
	m_userName = "";
	m_icon = 1;
	m_color1 = 0;
	m_color2 = 3;
	m_iconType = 0;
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
