#include "GameLevelManager.h"
#include "LevelInfoLayer.h"
#include "EditLevelLayer.h"
#include "LevelBrowserLayer.h"
#include "LevelTools.h"
#include "LocalLevelManager.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "GameToolbox.h"
#include "GJComment.h"
#include "LevelCommentDelegate.h"
#include "CommentUploadDelegate.h"
#include "LeaderboardManagerDelegate.h"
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

// inlined into sharedState in the binary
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
	m_downloadsActive = nullptr;
	m_uploadsActive = nullptr;
	m_localLevels = nullptr;
	m_lastLeaderboard = 0;
	m_delegate = nullptr;
	m_dlDelegate = nullptr;
	m_commentDelegate = nullptr;
	m_commentUpDelegate = nullptr;
	m_upDelegate = nullptr;
	m_updateDelegate = nullptr;
	m_leaderboardDelegate = nullptr;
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

	m_lastLeaderboard = 1;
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
}

void GameLevelManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setDictForKey("GLM_01", m_mainLevels);
	dict->setArrayForKey("GLM_02", m_localLevels);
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
	LocalLevelManager::sharedState()->getLocalLevels()->addObject(level);
	return level;
}

void GameLevelManager::deleteLevel(GJGameLevel* level)
{
	if (level->getLevelType() == GJLevelType::LocalLevel) {
		LocalLevelManager::sharedState()->getLocalLevels()->removeObject(level, true);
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
		result->addObject(m_onlineLevels->objectForKey(key->getCString()));
	}
	return result;
}

void GameLevelManager::saveLevel(GJGameLevel* level)
{
	GJGameLevel* saved = getSavedLevel(level->getLevelID());
	if (saved) {
		level->setAttempts(saved->getAttempts());
		level->setNormalPercent(saved->getNormalPercent());
		level->setPracticePercent(saved->getPracticePercent());
	}
	m_onlineLevels->setObject(level, getLevelKey(level->getLevelID()));
}

