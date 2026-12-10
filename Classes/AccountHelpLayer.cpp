#include "AccountHelpLayer.h"
#include "AccountLayer.h"
#include "AccountLoginLayer.h"
#include "TextArea.h"
#include "ButtonSprite.h"
#include "ServerConfig.h"
#include "ButtonSprite.h"
USING_NS_CC;

// inlined into create in the binary (only 0x1d4 is zeroed there)
AccountHelpLayer::AccountHelpLayer()
{
	m_setupDone = false;
}

AccountHelpLayer::~AccountHelpLayer()
{
	if (GJAccountManager::sharedState()->getAccountDelegate() == this)
		GJAccountManager::sharedState()->setAccountDelegate(nullptr);
}

AccountHelpLayer* AccountHelpLayer::create()
{
	AccountHelpLayer* pRet = new AccountHelpLayer();
	if (pRet->init("Account Help")) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

void AccountHelpLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_statusLabel = CCLabelBMFont::create("", "goldFont.fnt");
	m_statusLabel->setScale(0.8f);
	m_internalLayer->addChild(m_statusLabel);
	m_statusLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f));

	m_infoText = TextArea::create(" ", "bigFont.fnt", 1.0f, 1000.0f, ccp(0.5f, 1.0f), 35.0f, false);
	m_infoText->setScale(0.4f);
	m_internalLayer->addChild(m_infoText);
	m_infoText->setPosition(m_statusLabel->getPosition() + ccp(0.0f, -18.0f));

	m_reLoginButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Refresh Login", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountHelpLayer::onReLogin));
	m_uiMenu->addChild(m_reLoginButton);
	CCMenuItemSpriteExtra* manageButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Manage Account", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountHelpLayer::onAccountManagement));
	m_uiMenu->addChild(manageButton);
	m_unlinkButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Unlink Account", 160, 0, 1.0f, true), nullptr, this, menu_selector(AccountHelpLayer::onUnlink));
	m_uiMenu->addChild(m_unlinkButton);

	CCPoint pos = m_uiMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 30.0f)));
	m_reLoginButton->setPosition(pos + ccp(0.0f, 0.0f));
	manageButton->setPosition(pos + ccp(0.0f, -45.0f));
	m_unlinkButton->setPosition(pos + ccp(0.0f, -90.0f));

	updatePage();
	GJAccountManager::sharedState()->setAccountDelegate(this);
	m_setupDone = true;
}

void AccountHelpLayer::updatePage()
{
	GJAccountManager* accountManager = GJAccountManager::sharedState();
	bool done = false;

	if (accountManager->getAccountID() != 0) {
		int passwordLength = accountManager->getAccountPassword().length();
		m_infoText->colorAllCharactersTo(ccc3(255, 255, 255));
		if (passwordLength != 0) {
			m_statusLabel->setString(CCString::createWithFormat("Linked to account: %s", GJAccountManager::sharedState()->getAccountUserName().c_str())->getCString());
			m_infoText->setString("");
			done = true;
		}
	}
	else {
		m_infoText->colorAllCharactersTo(ccc3(255, 255, 255));
	}

	if (!done) {
		if (GJAccountManager::sharedState()->getAccountID() != 0) {
			m_statusLabel->setString(CCString::createWithFormat("Linked to account: %s", GJAccountManager::sharedState()->getAccountUserName().c_str())->getCString());
			m_infoText->setString("Login required");
		}
		else {
			m_statusLabel->setString("Not logged in");
			m_infoText->setString("Create an account to backup\nand sync your data");
		}
	}

	m_unlinkButton->setVisible(GJAccountManager::sharedState()->getAccountID() != 0);
}

void AccountHelpLayer::accountStatusChanged()
{
	updatePage();
}

void AccountHelpLayer::verifyUnlink()
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Warning", "This will <cr>delete</c> ALL <cl>save data</c>.\nDo you want to continue?\n<cy>(You cannot undo this action)</c>", "Cancel", "DELETE", 300.0f);
	alert->setTag(4);
	alert->getBtn2()->updateBGImage("GJ_button_06.png");
	alert->show();
}

void AccountHelpLayer::doUnlink()
{
	GJAccountManager::sharedState()->unlinkFromAccount();
	exitLayer();
}

void AccountHelpLayer::exitLayer()
{
	GJDropDownLayer::exitLayer(nullptr);
}

void AccountHelpLayer::layerHidden()
{
	if (m_setupDone) {
		AccountLayer* layer = AccountLayer::create();
		getParent()->addChild(layer, 100);
		layer->showLayer(false);
	}
	GJDropDownLayer::layerHidden();
}

void AccountHelpLayer::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	switch (layer->getTag()) {
	case 3:
		if (btn2)
			verifyUnlink();
		break;
	case 4:
		if (btn2)
			doUnlink();
		break;
	case 5:
		if (btn2)
			CCApplication::sharedApplication()->openURL(GD_SERVER_URL "/accounts/accountManagement.php");
		break;
	}
}

void AccountHelpLayer::onReLogin(CCObject* sender)
{
	AccountLoginLayer::create("")->show();
}

void AccountHelpLayer::onAccountManagement(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Manage", "Open the account management page?", "Cancel", "Yes", 360.0f);
	alert->setTag(5);
	alert->show();
}

void AccountHelpLayer::onUnlink(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Unlink Account",
		CCString::createWithFormat("Do you really want to <cg>unlink</c> from the account <cl>%s</c>?\n<cy>Unlinking will delete all save data on this device.</c>",
			GJAccountManager::sharedState()->getAccountUserName().c_str())->getCString(),
		"Cancel", "Unlink", 300.0f);
	alert->getBtn2()->updateBGImage("GJ_button_05.png");
	alert->setTag(3);
	alert->show();
}
