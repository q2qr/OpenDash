#include "GameLevelManager.h"
#include "LevelInfoLayer.h"
#include "EditLevelLayer.h"
#include "LevelBrowserLayer.h"
#include "LevelTools.h"
#include "LocalLevelManager.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "GameToolbox.h"
#include "GJMapPack.h"
#include "GJComment.h"
#include "GJFriendRequest.h"
#include "GJUserMessage.h"
#include "LevelCommentDelegate.h"
#include "CommentUploadDelegate.h"
#include "LeaderboardManagerDelegate.h"
#include "UserInfoDelegate.h"
#include "UploadActionDelegate.h"
#include "UserListDelegate.h"
#include "FriendRequestDelegate.h"
#include "MessageListDelegate.h"
#include "DownloadMessageDelegate.h"
#include "UploadMessageDelegate.h"
#include "FLAlertLayer.h"
#include "AchievementManager.h"
#include "ServerConfig.h"
#include "GJAccountManager.h"
#include "MusicDownloadManager.h"
#include "sha1.h"
#include "support/zip_support/ZipUtils.h"
#include <algorithm>
USING_NS_CC;
USING_NS_CC_EXT;

static GameLevelManager* s_sharedLevelManager = nullptr;

// unnamed local helper in the binary (1.93: 0x26eb00, gettimeofday instead of ftime)
static double getTimeStamp()
{
	struct timeval t;
	gettimeofday(&t, NULL);
	return t.tv_sec + (double)((float)t.tv_usec * 1e-06f);
}

// unnamed local helper in the binary (2.011 @0x2fb5a0)
CCArray* splitToCCArray(std::string str, char const* delim)
{
	CCArray* arr = CCArray::create();
	size_t length = str.size();
	size_t start = 0;
	size_t pos = str.find(delim, 0);
	while (true) {
		std::string part = str.substr(start, pos - start);
		if (part.size() != 0 || length != start)
			arr->addObject(CCString::create(part));
		if (pos == std::string::npos)
			break;
		start = pos + 1;
		pos = str.find(delim, start);
	}
	return arr;
}

// inlined into sharedState in the binary (0x140 isn't zeroed there)
GameLevelManager::GameLevelManager()
{
	m_mainLevels = nullptr;
	m_valueDict = nullptr;
	m_onlineLevels = nullptr;
	m_storedLevelData = nullptr;
	m_followedUsers = nullptr;
	m_timerDict = nullptr;
	m_userNames = nullptr;
	m_accountIDtoUserID = nullptr;
	m_userIDtoAccountID = nullptr;
	m_storedLevels = nullptr;
	m_pageInfo = nullptr;
	unk_0x114 = nullptr;
	m_mapPacks = nullptr;
	m_downloadsActive = nullptr;
	m_uploadsActive = nullptr;
	m_storedUserInfo = nullptr;
	m_friendRequests = nullptr;
	m_userMessages = nullptr;
	m_userMessageReplies = nullptr;
	m_lastLeaderboard = 0;
	m_createdNewLevel = false;
	m_delegate = nullptr;
	m_dlDelegate = nullptr;
	m_commentDelegate = nullptr;
	m_commentUpDelegate = nullptr;
	m_upDelegate = nullptr;
	m_updateDelegate = nullptr;
	m_leaderboardDelegate = nullptr;
	m_lvlDelDelegate = nullptr;
	m_userDelegate = nullptr;
	m_uActionDelegate = nullptr;
	m_ulDelegate = nullptr;
	m_fRequestDelegate = nullptr;
	m_mListDelegate = nullptr;
	m_dlMessageDelegate = nullptr;
	m_msgUDelegate = nullptr;
	m_lastSearchType = SearchType::Search;
	m_lastMapPackID = 0;
}

// 2.011: 0xf4 (StoredLevelDataDict) isn't released here
GameLevelManager::~GameLevelManager()
{
	s_sharedLevelManager = nullptr;
	CC_SAFE_RELEASE(m_timerDict);
	CC_SAFE_RELEASE(m_userNames);
	CC_SAFE_RELEASE(unk_0x114);
	CC_SAFE_RELEASE(m_onlineLevels);
	CC_SAFE_RELEASE(m_downloadsActive);
	CC_SAFE_RELEASE(m_storedLevels);
	CC_SAFE_RELEASE(m_pageInfo);
	CC_SAFE_RELEASE(m_uploadsActive);
	CC_SAFE_RELEASE(m_valueDict);
	CC_SAFE_RELEASE(m_mapPacks);
	CC_SAFE_RELEASE(m_accountIDtoUserID);
	CC_SAFE_RELEASE(m_userIDtoAccountID);
	CC_SAFE_RELEASE(m_followedUsers);
	CC_SAFE_RELEASE(m_storedUserInfo);
	CC_SAFE_RELEASE(m_friendRequests);
	CC_SAFE_RELEASE(m_userMessages);
	CC_SAFE_RELEASE(m_userMessageReplies);
}

GameLevelManager* GameLevelManager::sharedState()
{
	if (!s_sharedLevelManager) {
		s_sharedLevelManager = new GameLevelManager();
		s_sharedLevelManager->init();
	}
	return s_sharedLevelManager;
}

bool GameLevelManager::init()
{
	m_timerDict = CCDictionary::create();
	m_timerDict->retain();

	unk_0x114 = CCDictionary::create();
	unk_0x114->retain();

	m_downloadsActive = CCDictionary::create();
	m_downloadsActive->retain();

	m_storedLevels = CCDictionary::create();
	m_storedLevels->retain();

	m_pageInfo = CCDictionary::create();
	m_pageInfo->retain();

	m_uploadsActive = CCDictionary::create();
	m_uploadsActive->retain();

	m_mapPacks = CCDictionary::create();
	m_mapPacks->retain();

	m_userNames = CCDictionary::create();
	m_userNames->retain();
	m_accountIDtoUserID = CCDictionary::create();
	m_accountIDtoUserID->retain();
	m_userIDtoAccountID = CCDictionary::create();
	m_userIDtoAccountID->retain();

	m_storedUserInfo = CCDictionary::create();
	m_storedUserInfo->retain();
	m_friendRequests = CCDictionary::create();
	m_friendRequests->retain();
	m_userMessages = CCDictionary::create();
	m_userMessages->retain();
	m_userMessageReplies = CCDictionary::create();
	m_userMessageReplies->retain();

	m_lastLeaderboard = 1;
	m_lastSearchType = SearchType::SavedLevels;
	return true;
}

void GameLevelManager::firstSetup()
{
	setMainLevels(CCDictionary::create());
	if (!m_valueDict)
		setValueDict(CCDictionary::create());
	setSavedLevelsDict(CCDictionary::create());
	setStoredLevelDataDict(CCDictionary::create());
	setFollowedUsersDict(CCDictionary::create());
}

// 1.93: a load on top of existing data merges level stats instead of replacing
void GameLevelManager::dataLoaded(DS_Dictionary* dict)
{
	CCDictElement* element;

	CCDictionary* mainLevels = dict->getDictForKey("GLM_01", false);
	if (!m_mainLevels) {
		setMainLevels(mainLevels);
	}
	else {
		CCDICT_FOREACH(mainLevels, element) {
			GJGameLevel* loaded = static_cast<GJGameLevel*>(element->getObject());
			GJGameLevel* level = static_cast<GJGameLevel*>(m_mainLevels->objectForKey(element->getStrKey()));
			if (level) {
				level->handleStatsConflict(loaded);
			}
			else {
				m_mainLevels->setObject(loaded, element->getStrKey());
				level = loaded;
			}
			if (level->getNormalPercent() > 99)
				GameStatsManager::sharedState()->completedLevel(level);
		}
	}

	CCDictionary* savedLevels = dict->getDictForKey("GLM_03", false);
	if (!m_onlineLevels) {
		setSavedLevelsDict(savedLevels);
	}
	else {
		CCDICT_FOREACH(savedLevels, element) {
			GJGameLevel* loaded = static_cast<GJGameLevel*>(element->getObject());
			GJGameLevel* level = static_cast<GJGameLevel*>(m_onlineLevels->objectForKey(element->getStrKey()));
			if (level) {
				// the newer level version wins and takes the other's stats
				GJGameLevel* winner = level;
				GJGameLevel* other = loaded;
				if (level->getLevelVersion() <= loaded->getLevelVersion()) {
					winner = loaded;
					other = level;
				}
				winner->handleStatsConflict(other);
				m_onlineLevels->setObject(winner, element->getStrKey());
			}
			else {
				m_onlineLevels->setObject(loaded, element->getStrKey());
			}
			level = static_cast<GJGameLevel*>(m_onlineLevels->objectForKey(element->getStrKey()));
			if (level->getNormalPercent() > 99)
				GameStatsManager::sharedState()->completedLevel(level);
		}
	}

	CCDictionary* valueDict = dict->getDictForKey("GLM_04", false);
	if (!m_valueDict)
		setValueDict(valueDict);
	else
		GameToolbox::mergeDictsSaveLargestInt(m_valueDict, valueDict);

	// 2.011: followed users
	CCDictionary* followedUsers = dict->getDictForKey("GLM_06", false);
	if (!m_followedUsers)
		setFollowedUsersDict(followedUsers);
	else
		GameToolbox::mergeDictsSaveLargestInt(m_followedUsers, followedUsers);

	m_lastLeaderboard = 1;
	limitSavedLevels();
	purgeUnusedLevels();
	updateUsernames();
}

void GameLevelManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("GLM_01", m_mainLevels);
	limitSavedLevels();
	purgeUnusedLevels();
	dict->setDictForKey("GLM_03", m_onlineLevels);
	dict->setDictForKey("GLM_04", m_valueDict);
	dict->setDictForKey("GLM_06", m_followedUsers);
}

// ---- main / local / saved levels ----

GJGameLevel* GameLevelManager::getMainLevel(int levelID, bool loaded)
{
	GJGameLevel* level = static_cast<GJGameLevel*>(m_mainLevels->objectForKey(getLevelKey(levelID)));
	GJGameLevel* toolsLevel = LevelTools::getLevel(levelID, loaded);
	if (level) {
		level->setLevelString(toolsLevel->getLevelString());
		level->setStars(toolsLevel->getStars());
		level->setCoins(toolsLevel->getCoins());
		level->setRequiredCoins(toolsLevel->getRequiredCoins());
		level->setLevelName(toolsLevel->getLevelName());
		level->setAudioTrack(toolsLevel->getAudioTrack());
		level->setTwoPlayerMode(toolsLevel->getTwoPlayerMode());
		level->setDemon(toolsLevel->getDemon());
		level->setDifficulty(toolsLevel->getDifficulty());
		level->setCapacityString(toolsLevel->getCapacityString());
		return level;
	}

	level = LevelTools::getLevel(levelID, false);
	m_mainLevels->setObject(level, getLevelKey(levelID));
	return level;
}

GJGameLevel* GameLevelManager::createNewLevel()
{
	GJGameLevel* level = GJGameLevel::create();
	level->setLevelType(GJLevelType::LocalLevel);
	level->setIsEditable(true);
	level->setUserName(GameManager::sharedState()->getPlayerName());

	// 1.93: first free "Unnamed %i" (stops at 999)
	CCDictionary* levels = LocalLevelManager::sharedState()->getAllLevelsInDict();
	int i = 0;
	char const* name;
	while (true) {
		name = CCString::createWithFormat("Unnamed %i", i)->getCString();
		if (!levels->objectForKey(name) || i > 998)
			break;
		i++;
	}
	level->setTempName(name);

	LocalLevelManager::sharedState()->getLocalLevels()->insertObject(level, 0);
	return level;
}

void GameLevelManager::deleteLevel(GJGameLevel* level)
{
	if (level->getLevelType() == GJLevelType::LocalLevel) {
		LocalLevelManager::sharedState()->getLocalLevels()->removeObject(level, true);
		return;
	}

	// 2.011: a saved level with progress is only hidden, anything else is removed
	GJGameLevel* saved = static_cast<GJGameLevel*>(m_onlineLevels->objectForKey(getLevelKey(level->getLevelID())));
	if (saved && (saved->getNormalPercent() > 0 || saved->getPracticePercent() > 0)) {
		saved->setLevelString("");
		saved->setIsHidden(true);
		return;
	}
	m_onlineLevels->removeObjectForKey(getLevelKey(level->getLevelID()));
}

GJGameLevel* GameLevelManager::getLocalLevel(int levelID)
{
	CCArray* levels = LocalLevelManager::sharedState()->getLocalLevels();
	for (unsigned int i = 0; i < levels->count(); i++) {
		GJGameLevel* level = static_cast<GJGameLevel*>(levels->objectAtIndex(i));
		if (level->getM_ID() == levelID)
			return level;
	}
	return nullptr;
}

GJGameLevel* GameLevelManager::getSavedLevel(int levelID)
{
	return static_cast<GJGameLevel*>(m_onlineLevels->objectForKey(getLevelKey(levelID)));
}

CCArray* GameLevelManager::getSavedLevels()
{
	CCArray* result = CCArray::create();
	CCArray* keys = m_onlineLevels->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		CCString* key = static_cast<CCString*>(keys->objectAtIndex(keys->count() - 1 - i));
		GJGameLevel* level = static_cast<GJGameLevel*>(m_onlineLevels->objectForKey(key->getCString()));
		if (!level->getIsHidden())
			result->addObject(level);
	}
	return result;
}

CCArray* GameLevelManager::getCompletedLevels()
{
	CCArray* result = CCArray::create();
	CCArray* keys = m_onlineLevels->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		CCString* key = static_cast<CCString*>(keys->objectAtIndex(keys->count() - 1 - i));
		GJGameLevel* level = static_cast<GJGameLevel*>(m_onlineLevels->objectForKey(key->getCString()));
		if (level->getNormalPercent() > 99)
			result->addObject(level);
	}
	return result;
}

