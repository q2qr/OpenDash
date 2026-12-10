#include "AccountRegisterLayer.h"
#include "LoadingCircle.h"
#include "ButtonSprite.h"
#include "GameToolbox.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// free functions in the binary (0x2f90f0 / 0x2f9120), only used by validEmail
static bool isCharacter(char c)
{
	return (unsigned char)(c - 'A') <= 25 || (unsigned char)(c - 'a') <= 25;
}

static bool isValidEmailAddress(char const* email)
{
	if (!email)
		return false;
	if (!isCharacter(email[0]))
		return false;
	int length = strlen(email);
	if (length == 0)
		return false;
	int dotPos = -1;
	int atPos = -1;
	for (int i = 0; i < length; i++) {
		if (email[i] == '@')
			atPos = i;
		else if (email[i] == '.')
			dotPos = i;
	}
	if (dotPos == -1 || atPos == -1)
		return false;
	if (dotPos < atPos)
		return false;
	return length - 1 > dotPos;
}

// inlined into create in the binary; 0x1d8 and 0x1ec are not cleared there
AccountRegisterLayer::AccountRegisterLayer()
{
	m_usernameInput = nullptr;
	m_passwordInput = nullptr;
	m_confirmPasswordInput = nullptr;
	m_emailInput = nullptr;
	m_usernameLabel = nullptr;
	m_passwordLabel = nullptr;
	m_confirmPasswordLabel = nullptr;
	m_emailLabel = nullptr;
	m_loadingCircle = nullptr;
	m_blockTextInput = false;
}

AccountRegisterLayer::~AccountRegisterLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	if (GJAccountManager::sharedState()->getRegisterDelegate() == this)
		GJAccountManager::sharedState()->setRegisterDelegate(nullptr);
	CC_SAFE_RELEASE(m_loadingCircle);
}

AccountRegisterLayer* AccountRegisterLayer::create()
{
	AccountRegisterLayer* pRet = new AccountRegisterLayer();
	if (pRet->init()) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

bool AccountRegisterLayer::init()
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

	CCLabelBMFont* title = CCLabelBMFont::create("Register Account", "bigFont.fnt");
	title->setPosition(ccp(center.x, center.y + 150.0f - 16.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.6f);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCArray* buttons = CCArray::create();
	CCMenuItemSpriteExtra* cancelButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(AccountRegisterLayer::onClose));
	m_buttonMenu->addChild(cancelButton);
	buttons->addObject(cancelButton);
	CCMenuItemSpriteExtra* submitButton = CCMenuItemSpriteExtra::create(ButtonSprite::create("Submit"), nullptr, this, menu_selector(AccountRegisterLayer::onSubmit));
	m_buttonMenu->addChild(submitButton);
	buttons->addObject(submitButton);
	float buttonY = center.y - 150.0f + 22.0f;
	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(center.x, buttonY + m_internalLayer->getPosition().y)));

	CCSize fieldSize = CCSize(300, 30);

	CCPoint userPos = ccp(center.x, center.y + 90.0f);
	createTextBackground(userPos, fieldSize);
	m_usernameLabel = createTextLabel(userPos, "Username: (shown to other players)", fieldSize);
	m_usernameInput = createTextInput(userPos, fieldSize, "Username", 1);
	m_usernameInput->setAllowedChars("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
	m_usernameInput->setCharLimit(15);

	CCPoint passPos = userPos + ccp(0.0f, -45.0f);
	createTextBackground(passPos, fieldSize);
	m_passwordLabel = createTextLabel(passPos, "Password:", fieldSize);
	m_passwordInput = createTextInput(passPos, fieldSize, "Password", 2);
	m_passwordInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_");
	m_passwordInput->setCharLimit(20);
	m_passwordInput->setIsPassword(true);
	m_passwordInput->setMaxLabelScale(1.0f);

	CCPoint confirmPos = passPos + ccp(0.0f, -45.0f);
	createTextBackground(confirmPos, fieldSize);
	m_confirmPasswordLabel = createTextLabel(confirmPos, "Confirm Password:", fieldSize);
	m_confirmPasswordInput = createTextInput(confirmPos, fieldSize, "Confirm Password", 3);
	m_confirmPasswordInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_");
	m_confirmPasswordInput->setCharLimit(20);
	m_confirmPasswordInput->setIsPassword(true);
	m_confirmPasswordInput->setMaxLabelScale(1.0f);
	m_confirmPasswordInput->forceOffset();

	CCPoint emailPos = confirmPos + ccp(0.0f, -45.0f);
	createTextBackground(emailPos, fieldSize);
	m_emailLabel = createTextLabel(emailPos, "Email:", fieldSize);
	m_emailInput = createTextInput(emailPos, fieldSize, "Email", 4);
	m_emailInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_@.");
	m_emailInput->setCharLimit(50);
	m_emailInput->forceOffset();

	// the verify field uses tag 4 as well
	CCPoint verifyPos = emailPos + ccp(0.0f, -45.0f);
	createTextBackground(verifyPos, fieldSize);
	m_verifyEmailLabel = createTextLabel(verifyPos, "Verify Email:", fieldSize);
	m_verifyEmailInput = createTextInput(verifyPos, fieldSize, "Verify Email", 4);
	m_verifyEmailInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_@.");
	m_verifyEmailInput->setCharLimit(50);
	m_verifyEmailInput->forceOffset();

	m_loadingCircle = LoadingCircle::create();
	m_loadingCircle->setTargetScene(m_internalLayer);
	m_loadingCircle->setDarkOverlay(true);
	m_loadingCircle->retain();
	m_loadingCircle->show();
	m_loadingCircle->setVisible(false);
	m_loadingCircle->getCircle()->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	return true;
}

