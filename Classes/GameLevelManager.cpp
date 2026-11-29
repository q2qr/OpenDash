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
#include "LevelCommentDelegate.h"
#include "CommentUploadDelegate.h"
#include "LeaderboardManagerDelegate.h"
#include "FLAlertLayer.h"
#include "AchievementManager.h"
#include "ServerConfig.h"
#include <algorithm>
#include <sys/timeb.h>
USING_NS_CC;
USING_NS_CC_EXT;

static GameLevelManager* s_sharedLevelManager = nullptr;

// unnamed local helper in the binary (0x1fe510)
static float getTimeStamp()
{
	struct timeb t;
	ftime(&t);
	return (float)((t.time & 0xfffff) * 1000 + t.millitm) / 1000.0f;
}

// unnamed local helper in the binary (0x1fe780)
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

// inlined into sharedState in the binary (0x144 isn't zeroed there)
GameLevelManager::GameLevelManager()
{
	m_mainLevels = nullptr;
	m_valueDict = nullptr;
	m_timerDict = nullptr;
	m_knownUsers = nullptr;
	m_storedLevels = nullptr;
	m_pageInfo = nullptr;
	unk_0x100 = nullptr;
	m_onlineLevels = nullptr;
	m_mapPacks = nullptr;
	m_downloadsActive = nullptr;
	m_uploadsActive = nullptr;
	m_localLevels = nullptr;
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
	m_lastSearchType = SearchType::Search;
	m_lastMapPackID = 0;
}

GameLevelManager::~GameLevelManager()
{
	s_sharedLevelManager = nullptr;
	CC_SAFE_RELEASE(m_timerDict);
	CC_SAFE_RELEASE(m_localLevels);
	CC_SAFE_RELEASE(m_knownUsers);
	CC_SAFE_RELEASE(unk_0x100);
	CC_SAFE_RELEASE(m_onlineLevels);
	CC_SAFE_RELEASE(m_downloadsActive);
	CC_SAFE_RELEASE(m_storedLevels);
	CC_SAFE_RELEASE(m_pageInfo);
	CC_SAFE_RELEASE(m_uploadsActive);
	CC_SAFE_RELEASE(m_valueDict);
	CC_SAFE_RELEASE(m_mapPacks);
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

	m_knownUsers = CCDictionary::create();
	m_knownUsers->retain();

	unk_0x100 = CCDictionary::create();
	unk_0x100->retain();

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

	m_lastLeaderboard = 1;
	m_lastSearchType = SearchType::SavedLevels;
	return true;
}

void GameLevelManager::firstSetup()
{
	m_mainLevels = CCDictionary::create();
	m_mainLevels->retain();

	m_localLevels = CCArray::create();
	m_localLevels->retain();

	m_onlineLevels = CCDictionary::create();
	m_onlineLevels->retain();

	m_valueDict = CCDictionary::create();
	m_valueDict->retain();
}

void GameLevelManager::dataLoaded(DS_Dictionary* dict)
{
	m_mainLevels = dict->getDictForKey("GLM_01");
	m_mainLevels->retain();

	m_localLevels = dict->getArrayForKey("GLM_02");
	m_localLevels->retain();

	m_onlineLevels = dict->getDictForKey("GLM_03");
	m_onlineLevels->retain();

	m_valueDict = dict->getDictForKey("GLM_04");
	m_valueDict->retain();

	m_lastLeaderboard = (GameStatsManager::sharedState()->getStat("6") > 0) + 1;
	limitSavedLevels();
}

void GameLevelManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("GLM_01", m_mainLevels);
	dict->setArrayForKey("GLM_02", m_localLevels);
	limitSavedLevels();
	dict->setDictForKey("GLM_03", m_onlineLevels);
	dict->setDictForKey("GLM_04", m_valueDict);
}

// ---- main / local / saved levels ----