void GameLevelManager::gotoLevelPage(GJGameLevel* level)
{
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
		GameManager::sharedState()->setReturnToSearch(true);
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

char const* GameLevelManager::getDiffKey(int diff)
{
	return CCString::createWithFormat("Diff%i", diff)->getCString();
}

char const* GameLevelManager::getLenKey(int len)
{
	return CCString::createWithFormat("Len%i", len)->getCString();
}

char const* GameLevelManager::getCommentKey(int levelID, int page)
{
	return CCString::createWithFormat("comment_%i_%i", levelID, page)->getCString();
}

char const* GameLevelManager::getPostCommentKey(int levelID)
{
	return CCString::createWithFormat("comment_%i", levelID)->getCString();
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

std::string GameLevelManager::getDifficultyStr(bool na, bool easy, bool normal, bool hard, bool harder, bool insane, bool demon)
{
	if (na)
		return "-1";
	if (demon)
		return "-2";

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
	return isTimeValid(getLevelKey(levelID), 240.0f);
}

// ---- search results ----

CCArray* GameLevelManager::getStoredOnlineLevels(char const* key)
{
	if (!isTimeValid(key, 240.0f))
		return nullptr;
	return static_cast<CCArray*>(m_storedLevels->objectForKey(key));
}

CCArray* GameLevelManager::getStoredLevelComments(char const* key)
{
	if (!isTimeValid(key, 60.0f))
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
	return "Unknown";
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

// ---- online ----

void GameLevelManager::downloadLevel(int levelID)
{
	char const* key = getLevelKey(levelID);
	if (isDLActive(key))
		return;
	addDLToActive(key);
	CCLog("Starting download for levelID: %i", levelID);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/downloadGJLevel.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onDownloadLevelCompleted));

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&inc=%i", secret, levelID, !hasDownloadedLevel(levelID))->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(CCString::createWithFormat("%i", levelID)->getCString());
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onDownloadLevelCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	int levelID = atoi(response->getHttpRequest()->getTag());
	removeDLFromActive(getLevelKey(levelID));

	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr == "-1") {
		CCLog("Download failed for levelID: %i", levelID);
		if (m_dlDelegate)
			m_dlDelegate->levelDownloadFailed(levelID);
		return;
	}

	GJGameLevel* level = GJGameLevel::create(responseToDict(responseStr, false));
	if (!level) {
		CCLog("Download failed for levelID: %i", levelID);
		if (m_dlDelegate)
			m_dlDelegate->levelDownloadFailed(levelID);
		return;
	}

	markLevelAsDownloaded(levelID);
	saveLevel(level);
	makeTimeStamp(getLevelKey(levelID));
	CCLog("Download finished for levelID: %i", levelID);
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
	CCLog("Updating levelID: %i", levelID);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/updateGJLevel.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onUpdateLevelCompleted));

	int levelVersion = level->getLevelVersion();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&levelVersion=%i&gameVersion=%i", secret, levelID, levelVersion, 4)->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(CCString::createWithFormat("%i", levelID)->getCString());
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onUpdateLevelCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	int levelID = atoi(response->getHttpRequest()->getTag());
	removeDLFromActive(getLevelKey(levelID));

	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr == "-1") {
		CCLog("Update failed for levelID: %i", levelID);
		if (m_updateDelegate)
			m_updateDelegate->levelUpdateFailed(levelID);
		return;
	}

	GJGameLevel* newLevel = GJGameLevel::create(responseToDict(responseStr, false));
	if (!newLevel) {
		CCLog("Update failed for levelID: %i", levelID);
		if (m_updateDelegate)
			m_updateDelegate->levelUpdateFailed(levelID);
		return;
	}

	GJGameLevel* saved = getSavedLevel(levelID);
	if (!saved) {
		CCLog("Update error for levelID: %i", levelID);
		if (m_updateDelegate)
			m_updateDelegate->levelUpdateFailed(levelID);
		return;
	}

	makeTimeStamp(getLevelKey(levelID));

	UpdateResponse result;
	if (newLevel->getLevelString() == "") {
		// only the level info changed
		if (newLevel->getLevelVersion() > saved->getLevelVersion()) {
			if (newLevel->getGameVersion() > saved->getGameVersion()) {
				CCLog("Need to update game!");
				result = UpdateResponse::GameVersionOutOfDate;
			}
			else {
				result = UpdateResponse::Unknown;
			}
		}
		else {
			CCLog("Level is up to date!");
			result = UpdateResponse::UpToDate;
		}

		saved->setCompletes(newLevel->getCompletes());
		saved->setDownloads(newLevel->getDownloads());
		saved->setRatings(newLevel->getRatings());
		saved->setRatingsSum(newLevel->getRatingsSum());
		saved->setLikes(newLevel->getLikes());
		saved->setDislikes(newLevel->getDislikes());
		saved->setDemon(newLevel->getDemon());
		saved->setStars(newLevel->getStars());
	}
	else {
		CCLog("Level updated!");
		saved->setLevelDesc(newLevel->getLevelDesc());
		saved->setLevelString(newLevel->getLevelString());
		saved->setLevelVersion(newLevel->getLevelVersion());
		saved->setCompletes(newLevel->getCompletes());
		saved->setDownloads(newLevel->getDownloads());
		saved->setRatings(newLevel->getRatings());
		saved->setRatingsSum(newLevel->getRatingsSum());
		saved->setAudioTrack(newLevel->getAudioTrack());
		saved->setLikes(newLevel->getLikes());
		saved->setDislikes(newLevel->getDislikes());
		saved->setLevelLength(newLevel->getLevelLength());
		saved->setDemon(newLevel->getDemon());
		saved->setStars(newLevel->getStars());
		result = UpdateResponse::UpdateSuccess;
	}

	if (GameStatsManager::sharedState()->hasCompletedLevel(saved)) {
		if (saved->getDemon())
			GameStatsManager::sharedState()->completedDemonLevel(saved);
		if (saved->getStars() > 0)
			GameStatsManager::sharedState()->completedStarLevel(saved);
	}

	CCLog("Update finished for levelID: %i", levelID);
	if (m_updateDelegate)
		m_updateDelegate->levelUpdateFinished(saved, result);
}

