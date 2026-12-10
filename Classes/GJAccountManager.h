#ifndef _GJ_ACCOUNT_MANAGER_H
#define _GJ_ACCOUNT_MANAGER_H

#include "cocos2d.h"
#include "cocos-ext.h"
#include "GJHttpResult.h"

class DS_Dictionary;

// values the binary passes / compares; names from the message each one shows
// (AccountLoginLayer::updateLabel, AccountRegisterLayer::updateLabel)
enum class AccountError {
	EmailsDoNotMatch = -99,
	AlreadyLinkedToDifferentSteamAccount = -13,
	AccountDisabled = -12,
	AlreadyLinkedToDifferentAccount = -10,
	TooShortLessThan3 = -9,
	TooShortLessThan6 = -8,
	PasswordsDoNotMatch = -7,
	InvalidEmail = -6,
	InvalidPassword = -5,
	InvalidUsername = -4,
	AlreadyUsedEmail = -3,
	AlreadyUsedUsername = -2
};

// GJAccountManager passes -1 (request failed) and -2 (login no longer valid: the password is cleared)
enum class BackupAccountError {
	BackupOrSyncFailed = -1,
	LoginFailed = -2
};

class GJAccountDelegate {
public:
	virtual void accountStatusChanged() {}
};

class GJAccountBackupDelegate {
public:
	virtual void backupAccountFinished() {}
	virtual void backupAccountFailed(BackupAccountError error) {}
};

class GJAccountSyncDelegate {
public:
	virtual void syncAccountFinished() {}
	virtual void syncAccountFailed(BackupAccountError error) {}
};

class GJAccountRegisterDelegate {
public:
	virtual void registerAccountFinished() {}
	virtual void registerAccountFailed(AccountError error) {}
};

// vtable order from _ZTV25GJAccountSettingsDelegate (2.011)
class GJAccountSettingsDelegate {
public:
	virtual void updateSettingsFinished() {}
	virtual void updateSettingsFailed() {}
};

class GJAccountLoginDelegate {
public:
	virtual void loginAccountFinished(int accountID, int userID) {}
	virtual void loginAccountFailed(AccountError error) {}
};

class GJAccountManager : public cocos2d::CCNode {
public:
	GJAccountManager();
	virtual ~GJAccountManager();
	static GJAccountManager* sharedState();
	bool init();
	void firstSetup();
	void dataLoaded(DS_Dictionary* dict);
	void encodeDataTo(DS_Dictionary* dict);

	void addDLToActive(char const* key, cocos2d::CCObject* obj);
	void addDLToActive(char const* key);
	cocos2d::CCObject* getDLObject(char const* key);
	bool isDLActive(char const* key);
	void removeDLFromActive(char const* key);

	void ProcessHttpRequest(std::string url, std::string postData, std::string tag, GJHttpType type);
	void onProcessHttpRequestCompleted(cocos2d::extension::CCHttpClient* client, cocos2d::extension::CCHttpResponse* response);
	void handleIt(bool success, std::string response, std::string tag, GJHttpType type);
	void handleItDelayed(bool success, std::string response, std::string tag, GJHttpType type);
	void handleItND(cocos2d::CCNode* sender, void* data);

	bool registerAccount(std::string userName, std::string password, std::string email);
	bool loginAccount(std::string userName, std::string password);
	bool backupAccount();
	bool syncAccount();
	void linkToAccount(std::string userName, std::string password, int accountID, int userID);
	void unlinkFromAccount();
	std::string getGJP(); // 2.011
	bool updateAccountSettings(int messageSetting, int friendRequestSetting, std::string youtube); // 2.011

	void onRegisterAccountCompleted(std::string response, std::string tag);
	void onLoginAccountCompleted(std::string response, std::string tag);
	void onBackupAccountCompleted(std::string response, std::string tag);
	void onSyncAccountCompleted(std::string response, std::string tag);
	void onUpdateAccountSettingsCompleted(std::string response, std::string tag); // 2.011

protected:
	cocos2d::CCDictionary* m_activeDownloads; // 0xe8

	CC_SYNTHESIZE_READONLY(std::string, m_password, AccountPassword); // 0xec
	CC_SYNTHESIZE_READONLY(std::string, m_userName, AccountUserName); // 0xf0
	CC_SYNTHESIZE_READONLY(int, m_accountID, AccountID); // 0xf4
	CC_SYNTHESIZE(GJAccountRegisterDelegate*, m_registerDelegate, RegisterDelegate); // 0xf8
	CC_SYNTHESIZE(GJAccountLoginDelegate*, m_loginDelegate, LoginDelegate); // 0xfc
	CC_SYNTHESIZE(GJAccountDelegate*, m_accountDelegate, AccountDelegate); // 0x100
	CC_SYNTHESIZE(GJAccountBackupDelegate*, m_backupDelegate, BackupDelegate); // 0x104
	CC_SYNTHESIZE(GJAccountSyncDelegate*, m_syncDelegate, SyncDelegate); // 0x108
	CC_SYNTHESIZE(GJAccountSettingsDelegate*, m_settingsDelegate, SettingsDelegate); // 0x10c (2.011)
};

#endif