void GameLevelManager::saveLevel(GJGameLevel* level)
{
	GJGameLevel* saved = getSavedLevel(level->getLevelID());
	if (saved) {
		level->setAttempts(saved->getAttempts());
		level->setJumps(saved->getJumps());
		level->setNormalPercent(saved->getNormalPercent());
		level->setPracticePercent(saved->getPracticePercent());
		if (level->getUserName() == "-")
			level->setUserName(saved->getUserName());
		// 2.011
		if (level->getAccountID() == 0)
			level->setAccountID(saved->getAccountID());
	}
	m_onlineLevels->setObject(level, getLevelKey(level->getLevelID()));
}

void GameLevelManager::limitSavedLevels()
{
	CCArray* levels = getSavedLevels();
	// 2.011: game variable 0042 raises the limit
	int limit = GameManager::sharedState()->getGameVariable("0042") ? 100 : 20;
	for (unsigned int i = 0; i < levels->count(); i++)
		static_cast<GJGameLevel*>(levels->objectAtIndex(i))->setDontSave((int)i > limit);
}

// 2.011: drops hidden saved levels that have no progress left
void GameLevelManager::purgeUnusedLevels()
{
	CCArray* keys = m_onlineLevels->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		char const* key = static_cast<CCString*>(keys->objectAtIndex(keys->count() - 1 - i))->getCString();
		GJGameLevel* level = static_cast<GJGameLevel*>(m_onlineLevels->objectForKey(key));
		if (!level->getIsHidden())
			continue;
		if (level->getNormalPercent() > 0 || level->getPracticePercent() > 0 || level->getWasCheatReset())
			continue;
		m_onlineLevels->removeObjectForKey(key);
	}
}

void GameLevelManager::gotoLevelPage(GJGameLevel* level)
{
	GameManager::sharedState()->setReturnToSearch(true);
	if (!level)
		return;

	if (level->getLevelType() == GJLevelType::LocalLevel) {
		CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(level)));
		return;
	}
	if (level->getLevelType() != GJLevelType::SavedLevel) {
		if (level->getLevelType() != GJLevelType::SearchResult)
			return;
		GJGameLevel* saved = getSavedLevel(level->getLevelID());
		if (saved) {
			if (saved->getIsHidden()) {
				saveLevel(level);
			}
			else if (saved->getLevelVersion() >= level->getLevelVersion()) {
				saved->setSongID(level->getSongID());
				level = saved;
			}
		}
	}
	// 2.011 pushes the info page instead of replacing the scene
	CCDirector::sharedDirector()->pushScene(CCTransitionFade::create(0.5f, LevelInfoLayer::scene(level)));
}

void GameLevelManager::saveMapPack(GJMapPack* pack)
{
	m_mapPacks->setObject(pack, getMapPackKey(pack->getPackID()));
}

GJMapPack* GameLevelManager::getSavedMapPack(int packID)
{
	return static_cast<GJMapPack*>(m_mapPacks->objectForKey(getMapPackKey(packID)));
}

// ---- keys ----

char const* GameLevelManager::getLevelKey(int levelID)
{
	return CCString::createWithFormat("%i", levelID)->getCString();
}

char const* GameLevelManager::getLikeKey(int levelID)
{
	return CCString::createWithFormat("Like%i", levelID)->getCString();
}

char const* GameLevelManager::getRateKey(int levelID)
{
	return CCString::createWithFormat("Rate%i", levelID)->getCString();
}

char const* GameLevelManager::getRateStarsKey(int levelID)
{
	return CCString::createWithFormat("RateStars%i", levelID)->getCString();
}

char const* GameLevelManager::getReportKey(int levelID)
{
	return CCString::createWithFormat("report_%i", levelID)->getCString();
}

char const* GameLevelManager::getDiffKey(int diff)
{
	return CCString::createWithFormat("Diff%i", diff)->getCString();
}

char const* GameLevelManager::getLenKey(int len)
{
	return CCString::createWithFormat("Len%i", len)->getCString();
}

char const* GameLevelManager::getMapPackKey(int packID)
{
	return CCString::createWithFormat("pack_%i", packID)->getCString();
}

char const* GameLevelManager::getCommentKey(int levelID, int page)
{
	return CCString::createWithFormat("comment_%i_%i", levelID, page)->getCString();
}

char const* GameLevelManager::getPostCommentKey(int levelID)
{
	return CCString::createWithFormat("c_%i", levelID)->getCString();
}

char const* GameLevelManager::getDeleteCommentKey(int id, int commentID, int type)
{
	return CCString::createWithFormat("delcomment_%i_%i_%i", id, commentID, type)->getCString();
}

char const* GameLevelManager::getLikeItemKey(LikeItemType type, int itemID, bool like)
{
	return CCString::createWithFormat("like_%i_%i_%i", (int)type, itemID, like)->getCString();
}

// ---- 2.011 keys ----

char const* GameLevelManager::getLikeAccountItemKey(LikeItemType type, int itemID, bool like, int accountID)
{
	return CCString::createWithFormat("like_%i_%i_%i_%i", (int)type, itemID, like, accountID)->getCString();
}

char const* GameLevelManager::getUserInfoKey(int accountID)
{
	return CCString::createWithFormat("account_%i", accountID)->getCString();
}

char const* GameLevelManager::getFriendRequestKey(bool sent, int page)
{
	return CCString::createWithFormat("fReq_%i_%i", sent, page)->getCString();
}

char const* GameLevelManager::getMessageKey(int messageID)
{
	return CCString::createWithFormat("message_%i", messageID)->getCString();
}

char const* GameLevelManager::getMessagesKey(bool sent, int page)
{
	return CCString::createWithFormat("messages_%i_%i", sent, page)->getCString();
}

char const* GameLevelManager::getDeleteMessageKey(int messageID, bool sent)
{
	return CCString::createWithFormat("delMsg_%i_%i", messageID, sent)->getCString();
}

char const* GameLevelManager::getUploadMessageKey(int accountID)
{
	return CCString::createWithFormat("uMsg_%i", accountID)->getCString();
}

char const* GameLevelManager::getDescKey(int levelID)
{
	return CCString::createWithFormat("desc_%i", levelID)->getCString();
}

char const* GameLevelManager::getAccountCommentKey(int accountID, int page)
{
	return CCString::createWithFormat("a_%i_%i", accountID, page)->getCString();
}

int GameLevelManager::getSplitIntFromKey(char const* key, int index)
{
	CCArray* parts = splitToCCArray(key, "_");
	if (parts->count() < (unsigned int)(index + 1))
		return 0;
	return atoi(parts->stringAtIndex(index)->getCString());
}

int GameLevelManager::levelIDFromPostCommentKey(char const* key)
{
	CCArray* parts = splitToCCArray(key, "_");
	if (parts->count() > 1)
		return atoi(parts->stringAtIndex(1)->getCString());
	return 0;
}

int GameLevelManager::typeFromCommentKey(char const* key)
{
	CCArray* parts = splitToCCArray(key, "_");
	if (parts->count() > 3)
		return atoi(parts->stringAtIndex(3)->getCString());
	return 0;
}

LikeItemType GameLevelManager::typeFromLikeKey(char const* key)
{
	CCArray* parts = splitToCCArray(key, "_");
	if (parts->count() > 3)
		return (LikeItemType)atoi(static_cast<CCString*>(parts->objectAtIndex(1))->getCString());
	return LikeItemType::Unknown;
}

int GameLevelManager::itemIDFromLikeKey(char const* key)
{
	CCArray* parts = splitToCCArray(key, "_");
	if (parts->count() > 3)
		return atoi(static_cast<CCString*>(parts->objectAtIndex(2))->getCString());
	return 0;
}

int GameLevelManager::likeFromLikeKey(char const* key)
{
	CCArray* parts = splitToCCArray(key, "_");
	if (parts->count() > 3)
		return atoi(static_cast<CCString*>(parts->objectAtIndex(3))->getCString());
	return 0;
}

int GameLevelManager::levelIDFromCommentKey(char const* key)
{
	CCArray* parts = splitToCCArray(key, "_");
	if (parts->count() > 2)
		return atoi(static_cast<CCString*>(parts->objectAtIndex(1))->getCString());
	return 0;
}

int GameLevelManager::pageFromCommentKey(char const* key)
{
	CCArray* parts = splitToCCArray(key, "_");
	if (parts->count() > 2)
		return atoi(static_cast<CCString*>(parts->objectAtIndex(2))->getCString());
	return 0;
}

// ---- stored values ----

bool GameLevelManager::getBoolForKey(char const* key)
{
	return m_valueDict->valueForKey(key)->boolValue();
}

void GameLevelManager::setBoolForKey(bool value, char const* key)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", value), key);
}

int GameLevelManager::getIntForKey(char const* key)
{
	return m_valueDict->valueForKey(key)->intValue();
}

void GameLevelManager::setIntForKey(int value, char const* key)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", value), key);
}

bool GameLevelManager::getDiffVal(int diff)
{
	return m_valueDict->valueForKey(getDiffKey(diff))->boolValue();
}

void GameLevelManager::setDiffVal(int diff, bool value)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", value), getDiffKey(diff));
}

bool GameLevelManager::getLenVal(int len)
{
	return m_valueDict->valueForKey(getLenKey(len))->boolValue();
}

void GameLevelManager::setLenVal(int len, bool value)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", value), getLenKey(len));
}

std::string GameLevelManager::getDifficultyStr(bool na, bool easy, bool normal, bool hard, bool harder, bool insane, bool demon, bool autoDiff)
{
	if (na)
		return "-1";
	if (demon)
		return "-2";
	if (autoDiff)
		return "-3";

	bool diffs[] = { easy, normal, hard, harder, insane };
	std::string str = "";
	int count = 0;
	int last = 0;
	for (int i = 1; i < 6; i++) {
		if (!diffs[i - 1])
			continue;
		if (count != 0)
			str.append(",", 1);
		char const* num = CCString::createWithFormat("%i", i)->getCString();
		str.append(num, strlen(num));
		count++;
		last = i;
	}

	if (count == 1)
		return CCString::createWithFormat("%i", last)->getCString();
	if (str == "")
		return "-";
	return str;
}

// 2.011: a fifth length
std::string GameLevelManager::getLengthStr(bool tiny, bool shortLen, bool medium, bool longLen, bool xl)
{
	bool lens[] = { tiny, shortLen, medium, longLen, xl };
	std::string str = "";
	int count = 0;
	int last = 0;
	for (int i = 0; i < 5; i++) {
		if (!lens[i])
			continue;
		if (count != 0)
			str.append(",", 1);
		char const* num = CCString::createWithFormat("%i", i)->getCString();
		str.append(num, strlen(num));
		count++;
		last = i;
	}

	if (count == 1)
		return CCString::createWithFormat("%i", last)->getCString();
	if (str == "")
		return "-";
	return str;
}

bool GameLevelManager::hasDownloadedLevel(int levelID)
{
	return m_valueDict->objectForKey(getLevelKey(levelID)) != nullptr;
}

void GameLevelManager::markLevelAsDownloaded(int levelID)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", 1), getLevelKey(levelID));
}

bool GameLevelManager::hasLikedLevel(int levelID)
{
	return m_valueDict->objectForKey(getLikeKey(levelID)) != nullptr;
}

void GameLevelManager::markLevelAsLiked(int levelID)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", 1), getLikeKey(levelID));
}

bool GameLevelManager::hasRatedLevel(int levelID)
{
	return m_valueDict->objectForKey(getRateKey(levelID)) != nullptr;
}

void GameLevelManager::markLevelAsRated(int levelID)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", 1), getRateKey(levelID));
}

bool GameLevelManager::hasRatedLevelStars(int levelID)
{
	return m_valueDict->objectForKey(getRateStarsKey(levelID)) != nullptr;
}

void GameLevelManager::markLevelAsRatedStars(int levelID)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", 1), getRateStarsKey(levelID));
}

bool GameLevelManager::hasReportedLevel(int levelID)
{
	return m_valueDict->objectForKey(getReportKey(levelID)) != nullptr;
}

void GameLevelManager::markLevelAsReported(int levelID)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", 1), getReportKey(levelID));
}

bool GameLevelManager::hasLikedItem(LikeItemType type, int itemID, bool like)
{
	return m_valueDict->objectForKey(getLikeItemKey(type, itemID, like)) != nullptr;
}

// 2.011
bool GameLevelManager::hasLikedAccountItem(LikeItemType type, int itemID, bool like, int accountID)
{
	return m_valueDict->objectForKey(getLikeAccountItemKey(type, itemID, like, accountID)) != nullptr;
}

// 2.011
bool GameLevelManager::hasLikedItemFullCheck(LikeItemType type, int itemID, int accountID)
{
	if (type == LikeItemType::AccountComment) {
		if (hasLikedAccountItem(LikeItemType::AccountComment, itemID, true, accountID))
			return true;
		return hasLikedAccountItem(LikeItemType::AccountComment, itemID, false, accountID);
	}
	if (hasLikedItem(type, itemID, true))
		return true;
	return hasLikedItem(type, itemID, false);
}

void GameLevelManager::markItemAsLiked(LikeItemType type, int itemID, bool like, int accountID)
{
	char const* key;
	if (type == LikeItemType::AccountComment)
		key = getLikeAccountItemKey(LikeItemType::AccountComment, itemID, like, accountID);
	else
		key = getLikeItemKey(type, itemID, like);
	m_valueDict->setObject(CCString::createWithFormat("%i", 1), key);
}

// ---- followed users (2.011, GLM_06) ----

bool GameLevelManager::isFollowingUser(int accountID)
{
	return m_followedUsers->objectForKey(CCString::createWithFormat("%i", accountID)->getCString()) != nullptr;
}

void GameLevelManager::followUser(int accountID)
{
	m_followedUsers->setObject(CCString::create("1"), CCString::createWithFormat("%i", accountID)->getCString());
}

void GameLevelManager::unfollowUser(int accountID)
{
	m_followedUsers->removeObjectForKey(CCString::createWithFormat("%i", accountID)->getCString());
}

// ---- downloads / timers ----

bool GameLevelManager::isDLActive(char const* key)
{
	return m_downloadsActive->objectForKey(key) != nullptr;
}

void GameLevelManager::addDLToActive(char const* key)
{
	m_downloadsActive->setObject(CCNode::create(), key);
}

void GameLevelManager::removeDLFromActive(char const* key)
{
	m_downloadsActive->removeObjectForKey(key);
}

