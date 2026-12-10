#include "AccountLayer.h"
#include "AccountLoginLayer.h"
#include "AccountRegisterLayer.h"
#include "AccountHelpLayer.h"
#include "GameLevelManager.h"
#include "TextArea.h"
#include "LoadingCircle.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemToggler.h"
#include "ServerConfig.h"
#include "ButtonSprite.h"
USING_NS_CC;

// inlined into create in the binary (0x1e8 and 0x1ec aren't zeroed there)
AccountLayer::AccountLayer()
{
	m_statusLabel = nullptr;
	m_infoText = nullptr;
	m_loginButton = nullptr;
	m_registerButton = nullptr;
	m_backupButton = nullptr;
	m_syncButton = nullptr;
	m_helpButton = nullptr;
	m_exitAction = 0;
}

AccountLayer::~AccountLayer()
{
	// m_loadingCircle is retained in customSetup but never released here (as in the binary)
	if (GJAccountManager::sharedState()->getAccountDelegate() == this)
		GJAccountManager::sharedState()->setAccountDelegate(nullptr);
	if (GJAccountManager::sharedState()->getBackupDelegate() == this)
		GJAccountManager::sharedState()->setBackupDelegate(nullptr);
	if (GJAccountManager::sharedState()->getSyncDelegate() == this)
		GJAccountManager::sharedState()->setSyncDelegate(nullptr);
}

AccountLayer* AccountLayer::create()
{
	AccountLayer* pRet = new AccountLayer();
	if (pRet->init("Account")) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

void AccountLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_statusLabel = CCLabelBMFont::create("", "goldFont.fnt");
	m_statusLabel->setScale(0.8f);
	m_internalLayer->addChild(m_statusLabel);
	m_statusLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 87.0f));

	m_infoText = TextArea::create(" ", "bigFont.fnt", 1.0f, 1000.0f, ccp(0.5f, 1.0f), 35.0f, false);
	m_infoText->setScale(0.4f);
	m_internalLayer->addChild(m_infoText);
	m_infoText->setPosition(m_statusLabel->getPosition() + ccp(0.0f, -17.0f));

	m_loginButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Log in", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountLayer::onLogin));
	m_uiMenu->addChild(m_loginButton);
	m_registerButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Register", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountLayer::onRegister));
	m_uiMenu->addChild(m_registerButton);
	m_backupButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Save", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountLayer::onBackup));
	m_uiMenu->addChild(m_backupButton);
	m_syncButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Load", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountLayer::onSync));
	m_uiMenu->addChild(m_syncButton);
	m_helpButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Help", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountLayer::onHelp));
	m_uiMenu->addChild(m_helpButton);
	m_moreButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("More", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountLayer::onMore));
	m_uiMenu->addChild(m_moreButton);

	CCPoint pos = m_uiMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 30.0f)));
	m_loginButton->setPosition(pos + ccp(0.0f, 0.0f));
	m_registerButton->setPosition(pos + ccp(0.0f, -45.0f));
	m_backupButton->setPosition(pos + ccp(0.0f, 0.0f));
	m_syncButton->setPosition(pos + ccp(0.0f, -45.0f));
	m_helpButton->setPosition(pos + ccp(0.0f, -90.0f));
	m_moreButton->setPosition(pos + ccp(0.0f, -90.0f));

	updatePage();

	GJAccountManager::sharedState()->setAccountDelegate(this);
	GJAccountManager::sharedState()->setBackupDelegate(this);
	GJAccountManager::sharedState()->setSyncDelegate(this);

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(true);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
}

// not called anywhere in the 1.93 binary
void AccountLayer::createToggleButton(std::string text, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint position)
{
	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSprite->setScale(0.8f);
	offSprite->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSprite, offSprite, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(position));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(label);
	label->setAnchorPoint(ccp(0.0f, 0.5f));
	label->setPosition(position + ccp(onSprite->getContentSize().width * 0.5f * 0.8f + 8.0f, 0.0f));
	if (label->getContentSize().width > 120.0f)
		label->setScale(120.0f / label->getContentSize().width);
	label->setScale(label->getScale() > 0.5f ? 0.5f : label->getScale());
}

void AccountLayer::updatePage()
{
	bool loggedIn = false;
	GJAccountManager* accountManager = GJAccountManager::sharedState();

	if (accountManager->getAccountID() != 0) {
		int passwordLength = accountManager->getAccountPassword().length();
		m_infoText->colorAllCharactersTo(ccc3(255, 255, 255));
		if (passwordLength != 0) {
			m_statusLabel->setString(CCString::createWithFormat("Linked to account: %s", GJAccountManager::sharedState()->getAccountUserName().c_str())->getCString());
			m_infoText->setString("");
			loggedIn = true;
		}
	}
	else {
		m_infoText->colorAllCharactersTo(ccc3(255, 255, 255));
	}

	if (!loggedIn) {
		if (GJAccountManager::sharedState()->getAccountID() != 0) {
			m_statusLabel->setString(CCString::createWithFormat("Linked to account: %s", GJAccountManager::sharedState()->getAccountUserName().c_str())->getCString());
			m_infoText->setString("Login required");
		}
		else {
			m_statusLabel->setString("Not logged in");
			m_infoText->setString("Create an account to backup\nand sync your data");
		}
	}

	m_loginButton->setVisible(!loggedIn);
	m_registerButton->setVisible(GJAccountManager::sharedState()->getAccountID() == 0);
	m_backupButton->setVisible(loggedIn);
	m_syncButton->setVisible(loggedIn);
	m_helpButton->setVisible(!loggedIn);
	m_moreButton->setVisible(loggedIn);
}

