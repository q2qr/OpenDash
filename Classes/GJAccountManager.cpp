#include "GJAccountManager.h"
#include "GameManager.h"
#include "GameLevelManager.h"
#include "LocalLevelManager.h"
#include "GameStatsManager.h"
#include "AchievementManager.h"
#include "MusicDownloadManager.h"
#include "GJMapPack.h"
#include "GameToolbox.h"
#include "ServerConfig.h"
#include "support/zip_support/ZipUtils.h"
USING_NS_CC;
USING_NS_CC_EXT;

static GJAccountManager* s_sharedAccountManager = nullptr;

// inlined into sharedState in the binary
GJAccountManager::GJAccountManager()
{
	m_activeDownloads = nullptr;
	m_accountID = 0;
	m_registerDelegate = nullptr;
	m_loginDelegate = nullptr;
	m_accountDelegate = nullptr;
	m_backupDelegate = nullptr;
	m_syncDelegate = nullptr;
	m_settingsDelegate = nullptr;
}

GJAccountManager::~GJAccountManager()
{
	s_sharedAccountManager = nullptr;
	if (m_activeDownloads)
		m_activeDownloads->release();
}

GJAccountManager* GJAccountManager::sharedState()
{
	if (!s_sharedAccountManager) {
		s_sharedAccountManager = new GJAccountManager();
		s_sharedAccountManager->init();
	}
	return s_sharedAccountManager;
}

bool GJAccountManager::init()
{
	if (!CCNode::init())
		return false;
	m_activeDownloads = CCDictionary::create();
	m_activeDownloads->retain();
	return true;
}

void GJAccountManager::firstSetup()
{
}

void GJAccountManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setStringForKey("GJA_002", m_password);
	dict->setStringForKey("GJA_001", m_userName);
	dict->setIntegerForKey("GJA_003", m_accountID);
}

void GJAccountManager::dataLoaded(DS_Dictionary* dict)
{
	m_password = dict->getStringForKey("GJA_002");
	m_userName = dict->getStringForKey("GJA_001");
	m_accountID = dict->getIntegerForKey("GJA_003");
}

// ---- active requests ----

void GJAccountManager::addDLToActive(char const* key, CCObject* obj)
{
	m_activeDownloads->setObject(obj, key);
}

void GJAccountManager::addDLToActive(char const* key)
{
	addDLToActive(key, CCNode::create());
}

CCObject* GJAccountManager::getDLObject(char const* key)
{
	return m_activeDownloads->objectForKey(key);
}

bool GJAccountManager::isDLActive(char const* key)
{
	return getDLObject(key) != nullptr;
}

void GJAccountManager::removeDLFromActive(char const* key)
{
	m_activeDownloads->removeObjectForKey(key);
}

// ---- http ----