void GameLevelManager::makeTimeStamp(char const* key)
{
	m_timerDict->setObject(CCString::createWithFormat("%f", getTimeStamp()), key);
}

bool GameLevelManager::isTimeValid(char const* key, float time)
{
	CCString* stamp = static_cast<CCString*>(m_timerDict->objectForKey(key));
	if (!stamp)
		return false;
	double stampTime = stamp->doubleValue();
	return time >= getTimeStamp() - stampTime;
}

int GameLevelManager::getTimeLeft(char const* key, float time)
{
	CCString* stamp = static_cast<CCString*>(m_timerDict->objectForKey(key));
	if (!stamp)
		return 0;
	double stampTime = stamp->doubleValue();
	double elapsed = getTimeStamp() - stampTime;
	if (time >= elapsed)
		return (int)(time - elapsed);
	return 0;
}

void GameLevelManager::resetTimerForKey(char const* key)
{
	m_timerDict->removeObjectForKey(key);
}

void GameLevelManager::resetAllTimers()
{
	m_timerDict->removeAllObjects();
}

bool GameLevelManager::isUpdateValid(int levelID)
{
	return isTimeValid(getLevelKey(levelID), 3600.0f);
}

// ---- search results ----

CCArray* GameLevelManager::getStoredOnlineLevels(char const* key)
{
	if (!isTimeValid(key, 3600.0f))
		return nullptr;
	return static_cast<CCArray*>(m_storedLevels->objectForKey(key));
}

CCArray* GameLevelManager::getStoredLevelComments(char const* key)
{
	if (!isTimeValid(key, 600.0f))
		return nullptr;
	return static_cast<CCArray*>(m_storedLevels->objectForKey(key));
}

void GameLevelManager::storeSearchResult(CCArray* levels, std::string pageInfo, char const* key)
{
	makeTimeStamp(key);
	m_storedLevels->setObject(levels, key);
	m_pageInfo->setObject(CCString::create(pageInfo), key);
}

void GameLevelManager::storeCommentsResult(CCArray* comments, std::string pageInfo, char const* key)
{
	makeTimeStamp(key);
	m_storedLevels->setObject(comments, key);
	m_pageInfo->setObject(CCString::create(pageInfo), key);
}

char const* GameLevelManager::getPageInfo(char const* key)
{
	CCString* info = static_cast<CCString*>(m_pageInfo->objectForKey(key));
	if (!info)
		return "";
	return info->getCString();
}

std::string GameLevelManager::createPageInfo(int total, int offset, int count)
{
	return CCString::createWithFormat("%i%s%i%s%i", total, ":", offset, ":", count)->getCString();
}

CCScene* GameLevelManager::getSearchScene(char const* key)
{
	return LevelBrowserLayer::scene(GJSearchObject::createFromKey(key));
}

// "<userID>:<userName>:<accountID>" entries (2.011 @0x2fc410)
void GameLevelManager::storeUserNames(std::string userNames)
{
	CCArray* users = splitToCCArray(userNames, "|");
	for (unsigned int i = 0; i < users->count(); i++) {
		std::string user = static_cast<CCString*>(users->objectAtIndex(i))->getCString();
		CCArray* parts = splitToCCArray(user, ":");
		if (parts->count() > 2) {
			int userID = parts->stringAtIndex(0)->intValue();
			CCString* userName = parts->stringAtIndex(1);
			int accountID = parts->stringAtIndex(2)->intValue();
			storeUserName(userID, accountID, userName->getCString());
		}
	}
}

// 2.011 @0x2fc270
void GameLevelManager::storeUserName(int userID, int accountID, std::string userName)
{
	if (userID <= 0)
		return;
	m_userNames->setObject(CCString::create(userName), CCString::createWithFormat("%i", userID)->getCString());
	if (accountID <= 0)
		return;
	m_userIDtoAccountID->setObject(CCString::createWithFormat("%i", accountID), userID);
	m_accountIDtoUserID->setObject(CCString::createWithFormat("%i", userID), accountID);
}

// 2.011 @0x2fc690
std::string GameLevelManager::userNameForUserID(int userID)
{
	if (userID > 0) {
		CCString* name = static_cast<CCString*>(m_userNames->objectForKey(CCString::createWithFormat("%i", userID)->getCString()));
		if (name)
			return name->getCString();
	}
	return "-";
}

// 2.011 @0x2fc7b0
int GameLevelManager::accountIDForUserID(int userID)
{
	return m_userIDtoAccountID->valueForKey(userID)->intValue();
}

// 2.011 @0x2fc7f0
int GameLevelManager::userIDForAccountID(int accountID)
{
	return m_accountIDtoUserID->valueForKey(accountID)->intValue();
}

// ---- 2.011 user info / requests / messages storage ----

void GameLevelManager::updateUsernames()
{
	if (!m_onlineLevels)
		return;
	CCDictElement* element;
	CCDICT_FOREACH(m_onlineLevels, element) {
		GJGameLevel* level = static_cast<GJGameLevel*>(element->getObject());
		storeUserName(level->getUserID(), level->getAccountID(), level->getUserName());
	}
}

void GameLevelManager::storeUserInfo(GJUserScore* score)
{
	if (score && score->getAccountID() > 0)
		m_storedUserInfo->setObject(score, score->getAccountID());
}

void GameLevelManager::resetStoredUserInfo(int accountID)
{
	m_storedUserInfo->removeObjectForKey(accountID);
}

GJUserScore* GameLevelManager::userInfoForAccountID(int accountID)
{
	return static_cast<GJUserScore*>(m_storedUserInfo->objectForKey(accountID));
}

void GameLevelManager::storeFriendRequest(GJFriendRequest* request)
{
	if (request && request->getFromAccountID() > 0)
		m_friendRequests->setObject(request, request->getFromAccountID());
}

GJFriendRequest* GameLevelManager::friendRequestFromAccountID(int accountID)
{
	return static_cast<GJFriendRequest*>(m_friendRequests->objectForKey(accountID));
}

void GameLevelManager::storeUserMessage(GJUserMessage* message)
{
	if (message)
		m_userMessages->setObject(message, message->getMessageID());
}

GJUserMessage* GameLevelManager::getStoredUserMessage(int messageID)
{
	return static_cast<GJUserMessage*>(m_userMessages->objectForKey(messageID));
}

void GameLevelManager::storeUserMessageReply(int messageID, GJUserMessage* message)
{
	if (message)
		m_userMessageReplies->setObject(message, messageID);
}

GJUserMessage* GameLevelManager::getStoredUserMessageReply(int messageID)
{
	return static_cast<GJUserMessage*>(m_userMessageReplies->objectForKey(messageID));
}

CCArray* GameLevelManager::getStoredUserList(UserListType type)
{
	if (type == UserListType::Friends)
		return static_cast<CCArray*>(m_storedLevels->objectForKey("get_friends"));
	if (type == UserListType::Blocked)
		return static_cast<CCArray*>(m_storedLevels->objectForKey("get_blocked"));
	return nullptr;
}

void GameLevelManager::resetStoredUserList(UserListType type)
{
	if (type == UserListType::Friends)
		m_storedLevels->removeObjectForKey("get_friends");
	else if (type == UserListType::Blocked)
		m_storedLevels->removeObjectForKey("get_blocked");
}

void GameLevelManager::removeUserFromList(int accountID, UserListType type)
{
	CCArray* list = getStoredUserList(type);
	if (!list)
		return;
	for (unsigned int i = 0; i < list->count(); i++) {
		if (static_cast<GJUserScore*>(list->objectAtIndex(i))->getAccountID() != accountID)
			continue;
		list->removeObjectAtIndex(i, true);
		if (m_ulDelegate)
			m_ulDelegate->userListChanged(list, type);
		return;
	}
}

void GameLevelManager::invalidateUserList(UserListType type, bool notify)
{
	resetStoredUserList(type);
	if (notify && m_ulDelegate)
		m_ulDelegate->forceReloadList(type);
}

void GameLevelManager::invalidateMessages(bool sent, bool notify)
{
	for (int page = 0;; page++) {
		std::string key = getMessagesKey(sent, page);
		if (!getStoredOnlineLevels(key.c_str()))
			break;
		m_storedLevels->removeObjectForKey(key);
	}
	if (notify && m_mListDelegate)
		m_mListDelegate->forceReloadMessages(sent);
}

void GameLevelManager::messageWasRemoved(int messageID, bool sent)
{
	for (int page = 0;; page++) {
		char const* key = getMessagesKey(sent, page);
		CCArray* messages = getStoredOnlineLevels(key);
		if (!messages)
			return;
		for (unsigned int i = 0; i < messages->count(); i++) {
			if (static_cast<GJUserMessage*>(messages->objectAtIndex(i))->getMessageID() != messageID)
				continue;
			messages->removeObjectAtIndex(i, true);
			if (!m_mListDelegate)
				return;
			m_mListDelegate->loadMessagesFinished(messages, key);
			if (messages->count() == 0)
				m_storedLevels->removeObjectForKey(key);
			return;
		}
	}
}

void GameLevelManager::invalidateRequests(bool sent, bool notify)
{
	for (int page = 0;; page++) {
		std::string key = getFriendRequestKey(sent, page);
		if (!getStoredOnlineLevels(key.c_str()))
			break;
		m_storedLevels->removeObjectForKey(key);
	}
	if (notify && m_fRequestDelegate)
		m_fRequestDelegate->forceReloadRequests(sent);
}

void GameLevelManager::friendRequestWasRemoved(int accountID, bool sent)
{
	for (int page = 0;; page++) {
		char const* key = getFriendRequestKey(sent, page);
		CCArray* requests = getStoredOnlineLevels(key);
		if (!requests)
			return;
		for (unsigned int i = 0; i < requests->count(); i++) {
			if (static_cast<GJUserScore*>(requests->objectAtIndex(i))->getAccountID() != accountID)
				continue;
			requests->removeObjectAtIndex(i, true);
			if (!m_fRequestDelegate)
				return;
			m_fRequestDelegate->loadFRequestsFinished(requests, key);
			if (requests->count() == 0)
				m_storedLevels->removeObjectForKey(key);
			return;
		}
	}
}

void GameLevelManager::resetAccountComments(int accountID)
{
	for (int page = 0;; page++) {
		std::string key = getAccountCommentKey(accountID, page);
		if (!getStoredOnlineLevels(key.c_str()))
			break;
		m_storedLevels->removeObjectForKey(key);
	}
}

CCDictionary* GameLevelManager::responseToDict(std::string response, bool tildeSeparated)
{
	CCDictionary* dict = CCDictionary::create();
	CCArray* parts = splitToCCArray(response, tildeSeparated ? "~" : ":");
	for (unsigned int i = 0; i + 1 < parts->count(); i += 2) {
		char const* key = static_cast<CCString*>(parts->objectAtIndex(i))->getCString();
		dict->setObject(parts->objectAtIndex(i + 1), key);
	}
	return dict;
}

// ---- http (1.8: every request goes through ProcessHttpRequest and handleIt) ----

void GameLevelManager::ProcessHttpRequest(std::string url, std::string postData, std::string tag, GJHttpType type)
{
	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(url.c_str());
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, httpresponse_selector(GameLevelManager::onProcessHttpRequestCompleted));
	request->setRequestData(postData.c_str(), strlen(postData.c_str()));
	request->setTag(tag.c_str());
	request->setType((int)type);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onProcessHttpRequestCompleted(CCHttpClient* client, CCHttpResponse* response)
{
	CCHttpRequest* request = response->getHttpRequest();
	char const* tag = request->getTag();
	GJHttpType type = (GJHttpType)request->getType();
	// the binary always passes true; failed requests are turned into "-1" by GameToolbox::getResponse
	handleIt(true, GameToolbox::getResponse(response), tag, type);
}

// 2.011: the request types are numbered as in the 2.011 jump table (TODO(GJHttpResult.h): the GJHttpType
// enum still has the 1.93 numbering, so the cases are written as numbers)
void GameLevelManager::handleIt(bool success, std::string response, std::string tag, GJHttpType type)
{
	if (!success)
		response = "-1";

	switch (type) {
	case GJHttpType::UploadLevel: onUploadLevelCompleted(response, tag); break;
	case GJHttpType::GetOnlineLevels: onGetOnlineLevelsCompleted(response, tag); break;
	case GJHttpType::GetMapPacks: onGetMapPacksCompleted(response, tag); break;
	case GJHttpType::DownloadLevel: onDownloadLevelCompleted(response, tag); break;
	case GJHttpType::UpdateLevel: onUpdateLevelCompleted(response, tag); break;
	case GJHttpType::RateStars: onRateStarsCompleted(response, tag); break;
	case GJHttpType::DeleteServerLevel: onDeleteServerLevelCompleted(response, tag); break;
	case GJHttpType::SetLevelStars: onSetLevelStarsCompleted(response, tag); break;
	case GJHttpType::SetLevelFeatured: onSetLevelFeaturedCompleted(response, tag); break;
	case GJHttpType::UpdateUserScore: onUpdateUserScoreCompleted(response, tag); break;
	case GJHttpType::GetLeaderboardScores: onGetLeaderboardScoresCompleted(response, tag); break;
	case GJHttpType::GetLevelComments: onGetLevelCommentsCompleted(response, tag); break;
	case GJHttpType::UploadComment: onUploadCommentCompleted(response, tag); break;
	case GJHttpType::DeleteComment: onDeleteCommentCompleted(response, tag); break;
	case GJHttpType::LikeItem: onLikeItemCompleted(response, tag); break;
	case GJHttpType::RestoreItems: onRestoreItemsCompleted(response, tag); break;
	case GJHttpType::SubmitUserInfo: onSubmitUserInfoCompleted(response, tag); break;
	case GJHttpType::ReportLevel: onReportLevelCompleted(response, tag); break;
	// 19-23 and 26 are handled by MusicDownloadManager / GJAccountManager
	case GJHttpType::UpdateDescription: onUpdateDescriptionCompleted(response, tag); break;
	case GJHttpType::GetAccountComments: onGetAccountCommentsCompleted(response, tag); break;
	case GJHttpType::GetGJUserInfo: onGetGJUserInfoCompleted(response, tag); break;
	case GJHttpType::GetFriendRequests: onGetFriendRequestsCompleted(response, tag); break;
	case GJHttpType::UploadFriendRequest: onUploadFriendRequestCompleted(response, tag); break;
	case GJHttpType::DeleteFriendRequest: onDeleteFriendRequestCompleted(response, tag); break;
	case GJHttpType::AcceptFriendRequest: onAcceptFriendRequestCompleted(response, tag); break;
	case GJHttpType::ReadFriendRequest: onReadFriendRequestCompleted(response, tag); break;
	case GJHttpType::RemoveFriend: onRemoveFriendCompleted(response, tag); break;
	case GJHttpType::BlockUser: onBlockUserCompleted(response, tag); break;
	case GJHttpType::UnblockUser: onUnblockUserCompleted(response, tag); break;
	case GJHttpType::GetUserList: onGetUserListCompleted(response, tag); break;
	case GJHttpType::GetUserMessages: onGetUserMessagesCompleted(response, tag); break;
	case GJHttpType::DownloadUserMessage: onDownloadUserMessageCompleted(response, tag); break;
	case GJHttpType::DeleteUserMessages: onDeleteUserMessagesCompleted(response, tag); break;
	case GJHttpType::UploadUserMessage: onUploadUserMessageCompleted(response, tag); break;
	case GJHttpType::GetUsers: onGetUsersCompleted(response, tag); break;
	case GJHttpType::BanUser: onBanUserCompleted(response, tag); break;
	case GJHttpType::RequestUserAccess: onRequestUserAccessCompleted(response, tag); break;
	case GJHttpType::GetLevelSaveData: onGetLevelSaveDataCompleted(response, tag); break;
	case GJHttpType::SuggestLevelStars: onSuggestLevelStarsCompleted(response, tag); break;
	default:
		break;
	}
}