GJGameLevel* GameLevelManager::getMainLevel(int levelID)
{
	GJGameLevel* level = static_cast<GJGameLevel*>(m_mainLevels->objectForKey(getLevelKey(levelID)));
	GJGameLevel* toolsLevel = LevelTools::getLevel(levelID);
	if (level) {
		level->setLevelString(toolsLevel->getLevelString());
		level->setStars(toolsLevel->getStars());
		level->setCoins(toolsLevel->getCoins());
		level->setRequiredCoins(toolsLevel->getRequiredCoins());
		level->setLevelName(toolsLevel->getLevelName());
		level->setAudioTrack(toolsLevel->getAudioTrack());
		level->setDemon(toolsLevel->getDemon());
		return level;
	}

	level = LevelTools::getLevel(levelID);
	m_mainLevels->setObject(level, getLevelKey(levelID));
	return level;
}

GJGameLevel* GameLevelManager::createNewLevel()
{
	GJGameLevel* level = GJGameLevel::create();
	level->setLevelType(GJLevelType::LocalLevel);
	level->setIsEditable(true);
	level->setUserName(GameManager::sharedState()->getPlayerName());
	LocalLevelManager::sharedState()->getLocalLevels()->insertObject(level, 0);
	return level;
}

void GameLevelManager::deleteLevel(GJGameLevel* level)
{
	if (level->getLevelType() == GJLevelType::LocalLevel) {
		LocalLevelManager::sharedState()->getLocalLevels()->removeObject(level, true);
		return;
	}

	GJGameLevel* saved = static_cast<GJGameLevel*>(m_onlineLevels->objectForKey(getLevelKey(level->getLevelID())));
	saved->setLevelString("");
	saved->setIsHidden(true);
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
	}
	level->updateLevelSize();
	m_onlineLevels->setObject(level, getLevelKey(level->getLevelID()));
}

void GameLevelManager::limitSavedLevels()
{
	CCArray* levels = getSavedLevels();
	for (unsigned int i = 0; i < levels->count(); i++)
		static_cast<GJGameLevel*>(levels->objectAtIndex(i))->setDontSave(i > 20);
}

void GameLevelManager::gotoLevelPage(GJGameLevel* level)
{
	GameManager::sharedState()->setReturnToSearch(true);
	if (!level)
		return;

	CCScene* scene;
	if (level->getLevelType() == GJLevelType::LocalLevel) {
		scene = EditLevelLayer::scene(level);
	}
	else if (level->getLevelType() == GJLevelType::SavedLevel) {
		scene = LevelInfoLayer::scene(level);
	}
	else if (level->getLevelType() == GJLevelType::SearchResult) {
		GJGameLevel* saved = getSavedLevel(level->getLevelID());
		if (saved && saved->getLevelVersion() >= level->getLevelVersion())
			level = saved;
		scene = LevelInfoLayer::scene(level);
	}
	else {
		return;
	}
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, scene));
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
	return CCString::createWithFormat("comment_%i", levelID)->getCString();
}

char const* GameLevelManager::getDeleteCommentKey(int levelID, long commentID)
{
	return CCString::createWithFormat("delcomment_%i_%ld", levelID, commentID)->getCString();
}

