#include "AccountLoginLayer.h"
#include "LoadingCircle.h"
#include "ButtonSprite.h"
#include "GameToolbox.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary
AccountLoginLayer::AccountLoginLayer()
{
	m_usernameInput = nullptr;
	m_passwordInput = nullptr;
	m_usernameLabel = nullptr;
	m_passwordLabel = nullptr;
	m_loadingCircle = nullptr;
}

AccountLoginLayer::~AccountLoginLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	if (GJAccountManager::sharedState()->getLoginDelegate() == this)
		GJAccountManager::sharedState()->setLoginDelegate(nullptr);
	CC_SAFE_RELEASE(m_loadingCircle);
}

AccountLoginLayer* AccountLoginLayer::create(std::string userName)
{
	AccountLoginLayer* pRet = new AccountLoginLayer();
	if (pRet->init(userName)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

bool AccountLoginLayer::init(std::string userName)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(400, 300));
	m_internalLayer->addChild(bg, -1);
	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f);
	bg->setPosition(center);

	CCLabelBMFont* title = CCLabelBMFont::create("Login", "bigFont.fnt");
	title->setPosition(ccp(center.x, center.y + 150.0f - 16.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.6f);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCArray* buttons = CCArray::create();
	CCMenuItemSpriteExtra* cancelButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(AccountLoginLayer::onClose));
	m_buttonMenu->addChild(cancelButton);
	buttons->addObject(cancelButton);
	CCMenuItemSpriteExtra* loginButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Login"), nullptr, this, menu_selector(AccountLoginLayer::onSubmit));
	m_buttonMenu->addChild(loginButton);
	buttons->addObject(loginButton);
	float buttonY = center.y - 150.0f + 22.0f;
	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(center.x, buttonY + m_internalLayer->getPosition().y)));

	CCSize fieldSize = CCSize(300, 30);
	CCPoint userPos = ccp(center.x, center.y + 80.0f);
	createTextBackground(userPos, "Username:", fieldSize);
	m_usernameLabel = createTextLabel(userPos, "Username:", fieldSize);
	m_usernameInput = createTextInput(userPos, fieldSize, "Username", 1);
	m_usernameInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
	m_usernameInput->setCharLimit(15);
	if (userName.length() != 0) {
		m_usernameInput->setString(userName);
	}

	CCPoint passPos = userPos + ccp(0.0f, -50.0f);
	createTextBackground(passPos, "Password:", fieldSize);
	m_passwordLabel = createTextLabel(passPos, "Password:", fieldSize);
	m_passwordInput = createTextInput(passPos, fieldSize, "Password", 2);
	m_passwordInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-");
	m_passwordInput->setCharLimit(20);
	m_passwordInput->setIsPassword(true);
	m_passwordInput->setMaxLabelScale(1.0f);

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(true);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	return true;
}

// the text argument is unused
CCScale9Sprite* AccountLoginLayer::createTextBackground(CCPoint position, char const* text, CCSize size)
{
	CCScale9Sprite* bg = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	bg->setContentSize(size);
	m_internalLayer->addChild(bg, 1);
	bg->setOpacity(100);
	bg->setPosition(position);
	return bg;
}

CCLabelBMFont* AccountLoginLayer::createTextLabel(CCPoint position, char const* text, CCSize size)
{
	CCLabelBMFont* label = CCLabelBMFont::create(text, "bigFont.fnt");
	label->setAnchorPoint(ccp(0.0f, 0.0f));
	label->setPosition(position + ccp(-size.width * 0.5f, size.height * 0.5f + 1.0f));
	label->setScale(0.4f);
	m_internalLayer->addChild(label);
	return label;
}

CCTextInputNode* AccountLoginLayer::createTextInput(CCPoint position, CCSize size, char const* placeholder, int tag)
{
	CCTextInputNode* input = CCTextInputNode::create(size.width, size.height + 10.0f, placeholder, "Thonburi", 24, "bigFont.fnt");
	m_internalLayer->addChild(input, 20);
	input->setMaxLabelScale(0.8f);
	input->setDelegate(this);
	input->setTag(tag);
	input->setPosition(position);
	input->getTextField()->setVisible(false);
	input->setLabelPlaceholderColor(ccc3(120, 170, 240));
	input->setLabelPlaceholderScale(0.5f);
	return input;
}