void GJAccountManager::ProcessHttpRequest(std::string url, std::string postData, std::string tag, GJHttpType type)
{
	CCHttpRequest* request = new CCHttpRequest();
	request->setUrl(url.c_str());
	request->setRequestType(CCHttpRequest::kHttpPost);
	request->setResponseCallback(this, httpresponse_selector(GJAccountManager::onProcessHttpRequestCompleted));
	if (type == GJHttpType::BackupAccount || type == GJHttpType::SyncAccount)
		request->setTimeout(600);
	request->setRequestData(postData.c_str(), strlen(postData.c_str()));
	request->setTag(tag.c_str());
	request->setType((int)type);
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void GJAccountManager::onProcessHttpRequestCompleted(CCHttpClient* client, CCHttpResponse* response)
{
	CCHttpRequest* request = response->getHttpRequest();
	char const* tag = request->getTag();
	GJHttpType type = (GJHttpType)request->getType();
	handleIt(true, GameToolbox::getResponse(response), tag, type);
}

void GJAccountManager::handleIt(bool success, std::string response, std::string tag, GJHttpType type)
{
	if (!success)
		response = "-1";

	switch (type) {
	case GJHttpType::BackupAccount:
		onBackupAccountCompleted(response, tag);
		break;
	case GJHttpType::SyncAccount:
		onSyncAccountCompleted(response, tag);
		break;
	case GJHttpType::RegisterAccount:
		onRegisterAccountCompleted(response, tag);
		break;
	case GJHttpType::LoginAccount:
		onLoginAccountCompleted(response, tag);
		break;
	case GJHttpType::UpdateAccountSettings:
		onUpdateAccountSettingsCompleted(response, tag);
		break;
	default:
		break;
	}
}

void GJAccountManager::handleItDelayed(bool success, std::string response, std::string tag, GJHttpType type)
{
	// the binary passes true here, not `success`
	GJHttpResult* result = GJHttpResult::create(true, response, tag, type);
	result->retain();
	m_pActionManager->addAction(CCSequence::create(CCDelayTime::create(0.1f),
		CCCallFuncND::create(this, callfuncND_selector(GJAccountManager::handleItND), result), nullptr), this, false);
}

void GJAccountManager::handleItND(CCNode* sender, void* data)
{
	GJHttpResult* result = static_cast<GJHttpResult*>(data);
	handleIt(result->getSuccess(), result->getResult(), result->getRequestTag(), result->getType());
	result->release();
}

// ---- requests ----

bool GJAccountManager::registerAccount(std::string userName, std::string password, std::string email)
{
	if (isDLActive("reg_account"))
		return false;
	addDLToActive("reg_account");

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfv", "3899", 'g', 'c', "9")->getCString();
	char const* postData = CCString::createWithFormat("userName=%s&password=%s&email=%s&secret=%s",
		userName.c_str(), password.c_str(), email.c_str(), secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/accounts/registerGJAccount.php", postData, "RegisterAccount", GJHttpType::RegisterAccount);
	return true;
}

bool GJAccountManager::loginAccount(std::string userName, std::string password)
{
	if (isDLActive("login_account"))
		return false;
	addDLToActive("login_account");

	std::string postData = CCString::createWithFormat("udid=%s&userName=%s&password=%s",
		GameManager::sharedState()->getPlayerUDID().c_str(), userName.c_str(), password.c_str())->getCString();
	postData += "&secret=";
	postData += CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfv", "3899", 'g', 'c', "9")->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/accounts/loginGJAccount.php", postData, "LoginAccount", GJHttpType::LoginAccount);
	return true;
}

bool GJAccountManager::backupAccount()
{
	if (isDLActive("bak_account"))
		return false;
	addDLToActive("bak_account");

	GameManager::sharedState()->setQuickSave(true);
	MusicDownloadManager::sharedState()->clearUnusedSongs();
	std::string gameData = GameManager::sharedState()->getCompressedSaveString();
	GameManager::sharedState()->setQuickSave(false);
	LocalLevelManager::sharedState()->updateLevelOrder();
	std::string levelData = LocalLevelManager::sharedState()->getCompressedSaveString();

	std::string postData = CCString::createWithFormat("userName=%s&password=%s&gameVersion=%i&binaryVersion=%i",
		m_userName.c_str(), m_password.c_str(), 20, 29)->getCString();
	postData += "&saveData=";
	postData += gameData.c_str();
	postData += ";";
	postData += levelData.c_str();
	postData += "&secret=";
	postData += CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfv", "3899", 'g', 'c', "9")->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/accounts/backupGJAccount.php", postData, "BackupAccount", GJHttpType::BackupAccount);
	return true;
}

bool GJAccountManager::syncAccount()
{
	if (isDLActive("sync_account"))
		return false;
	addDLToActive("sync_account");

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfv", "3899", 'g', 'c', "9")->getCString();
	char const* postData = CCString::createWithFormat("userName=%s&password=%s&secret=%s&gameVersion=%i&binaryVersion=%i",
		m_userName.c_str(), m_password.c_str(), secret, 20, 29)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/accounts/syncGJAccount20.php", postData, "SyncAccount", GJHttpType::SyncAccount);
	return true;
}

void GJAccountManager::linkToAccount(std::string userName, std::string password, int accountID, int userID)
{
	m_password = password;
	m_userName = userName;
	m_accountID = accountID;
	GameManager::sharedState()->setPlayerName(m_userName);
	GameManager::sharedState()->setPlayerUserID(userID);
	if (m_accountDelegate)
		m_accountDelegate->accountStatusChanged();
	GameManager::sharedState()->accountStatusChanged();
}