char const* GameLevelManager::getLikeItemKey(LikeItemType type, int itemID, bool like)
{
	return CCString::createWithFormat("like_%i_%i_%i", (int)type, itemID, like)->getCString();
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

std::string GameLevelManager::getLengthStr(bool tiny, bool shortLen, bool medium, bool longLen)
{
	bool lens[] = { tiny, shortLen, medium, longLen };
	std::string str = "";
	int count = 0;
	int last = 0;
	for (int i = 0; i < 4; i++) {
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

bool GameLevelManager::hasLikedItem(LikeItemType type, int itemID)
{
	if (hasLikedItem(type, itemID, true))
		return true;
	return hasLikedItem(type, itemID, false);
}

bool GameLevelManager::hasLikedItem(LikeItemType type, int itemID, bool like)
{
	return m_valueDict->objectForKey(getLikeItemKey(type, itemID, like)) != nullptr;
}

void GameLevelManager::markItemAsLiked(LikeItemType type, int itemID, bool like)
{
	m_valueDict->setObject(CCString::createWithFormat("%i", 1), getLikeItemKey(type, itemID, like));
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
	float stampTime = stamp->floatValue();
	return time >= getTimeStamp() - stampTime;
}

int GameLevelManager::getTimeLeft(char const* key, float time)
{
	CCString* stamp = static_cast<CCString*>(m_timerDict->objectForKey(key));
	if (!stamp)
		return 0;
	float stampTime = stamp->floatValue();
	float elapsed = getTimeStamp() - stampTime;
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

void GameLevelManager::storeUserNames(std::string userNames)
{
	CCArray* users = splitToCCArray(userNames, "|");
	for (unsigned int i = 0; i < users->count(); i++) {
		std::string user = static_cast<CCString*>(users->objectAtIndex(i))->getCString();
		CCArray* parts = splitToCCArray(user, ":");
		if (parts->count() > 1) {
			std::string userID = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			m_knownUsers->setObject(parts->objectAtIndex(1), userID);
		}
	}
}

std::string GameLevelManager::userNameForID(char const* userID)
{
	CCString* name = static_cast<CCString*>(m_knownUsers->objectForKey(userID));
	if (name)
		return name->getCString();
	return "-";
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

void GameLevelManager::handleIt(bool success, std::string response, std::string tag, GJHttpType type)
{
	if (!success)
		response = "-1";

	switch (type) {
	case GJHttpType::UploadLevel:
		onUploadLevelCompleted(response, tag);
		break;
	case GJHttpType::GetOnlineLevels:
		onGetOnlineLevelsCompleted(response, tag);
		break;
	case GJHttpType::GetMapPacks:
		onGetMapPacksCompleted(response, tag);
		break;
	case GJHttpType::DownloadLevel:
		onDownloadLevelCompleted(response, tag);
		break;
	case GJHttpType::UpdateLevel:
		onUpdateLevelCompleted(response, tag);
		break;
	case GJHttpType::RateLevel:
		onRateLevelCompleted(response, tag);
		break;
	case GJHttpType::RateStars:
		onRateStarsCompleted(response, tag);
		break;
	case GJHttpType::DeleteServerLevel:
		onDeleteServerLevelCompleted(response, tag);
		break;
	case GJHttpType::SetLevelStars:
		onSetLevelStarsCompleted(response, tag);
		break;
	case GJHttpType::SetLevelFeatured:
		onSetLevelFeaturedCompleted(response, tag);
		break;
	case GJHttpType::UpdateUserScore:
		onUpdateUserScoreCompleted(response, tag);
		break;
	case GJHttpType::GetLeaderboardScores:
		onGetLeaderboardScoresCompleted(response, tag);
		break;
	case GJHttpType::GetLevelComments:
		onGetLevelCommentsCompleted(response, tag);
		break;
	case GJHttpType::UploadComment:
		onUploadCommentCompleted(response, tag);
		break;
	case GJHttpType::DeleteComment:
		onDeleteCommentCompleted(response, tag);
		break;
	case GJHttpType::LikeItem:
		onLikeItemCompleted(response, tag);
		break;
	case GJHttpType::RestoreItems:
		onRestoreItemsCompleted(response, tag);
		break;
	case GJHttpType::SubmitUserInfo:
		onSubmitUserInfoCompleted(response, tag);
		break;
	case GJHttpType::ReportLevel:
		onReportLevelCompleted(response, tag);
		break;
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

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&inc=%i", secret, levelID, !hasDownloadedLevel(levelID))->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/downloadGJLevel.php", postData, key, GJHttpType::DownloadLevel);
}

void GameLevelManager::onDownloadLevelCompleted(std::string response, std::string tag)
{
	int levelID = atoi(tag.c_str());
	removeDLFromActive(getLevelKey(levelID));

	if (response == "-1") {
		if (m_dlDelegate)
			m_dlDelegate->levelDownloadFailed(levelID);
		return;
	}

	GJGameLevel* level = GJGameLevel::create(responseToDict(response, false));
	if (!level) {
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

	// 1.8 fetches the whole level again from downloadGJLevel.php (1.71 used updateGJLevel.php with the level version)
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&gameVersion=%i", secret, levelID, 11)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/downloadGJLevel.php", postData, CCString::createWithFormat("%i", levelID)->getCString(), GJHttpType::UpdateLevel);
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

	GJGameLevel* newLevel = GJGameLevel::create(responseToDict(response, false));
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

	// 1.8 replaces the saved level with the downloaded one instead of copying fields over
	UpdateResponse result = newLevel->getLevelVersion() > saved->getLevelVersion() ? UpdateResponse::UpdateSuccess : UpdateResponse::UpToDate;
	saveLevel(newLevel);
	makeTimeStamp(getLevelKey(levelID));

	if (GameStatsManager::sharedState()->hasCompletedLevel(newLevel)) {
		if (newLevel->getDemon())
			GameStatsManager::sharedState()->completedDemonLevel(newLevel);
		if (newLevel->getStars() > 0)
			GameStatsManager::sharedState()->completedStarLevel(newLevel);
	}

	if (m_updateDelegate)
		m_updateDelegate->levelUpdateFinished(newLevel, result);
}

void GameLevelManager::deleteServerLevel(int levelID)
{
	char const* key = getLevelKey(levelID);
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string udid = GameManager::sharedState()->getPlayerUDID();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfv", "2898", 'g', 'c', "9")->getCString();
	char const* postData = CCString::createWithFormat("udid=%s&levelID=%i&secret=%s", udid.c_str(), levelID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/deleteGJLevelUser.php", postData, key, GJHttpType::DeleteServerLevel);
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

void GameLevelManager::setLevelFeatured(int levelID, int featured)
{
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfx", "2878", 'g', 'b', "9")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&featured=%i", secret, levelID, featured)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/setGJFeaturedAdmin.php", postData, CCString::createWithFormat("%i", levelID)->getCString(), GJHttpType::SetLevelFeatured);
}

void GameLevelManager::onSetLevelFeaturedCompleted(std::string response, std::string tag)
{
	// the binary only compares the response with "-1" and does nothing with the result
}

void GameLevelManager::setLevelStars(int levelID, int stars)
{
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfx", "2878", 'g', 'b', "9")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&stars=%i", secret, levelID, stars)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/setGJStarsAdmin.php", postData, CCString::createWithFormat("%i", levelID)->getCString(), GJHttpType::SetLevelStars);
}

void GameLevelManager::onSetLevelStarsCompleted(std::string response, std::string tag)
{
	// the binary only compares the response with "-1" and does nothing with the result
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

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	std::string postData = CCString::createWithFormat("secret=%s&type=%i&str=%s&diff=%s&len=%s&page=%i&star=%i&total=%i&uncompleted=%i&featured=%i&song=%i&original=%i&twoPlayer=%i",
		secret, (int)searchObject->getType(), searchObject->getString().c_str(), searchObject->getDifficultyStr().c_str(),
		searchObject->getLengthStr().c_str(), searchObject->getPage(), searchObject->getStar(), searchObject->getTotal(),
		uncompleted, searchObject->getFeatured(), searchObject->getSong(), searchObject->getOriginal(), searchObject->getTwoP())->getCString();
	if (uncompleted) {
		postData += "&completedLevels=";
		postData += completedLevels.c_str();
	}

	ProcessHttpRequest(GD_SERVER_URL "/getGJLevels.php", postData, key, GJHttpType::GetOnlineLevels);
}

void GameLevelManager::onGetOnlineLevelsCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	removeDLFromActive(key);

	if (response != "-1") {
		// <levels>#<users>#<page info>
		CCArray* parts = splitToCCArray(response, "#");
		if (parts->count() > 2) {
			std::string levels = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			std::string users = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();
			std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(2))->getCString();

			if (m_delegate)
				m_delegate->setupPageInfo(pageInfo, key);
			storeUserNames(users);
			CCArray* result = createAndGetLevels(levels);
			storeSearchResult(result, pageInfo, key);
			if (m_delegate)
				m_delegate->loadLevelsFinished(result, key);
			return;
		}
	}

	if (m_delegate)
		m_delegate->loadLevelsFailed(key);
}

CCArray* GameLevelManager::createAndGetLevels(std::string levels)
{
	CCArray* result = CCArray::create();
	CCArray* levelStrings = splitToCCArray(levels, "|");
	for (unsigned int i = 0; i < levelStrings->count(); i++) {
		std::string levelString = static_cast<CCString*>(levelStrings->objectAtIndex(i))->getCString();
		GJGameLevel* level = GJGameLevel::create(responseToDict(levelString, false));
		if (!level)
			continue;
		result->addObject(level);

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
			saved->setStarRatings(level->getStarRatings());
			saved->setStarRatingsSum(level->getStarRatingsSum());
			saved->setMaxStarRatings(level->getMaxStarRatings());
			saved->setMinStarRatings(level->getMinStarRatings());
			saved->setDemonVotes(level->getDemonVotes());

			if (GameStatsManager::sharedState()->hasCompletedLevel(saved)) {
				saved->setNormalPercent(100);
				if (saved->getDemon())
					GameStatsManager::sharedState()->completedDemonLevel(saved);
				if (saved->getStars() > 0)
					GameStatsManager::sharedState()->completedStarLevel(saved);
			}
		}
		else if (GameStatsManager::sharedState()->hasCompletedOnlineLevel(level->getLevelID())) {
			level->setNormalPercent(100);
		}
	}
	return result;
}

void GameLevelManager::getMapPacks(GJSearchObject* searchObject)
{
	char const* key = searchObject->getKey();
	if (isDLActive(key))
		return;
	addDLToActive(key);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&page=%i&gameVersion=%i", secret, searchObject->getPage(), 11)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJMapPacks.php", postData, key, GJHttpType::GetMapPacks);
}

void GameLevelManager::onGetMapPacksCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	removeDLFromActive(key);

	if (response != "-1") {
		// <packs>#<page info>
		CCArray* parts = splitToCCArray(response, "#");
		if (parts->count() > 1) {
			std::string packs = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();

			if (m_delegate)
				m_delegate->setupPageInfo(pageInfo, key);
			CCArray* result = createAndGetMapPacks(packs);
			storeSearchResult(result, pageInfo, key);
			if (m_delegate)
				m_delegate->loadLevelsFinished(result, key);
			return;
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
		if (!pack)
			continue;
		result->addObject(pack);
		saveMapPack(pack);
		pack->hasCompletedMapPack(); // the binary calls this and ignores the result
	}
	return result;
}

// ---- upload ----

void GameLevelManager::removeDelimiterChars(std::string str, bool tilde)
{
	char const* delimiters = tilde ? "~|#" : ":|#";
	for (unsigned int i = 0; i < strlen(delimiters); i++)
		str.erase(std::remove(str.begin(), str.end(), delimiters[i]), str.end());
}

void GameLevelManager::uploadLevel(GJGameLevel* level)
{
	GameManager::sharedState()->reportAchievementWithID("geometry.ach.submit", 100, false);

	char const* key = CCString::createWithFormat("%i", level->getM_ID())->getCString();
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string userName = GameManager::sharedState()->getPlayerName();
	std::string udid = GameManager::sharedState()->getPlayerUDID();
	std::string levelName = level->getLevelName();
	std::string levelDesc = level->getLevelDesc();
	removeDelimiterChars(userName, false);
	removeDelimiterChars(levelName, false);
	removeDelimiterChars(levelDesc, false);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	std::string postData = CCString::createWithFormat("udid=%s&userName=%s&secret=%s&levelID=%i&levelName=%s&levelDesc=%s&levelVersion=%i&levelLength=%i&audioTrack=%i&gameVersion=%i&auto=%i&password=%i&original=%i&twoPlayer=%i",
		udid.c_str(), userName.c_str(), secret, level->getLevelID(), levelName.c_str(), levelDesc.c_str(),
		level->getLevelVersion(), level->getLevelLength(), level->getAudioTrack(), 11, level->getAutoLevel(), level->getPassword(),
		level->getOriginalLevel(), level->getTwoPlayerMode())->getCString();
	postData += "&levelString=";
	postData += level->getLevelString().c_str();
	postData += "&levelReplay=";
	postData += level->getRecordString().c_str();

	ProcessHttpRequest(GD_SERVER_URL "/uploadGJLevel.php", postData, key, GJHttpType::UploadLevel);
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

void GameLevelManager::likeItem(LikeItemType type, int itemID, bool like)
{
	if (type == LikeItemType::Level)
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like", 100, false);
	if (hasLikedItem(type, itemID))
		return;
	markItemAsLiked(type, itemID, like);
	char const* key = getLikeItemKey(type, itemID, like);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&itemID=%i&like=%i&type=%i", secret, itemID, like, (int)type)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/likeGJItem.php", postData, key, GJHttpType::LikeItem);
}

void GameLevelManager::onLikeItemCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	// the binary parses all three and uses none of them
	typeFromLikeKey(key);
	itemIDFromLikeKey(key);
	likeFromLikeKey(key);
	if (response == "-1")
		m_valueDict->removeObjectForKey(key);
}