// not called anywhere in the 1.8 binary
void GameLevelManager::handleItDelayed(bool success, std::string response, std::string tag, GJHttpType type)
{
	// the binary passes true here, not `success`
	GJHttpResult* result = GJHttpResult::create(true, response, tag, type);
	result->retain();
	m_pActionManager->addAction(CCSequence::create(CCDelayTime::create(0.1f),
		CCCallFuncND::create(this, callfuncND_selector(GameLevelManager::handleItND), result), nullptr), this, false);
}

void GameLevelManager::handleItND(CCNode* sender, void* data)
{
	GJHttpResult* result = static_cast<GJHttpResult*>(data);
	handleIt(result->getSuccess(), result->getResult(), result->getRequestTag(), result->getType());
	result->release();
}

// ---- online ----

void GameLevelManager::downloadLevel(int levelID)
{
	char const* key = getLevelKey(levelID);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(false);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&levelID=%i&inc=%i&extras=%i&secret=%s", levelID, !hasDownloadedLevel(levelID), 0, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/downloadGJLevel21.php", postData, key, GJHttpType::DownloadLevel);
}

// 2.011: "<level>#<hash>"; the hash is sha1 over 40 chars sampled from the level string (or all of it), salted
void GameLevelManager::onDownloadLevelCompleted(std::string response, std::string tag)
{
	int levelID = atoi(tag.c_str());
	removeDLFromActive(getLevelKey(levelID));

	CCArray* parts = splitToCCArray(response, "#");
	if (parts->count() <= 1 || response == "-1") {
		if (m_dlDelegate)
			m_dlDelegate->levelDownloadFailed(levelID);
		return;
	}

	std::string levelData = parts->stringAtIndex(0)->getCString();
	std::string hash = parts->stringAtIndex(1)->getCString();
	GJGameLevel* level = GJGameLevel::create(responseToDict(levelData, false), true);
	if (!level) {
		if (m_dlDelegate)
			m_dlDelegate->levelDownloadFailed(levelID);
		return;
	}

	std::string levelString = level->getLevelString();
	std::string seedString = "";
	int length = strlen(levelString.c_str());
	if (length < 40) {
		seedString = levelString;
	}
	else {
		int step = (int)(length / 40.0f);
		int pos = 0;
		for (int i = 0; i < 40; i++) {
			seedString += levelString[pos];
			pos += step;
		}
	}
	seedString += CCString::createWithFormat("%c%s%s%c%c%s", 'x', "I25", "fpAa", 'p', 'C', "Qg")->getCString();
	unsigned char sha[20];
	char hexHash[41];
	sha1::calc(seedString.c_str(), strlen(seedString.c_str()), sha);
	sha1::toHexString(sha, hexHash);
	if (std::string(hexHash) != hash) {
		if (m_dlDelegate)
			m_dlDelegate->levelDownloadFailed(levelID);
		return;
	}

	markLevelAsDownloaded(levelID);
	saveLevel(level);
	makeTimeStamp(getLevelKey(levelID));
	if (m_dlDelegate)
		m_dlDelegate->levelDownloadFinished(level);
}

void GameLevelManager::updateLevel(GJGameLevel* level)
{
	int levelID = level->getLevelID();
	char const* key = getLevelKey(levelID);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(false);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&levelID=%i&gameVersion=%i&secret=%s", levelID, 20, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/downloadGJLevel20.php", postData, CCString::createWithFormat("%i", levelID)->getCString(), GJHttpType::UpdateLevel);
}

void GameLevelManager::onUpdateLevelCompleted(std::string response, std::string tag)
{
	int levelID = atoi(tag.c_str());
	removeDLFromActive(getLevelKey(levelID));

	if (response == "-1") {
		if (m_updateDelegate)
			m_updateDelegate->levelUpdateFailed(levelID);
		return;
	}

	GJGameLevel* newLevel = GJGameLevel::create(responseToDict(response, false), true);
	if (!newLevel) {
		if (m_updateDelegate)
			m_updateDelegate->levelUpdateFailed(levelID);
		return;
	}

	GJGameLevel* saved = getSavedLevel(levelID);
	if (!saved) {
		if (m_updateDelegate)
			m_updateDelegate->levelUpdateFailed(levelID);
		return;
	}

	UpdateResponse result = newLevel->getLevelVersion() > saved->getLevelVersion() ? UpdateResponse::UpdateSuccess : UpdateResponse::UpToDate;
	saveLevel(newLevel);
	makeTimeStamp(getLevelKey(levelID));
	// 2.011: the reward bookkeeping moved into updateLevelRewards
	updateLevelRewards(newLevel);

	if (m_updateDelegate)
		m_updateDelegate->levelUpdateFinished(newLevel, result);
}

void GameLevelManager::deleteServerLevel(int levelID)
{
	char const* key = getLevelKey(levelID);
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfv", "2898", 'g', 'c', "9")->getCString();
	std::string postData = getBasePostString(true);
	postData += CCString::createWithFormat("&levelID=%i&secret=%s", levelID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/deleteGJLevelUser20.php", postData, key, GJHttpType::DeleteServerLevel);
}

void GameLevelManager::onDeleteServerLevelCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int levelID = atoi(tag.c_str());

	if (response == "-1") {
		if (m_lvlDelDelegate)
			m_lvlDelDelegate->levelDeleteFailed(levelID);
	}
	else {
		if (m_lvlDelDelegate)
			m_lvlDelDelegate->levelDeleteFinished(levelID);
	}
}

// 2.011: empty
void GameLevelManager::setLevelFeatured(int levelID, int featured)
{
}

void GameLevelManager::onSetLevelFeaturedCompleted(std::string response, std::string tag)
{
	// the binary only compares the response with "-1" and does nothing with the result
}

// 2.011: empty
void GameLevelManager::setLevelStars(int levelID, int stars, bool feature)
{
}

void GameLevelManager::onSetLevelStarsCompleted(std::string response, std::string tag)
{
	// the binary only compares the response with "-1" and does nothing with the result
}

// 2.011: empty
void GameLevelManager::banUser(int userID)
{
}

void GameLevelManager::onBanUserCompleted(std::string response, std::string tag)
{
	if (response != "-1")
		resetTimerForKey("leaderboard_top");
}

bool GameLevelManager::suggestLevelStars(int levelID, int stars, bool feature)
{
	char const* key = CCString::createWithFormat("suggest_%i_%i_%i", levelID, stars, feature)->getCString();
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfp", "3879", 'g', 'c', "3")->getCString();
	postData += CCString::createWithFormat("&levelID=%i&stars=%i&feature=%i&secret=%s", levelID, stars, feature, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/suggestGJStars20.php", postData, key, GJHttpType::SuggestLevelStars);
	return true;
}

void GameLevelManager::onSuggestLevelStarsCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int levelID = getSplitIntFromKey(tag.c_str(), 1);

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(levelID, 45);
		return;
	}
	if (response == "-2") {
		GameManager::sharedState()->setHasRatingPower(false);
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(levelID, 45);
		return;
	}
	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFinished(levelID, 45);
}

bool GameLevelManager::requestUserAccess()
{
	char const* key = "req_ua";
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&secret=%s", secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/requestUserAccess.php", postData, key, GJHttpType::RequestUserAccess);
	return true;
}

void GameLevelManager::onRequestUserAccessCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey("req_ua");

	if (response != "-1" && response == "1") {
		GameManager::sharedState()->setHasRatingPower(true);
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFinished(0, 43);
		return;
	}
	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFailed(0, 43);
}

bool GameLevelManager::updateDescription(int levelID, std::string description)
{
	char const* key = getDescKey(levelID);
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	removeDelimiterChars(description, false);
	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&levelID=%i&levelDesc=%s&secret=%s", levelID, description.c_str(), secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/updateGJDesc20.php", postData, key, GJHttpType::UpdateDescription);
	return true;
}

void GameLevelManager::onUpdateDescriptionCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int levelID = 0;
	CCArray* parts = splitToCCArray(tag, "_");
	if (parts->count() > 1)
		levelID = atoi(parts->stringAtIndex(1)->getCString());

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(levelID, 24);
	}
	else {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFinished(levelID, 24);
	}
}

// ---- level save data (2.011) ----

void GameLevelManager::getLevelSaveData()
{
	char const* key = "lvl_data";
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(false);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += "&secret=";
	postData += secret;
	ProcessHttpRequest(GD_SERVER_URL "/getSaveData.php", postData, key, GJHttpType::GetLevelSaveData);
}

// the response is "<20 chars><compressed data><20 chars>"; the data is "<levelID>,<stars>,..."
void GameLevelManager::onGetLevelSaveDataCompleted(std::string response, std::string tag)
{
	removeDLFromActive(tag.c_str());
	if (response == "-1")
		return;
	if (strlen(response.c_str()) <= 40)
		return;

	std::string data = ZipUtils::decompressString(response.substr(20, response.size() - 40), false, 11);
	CCArray* values = splitToCCArray(data, ",");
	for (unsigned int i = 0; i + 1 < values->count(); i += 2) {
		int levelID = values->stringAtIndex(i)->intValue();
		int stars = values->stringAtIndex(i + 1)->intValue();
		if ((unsigned int)(stars - 1) > 9)
			continue;
		GJGameLevel* level = getSavedLevel(levelID);
		if (!level)
			continue;
		level->setStars(stars);
		level->setDemon(stars == 10);
		verifyLevelState(level);
		updateLevelRewards(level);
	}
}

// 2.011: undoes a completion that looks impossible for the level's stats
void GameLevelManager::verifyLevelState(GJGameLevel* level)
{
	if (!GameStatsManager::sharedState()->hasCompletedLevel(level))
		return;
	if (level->getStars() <= 7)
		return;
	if (level->getJumps() > 49)
		return;
	if (level->getAttempts() > 9)
		return;
	if (level->getAttempts() <= 0)
		return;
	GameStatsManager::sharedState()->uncompleteLevel(level->getLevelID());
	level->setNormalPercent(0);
	level->setWasCheatReset(true);
}

// ---- level search ----

void GameLevelManager::getOnlineLevels(GJSearchObject* searchObject)
{
	char const* key = searchObject->getKey();
	if (isDLActive(key))
		return;
	addDLToActive(key);

	bool uncompleted = searchObject->getUncompleted();
	std::string completedLevels = "(";
	if (searchObject->getUncompleted()) {
		CCArray* levels = GameLevelManager::sharedState()->getCompletedLevels();
		for (unsigned int i = 0; i < levels->count(); i++) {
			GJGameLevel* level = static_cast<GJGameLevel*>(levels->objectAtIndex(i));
			if (i != 0)
				completedLevels += ",";
			completedLevels += CCString::createWithFormat("%i", level->getLevelID())->getCString();
		}
		completedLevels += ")";
		if (levels->count() == 0)
			uncompleted = false;
	}

	int song = searchObject->getSong();
	bool songFilter = searchObject->getSongFilter();
	bool customSong = searchObject->getCustomSong();
	// TODO: search type 13 has no SearchType name yet; it sends the account
	std::string postData = getBasePostString((int)searchObject->getType() == 13);
	postData += CCString::createWithFormat("&type=%i&str=%s&diff=%s&len=%s&page=%i&total=%i&uncompleted=%i&featured=%i&original=%i&twoPlayer=%i&coins=%i",
		(int)searchObject->getType(), searchObject->getString().c_str(), searchObject->getDifficultyStr().c_str(),
		searchObject->getLengthStr().c_str(), searchObject->getPage(), searchObject->getTotal(),
		uncompleted, searchObject->getFeatured(), searchObject->getOriginal(), searchObject->getTwoP(), searchObject->getCoins())->getCString();
	if (searchObject->getStar())
		postData += "&star=1";
	else if (searchObject->getNoStar())
		postData += "&noStar=1";
	if (songFilter) {
		postData += "&song=";
		postData += CCString::createWithFormat("%i", song)->getCString();
		if (customSong)
			postData += "&customSong=1";
	}
	if (uncompleted) {
		postData += "&completedLevels=";
		postData += completedLevels.c_str();
	}
	// TODO: search type 12 has no SearchType name yet; it sends the followed account IDs
	if ((int)searchObject->getType() == 12) {
		std::string followed = "";
		CCArray* keys = GameLevelManager::sharedState()->getFollowedUsersDict()->allKeys();
		for (unsigned int i = 0; i < keys->count(); i++) {
			if (i != 0)
				followed += ",";
			followed += CCString::createWithFormat("%i", keys->stringAtIndex(i)->intValue())->getCString();
		}
		postData += "&followed=";
		postData += followed.c_str();
	}
	postData += "&secret=";
	postData += CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();

	ProcessHttpRequest(GD_SERVER_URL "/getGJLevels21.php", postData, key, GJHttpType::GetOnlineLevels);
}