CCScale9Sprite* AccountRegisterLayer::createTextBackground(CCPoint position, CCSize size)
{
	CCScale9Sprite* bg = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	bg->setContentSize(size);
	m_internalLayer->addChild(bg, 1);
	bg->setOpacity(100);
	bg->setPosition(position);
	return bg;
}

CCLabelBMFont* AccountRegisterLayer::createTextLabel(CCPoint position, std::string text, CCSize size)
{
	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	label->setAnchorPoint(ccp(0.0f, 0.0f));
	label->setPosition(position + ccp(-size.width * 0.5f, size.height * 0.5f + 1.0f));
	label->setScale(0.4f);
	m_internalLayer->addChild(label);
	return label;
}

CCTextInputNode* AccountRegisterLayer::createTextInput(CCPoint position, CCSize size, std::string placeholder, int tag)
{
	CCTextInputNode* input = CCTextInputNode::create(size.width - 20.0f, size.height + 10.0f, placeholder.c_str(), "Thonburi", 24, "bigFont.fnt");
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

void AccountRegisterLayer::updateLabel(AccountError error)
{
	CCLabelBMFont* label;
	switch (error) {
	case AccountError::AlreadyUsedUsername:
		label = m_usernameLabel;
		label->setString("Username is already in use");
		break;
	case AccountError::AlreadyUsedEmail:
		label = m_emailLabel;
		label->setString("Email is already in use");
		break;
	case AccountError::InvalidUsername:
		label = m_usernameLabel;
		label->setString("Username is invalid");
		break;
	case AccountError::InvalidPassword:
		label = m_passwordLabel;
		label->setString("Password is invalid");
		break;
	case AccountError::InvalidEmail:
		label = m_emailLabel;
		label->setString("Email is invalid");
		break;
	case AccountError::PasswordsDoNotMatch:
		label = m_confirmPasswordLabel;
		label->setString("Passwords do not match");
		break;
	case AccountError::TooShortLessThan6:
		label = m_passwordLabel;
		label->setString("Too short. Minimum 6 characters");
		break;
	case AccountError::TooShortLessThan3:
		label = m_usernameLabel;
		label->setString("Too short. Minimum 3 characters");
		break;
	case AccountError::EmailsDoNotMatch:
		label = m_verifyEmailLabel;
		label->setString("Emails do not match");
		break;
	default:
		label = m_usernameLabel;
		label->setString("Login Failed");
		break;
	}
	label->setColor(ccc3(255, 0, 0));
}

void AccountRegisterLayer::resetLabel(int tag)
{
	switch (tag) {
	case 1:
		m_usernameLabel->setString("Username: (shown to other players)");
		m_usernameLabel->setColor(ccc3(255, 255, 255));
		break;
	case 2:
		m_passwordLabel->setString("Password:");
		m_passwordLabel->setColor(ccc3(255, 255, 255));
		break;
	case 3:
		m_confirmPasswordLabel->setString("Confirm Password:");
		m_confirmPasswordLabel->setColor(ccc3(255, 255, 255));
		break;
	case 4:
		m_emailLabel->setString("Email:");
		m_emailLabel->setColor(ccc3(255, 255, 255));
		// fallthrough
	case 5:
		m_verifyEmailLabel->setString("Verify Email:");
		m_verifyEmailLabel->setColor(ccc3(255, 255, 255));
		break;
	}
}

void AccountRegisterLayer::resetLabels()
{
	resetLabel(1);
	resetLabel(2);
	resetLabel(3);
	resetLabel(4);
	resetLabel(5);
}

void AccountRegisterLayer::textInputOpened(CCTextInputNode* input)
{
}

void AccountRegisterLayer::textChanged(CCTextInputNode* input)
{
}

bool AccountRegisterLayer::allowTextInput(CCTextInputNode* input)
{
	return !m_blockTextInput;
}

void AccountRegisterLayer::textInputReturn(CCTextInputNode* input)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, ccp(0.0f, 0.0f)));
}

void AccountRegisterLayer::textInputShouldOffset(CCTextInputNode* input, float offset)
{
	m_internalLayer->stopAllActions();
	m_internalLayer->runAction(CCMoveTo::create(0.2f, ccp(0.0f, offset)));
}