void GameLevelManager::rateLevel(int levelID, int rating)
{
	GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff", 100, false);
	if (hasRatedLevel(levelID))
		return;
	markLevelAsRated(levelID);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&rating=%i", secret, levelID, rating)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/rateGJLevel.php", postData, CCString::createWithFormat("%i", levelID)->getCString(), GJHttpType::RateLevel);
}

void GameLevelManager::onRateLevelCompleted(std::string response, std::string tag)
{
	int levelID = atoi(tag.c_str());
	if (response == "-1")
		m_valueDict->removeObjectForKey(getRateKey(levelID));
}

void GameLevelManager::rateStars(int levelID, int stars)
{
	if (hasRatedLevelStars(levelID))
		return;
	markLevelAsRatedStars(levelID);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&rating=%i", secret, levelID, stars)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/rateGJStars.php", postData, CCString::createWithFormat("%i", levelID)->getCString(), GJHttpType::RateStars);
}

void GameLevelManager::onRateStarsCompleted(std::string response, std::string tag)
{
	int levelID = atoi(tag.c_str());
	if (response == "-1")
		m_valueDict->removeObjectForKey(getRateStarsKey(levelID));
}

void GameLevelManager::reportLevel(int levelID)
{
	if (hasReportedLevel(levelID))
		return;
	markLevelAsReported(levelID);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i", secret, levelID)->getCString();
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

	int userID = GameManager::sharedState()->getPlayerUserID();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&page=%i&userID=%i&total=%i", secret, levelID, page, userID, total)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/getGJComments.php", postData, key, GJHttpType::GetLevelComments);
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
			CCArray* result = createAndGetComments(comments, levelID);
			storeCommentsResult(result, pageInfo, key);
			if (m_commentDelegate)
				m_commentDelegate->loadCommentsFinished(result, key);
			return;
		}
	}

	if (m_commentDelegate)
		m_commentDelegate->loadCommentsFailed(key);
}