void AccountLoginLayer::updateLabel(AccountError error)
{
	ccColor3B red = ccc3(255, 0, 0);
	switch (error) {
	case AccountError::AlreadyLinkedToDifferentSteamAccount:
		m_usernameLabel->setString("Already linked to different Steam account");
		m_usernameLabel->setColor(red);
		break;
	case AccountError::AccountDisabled:
		m_usernameLabel->setString("Account has been disabled");
		m_usernameLabel->setColor(red);
		m_passwordLabel->setString("Contact RobTop Support for more info");
		m_passwordLabel->setColor(red);
		break;
	case AccountError::AlreadyLinkedToDifferentAccount:
		m_usernameLabel->setString("Already linked to different account");
		m_usernameLabel->setColor(red);
		break;
	case AccountError::TooShortLessThan3:
		m_usernameLabel->setString("Too short. Minimum 3 characters");
		m_usernameLabel->setColor(red);
		break;
	case AccountError::TooShortLessThan6:
		m_passwordLabel->setString("Too short. Minimum 6 characters");
		m_passwordLabel->setColor(red);
		break;
	default:
		m_usernameLabel->setString("Login failed");
		m_usernameLabel->setColor(red);
		break;
	}
}

void AccountLoginLayer::resetLabel(int tag)
{
	if (tag == 1) {
		m_usernameLabel->setString("Username:");
		m_usernameLabel->setColor(ccc3(255, 255, 255));
	}
	else if (tag == 2) {
		m_passwordLabel->setString("Password:");
		m_passwordLabel->setColor(ccc3(255, 255, 255));
	}
}

void AccountLoginLayer::resetLabels()
{
	resetLabel(1);
	resetLabel(2);
}

void AccountLoginLayer::textInputOpened(CCTextInputNode* input)
{
}

void AccountLoginLayer::textChanged(CCTextInputNode* input)
{
}

void AccountLoginLayer::textInputClosed(CCTextInputNode* input)
{
	std::string text = input->getString();
	resetLabel(input->getTag());
	switch (input->getTag()) {
	case 1:
		if (text.length() <= 2)
			updateLabel(AccountError::TooShortLessThan3);
		break;
	case 2:
		if (text.length() <= 5)
			updateLabel(AccountError::TooShortLessThan6);
		break;
	}
}

void AccountLoginLayer::disableNodes()
{
	m_usernameInput->onClickTrackNode(false);
	m_passwordInput->onClickTrackNode(false);
}

void AccountLoginLayer::onClose(CCObject* sender)
{
	disableNodes();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void AccountLoginLayer::keyBackClicked()
{
	onClose(nullptr);
}

void AccountLoginLayer::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (layer->getTag() == 2)
		onClose(nullptr);
}

void AccountLoginLayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

void AccountLoginLayer::toggleUI(bool enabled)
{
	m_buttonMenu->setEnabled(enabled);
	m_usernameInput->setTouchEnabled(enabled);
	m_passwordInput->setTouchEnabled(enabled);
	setTouchEnabled(enabled);
	setKeypadEnabled(enabled);
}

void AccountLoginLayer::showLoadingUI()
{
	disableNodes();
	toggleUI(false);
	m_loadingCircle->setVisible(true);
}

void AccountLoginLayer::hideLoadingUI()
{
	toggleUI(true);
	m_loadingCircle->setVisible(false);
}

void AccountLoginLayer::onSubmit(CCObject* sender)
{
	resetLabels();
	disableNodes();
	m_userName = m_usernameInput->getString();
	m_password = m_passwordInput->getString();

	if (m_userName.length() <= 2) {
		updateLabel(AccountError::TooShortLessThan3);
		return;
	}
	if (m_password.length() <= 5) {
		updateLabel(AccountError::TooShortLessThan6);
		return;
	}

	GJAccountManager::sharedState()->setLoginDelegate(this);
	if (GJAccountManager::sharedState()->loginAccount(m_userName, m_password))
		showLoadingUI();
	else
		loginAccountFailed((AccountError)-1);
}

void AccountLoginLayer::loginAccountFinished(int accountID, int userID)
{
	GJAccountManager::sharedState()->linkToAccount(m_userName, m_password, accountID, userID);
	FLAlertLayer* alert = FLAlertLayer::create(this, "Login Success",
		CCString::createWithFormat("Thank you for logging in.\nYou have now linked your account:\n<cg>%s</c>", m_usernameInput->getString().c_str())->getCString(),
		"OK", nullptr, 320.0f);
	alert->setTag(2);
	alert->show();
	hideLoadingUI();
}

void AccountLoginLayer::loginAccountFailed(AccountError error)
{
	updateLabel(error);
	hideLoadingUI();
}