// 2.011: "<levels>#<users>#<songs>#<page info>#<hash>"; the hash is sha1 over the first and last digit of
// every level ID plus its stars and coinsVerified, salted
void GameLevelManager::onGetOnlineLevelsCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	removeDLFromActive(key);

	if (response != "-1") {
		CCArray* parts = splitToCCArray(response, "#");
		if (parts->count() > 4) {
			std::string levels = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			std::string users = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();
			std::string songs = static_cast<CCString*>(parts->objectAtIndex(2))->getCString();
			std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(3))->getCString();
			std::string hash = parts->stringAtIndex(4)->getCString();

			if (songs.length())
				MusicDownloadManager::sharedState()->createSongsInfo(songs);
			storeUserNames(users);
			CCArray* result = createAndGetLevels(levels);

			std::string hashString = "";
			for (unsigned int i = 0; i < result->count(); i++) {
				GJGameLevel* level = static_cast<GJGameLevel*>(result->objectAtIndex(i));
				std::string levelID = CCString::createWithFormat("%i", level->getLevelID())->getCString();
				if (levelID.length()) {
					hashString += levelID[0];
					hashString += levelID[levelID.length() - 1];
				}
				hashString += CCString::createWithFormat("%i", level->getStars())->getCString();
				hashString += CCString::createWithFormat("%i", level->getCoinsVerified())->getCString();
			}
			hashString += CCString::createWithFormat("%c%s%s%c%c%s", 'x', "I25", "fpAa", 'p', 'C', "Qg")->getCString();
			unsigned char sha[20];
			char hexHash[41];
			sha1::calc(hashString.c_str(), strlen(hashString.c_str()), sha);
			sha1::toHexString(sha, hexHash);

			if (std::string(hexHash) == hash) {
				if (m_delegate)
					m_delegate->setupPageInfo(pageInfo, key);
				saveFetchedLevels(result);
				storeSearchResult(result, pageInfo, key);
				if (m_delegate)
					m_delegate->loadLevelsFinished(result, key);
				return;
			}
		}
	}

	if (m_delegate)
		m_delegate->loadLevelsFailed(key);
}

// 2.011: only creates the levels, saveFetchedLevels updates the saved copies
CCArray* GameLevelManager::createAndGetLevels(std::string levels)
{
	CCArray* result = CCArray::create();
	CCArray* levelStrings = splitToCCArray(levels, "|");
	for (unsigned int i = 0; i < levelStrings->count(); i++) {
		std::string levelString = static_cast<CCString*>(levelStrings->objectAtIndex(i))->getCString();
		GJGameLevel* level = GJGameLevel::create(responseToDict(levelString, false), true);
		if (level)
			result->addObject(level);
	}
	return result;
}

void GameLevelManager::saveFetchedLevels(CCArray* levels)
{
	for (unsigned int i = 0; i < levels->count(); i++) {
		GJGameLevel* level = static_cast<GJGameLevel*>(levels->objectAtIndex(i));
		GJGameLevel* saved = getSavedLevel(level->getLevelID());
		if (saved) {
			saved->setLikes(level->getLikes());
			saved->setDislikes(level->getDislikes());
			saved->setDownloads(level->getDownloads());
			saved->setDemon(level->getDemon());
			saved->setStars(level->getStars());
			saved->setFeatured(level->getFeatured());
			saved->setRatings(level->getRatings());
			saved->setRatingsSum(level->getRatingsSum());
			saved->setAutoLevel(level->getAutoLevel());
			saved->setCoins(level->getCoins());
			saved->setCoinsVerified(level->getCoinsVerified());
			updateLevelRewards(saved);
		}
		else if (GameStatsManager::sharedState()->hasCompletedOnlineLevel(level->getLevelID())) {
			level->setNormalPercent(100);
		}
	}
}

void GameLevelManager::getMapPacks(GJSearchObject* searchObject)
{
	char const* key = searchObject->getKey();
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(false);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&page=%i&secret=%s", searchObject->getPage(), secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJMapPacks21.php", postData, key, GJHttpType::GetMapPacks);
}

// 2.011: "<packs>#<page info>#<hash>"; the hash is sha1 over the first and last digit of every pack ID
// plus its stars and coins, salted
void GameLevelManager::onGetMapPacksCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	removeDLFromActive(key);

	if (response != "-1") {
		CCArray* parts = splitToCCArray(response, "#");
		if (parts->count() > 2) {
			std::string packs = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();
			std::string hash = parts->stringAtIndex(2)->getCString();

			CCArray* result = createAndGetMapPacks(packs);

			std::string hashString = "";
			for (unsigned int i = 0; i < result->count(); i++) {
				GJMapPack* pack = static_cast<GJMapPack*>(result->objectAtIndex(i));
				std::string packID = CCString::createWithFormat("%i", pack->getPackID())->getCString();
				if (packID.length()) {
					hashString += packID[0];
					hashString += packID[packID.length() - 1];
				}
				hashString += CCString::createWithFormat("%i", pack->getPackStars())->getCString();
				hashString += CCString::createWithFormat("%i", pack->getPackCoins())->getCString();
			}
			hashString += CCString::createWithFormat("%c%s%s%c%c%s", 'x', "I25", "fpAa", 'p', 'C', "Qg")->getCString();
			unsigned char sha[20];
			char hexHash[41];
			sha1::calc(hashString.c_str(), strlen(hashString.c_str()), sha);
			sha1::toHexString(sha, hexHash);

			if (std::string(hexHash) == hash) {
				saveFetchedMapPacks(result);
				if (m_delegate)
					m_delegate->setupPageInfo(pageInfo, key);
				storeSearchResult(result, pageInfo, key);
				if (m_delegate)
					m_delegate->loadLevelsFinished(result, key);
				return;
			}
		}
	}

	if (m_delegate)
		m_delegate->loadLevelsFailed(key);
}

CCArray* GameLevelManager::createAndGetMapPacks(std::string packs)
{
	CCArray* result = CCArray::create();
	CCArray* packStrings = splitToCCArray(packs, "|");
	for (unsigned int i = 0; i < packStrings->count(); i++) {
		std::string packString = static_cast<CCString*>(packStrings->objectAtIndex(i))->getCString();
		GJMapPack* pack = GJMapPack::create(responseToDict(packString, false));
		if (pack)
			result->addObject(pack);
	}
	return result;
}

void GameLevelManager::saveFetchedMapPacks(CCArray* packs)
{
	for (unsigned int i = 0; i < packs->count(); i++)
		saveMapPack(static_cast<GJMapPack*>(packs->objectAtIndex(i)));
}

// 2.011: demon and star rewards are both checked, then the coins
void GameLevelManager::updateLevelRewards(GJGameLevel* level)
{
	if (!GameStatsManager::sharedState()->hasCompletedLevel(level))
		return;
	level->setNormalPercent(100);
	if (level->getDemon())
		GameStatsManager::sharedState()->completedDemonLevel(level);
	if (level->getStars() > 0)
		GameStatsManager::sharedState()->completedStarLevel(level);
	GameStatsManager::sharedState()->checkCoinsForLevel(level);
}

// ---- user search (2.011) ----

void GameLevelManager::getUsers(GJSearchObject* searchObject)
{
	char const* key = searchObject->getKey();
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(false);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&str=%s&total=%i&page=%i&secret=%s", searchObject->getString().c_str(), searchObject->getTotal(), searchObject->getPage(), secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJUsers20.php", postData, key, GJHttpType::GetUsers);
}

// "<users>#<page info>"
void GameLevelManager::onGetUsersCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	removeDLFromActive(key);

	if (response != "-1") {
		CCArray* parts = splitToCCArray(response, "#");
		if (parts->count() > 1) {
			std::string users = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();

			if (m_delegate)
				m_delegate->setupPageInfo(pageInfo, key);
			// TODO: the binary passes the whole response here, not `users`
			CCArray* result = createAndGetScores(response, (GJScoreType)2);
			storeSearchResult(result, pageInfo, key);
			if (m_delegate)
				m_delegate->loadLevelsFinished(result, key);
			return;
		}
	}

	if (m_delegate)
		m_delegate->loadLevelsFailed(key);
}

// ---- upload ----

void GameLevelManager::removeDelimiterChars(std::string str, bool tilde)
{
	char const* delimiters = tilde ? "~|#" : ":|#";
	for (unsigned int i = 0; i < strlen(delimiters); i++)
		str.erase(std::remove(str.begin(), str.end(), delimiters[i]), str.end());
}

// 2.011 @0x2fbb70
std::string gen_random(int len)
{
	static const char alphanum[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
	CCString* str = CCString::create("");
	for (int i = 0; i < len; i++) {
#ifdef _WIN32
		char c = alphanum[rand() % (sizeof(alphanum) - 1)]; // Win32 port: the binary uses lrand48(), which MSVC lacks
#else
		char c = alphanum[lrand48() % (sizeof(alphanum) - 1)];
#endif
		str = CCString::createWithFormat("%s%c", str->getCString(), c);
	}
	return str->getCString();
}

// 2.011 @0x2fdb30
std::string GameLevelManager::getBasePostString(bool addAccount)
{
	std::string ret = CCString::createWithFormat("gameVersion=%i&binaryVersion=%i", 20, 29)->getCString();
	if (addAccount) {
		if (GJAccountManager::sharedState()->getAccountID() > 0)
			ret += CCString::createWithFormat("&accountID=%i&gjp=%s", GJAccountManager::sharedState()->getAccountID(), GJAccountManager::sharedState()->getGJP().c_str())->getCString();
		else
			ret += CCString::createWithFormat("&udid=%s", GameManager::sharedState()->getPlayerUDID().c_str())->getCString();
	}
	return ret;
}

// 2.011 @0x31f4e0
void GameLevelManager::uploadLevel(GJGameLevel* level)
{
	GameManager::sharedState()->reportAchievementWithID("geometry.ach.submit", 100, false);

	char const* key = CCString::createWithFormat("%i", level->getM_ID())->getCString();
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string userName = GameManager::sharedState()->getPlayerName();
	std::string udid = GameManager::sharedState()->getPlayerUDID(); // TODO: read but not used past this point in 2.011 (getBasePostString adds it)
	std::string levelName = level->getLevelName();
	std::string levelDesc = level->getLevelDesc();
	removeDelimiterChars(userName, false);
	removeDelimiterChars(levelName, false);
	removeDelimiterChars(levelDesc, false);

	std::string postData = getBasePostString(true);
	postData += CCString::createWithFormat("&userName=%s&levelID=%i&levelName=%s&levelDesc=%s&levelVersion=%i&levelLength=%i&audioTrack=%i&auto=%i&password=%i&original=%i&twoPlayer=%i&songID=%i&objects=%i&coins=%i&requestedStars=%i",
		userName.c_str(), level->getLevelID(), levelName.c_str(), levelDesc.c_str(),
		level->getLevelVersion(), level->getLevelLength(), level->getAudioTrack(), level->getAutoLevel(), level->getPassword(),
		level->getOriginalLevel(), level->getTwoPlayerMode(), level->getSongID(), level->getObjectCount(), level->getCoins(), level->getRequestedStars())->getCString();
	if (level->getCapacityString().length() != 0) {
		postData += "&extraString=";
		postData += level->getCapacityString().c_str();
	}

	// seed2: 50 chars sampled evenly from the level string (or all of it), salted, sha1'd, base64Enc'd
	std::string levelString = level->getLevelString();
	std::string seedString = "";
	int length = strlen(levelString.c_str());
	if (length < 50) {
		seedString = levelString;
	}
	else {
		int step = (int)(length / 50.0f);
		int pos = 0;
		for (int i = 0; i < 50; i++) {
			seedString += levelString[pos];
			pos += step;
		}
	}
	seedString += CCString::createWithFormat("%c%s%s%c%c%s", 'x', "I25", "fpAa", 'p', 'C', "Qg")->getCString();
	unsigned char hash[20];
	char hexHash[41];
	sha1::calc(seedString.c_str(), strlen(seedString.c_str()), hash);
	sha1::toHexString(hash, hexHash);
	std::string seed2 = ZipUtils::base64EncodeEnc(hexHash, "41274");
	std::string seed = gen_random(10);
	postData += CCString::createWithFormat("&seed=%s&seed2=%s", seed.c_str(), seed2.c_str())->getCString();

	postData += "&levelString=";
	postData += level->getLevelString().c_str();
	postData += "&levelInfo=";
	postData += level->getRecordString().c_str();
	postData += "&secret=";
	postData += CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();

	ProcessHttpRequest(GD_SERVER_URL "/uploadGJLevel21.php", postData, key, GJHttpType::UploadLevel);
}

void GameLevelManager::onUploadLevelCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int localID = atoi(tag.c_str());

	if (response == "-1") {
		if (m_upDelegate)
			m_upDelegate->levelUploadFailed(getLocalLevel(localID));
		return;
	}

	int levelID = atoi(response.c_str());
	GJGameLevel* level = getLocalLevel(localID);
	if (level) {
		level->setLevelID(levelID);
		level->levelWasSubmitted();
	}
	if (m_upDelegate)
		m_upDelegate->levelUploadFinished(level);
}

// ---- likes / ratings / reports ----

// 2.011: account comment likes (type 3) carry the account ID
void GameLevelManager::likeItem(LikeItemType type, int itemID, bool like, int accountID)
{
	if (type == LikeItemType::Level)
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like", 100, false);
	if (hasLikedItemFullCheck(type, itemID, accountID))
		return;
	markItemAsLiked(type, itemID, like, accountID);
	char const* key = getLikeItemKey(type, itemID, like);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	std::string postData = CCString::createWithFormat("itemID=%i&like=%i&type=%i&secret=%s", itemID, like, (int)type, secret)->getCString();
	if (type == LikeItemType::AccountComment) {
		postData += "&accountID=";
		postData += CCString::createWithFormat("%i", accountID)->getCString();
	}
	ProcessHttpRequest(GD_SERVER_URL "/likeGJItem20.php", postData, key, GJHttpType::LikeItem);
}