void AccountRegisterLayer::textInputClosed(CCTextInputNode* input)
{
	std::string text = input->getString();
	resetLabel(input->getTag());
	switch (input->getTag()) {
	case 1:
		if (!validUser(text) && text.length() != 0)
			updateLabel(AccountError::TooShortLessThan3);
		break;
	case 2: {
		resetLabel(3);
		std::string confirm = m_confirmPasswordInput->getString();
		// the binary compares against the label texts, not the placeholders
		bool isLabelText = confirm == "Confirm Password:" || text == "Password:";
		if (!validPassword(text) && text.length() != 0) {
			updateLabel(AccountError::TooShortLessThan6);
		}
		else if (confirm != text && text.length() != 0 && confirm.length() != 0 && !isLabelText) {
			updateLabel(AccountError::PasswordsDoNotMatch);
		}
		break;
	}
	case 3: {
		std::string password = m_passwordInput->getString();
		// the binary compares against the label texts (swapped compared to case 2)
		bool isLabelText = text == "Password:" || password == "Confirm Password:";
		if (text != password && text.length() != 0 && password.length() != 0 && !isLabelText)
			updateLabel(AccountError::PasswordsDoNotMatch);
		break;
	}
	case 4:
		if (!validEmail(text) && text.length() != 0)
			updateLabel(AccountError::InvalidEmail);
		break;
	}
	m_blockTextInput = false;
}

void AccountRegisterLayer::disableNodes()
{
	m_usernameInput->onClickTrackNode(false);
	m_passwordInput->onClickTrackNode(false);
	m_confirmPasswordInput->onClickTrackNode(false);
	m_emailInput->onClickTrackNode(false);
	m_verifyEmailInput->onClickTrackNode(false);
}

void AccountRegisterLayer::onClose(CCObject* sender)
{
	disableNodes();
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void AccountRegisterLayer::keyBackClicked()
{
	onClose(nullptr);
}

void AccountRegisterLayer::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (layer->getTag() == 1)
		onClose(nullptr);
}

void AccountRegisterLayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

void AccountRegisterLayer::toggleUI(bool enabled)
{
	m_buttonMenu->setEnabled(enabled);
	m_usernameInput->setTouchEnabled(enabled);
	m_passwordInput->setTouchEnabled(enabled);
	m_confirmPasswordInput->setTouchEnabled(enabled);
	m_emailInput->setTouchEnabled(enabled);
	m_verifyEmailInput->setTouchEnabled(enabled);
	setTouchEnabled(enabled);
	setKeypadEnabled(enabled);
}

void AccountRegisterLayer::showLoadingUI()
{
	disableNodes();
	toggleUI(false);
	m_loadingCircle->setVisible(true);
}

void AccountRegisterLayer::hideLoadingUI()
{
	toggleUI(true);
	m_loadingCircle->setVisible(false);
}

bool AccountRegisterLayer::validEmail(std::string email)
{
	return isValidEmailAddress(email.c_str());
}

bool AccountRegisterLayer::validUser(std::string userName)
{
	return userName.length() > 2;
}

bool AccountRegisterLayer::validPassword(std::string password)
{
	return password.length() > 5;
}

void AccountRegisterLayer::onSubmit(CCObject* sender)
{
	resetLabels();
	disableNodes();
	std::string userName = m_usernameInput->getString();
	std::string password = m_passwordInput->getString();
	std::string confirmPassword = m_confirmPasswordInput->getString();
	std::string email = m_emailInput->getString();
	std::string verifyEmail = m_verifyEmailInput->getString();

	if (!validUser(userName)) {
		updateLabel(AccountError::TooShortLessThan3);
	}
	else if (!validPassword(password)) {
		updateLabel(AccountError::TooShortLessThan6);
	}
	else if (password != confirmPassword) {
		updateLabel(AccountError::PasswordsDoNotMatch);
	}
	else if (!validEmail(email)) {
		updateLabel(AccountError::InvalidEmail);
	}
	else if (email != verifyEmail) {
		updateLabel(AccountError::EmailsDoNotMatch);
	}
	else {
		GJAccountManager::sharedState()->setRegisterDelegate(this);
		if (GJAccountManager::sharedState()->registerAccount(userName, m_passwordInput->getString(), m_emailInput->getString()))
			showLoadingUI();
		else
			registerAccountFailed((AccountError)-1);
	}
}

void AccountRegisterLayer::registerAccountFinished()
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Created",
		CCString::createWithFormat("Thank you for registering.\nA confirmation email has been sent to your inbox <cy>%s</c>.\nPlease <cg>activate</c> your account.", m_emailInput->getString().c_str())->getCString(),
		"OK", nullptr, 320.0f);
	alert->setTag(1);
	alert->show();
	m_loadingCircle->setVisible(false);
}

void AccountRegisterLayer::registerAccountFailed(AccountError error)
{
	updateLabel(error);
	hideLoadingUI();
}