void AccountLayer::accountStatusChanged()
{
	updatePage();
}

void AccountLayer::toggleUI(bool enabled)
{
	m_uiMenu->setEnabled(enabled);
	setKeypadEnabled(enabled);
}

void AccountLayer::showLoadingUI()
{
	toggleUI(false);
	m_loadingCircle->setVisible(true);
}

void AccountLayer::hideLoadingUI()
{
	toggleUI(true);
	m_loadingCircle->setVisible(false);
}

void AccountLayer::doSync()
{
	updatePage();
	if (GJAccountManager::sharedState()->syncAccount())
		showLoadingUI();
	else
		syncAccountFailed(BackupAccountError::BackupOrSyncFailed);
}

void AccountLayer::doBackup()
{
	updatePage();
	if (GJAccountManager::sharedState()->backupAccount())
		showLoadingUI();
	else
		backupAccountFailed(BackupAccountError::BackupOrSyncFailed);
}

void AccountLayer::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	switch (layer->getTag()) {
	case 1:
		if (btn2)
			doBackup();
		break;
	case 2:
		if (btn2)
			doSync();
		break;
	case 5:
		if (btn2)
			CCApplication::sharedApplication()->openURL(GD_SERVER_URL "/accounts/accountManagement.php");
		break;
	}
}

void AccountLayer::syncAccountFailed(BackupAccountError error)
{
	hideLoadingUI();
	if (error == BackupAccountError::LoginFailed)
		m_infoText->setString("Login failed. Please login to verify your account.");
	else
		m_infoText->setString("Sync failed. Please try again later.");
	m_infoText->colorAllCharactersTo(ccc3(255, 75, 0));
}

void AccountLayer::syncAccountFinished()
{
	hideLoadingUI();
	m_infoText->setString("Sync successful");
	m_infoText->colorAllCharactersTo(ccc3(0, 255, 0));
	FLAlertLayer::create(nullptr, "Sync", "<cg>Save data</c> has been <cy>restored</c>.", "OK", nullptr, 300.0f)->show();
}

void AccountLayer::backupAccountFailed(BackupAccountError error)
{
	hideLoadingUI();
	if (error == BackupAccountError::LoginFailed)
		m_infoText->setString("Login failed. Please login to verify your account.");
	else
		m_infoText->setString("Backup failed. Please try again later.");
	m_infoText->colorAllCharactersTo(ccc3(255, 75, 0));
}

void AccountLayer::backupAccountFinished()
{
	hideLoadingUI();
	m_infoText->setString("Backup successful");
	m_infoText->colorAllCharactersTo(ccc3(0, 255, 0));
	FLAlertLayer::create(nullptr, "Backup", "Your <cg>save data</c> has been <cy>backed up</c>.", "OK", nullptr, 300.0f)->show();
}

void AccountLayer::exitLayer()
{
	GJDropDownLayer::exitLayer(nullptr);
}

void AccountLayer::layerHidden()
{
	if (m_exitAction == 1) {
		AccountHelpLayer* layer = AccountHelpLayer::create();
		getParent()->addChild(layer, 100);
		layer->showLayer(false);
	}
	GJDropDownLayer::layerHidden();
}

void AccountLayer::onLogin(CCObject* sender)
{
	AccountLoginLayer::create(GJAccountManager::sharedState()->getAccountUserName())->show();
}

void AccountLayer::onRegister(CCObject* sender)
{
	AccountRegisterLayer::create()->show();
}

void AccountLayer::onBackup(CCObject* sender)
{
	int timeLeft = GameLevelManager::sharedState()->getTimeLeft("bak_account", 30.0f);
	if (timeLeft >= 1 && timeLeft <= 30) {
		FLAlertLayer::create(nullptr, "Too fast", CCString::createWithFormat("Please wait %i seconds before attempting to backup your account again.", timeLeft)->getCString(), "OK", nullptr, 300.0f)->show();
		return;
	}
	FLAlertLayer* alert = FLAlertLayer::create(this, "Backup", "Do you want to <cg>save</c> your game data to the <cl>Cloud</c>?\n<cy>This will overwrite old clouddata</c>", "Cancel", "Save", 300.0f);
	alert->setTag(1);
	alert->show();
}

void AccountLayer::onSync(CCObject* sender)
{
	int timeLeft = GameLevelManager::sharedState()->getTimeLeft("sync_account", 30.0f);
	if (timeLeft >= 1 && timeLeft <= 30) {
		FLAlertLayer::create(nullptr, "Too fast", CCString::createWithFormat("Please wait %i seconds before attempting to sync your account again.", timeLeft)->getCString(), "OK", nullptr, 300.0f)->show();
		return;
	}
	FLAlertLayer* alert = FLAlertLayer::create(this, "Sync", "Do you want to <cg>download</c> the save data from the <cl>Cloud</c>?\n<cy>Current save data will be merged with the cloudsave</c>", "Cancel", "Load", 300.0f);
	alert->setTag(2);
	alert->show();
}

void AccountLayer::onHelp(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Help", "Open the account help page?", "Cancel", "Yes", 300.0f);
	alert->setTag(5);
	alert->show();
}

void AccountLayer::onMore(CCObject* sender)
{
	m_exitAction = 1;
	exitLayer();
}