void GameLevelManager::onLikeItemCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	LikeItemType type = typeFromLikeKey(key);
	int itemID = itemIDFromLikeKey(key);
	int like = likeFromLikeKey(key);
	if (response == "-1") {
		m_valueDict->removeObjectForKey(key);
		// 1.93: undo the local like/dislike count
		if (type == LikeItemType::Level) {
			GJGameLevel* level = getSavedLevel(itemID);
			if (level) {
				if (like)
					level->setLikes(level->getLikes() - 1);
				else
					level->setDislikes(level->getDislikes() - 1);
			}
		}
	}
	else if (type == LikeItemType::Level) {
		GameStatsManager::sharedState()->incrementStat("10");
	}
}

void GameLevelManager::rateStars(int levelID, int stars)
{
	GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff", 100, false);
	if (hasRatedLevelStars(levelID))
		return;
	markLevelAsRatedStars(levelID);

	std::string postData = getBasePostString(false);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&levelID=%i&stars=%i&secret=%s", levelID, stars, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/rateGJStars20.php", postData, CCString::createWithFormat("%i", levelID)->getCString(), GJHttpType::RateStars);
}

void GameLevelManager::onRateStarsCompleted(std::string response, std::string tag)
{
	int levelID = atoi(tag.c_str());
	if (response == "-1")
		m_valueDict->removeObjectForKey(getRateStarsKey(levelID));
	else
		GameStatsManager::sharedState()->incrementStat("11");
}

void GameLevelManager::reportLevel(int levelID)
{
	if (hasReportedLevel(levelID))
		return;
	markLevelAsReported(levelID);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("levelID=%i&secret=%s", levelID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/reportGJLevel.php", postData, CCString::createWithFormat("%i", levelID)->getCString(), GJHttpType::ReportLevel);
}

void GameLevelManager::onReportLevelCompleted(std::string response, std::string tag)
{
	int levelID = atoi(tag.c_str());
	if (response == "-1")
		m_valueDict->removeObjectForKey(getReportKey(levelID));
}

// ---- comments ----

void GameLevelManager::getLevelComments(int levelID, int page, int total)
{
	char const* key = getCommentKey(levelID, page);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(false);
	int userID = GameManager::sharedState()->getPlayerUserID();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&levelID=%i&page=%i&userID=%i&total=%i&secret=%s", levelID, page, userID, total, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJComments20.php", postData, key, GJHttpType::GetLevelComments);
}

void GameLevelManager::onGetLevelCommentsCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	int levelID = levelIDFromCommentKey(key);
	removeDLFromActive(key);

	if (response != "-1") {
		// <comments>#<users>#<page info>
		CCArray* parts = splitToCCArray(response, "#");
		if (parts->count() > 2) {
			std::string comments = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			std::string users = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();
			std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(2))->getCString();

			if (m_commentDelegate)
				m_commentDelegate->setupPageInfo(pageInfo, key);
			storeUserNames(users);
			CCArray* result = createAndGetLevelComments(comments, levelID);
			storeCommentsResult(result, pageInfo, key);
			if (m_commentDelegate)
				m_commentDelegate->loadCommentsFinished(result, key);
			return;
		}
	}

	if (m_commentDelegate)
		m_commentDelegate->loadCommentsFailed(key);
}

void GameLevelManager::getAccountComments(int accountID, int page, int total)
{
	char const* key = getAccountCommentKey(accountID, page);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(false);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&accountID=%i&page=%i&total=%i&secret=%s", accountID, page, total, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJAccountComments20.php", postData, key, GJHttpType::GetAccountComments);
}

// "<comments>#<page info>"
void GameLevelManager::onGetAccountCommentsCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	int accountID = levelIDFromCommentKey(key);
	removeDLFromActive(key);

	if (response != "-1") {
		CCArray* parts = splitToCCArray(response, "#");
		if (parts->count() > 1) {
			std::string comments = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();

			if (m_commentDelegate)
				m_commentDelegate->setupPageInfo(pageInfo, key);
			CCArray* result = createAndGetAccountComments(comments, accountID);
			storeCommentsResult(result, pageInfo, key);
			if (m_commentDelegate)
				m_commentDelegate->loadCommentsFinished(result, key);
			return;
		}
	}

	if (m_commentDelegate)
		m_commentDelegate->loadCommentsFailed(key);
}

// level comments get the level ID, account comments the account ID
CCArray* GameLevelManager::createAndGetCommentsFull(std::string comments, int id, bool accountComments)
{
	CCArray* result = CCArray::create();
	CCArray* commentStrings = splitToCCArray(comments, "|");
	for (unsigned int i = 0; i < commentStrings->count(); i++) {
		std::string commentString = static_cast<CCString*>(commentStrings->objectAtIndex(i))->getCString();
		GJComment* comment = GJComment::create(responseToDict(commentString, true));
		if (!comment)
			continue;
		if (accountComments)
			comment->setAccountID(id);
		else
			comment->setLevelID(id);
		result->addObject(comment);
	}
	return result;
}

CCArray* GameLevelManager::createAndGetLevelComments(std::string comments, int levelID)
{
	return createAndGetCommentsFull(comments, levelID, false);
}

CCArray* GameLevelManager::createAndGetAccountComments(std::string comments, int accountID)
{
	return createAndGetCommentsFull(comments, accountID, true);
}

void GameLevelManager::uploadComment(std::string comment, CommentType type, int id)
{
	comment = LevelTools::base64EncodeString(comment);
	char const* key = type != CommentType::Level ? "acc_comment" : getPostCommentKey(id);
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);
	makeTimeStamp(key);

	std::string userName = GameManager::sharedState()->getPlayerName();
	std::string udid = GameManager::sharedState()->getPlayerUDID(); // TODO: read but not used in 2.011 (getBasePostString adds it)
	removeDelimiterChars(userName, false);
	removeDelimiterChars(comment, true);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&userName=%s&comment=%s&secret=%s", userName.c_str(), comment.c_str(), secret)->getCString();
	if (type == CommentType::Level) {
		postData += "&levelID=";
		postData += CCString::createWithFormat("%i", id)->getCString();
		ProcessHttpRequest(GD_SERVER_URL "/uploadGJComment20.php", postData, key, GJHttpType::UploadComment);
	}
	else {
		postData += "&cType=";
		postData += CCString::createWithFormat("%i", (int)type)->getCString();
		ProcessHttpRequest(GD_SERVER_URL "/uploadGJAccComment20.php", postData, key, GJHttpType::UploadComment);
	}
}

void GameLevelManager::uploadLevelComment(int levelID, std::string comment)
{
	uploadComment(comment, CommentType::Level, levelID);
}

void GameLevelManager::uploadAccountComment(std::string comment)
{
	uploadComment(comment, CommentType::Account, 0);
}

void GameLevelManager::onUploadCommentCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	m_uploadsActive->removeObjectForKey(key);
	bool accountComment = std::string("acc_comment") == tag;
	int id = accountComment ? GJAccountManager::sharedState()->getAccountID() : levelIDFromPostCommentKey(key);

	if (response == "-1") {
		if (m_commentUpDelegate)
			m_commentUpDelegate->commentUploadFailed(id);
		resetTimerForKey(key);
	}
	else if (response == "-10") {
		if (m_commentUpDelegate)
			m_commentUpDelegate->commentUploadFailed(id);
		char const* caption = CCString::createWithFormat("You have been <cg>banned</c> from making comments. \nPlease contact <cy>support</c> with ID <cy>%i</c> if you have any questions.",
			GameManager::sharedState()->getPlayerUserID())->getCString();
		FLAlertLayer::create(nullptr, "Banned", caption, "OK", nullptr)->show();
	}
	else {
		char const* commentKey = accountComment ? getAccountCommentKey(id, 0) : GameLevelManager::sharedState()->getCommentKey(id, 0);
		GameLevelManager::sharedState()->resetTimerForKey(commentKey);
		if (m_commentUpDelegate)
			m_commentUpDelegate->commentUploadFinished(id);
	}
}

void GameLevelManager::deleteComment(int commentID, CommentType type, int id)
{
	char const* key = getDeleteCommentKey(id, commentID, (int)type);
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&commentID=%i&secret=%s", commentID, secret)->getCString();
	if (type == CommentType::Level) {
		postData += "&levelID=";
		postData += CCString::createWithFormat("%i", id)->getCString();
		ProcessHttpRequest(GD_SERVER_URL "/deleteGJComment20.php", postData, key, GJHttpType::DeleteComment);
	}
	else {
		postData += "&cType=";
		postData += CCString::createWithFormat("%i", (int)type)->getCString();
		ProcessHttpRequest(GD_SERVER_URL "/deleteGJAccComment20.php", postData, key, GJHttpType::DeleteComment);
	}
}

void GameLevelManager::deleteLevelComment(int levelID, int commentID)
{
	deleteComment(commentID, CommentType::Level, levelID);
}

void GameLevelManager::deleteAccountComment(int commentID)
{
	deleteComment(commentID, CommentType::Account, 0);
}

void GameLevelManager::onDeleteCommentCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	m_uploadsActive->removeObjectForKey(key);
	int id = typeFromCommentKey(key) == 1 ? GJAccountManager::sharedState()->getAccountID() : levelIDFromCommentKey(key);
	int commentID = pageFromCommentKey(key);

	// TODO(CommentUploadDelegate): 2.011 calls m_commentUpDelegate->commentDeleteFailed(id, commentID) here
	// (third virtual of CommentUploadDelegate, missing from its header)
	if (response == "-1" && m_commentUpDelegate) {
		(void)id;
		(void)commentID;
	}
}

// ---- leaderboards / user ----

void GameLevelManager::getLeaderboardScores(char const* key)
{
	if (std::string(key) == "leaderboard_friends" && GJAccountManager::sharedState()->getAccountID() <= 0) {
		if (m_leaderboardDelegate)
			m_leaderboardDelegate->loadLeaderboardFailed(key);
		return;
	}
	if (isDLActive(key))
		return;
	addDLToActive(key);

	char const* type;
	int count;
	if (std::string("leaderboard_global") == std::string(key)) {
		type = "relative";
		count = 50;
	}
	else if (std::string("leaderboard_friends") == std::string(key)) {
		type = "friends";
		count = 100;
	}
	else if (std::string("leaderboard_creator") == std::string(key)) {
		type = "creators";
		count = 100;
	}
	else {
		type = "top";
		count = 100;
	}

	std::string udid = GameManager::sharedState()->getPlayerUDID(); // TODO: read but not used in 2.011
	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&type=%s&count=%i&secret=%s", type, count, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJScores20.php", postData, key, GJHttpType::GetLeaderboardScores);
}

// qsort comparator (2.011 @0x2f8eb0): stars, then demons, coins and user coins break ties (highest first)
static int scoreCompare(void const* p1, void const* p2)
{
	GJUserScore* score1 = *(GJUserScore* const*)p1;
	GJUserScore* score2 = *(GJUserScore* const*)p2;
	float value1 = score1->getStars();
	float value2 = score2->getStars();
	if (value1 == value2) {
		value1 += score1->getDemons();
		value2 += score2->getDemons();
		if (value1 == value2) {
			value1 += score1->getCoins();
			value2 += score2->getCoins();
			if (value1 == value2) {
				value1 += score1->getUserCoins();
				value2 += score2->getUserCoins();
			}
		}
	}
	return (int)(value2 - value1);
}

void GameLevelManager::onGetLeaderboardScoresCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	removeDLFromActive(key);

	if (response == "-1") {
		if (m_leaderboardDelegate)
			m_leaderboardDelegate->loadLeaderboardFailed(key);
		return;
	}

	bool creators = std::string("leaderboard_creator") == std::string(key);
	CCArray* result = createAndGetScores(response, (GJScoreType)creators);
	// 2.011: the friends board is sorted and ranked here
	if (result->count() != 0 && std::string("leaderboard_friends") == std::string(key)) {
		qsort(result->data->arr, result->data->num, sizeof(CCObject*), scoreCompare);
		int rank = 1;
		CCObject* obj;
		CCARRAY_FOREACH(result, obj) {
			static_cast<GJUserScore*>(obj)->setRank(rank);
			rank++;
		}
	}
	storeSearchResult(result, " ", key);
	if (m_leaderboardDelegate)
		m_leaderboardDelegate->loadLeaderboardFinished(result, key);
}

// 2.011: also stores the user names
CCArray* GameLevelManager::createAndGetScores(std::string scores, GJScoreType type)
{
	CCArray* result = CCArray::create();
	CCArray* scoreStrings = splitToCCArray(scores, "|");
	for (unsigned int i = 0; i < scoreStrings->count(); i++) {
		std::string scoreString = static_cast<CCString*>(scoreStrings->objectAtIndex(i))->getCString();
		GJUserScore* score = GJUserScore::create(responseToDict(scoreString, false));
		if (!score)
			continue;
		score->setScoreType(type);
		result->addObject(score);
		storeUserName(score->getUserID(), score->getAccountID(), score->getUserName());
	}
	return result;
}