void GameLevelManager::setLevelStars(int levelID, int stars)
{
	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/setGJStars.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onSetLevelStarsCompleted));

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&stars=%i", secret, levelID, stars)->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(CCString::createWithFormat("%i", levelID)->getCString());
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onSetLevelStarsCompleted(CCNode* sender, void* data)
{
	std::string responseStr = GameToolbox::getResponse(static_cast<CCHttpResponse*>(data));
	if (responseStr == "-1")
		CCLog("Set stars failed");
	else
		CCLog("Set stars completed");
}

// ---- level search ----

void GameLevelManager::getOnlineLevels(GJSearchObject* searchObject)
{
	char const* key = searchObject->getKey();
	if (isDLActive(key))
		return;
	addDLToActive(key);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/getGJLevels.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onGetOnlineLevelsCompleted));

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	std::string postData = CCString::createWithFormat("secret=%s&type=%i&str=%s&diff=%s&len=%s&page=%i&star=%i",
		secret, (int)searchObject->getType(), searchObject->getString().c_str(), searchObject->getDifficultyStr().c_str(),
		searchObject->getLengthStr().c_str(), searchObject->getPage(), searchObject->getStar())->getCString();

	request->setRequestData(postData.c_str(), strlen(postData.c_str()));
	request->setTag(key);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onGetOnlineLevelsCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	char const* key = response->getHttpRequest()->getTag();
	removeDLFromActive(key);

	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr != "-1") {
		// <levels>#<users>#<page info>
		CCArray* parts = splitToCCArray(responseStr, "#");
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

			if (GameStatsManager::sharedState()->hasCompletedLevel(saved)) {
				if (saved->getDemon())
					GameStatsManager::sharedState()->completedDemonLevel(saved);
				if (saved->getStars() > 0)
					GameStatsManager::sharedState()->completedStarLevel(saved);
			}
		}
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

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/uploadGJLevel.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onUploadLevelCompleted));

	std::string userName = GameManager::sharedState()->getPlayerName();
	std::string udid = GameManager::sharedState()->getPlayerUDID();
	std::string levelName = level->getLevelName();
	std::string levelDesc = level->getLevelDesc();
	removeDelimiterChars(userName, false);
	removeDelimiterChars(levelName, false);
	removeDelimiterChars(levelDesc, false);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	std::string postData = CCString::createWithFormat("udid=%s&userName=%s&secret=%s&levelID=%i&levelName=%s&levelDesc=%s&levelString=%s&levelVersion=%i&levelLength=%i&audioTrack=%i&gameVersion=%i",
		udid.c_str(), userName.c_str(), secret, level->getLevelID(), levelName.c_str(), levelDesc.c_str(), level->getLevelString().c_str(),
		level->getLevelVersion(), level->getLevelLength(), level->getAudioTrack(), 4)->getCString();

	request->setRequestData(postData.c_str(), strlen(postData.c_str()));
	request->setTag(key);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onUploadLevelCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	char const* tag = response->getHttpRequest()->getTag();
	m_uploadsActive->removeObjectForKey(tag);
	int localID = atoi(tag);

	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr == "-1") {
		if (m_upDelegate)
			m_upDelegate->levelUploadFailed(getLocalLevel(localID));
		return;
	}

	int levelID = atoi(responseStr.c_str());
	CCLog("Upload was successful!");
	CCLog("Level ID is: %i", levelID);
	GJGameLevel* level = getLocalLevel(localID);
	if (level) {
		level->setLevelID(levelID);
		level->levelWasSubmitted();
	}
	if (m_upDelegate)
		m_upDelegate->levelUploadFinished(level);
}

// ---- likes / ratings / reports ----