void GJAccountManager::unlinkFromAccount()
{
	m_password.assign("", 0);
	m_userName.assign("", 0);
	m_accountID = 0;
	GameManager::sharedState()->setIsResetting(true);
	GameManager::sharedState()->firstLoad();
	GameManager::sharedState()->setIsResetting(false);
	LocalLevelManager::sharedState()->firstLoad();
	if (m_accountDelegate)
		m_accountDelegate->accountStatusChanged();
	GameManager::sharedState()->accountStatusChanged();
}

// ---- responses ----

void GJAccountManager::onRegisterAccountCompleted(std::string response, std::string tag)
{
	removeDLFromActive("reg_account");

	if (std::string("1") == response) {
		if (m_registerDelegate)
			m_registerDelegate->registerAccountFinished();
	}
	else if (m_registerDelegate) {
		m_registerDelegate->registerAccountFailed((AccountError)atoi(response.c_str()));
	}
}

void GJAccountManager::onLoginAccountCompleted(std::string response, std::string tag)
{
	removeDLFromActive("login_account");

	if (std::string(CCString::createWithFormat("%i", -12)->getCString()) == response) {
		if (m_loginDelegate)
			m_loginDelegate->loginAccountFailed(AccountError::AccountDisabled);
		return;
	}
	if (std::string(CCString::createWithFormat("%i", -13)->getCString()) == response) {
		if (m_loginDelegate)
			m_loginDelegate->loginAccountFailed(AccountError::AlreadyLinkedToDifferentSteamAccount);
		return;
	}
	if (std::string("-1") == response) {
		if (m_loginDelegate)
			m_loginDelegate->loginAccountFailed((AccountError)-1);
		return;
	}

	CCArray* parts = splitToCCArray(response, ",");
	if (parts->count() < 2) {
		if (m_loginDelegate)
			m_loginDelegate->loginAccountFailed((AccountError)-1);
		return;
	}
	int accountID = parts->stringAtIndex(0)->intValue();
	int userID = parts->stringAtIndex(1)->intValue();
	if (accountID <= 0) {
		if (m_loginDelegate)
			m_loginDelegate->loginAccountFailed((AccountError)-1);
		return;
	}
	if (m_accountID != 0 && accountID != m_accountID) {
		if (m_loginDelegate)
			m_loginDelegate->loginAccountFailed(AccountError::AlreadyLinkedToDifferentAccount);
		return;
	}
	if (m_loginDelegate)
		m_loginDelegate->loginAccountFinished(accountID, userID);
}

void GJAccountManager::onBackupAccountCompleted(std::string response, std::string tag)
{
	removeDLFromActive("bak_account");

	if (std::string("-1") == response) {
		if (m_backupDelegate)
			m_backupDelegate->backupAccountFailed(BackupAccountError::BackupOrSyncFailed);
		return;
	}
	if (std::string(CCString::createWithFormat("%i", -2)->getCString()) == response) {
		m_password.assign("", 0);
		if (m_accountDelegate)
			m_accountDelegate->accountStatusChanged();
		if (m_backupDelegate)
			m_backupDelegate->backupAccountFailed(BackupAccountError::LoginFailed);
		return;
	}

	GameLevelManager::sharedState()->makeTimeStamp("bak_account");
	LocalLevelManager::sharedState()->markLevelsAsUnmodified();
	if (m_backupDelegate)
		m_backupDelegate->backupAccountFinished();
}