// 2.011: seed2 is sha1 over the account ID and the stats, salted and base64Enc'd; accounts also send their icons
void GameLevelManager::updateUserScore()
{
	if (isDLActive("user_score"))
		return;
	addDLToActive("user_score");

	std::string userName = GameManager::sharedState()->getPlayerName();
	int stars = GameStatsManager::sharedState()->getStat("6");
	int demons = GameStatsManager::sharedState()->getStat("5");
	int coins = GameStatsManager::sharedState()->getStat("8");
	int userCoins = GameStatsManager::sharedState()->getStat("12");
	IconType iconType = GameManager::sharedState()->getPlayerIconType();
	int special = GameManager::sharedState()->getPlayerGlow() ? 2 : 0;
	int icon;
	switch (iconType) {
	case IconType::Ship: icon = GameManager::sharedState()->getPlayerShip(); break;
	case IconType::Ball: icon = GameManager::sharedState()->getPlayerBall(); break;
	case IconType::UFO: icon = GameManager::sharedState()->getPlayerBird(); break;
	case IconType::Dart: icon = GameManager::sharedState()->getPlayerDart(); break;
	case IconType::Robot: icon = GameManager::sharedState()->getPlayerRobot(); break;
	default: icon = GameManager::sharedState()->getPlayerFrame(); break;
	}
	removeDelimiterChars(userName, false);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	int color2 = GameManager::sharedState()->getPlayerColor2();
	int color1 = GameManager::sharedState()->getPlayerColor();
	postData += CCString::createWithFormat("&userName=%s&stars=%i&demons=%i&icon=%i&color1=%i&color2=%i&iconType=%i&coins=%i&userCoins=%i&special=%i&gameVersion=%i&secret=%s",
		userName.c_str(), stars, demons, icon, color1, color2, (int)iconType, coins, userCoins, special, 20, secret)->getCString();

	std::string seedString = "";
	seedString += CCString::createWithFormat("%i", GJAccountManager::sharedState()->getAccountID())->getCString();
	seedString += CCString::createWithFormat("%i", userCoins)->getCString();
	seedString += CCString::createWithFormat("%i", demons)->getCString();
	seedString += CCString::createWithFormat("%i", stars)->getCString();
	seedString += CCString::createWithFormat("%i", coins)->getCString();
	seedString += CCString::createWithFormat("%i", (int)iconType)->getCString();
	seedString += CCString::createWithFormat("%i", icon)->getCString();
	seedString += CCString::createWithFormat("%c%s%s%c%c%s", 'x', "I35", "fsAa", 'p', 'C', "Rg")->getCString();
	unsigned char hash[20];
	char hexHash[41];
	sha1::calc(seedString.c_str(), strlen(seedString.c_str()), hash);
	sha1::toHexString(hash, hexHash);
	std::string seed2 = ZipUtils::base64EncodeEnc(hexHash, "85271");
	std::string seed = gen_random(10);
	postData += CCString::createWithFormat("&seed=%s&seed2=%s", seed.c_str(), seed2.c_str())->getCString();

	if (GJAccountManager::sharedState()->getAccountID() > 0) {
		bool glow = GameManager::sharedState()->getPlayerGlow();
		int robot = GameManager::sharedState()->getPlayerRobot();
		int dart = GameManager::sharedState()->getPlayerDart();
		int bird = GameManager::sharedState()->getPlayerBird();
		int ball = GameManager::sharedState()->getPlayerBall();
		int ship = GameManager::sharedState()->getPlayerShip();
		postData += CCString::createWithFormat("&accIcon=%i&accShip=%i&accBall=%i&accBird=%i&accDart=%i&accRobot=%i&accGlow=%i",
			GameManager::sharedState()->getPlayerFrame(), ship, ball, bird, dart, robot, glow)->getCString();
	}

	ProcessHttpRequest(GD_SERVER_URL "/updateGJUserScore21.php", postData, "Update user score", GJHttpType::UpdateUserScore);
}

void GameLevelManager::onUpdateUserScoreCompleted(std::string response, std::string tag)
{
	removeDLFromActive("user_score");

	if (response == "-1") {
		if (m_leaderboardDelegate)
			m_leaderboardDelegate->updateUserScoreFailed();
		return;
	}

	if (response == "-9")
		GameLevelManager::sharedState()->submitUserInfo();
	else
		GameManager::sharedState()->setPlayerUserID(atoi(response.c_str()));
	GameManager::sharedState()->setPlayerScoreValid(true);

	if (m_leaderboardDelegate)
		m_leaderboardDelegate->updateUserScoreFinished();
	if (m_commentDelegate)
		m_commentDelegate->updateUserScoreFinished();
}

void GameLevelManager::submitUserInfo()
{
	// <id>,<attempts>,<jumps>,<level string length> per completed online level, keyed 1-4, separated by ';'
	std::string levelsInfo = "";
	CCArray* levels = GameLevelManager::sharedState()->getCompletedLevels();
	for (unsigned int i = 0; i < levels->count(); i++) {
		GJGameLevel* level = static_cast<GJGameLevel*>(levels->objectAtIndex(i));
		if (i != 0)
			levelsInfo += ";";
		int length = strlen(level->getLevelString().c_str());
		int jumps = level->getJumps();
		int attempts = level->getAttempts();
		levelsInfo += CCString::createWithFormat("%s,%i,%s,%i,%s,%i,%s,%i", "1", level->getLevelID(), "2", attempts, "3", jumps, "4", length)->getCString();
	}

	std::string udid = GameManager::sharedState()->getPlayerUDID();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	std::string postData = CCString::createWithFormat("udid=%s&accountID=%i&secret=%s", udid.c_str(), GJAccountManager::sharedState()->getAccountID(), secret)->getCString();
	postData += "&levelsInfo=";
	postData += levelsInfo.c_str();

	// the binary sets no tag on this request
	ProcessHttpRequest(GD_SERVER_URL "/submitGJUserInfo.php", postData, "", GJHttpType::SubmitUserInfo);
}

void GameLevelManager::onSubmitUserInfoCompleted(std::string response, std::string tag)
{
	// the binary only compares the response with "-1" and does nothing with the result
}

// ---- restore ----

void GameLevelManager::restoreItems()
{
	if (isDLActive("restoreKey"))
		return;
	addDLToActive("restoreKey");

	std::string udid = GameManager::sharedState()->getPlayerUDID();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("udid=%s&secret=%s", udid.c_str(), secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/restoreGJItems.php", postData, "restoreKey", GJHttpType::RestoreItems);
}

void GameLevelManager::onRestoreItemsCompleted(std::string response, std::string tag)
{
	removeDLFromActive("restoreKey");

	if (response == "-1") {
		FLAlertLayer::create(nullptr, "Error", "No restore data found.", "OK", nullptr, 300.0f)->show();
		return;
	}

	FLAlertLayer::create(nullptr, "Data restored", "Your data has been restored.", "OK", nullptr, 300.0f)->show();
	parseRestoreData(response);
}

// ---- user info (2.011) ----

void GameLevelManager::getGJUserInfo(int accountID)
{
	char const* key = getUserInfoKey(accountID);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&targetAccountID=%i&secret=%s", accountID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJUserInfo20.php", postData, key, GJHttpType::GetGJUserInfo);
}

void GameLevelManager::onGetGJUserInfoCompleted(std::string response, std::string tag)
{
	removeDLFromActive(tag.c_str());
	int accountID = getSplitIntFromKey(tag.c_str(), 1);

	if (response != "-1") {
		CCDictionary* dict = responseToDict(response, false);
		GJUserScore* score = GJUserScore::create(dict);
		if (score) {
			storeUserInfo(score);
			// TODO(GJUserScore.h): friend status 3 has no GJFriendStatus name yet (an incoming request)
			if (score->getFriendStatus() == (GJFriendStatus)3) {
				GJFriendRequest* request = GJFriendRequest::create(dict);
				request->setFromAccountID(accountID);
				storeFriendRequest(request);
			}
			if (m_userDelegate)
				m_userDelegate->getUserInfoFinished(score);
			return;
		}
	}

	if (m_userDelegate)
		m_userDelegate->getUserInfoFailed(accountID);
}

// ---- friend requests (2.011) ----
// TODO(GJUserScore.h): the friend statuses are written as numbers (1 friend, 2 blocked, 3 incoming request,
// 4 outgoing request, names ours) until GJFriendStatus gets them

void GameLevelManager::getFriendRequests(bool sent, int page, int total)
{
	char const* key = getFriendRequestKey(sent, page);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&page=%i&total=%i&secret=%s", page, total, secret)->getCString();
	if (sent)
		postData += "&getSent=1";
	ProcessHttpRequest(GD_SERVER_URL "/getGJFriendRequests20.php", postData, key, GJHttpType::GetFriendRequests);
}

// "<requests>#<page info>"; each entry is both a GJUserScore and a GJFriendRequest
void GameLevelManager::onGetFriendRequestsCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	int sent = getSplitIntFromKey(key, 1);
	removeDLFromActive(key);

	if (response == "-1") {
		if (m_fRequestDelegate)
			m_fRequestDelegate->loadFRequestsFailed(key, (GJErrorCode)-1);
		return;
	}
	if (atoi(response.c_str()) < 0) {
		if (m_fRequestDelegate)
			m_fRequestDelegate->loadFRequestsFailed(key, (GJErrorCode)-2);
		return;
	}

	CCArray* parts = splitToCCArray(response, "#");
	if (parts->count() <= 1) {
		if (m_fRequestDelegate)
			m_fRequestDelegate->loadFRequestsFailed(key, (GJErrorCode)-1);
		return;
	}
	std::string requests = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
	std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();
	if (m_fRequestDelegate)
		m_fRequestDelegate->setupPageInfo(pageInfo, key);

	CCArray* result = CCArray::create();
	CCArray* requestStrings = splitToCCArray(requests, "|");
	for (unsigned int i = 0; i < requestStrings->count(); i++) {
		std::string requestString = static_cast<CCString*>(requestStrings->objectAtIndex(i))->getCString();
		CCDictionary* dict = responseToDict(requestString, false);
		GJUserScore* score = GJUserScore::create(dict);
		if (!score)
			continue;
		GJFriendRequest* request = GJFriendRequest::create(dict);
		if (!request)
			continue;
		score->setFriendStatus((GJFriendStatus)(sent ? 4 : 3));
		request->setIsRead(!score->getIsNewRelation());
		request->setFromAccountID(score->getAccountID());
		result->addObject(score);
		storeFriendRequest(request);
		storeUserName(score->getUserID(), score->getAccountID(), score->getUserName());
	}

	storeCommentsResult(result, pageInfo, key);
	if (m_fRequestDelegate)
		m_fRequestDelegate->loadFRequestsFinished(result, key);
}

bool GameLevelManager::uploadFriendRequest(int accountID, std::string comment)
{
	comment = LevelTools::base64EncodeString(comment);
	char const* key = CCString::createWithFormat("friendReq_%i", accountID)->getCString();
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);
	makeTimeStamp(key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&toAccountID=%i&comment=%s&secret=%s", accountID, comment.c_str(), secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/uploadFriendRequest20.php", postData, key, GJHttpType::UploadFriendRequest);
	return true;
}

void GameLevelManager::onUploadFriendRequestCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int accountID = getSplitIntFromKey(tag.c_str(), 1);

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(accountID, 29);
		resetTimerForKey(tag.c_str());
		return;
	}

	GJUserScore* score = userInfoForAccountID(accountID);
	if (score) {
		score->setFriendStatus((GJFriendStatus)4);
		if (m_userDelegate)
			m_userDelegate->userInfoChanged(score);
	}
	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFinished(accountID, 29);
}

// a single user in `users` is sent as accountID
bool GameLevelManager::deleteFriendRequests(int accountID, CCArray* users, bool isSender)
{
	if (users && users->count() == 1) {
		accountID = static_cast<GJUserScore*>(users->objectAtIndex(0))->getAccountID();
		users = nullptr;
	}
	if (accountID <= 0 && (!users || users->count() == 0))
		return false;

	char const* key = CCString::createWithFormat("delFriendReq_%i_%i", users ? -1 : accountID, isSender)->getCString();
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&targetAccountID=%i&isSender=%i&secret=%s", accountID, isSender, secret)->getCString();
	if (users) {
		postData += "&accounts=";
		for (unsigned int i = 0; i < users->count(); i++) {
			if (i != 0)
				postData += ",";
			postData += CCString::createWithFormat("%i", static_cast<GJUserScore*>(users->objectAtIndex(i))->getAccountID())->getCString();
		}
	}
	ProcessHttpRequest(GD_SERVER_URL "/deleteGJFriendRequests20.php", postData, key, GJHttpType::DeleteFriendRequest);
	return true;
}

void GameLevelManager::deleteSentFriendRequest(int accountID)
{
	deleteFriendRequests(accountID, nullptr, true);
}

void GameLevelManager::onDeleteFriendRequestCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int accountID = getSplitIntFromKey(tag.c_str(), 1);
	int sender = getSplitIntFromKey(tag.c_str(), 2);

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(accountID, 30);
		return;
	}

	GJUserScore* score = userInfoForAccountID(accountID);
	if (score) {
		score->setFriendStatus((GJFriendStatus)0);
		if (m_userDelegate)
			m_userDelegate->userInfoChanged(score);
	}
	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFinished(accountID, 30);
	if (accountID != -1)
		friendRequestWasRemoved(accountID, sender != 0);
	else
		invalidateRequests(sender != 0, true);
}

bool GameLevelManager::acceptFriendRequest(int accountID, int requestID)
{
	if (accountID <= 0)
		return false;
	char const* key = CCString::createWithFormat("accFriendReq_%i_%i", accountID, requestID)->getCString();
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&targetAccountID=%i&requestID=%i&secret=%s", accountID, requestID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/acceptGJFriendRequest20.php", postData, key, GJHttpType::AcceptFriendRequest);
	return true;
}

void GameLevelManager::onAcceptFriendRequestCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int accountID = getSplitIntFromKey(tag.c_str(), 1);
	int requestID = getSplitIntFromKey(tag.c_str(), 2);

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(requestID, 31);
		return;
	}

	GJUserScore* score = userInfoForAccountID(accountID);
	if (score) {
		score->setFriendStatus((GJFriendStatus)1);
		if (m_userDelegate)
			m_userDelegate->userInfoChanged(score);
	}
	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFinished(requestID, 31);
	friendRequestWasRemoved(accountID, false);
	resetStoredUserList(UserListType::Friends);
}

void GameLevelManager::readFriendRequest(int requestID)
{
	if (requestID <= 0)
		return;
	char const* key = CCString::createWithFormat("readFriendReq_%i", requestID)->getCString();
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&requestID=%i&secret=%s", requestID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/readGJFriendRequest20.php", postData, key, GJHttpType::ReadFriendRequest);
}

void GameLevelManager::onReadFriendRequestCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
}

// ---- friends / blocked (2.011) ----