void GameLevelManager::likeLevel(int levelID)
{
	GameManager::sharedState()->reportAchievementWithID("geometry.ach.like", 100, false);
	if (hasLikedLevel(levelID))
		return;
	markLevelAsLiked(levelID);
	CCLog("Try like levelID %i", levelID);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/likeGJLevel.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onLikeLevelCompleted));

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i", secret, levelID)->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(CCString::createWithFormat("%i", levelID)->getCString());
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onLikeLevelCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	int levelID = atoi(response->getHttpRequest()->getTag());
	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr == "-1") {
		CCLog("Like failed for levelID: %i", levelID);
		m_valueDict->removeObjectForKey(getLikeKey(levelID));
	}
	else {
		CCLog("Like completed for levelID: %i", levelID);
	}
}

void GameLevelManager::likeItem(LikeItemType type, int itemID, bool like)
{
	if (type == LikeItemType::Level)
		GameManager::sharedState()->reportAchievementWithID("geometry.ach.like", 100, false);
	if (hasLikedItem(type, itemID))
		return;
	markItemAsLiked(type, itemID, like);
	char const* key = getLikeItemKey(type, itemID, like);
	CCLog("Try like itemID: %i, Like: %i, Type: %i", itemID, like, (int)type);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/likeGJItem.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onLikeItemCompleted));

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&itemID=%i&like=%i&type=%i", secret, itemID, like, (int)type)->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(key);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onLikeItemCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	char const* key = response->getHttpRequest()->getTag();
	LikeItemType type = typeFromLikeKey(key);
	int itemID = itemIDFromLikeKey(key);
	int like = likeFromLikeKey(key);
	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr == "-1") {
		CCLog("Like failed for itemID: %i, Like: %i, Type: %i", itemID, like, (int)type);
		m_valueDict->removeObjectForKey(key);
	}
	else {
		CCLog("Like completed for itemID: %i, Like: %i, Type: %i", itemID, like, (int)type);
	}
}

void GameLevelManager::rateLevel(int levelID, int rating)
{
	GameManager::sharedState()->reportAchievementWithID("geometry.ach.rateDiff", 100, false);
	if (hasRatedLevel(levelID))
		return;
	markLevelAsRated(levelID);
	CCLog("Try rate levelID %i, difficulty %i", levelID, rating);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/rateGJLevel.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onRateLevelCompleted));

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&rating=%i", secret, levelID, rating)->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(CCString::createWithFormat("%i", levelID)->getCString());
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onRateLevelCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	int levelID = atoi(response->getHttpRequest()->getTag());
	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr == "-1") {
		CCLog("Rate failed for levelID: %i", levelID);
		m_valueDict->removeObjectForKey(getRateKey(levelID));
	}
	else {
		CCLog("Rate completed for levelID: %i", levelID);
	}
}

// ---- comments ----

void GameLevelManager::getLevelComments(int levelID, int page)
{
	char const* key = getCommentKey(levelID, page);
	if (isDLActive(key))
		return;
	addDLToActive(key);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/getGJComments.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onGetLevelCommentsCompleted));

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&levelID=%i&page=%i", secret, levelID, page)->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(key);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onGetLevelCommentsCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	char const* key = response->getHttpRequest()->getTag();
	levelIDFromCommentKey(key); // 1.3 calls this here and never uses the result
	removeDLFromActive(key);

	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr != "-1") {
		// <comments>#<users>#<page info>
		CCArray* parts = splitToCCArray(responseStr, "#");
		if (parts->count() > 2) {
			std::string comments = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			std::string users = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();
			std::string pageInfo = static_cast<CCString*>(parts->objectAtIndex(2))->getCString();

			if (m_commentDelegate)
				m_commentDelegate->setupPageInfo(pageInfo, key);
			storeUserNames(users);
			CCArray* result = createAndGetComments(comments);
			storeCommentsResult(result, pageInfo, key);
			if (m_commentDelegate)
				m_commentDelegate->loadCommentsFinished(result, key);
			return;
		}
	}

	if (m_commentDelegate)
		m_commentDelegate->loadCommentsFailed(key);
}