CCArray* GameLevelManager::createAndGetComments(std::string comments, int levelID)
{
	CCArray* result = CCArray::create();
	CCArray* commentStrings = splitToCCArray(comments, "|");
	for (unsigned int i = 0; i < commentStrings->count(); i++) {
		std::string commentString = static_cast<CCString*>(commentStrings->objectAtIndex(i))->getCString();
		GJComment* comment = GJComment::create(responseToDict(commentString, true));
		if (!comment)
			continue;
		comment->setLevelID(levelID);
		result->addObject(comment);
	}
	return result;
}

void GameLevelManager::uploadComment(int levelID, std::string comment)
{
	char const* key = getCommentKey(levelID, 0);
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);
	makeTimeStamp(getPostCommentKey(levelID));

	std::string userName = GameManager::sharedState()->getPlayerName();
	std::string udid = GameManager::sharedState()->getPlayerUDID();
	removeDelimiterChars(userName, false);
	removeDelimiterChars(comment, true);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("udid=%s&userName=%s&secret=%s&levelID=%i&comment=%s",
		udid.c_str(), userName.c_str(), secret, levelID, comment.c_str())->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/uploadGJComment.php", postData, key, GJHttpType::UploadComment);
}

void GameLevelManager::onUploadCommentCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	m_uploadsActive->removeObjectForKey(key);
	int levelID = levelIDFromCommentKey(key);

	if (response == "-1") {
		if (m_commentUpDelegate)
			m_commentUpDelegate->commentUploadFailed(levelID);
		resetTimerForKey(getPostCommentKey(levelID));
	}
	else if (response == "-10") {
		if (m_commentUpDelegate)
			m_commentUpDelegate->commentUploadFailed(levelID);
		char const* caption = CCString::createWithFormat("You have been <cg>banned</c> from making comments. \nPlease contact <cy>support</c> with ID <cy>%i</c> if you have any questions.",
			GameManager::sharedState()->getPlayerUserID())->getCString();
		FLAlertLayer::create(nullptr, "Banned", caption, "OK", nullptr)->show();
	}
	else {
		char const* commentKey = GameLevelManager::sharedState()->getCommentKey(levelID, 0);
		GameLevelManager::sharedState()->resetTimerForKey(commentKey);
		if (m_commentUpDelegate)
			m_commentUpDelegate->commentUploadFinished(levelID);
	}
}