bool GameLevelManager::removeFriend(int accountID)
{
	if (accountID <= 0)
		return false;
	char const* key = CCString::createWithFormat("removeFriend_%i", accountID)->getCString();
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&targetAccountID=%i&secret=%s", accountID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/removeGJFriend20.php", postData, key, GJHttpType::RemoveFriend);
	return true;
}

void GameLevelManager::onRemoveFriendCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int accountID = getSplitIntFromKey(tag.c_str(), 1);

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(accountID, 33);
		return;
	}

	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFinished(accountID, 33);
	GJUserScore* score = userInfoForAccountID(accountID);
	if (score) {
		score->setFriendStatus((GJFriendStatus)0);
		if (m_userDelegate)
			m_userDelegate->userInfoChanged(score);
	}
	removeUserFromList(accountID, UserListType::Friends); // inlined in the binary
}

bool GameLevelManager::blockUser(int accountID)
{
	if (accountID <= 0)
		return false;
	char const* key = CCString::createWithFormat("blockUser_%i", accountID)->getCString();
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&targetAccountID=%i&secret=%s", accountID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/blockGJUser20.php", postData, key, GJHttpType::BlockUser);
	return true;
}

void GameLevelManager::onBlockUserCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int accountID = getSplitIntFromKey(tag.c_str(), 1);

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(accountID, 34);
		return;
	}

	GJUserScore* score = userInfoForAccountID(accountID);
	if (score) {
		score->setFriendStatus((GJFriendStatus)2);
		if (m_userDelegate)
			m_userDelegate->userInfoChanged(score);
	}
	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFinished(accountID, 34);
	friendRequestWasRemoved(accountID, false);
	resetStoredUserList(UserListType::Blocked);
	invalidateMessages(false, true);
	removeUserFromList(accountID, UserListType::Friends);
}

bool GameLevelManager::unblockUser(int accountID)
{
	if (accountID <= 0)
		return false;
	char const* key = CCString::createWithFormat("unblock_%i", accountID)->getCString();
	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&targetAccountID=%i&secret=%s", accountID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/unblockGJUser20.php", postData, key, GJHttpType::UnblockUser);
	return true;
}

void GameLevelManager::onUnblockUserCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int accountID = getSplitIntFromKey(tag.c_str(), 1);

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(accountID, 35);
		return;
	}

	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFinished(accountID, 35);
	m_storedUserInfo->removeObjectForKey(accountID);
	removeUserFromList(accountID, UserListType::Blocked);
}

void GameLevelManager::getUserList(UserListType type)
{
	char const* key = type != UserListType::Friends ? "get_blocked" : "get_friends";
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&type=%i&secret=%s", (int)type, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJUserList20.php", postData, key, GJHttpType::GetUserList);
}

void GameLevelManager::onGetUserListCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	UserListType type = std::string("get_friends") == tag ? UserListType::Friends : UserListType::Blocked;
	removeDLFromActive(key);

	if (response == "-1") {
		if (m_ulDelegate)
			m_ulDelegate->getUserListFailed(type, (GJErrorCode)-1);
		return;
	}
	if (atoi(response.c_str()) < 0) {
		if (m_ulDelegate)
			m_ulDelegate->getUserListFailed(type, (GJErrorCode)-2);
		return;
	}

	CCArray* result = CCArray::create();
	CCArray* userStrings = splitToCCArray(response, "|");
	for (unsigned int i = 0; i < userStrings->count(); i++) {
		std::string userString = static_cast<CCString*>(userStrings->objectAtIndex(i))->getCString();
		GJUserScore* score = GJUserScore::create(responseToDict(userString, false));
		// the binary sets the status before checking for null
		score->setFriendStatus((GJFriendStatus)(type == UserListType::Blocked ? 2 : 1));
		if (!score || score->getAccountID() <= 0 || score->getUserID() <= 0)
			continue;
		result->addObject(score);
		storeUserName(score->getUserID(), score->getAccountID(), score->getUserName());
	}

	if (result->count() == 0) {
		if (m_ulDelegate)
			m_ulDelegate->getUserListFailed(type, (GJErrorCode)-1);
		return;
	}
	m_storedLevels->setObject(result, key);
	if (m_ulDelegate)
		m_ulDelegate->getUserListFinished(result, type);
}

// ---- messages (2.011) ----

void GameLevelManager::getUserMessages(bool sent, int page, int total)
{
	char const* key = getMessagesKey(sent, page);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&page=%i&total=%i&secret=%s", page, total, secret)->getCString();
	if (sent)
		postData += "&getSent=1";
	ProcessHttpRequest(GD_SERVER_URL "/getGJMessages20.php", postData, key, GJHttpType::GetUserMessages);
}

// "<messages>#<page info>"
void GameLevelManager::onGetUserMessagesCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	removeDLFromActive(key);

	if (response == "-1") {
		if (m_mListDelegate)
			m_mListDelegate->loadMessagesFailed(key, (GJErrorCode)-1);
		return;
	}
	if (atoi(response.c_str()) < 0) {
		if (m_mListDelegate)
			m_mListDelegate->loadMessagesFailed(key, (GJErrorCode)-2);
		return;
	}

	CCArray* parts = splitToCCArray(response, "#");
	if (parts->count() <= 1) {
		if (m_mListDelegate)
			m_mListDelegate->loadMessagesFailed(key, (GJErrorCode)-1);
		return;
	}
	std::string messages = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
	std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();
	if (m_mListDelegate)
		m_mListDelegate->setupPageInfo(pageInfo, key);

	CCArray* result = CCArray::create();
	CCArray* messageStrings = splitToCCArray(messages, "|");
	for (unsigned int i = 0; i < messageStrings->count(); i++) {
		std::string messageString = static_cast<CCString*>(messageStrings->objectAtIndex(i))->getCString();
		GJUserMessage* message = GJUserMessage::create(responseToDict(messageString, false));
		if (!message)
			continue;
		result->addObject(message);
		storeUserMessage(message);
		storeUserName(message->getUserID(), message->getAccountID(), message->getUserName());
	}

	storeCommentsResult(result, pageInfo, key);
	if (m_mListDelegate)
		m_mListDelegate->loadMessagesFinished(result, key);
}

void GameLevelManager::downloadUserMessage(int messageID, bool isSender)
{
	char const* key = getMessageKey(messageID);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&messageID=%i&secret=%s", messageID, secret)->getCString();
	if (isSender)
		postData += "&isSender=1";
	ProcessHttpRequest(GD_SERVER_URL "/downloadGJMessage20.php", postData, key, GJHttpType::DownloadUserMessage);
}

void GameLevelManager::onDownloadUserMessageCompleted(std::string response, std::string tag)
{
	int messageID = getSplitIntFromKey(tag.c_str(), 1);
	removeDLFromActive(tag.c_str());

	if (response != "-1") {
		GJUserMessage* message = GJUserMessage::create(responseToDict(response, false));
		if (message) {
			storeUserMessage(message);
			if (m_dlMessageDelegate)
				m_dlMessageDelegate->downloadMessageFinished(message);
			return;
		}
	}

	if (m_dlMessageDelegate)
		m_dlMessageDelegate->downloadMessageFailed(messageID);
}

void GameLevelManager::uploadUserMessage(int accountID, std::string subject, std::string body)
{
	char const* key = getUploadMessageKey(accountID);
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);
	makeTimeStamp(key);

	subject = LevelTools::base64EncodeString(subject);
	body = ZipUtils::base64EncodeEnc(body, "14251");

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&toAccountID=%i&subject=%s&body=%s&secret=%s", accountID, subject.c_str(), body.c_str(), secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/uploadGJMessage20.php", postData, key, GJHttpType::UploadUserMessage);
}

void GameLevelManager::onUploadUserMessageCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int accountID = getSplitIntFromKey(tag.c_str(), 1);

	if (response == "-1") {
		if (m_msgUDelegate)
			m_msgUDelegate->uploadMessageFailed(accountID);
		resetTimerForKey(tag.c_str());
		return;
	}

	GameLevelManager::sharedState()->resetTimerForKey(getMessagesKey(true, 0));
	if (m_msgUDelegate)
		m_msgUDelegate->uploadMessageFinished(accountID);
}

// a single message in `messages` is sent as `message`
bool GameLevelManager::deleteUserMessages(GJUserMessage* message, CCArray* messages, bool isSender)
{
	std::string key = "";
	if (messages && messages->count() == 1) {
		message = static_cast<GJUserMessage*>(messages->objectAtIndex(0));
		messages = nullptr;
	}
	if (message)
		key = getDeleteMessageKey(message->getMessageID(), isSender);
	else if (messages)
		key = getDeleteMessageKey(-1, isSender);
	else
		return false;

	if (m_uploadsActive->objectForKey(key))
		return false;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string postData = getBasePostString(true);
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	postData += CCString::createWithFormat("&secret=%s", secret)->getCString();
	if (isSender)
		postData += "&isSender=1";
	if (message) {
		postData += "&messageID=";
		postData += CCString::createWithFormat("%i", message->getMessageID())->getCString();
	}
	else {
		postData += "&messages=";
		for (unsigned int i = 0; i < messages->count(); i++) {
			if (i != 0)
				postData += ",";
			postData += CCString::createWithFormat("%i", static_cast<GJUserMessage*>(messages->objectAtIndex(i))->getMessageID())->getCString();
		}
	}
	ProcessHttpRequest(GD_SERVER_URL "/deleteGJMessages20.php", postData, key, GJHttpType::DeleteUserMessages);
	return true;
}

void GameLevelManager::onDeleteUserMessagesCompleted(std::string response, std::string tag)
{
	m_uploadsActive->removeObjectForKey(tag.c_str());
	int messageID = getSplitIntFromKey(tag.c_str(), 1);
	bool sender = getSplitIntFromKey(tag.c_str(), 2) != 0;

	if (response == "-1") {
		if (m_uActionDelegate)
			m_uActionDelegate->uploadActionFailed(messageID, 39);
		return;
	}

	if (m_uActionDelegate)
		m_uActionDelegate->uploadActionFinished(messageID, 39);
	if (messageID != -1)
		messageWasRemoved(messageID, sender);
	else
		invalidateMessages(sender, true);
}

void GameLevelManager::parseRestoreData(std::string data)
{
	AchievementManager::sharedState()->setDontNotifyAch(true);
	CCDictionary* dict = responseToDict(data, false);

	// key 1: main levels, ';'-separated "<normal>,<practice>,<coins>" in level order
	CCArray* mainLevels = splitToCCArray(dict->valueForKey("1")->getCString(), ";");
	for (int levelID = 1; (unsigned int)(levelID - 1) < mainLevels->count(); levelID++) {
		CCArray* values = splitToCCArray(static_cast<CCString*>(mainLevels->objectAtIndex(levelID - 1))->getCString(), ",");
		if (values->count() <= 2)
			continue;
		int normal = static_cast<CCString*>(values->objectAtIndex(0))->intValue();
		int practice = static_cast<CCString*>(values->objectAtIndex(1))->intValue();
		int coins = static_cast<CCString*>(values->objectAtIndex(2))->intValue();

		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(levelID, false);
		if (normal) {
			level->setNormalPercent(100);
			GameManager::sharedState()->reportPercentageForLevel(levelID, 100, false);
			GameStatsManager::sharedState()->completedLevel(level);
		}
		if (practice) {
			level->setPracticePercent(100);
			GameManager::sharedState()->reportPercentageForLevel(levelID, 100, true);
			GameStatsManager::sharedState()->completedLevel(level);
		}
		// unrolled in the binary: coin 1 if coins > 0, coin 2 unless coins == 1, coin 3 unless coins == 2
		for (int coin = 1; coin <= 3 && coin <= coins; coin++) {
			char const* coinKey = level->getCoinKey(coin);
			if (!GameStatsManager::sharedState()->hasUniqueItem(coinKey)) {
				GameStatsManager::sharedState()->storeUniqueItem(coinKey);
				GameStatsManager::sharedState()->incrementStat("8");
			}
		}
	}

	// key 6: completed online level IDs
	CCArray* onlineLevels = splitToCCArray(dict->valueForKey("6")->getCString(), ",");
	for (unsigned int i = 0; i < onlineLevels->count(); i++) {
		int levelID = static_cast<CCString*>(onlineLevels->objectAtIndex(i))->intValue();
		GameStatsManager::sharedState()->markLevelAsCompletedAndClaimed(levelID);
		GJGameLevel* saved = GameLevelManager::sharedState()->getSavedLevel(levelID);
		if (saved)
			saved->setNormalPercent(100);
	}

	GameStatsManager::sharedState()->setStatIfHigher("4", onlineLevels->count());
	GameStatsManager::sharedState()->setStatIfHigher("6", dict->valueForKey("2")->intValue());
	GameStatsManager::sharedState()->setStatIfHigher("5", dict->valueForKey("3")->intValue());
	GameStatsManager::sharedState()->setStatIfHigher("1", dict->valueForKey("4")->intValue());
	GameStatsManager::sharedState()->setStatIfHigher("2", dict->valueForKey("5")->intValue());
	AchievementManager::sharedState()->setDontNotifyAch(false);
}

// 2.011 @0x30a0a0
CCDictionary* GameLevelManager::getAllUsedSongIDs()
{
	CCDictionary* songIDs = CCDictionary::create();

	CCDictElement* element;
	CCDICT_FOREACH(m_onlineLevels, element) {
		GJGameLevel* level = static_cast<GJGameLevel*>(element->getObject());
		if (level->getIsHidden())
			continue;
		if (level->getSongID() <= 0)
			continue;
		if (songIDs->objectForKey(level->getSongID()))
			continue;
		songIDs->setObject(CCNode::create(), level->getSongID());
	}

	CCArray* localLevels = LocalLevelManager::sharedState()->getLocalLevels();
	for (unsigned int i = 0; i < localLevels->count(); i++) {
		GJGameLevel* level = static_cast<GJGameLevel*>(localLevels->objectAtIndex(i));
		if (level->getIsHidden())
			continue;
		if (level->getSongID() <= 0)
			continue;
		if (songIDs->objectForKey(level->getSongID()))
			continue;
		songIDs->setObject(CCNode::create(), level->getSongID());
	}

	return songIDs;
}