void GJAccountManager::onSyncAccountCompleted(std::string response, std::string tag)
{
	removeDLFromActive("sync_account");

	if (std::string("-1") == response) {
		if (m_syncDelegate)
			m_syncDelegate->syncAccountFailed(BackupAccountError::BackupOrSyncFailed);
		return;
	}
	if (std::string(CCString::createWithFormat("%i", -2)->getCString()) == response) {
		m_password.assign("", 0);
		if (m_accountDelegate)
			m_accountDelegate->accountStatusChanged();
		if (m_syncDelegate)
			m_syncDelegate->syncAccountFailed(BackupAccountError::LoginFailed);
		return;
	}

	// 2.011 @0x3c9420: "gameData;levelData;gameVersion;binaryVersion;starList;mapPacks"
	CCArray* parts = splitToCCArray(response, ";");
	if (parts->count() <= 5) {
		if (m_syncDelegate)
			m_syncDelegate->syncAccountFailed(BackupAccountError::BackupOrSyncFailed);
		return;
	}
	GameLevelManager::sharedState()->makeTimeStamp("sync_account");
	AchievementManager::sharedState()->setDontNotifyAch(true);
	GameManager::sharedState()->loadFromCompressedString(parts->stringAtIndex(0)->getCString());
	LocalLevelManager::sharedState()->loadFromCompressedString(parts->stringAtIndex(1)->getCString());
	// TODO: the binary reads parts 2 and 3 with intValue() and never uses the results
	parts->stringAtIndex(2)->intValue();
	parts->stringAtIndex(3)->intValue();

	// parts 4 / 5: 20 characters, the compressed string, 20 characters
	std::string starList = "";
	std::string starListData = parts->stringAtIndex(4)->getCString();
	if (strlen(starListData.c_str()) > 40)
		starList = ZipUtils::decompressString(starListData.substr(20, starListData.size() - 40), false, 11);
	std::string mapPackList = "";
	std::string mapPackData = parts->stringAtIndex(5)->getCString();
	if (strlen(mapPackData.c_str()) > 40)
		mapPackList = ZipUtils::decompressString(mapPackData.substr(20, mapPackData.size() - 40), false, 11);

	CCArray* mapPacks = GameLevelManager::sharedState()->createAndGetMapPacks(mapPackList);
	for (unsigned int i = 0; i < mapPacks->count(); i++) {
		GJMapPack* pack = (GJMapPack*)mapPacks->objectAtIndex(i);
		if (pack->hasCompletedMapPack())
			GameStatsManager::sharedState()->completedMapPack(pack);
		int stars = pack->getPackStars();
		GameStatsManager::sharedState()->setStarsForMapPack(pack->getPackID(), stars);
	}
	GameManager::sharedState()->recountUserStats(starList);
	GameStatsManager::sharedState()->verifyUserCoins();
	GameManager::sharedState()->setPlayerName(GJAccountManager::sharedState()->getAccountUserName());
	AchievementManager::sharedState()->setDontNotifyAch(false);
	if (m_syncDelegate)
		m_syncDelegate->syncAccountFinished();
}

// 2.011 @0x3ca990
std::string GJAccountManager::getGJP()
{
	return ZipUtils::base64EncodeEnc(m_password, "37526");
}

// 2.011 @0x3cafa0
bool GJAccountManager::updateAccountSettings(int messageSetting, int friendRequestSetting, std::string youtube)
{
	if (isDLActive("acc_sett"))
		return false;
	addDLToActive("acc_sett");

	char const* secret = CCString::createWithFormat("%c%s%s%c%c%s", 'W', "mfv", "3899", 'g', 'c', "9")->getCString();
	char const* postData = CCString::createWithFormat("accountID=%i&gjp=%s&mS=%i&frS=%i&yt=%s&secret=%s",
		GJAccountManager::sharedState()->getAccountID(), GJAccountManager::sharedState()->getGJP().c_str(),
		messageSetting, friendRequestSetting, youtube.c_str(), secret)->getCString();
	ProcessHttpRequest(GD_SERVER_URL "/updateGJAccSettings20.php", postData, "acc_sett",
		GJHttpType::UpdateAccountSettings);
	return true;
}

// 2.011 @0x3ca1a0
void GJAccountManager::onUpdateAccountSettingsCompleted(std::string response, std::string tag)
{
	removeDLFromActive("acc_sett");

	if (response == std::string("-1")) {
		if (m_settingsDelegate)
			m_settingsDelegate->updateSettingsFailed();
	}
	else if (m_settingsDelegate) {
		m_settingsDelegate->updateSettingsFinished();
	}
}