void GameLevelManager::deleteComment(int levelID, long commentID)
{
	char const* key = getDeleteCommentKey(levelID, commentID);
	if (m_uploadsActive->objectForKey(key))
		return;
	m_uploadsActive->setObject(CCNode::create(), key);

	std::string udid = GameManager::sharedState()->getPlayerUDID();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("udid=%s&commentID=%ld&levelID=%i&secret=%s", udid.c_str(), commentID, levelID, secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/deleteGJComment.php", postData, key, GJHttpType::DeleteComment);
}

void GameLevelManager::onDeleteCommentCompleted(std::string response, std::string tag)
{
	char const* key = tag.c_str();
	m_uploadsActive->removeObjectForKey(key);
	int levelID = levelIDFromCommentKey(key);

	if (response == "-1" && m_commentUpDelegate)
		m_commentUpDelegate->commentUploadFailed(levelID);
}

// ---- leaderboards / user ----

void GameLevelManager::getLeaderboardScores(char const* key)
{
	if (isDLActive(key))
		return;
	addDLToActive(key);

	char const* type;
	if (std::string("leaderboard_global") == std::string(key))
		type = "relative";
	else
		type = std::string("leaderboard_week") == std::string(key) ? "week" : "top";
	bool creators = std::string("leaderboard_creator") == std::string(key);

	std::string udid = GameManager::sharedState()->getPlayerUDID();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&type=%s&udid=%s", secret, type, udid.c_str())->getCString();
	ProcessHttpRequest(creators ? GD_SERVER_URL "/getGJCreators.php" : GD_SERVER_URL "/getGJScores.php", postData, key, GJHttpType::GetLeaderboardScores);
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
	storeSearchResult(result, " ", key);
	if (m_leaderboardDelegate)
		m_leaderboardDelegate->loadLeaderboardFinished(result, key);
}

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
	}
	return result;
}