CCArray* GameLevelManager::createAndGetComments(std::string comments)
{
	CCArray* result = CCArray::create();
	CCArray* commentStrings = splitToCCArray(comments, "|");
	for (unsigned int i = 0; i < commentStrings->count(); i++) {
		std::string commentString = static_cast<CCString*>(commentStrings->objectAtIndex(i))->getCString();
		GJComment* comment = GJComment::create(responseToDict(commentString, true));
		if (!comment)
			continue;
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

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/uploadGJComment.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onUploadCommentCompleted));

	std::string userName = GameManager::sharedState()->getPlayerName();
	std::string udid = GameManager::sharedState()->getPlayerUDID();
	removeDelimiterChars(userName, false);
	removeDelimiterChars(comment, true);

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("udid=%s&userName=%s&secret=%s&levelID=%i&comment=%s",
		udid.c_str(), userName.c_str(), secret, levelID, comment.c_str())->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(key);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onUploadCommentCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	char const* key = response->getHttpRequest()->getTag();
	m_uploadsActive->removeObjectForKey(key);
	int levelID = levelIDFromCommentKey(key);

	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr == "-1") {
		if (m_commentUpDelegate)
			m_commentUpDelegate->commentUploadFailed(levelID);
		resetTimerForKey(getPostCommentKey(levelID));
	}
	else {
		CCLog("Comment upload was successful!");
		char const* commentKey = GameLevelManager::sharedState()->getCommentKey(levelID, 0);
		GameLevelManager::sharedState()->resetTimerForKey(commentKey);
		if (m_commentUpDelegate)
			m_commentUpDelegate->commentUploadFinished(levelID);
	}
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
		type = "top";
	bool creators = std::string("leaderboard_creator") == std::string(key);

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(creators ? GD_SERVER_URL "/getGJCreators.php" : GD_SERVER_URL "/getGJScores.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onGetLeaderboardScoresCompleted));

	std::string udid = GameManager::sharedState()->getPlayerUDID();
	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("secret=%s&type=%s&udid=%s", secret, type, udid.c_str())->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag(key);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onGetLeaderboardScoresCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	char const* key = response->getHttpRequest()->getTag();
	removeDLFromActive(key);

	std::string responseStr = GameToolbox::getResponse(response);
	if (responseStr == "-1") {
		if (m_leaderboardDelegate)
			m_leaderboardDelegate->loadLeaderboardFailed(key);
		return;
	}

	bool creators = std::string("leaderboard_creator") == std::string(key);
	CCArray* result = createAndGetScores(responseStr, (GJScoreType)creators);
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

	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(GD_SERVER_URL "/updateGJUserScore.php");
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, callfuncND_selector(GameLevelManager::onUpdateUserScoreCompleted));

	std::string userName = GameManager::sharedState()->getPlayerName();
	std::string udid = GameManager::sharedState()->getPlayerUDID();
	int stars = GameStatsManager::sharedState()->getStat("6");
	int demons = GameStatsManager::sharedState()->getStat("5");
	int icon = GameManager::sharedState()->getPlayerFrame();
	removeDelimiterChars(userName, false);
	int color2 = GameManager::sharedState()->getPlayerColor2();
	int color1 = GameManager::sharedState()->getPlayerColor();

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfd", "2893", 'g', 'b', "7")->getCString();
	char const* postData = CCString::createWithFormat("udid=%s&userName=%s&secret=%s&stars=%i&demons=%i&icon=%i&color1=%i&color2=%i",
		udid.c_str(), userName.c_str(), secret, stars, demons, icon, color1, color2)->getCString();
	request->setRequestData(postData, strlen(postData));
	request->setTag("Update user score");
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GameLevelManager::onUpdateUserScoreCompleted(CCNode* sender, void* data)
{
	removeDLFromActive("user_score");

	std::string responseStr = GameToolbox::getResponse(static_cast<CCHttpResponse*>(data));
	if (responseStr == "-1") {
		if (m_leaderboardDelegate)
			m_leaderboardDelegate->updateUserScoreFailed();
		return;
	}

	CCLog("User score updated");
	GameManager::sharedState()->setPlayerScoreValid(true);

	if (m_leaderboardDelegate)
		m_leaderboardDelegate->updateUserScoreFinished();
}