void GameLevelManager::updateUserScore()
{
	if (isDLActive("user_score"))
		return;
	addDLToActive("user_score");

	std::string userName = GameManager::sharedState()->getPlayerName();
	std::string udid = GameManager::sharedState()->getPlayerUDID();
	int stars = GameStatsManager::sharedState()->getStat("6");
	int demons = GameStatsManager::sharedState()->getStat("5");
	int coins = GameStatsManager::sharedState()->getStat("8");
	IconType iconType = GameManager::sharedState()->getPlayerIconType();
	int special = GameManager::sharedState()->getPlayerStreak();
	int icon;
	if (iconType == IconType::Ball)
		icon = GameManager::sharedState()->getPlayerBall();
	else if (iconType == IconType::UFO)
		icon = GameManager::sharedState()->getPlayerBird();
	else if (iconType == IconType::Ship)
		icon = GameManager::sharedState()->getPlayerShip();
	else
		icon = GameManager::sharedState()->getPlayerFrame();
	removeDelimiterChars(userName, false);
	int color2 = GameManager::sharedState()->getPlayerColor2();
	int color1 = GameManager::sharedState()->getPlayerColor();

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("udid=%s&userName=%s&secret=%s&stars=%i&demons=%i&icon=%i&color1=%i&color2=%i&iconType=%i&coins=%i&special=%i&gameVersion=%i",
		udid.c_str(), userName.c_str(), secret, stars, demons, icon, color1, color2, (int)iconType, coins, special, 11)->getCString();

	ProcessHttpRequest(GD_SERVER_URL "/updateGJUserScore.php", postData, "Update user score", GJHttpType::UpdateUserScore);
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
	std::string postData = CCString::createWithFormat("secret=%s&udid=%s", secret, udid.c_str())->getCString();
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

		GJGameLevel* level = GameLevelManager::sharedState()->getMainLevel(levelID);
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
