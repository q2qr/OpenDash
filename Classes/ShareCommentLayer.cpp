#include "ShareCommentLayer.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x363f40)
ShareCommentLayer::ShareCommentLayer()
{
	m_descText = nullptr;
	m_commentInput = nullptr;
	m_charLimit = 0;
	m_id = 0;
	m_commentType = CommentType::Level;
	m_charCountLabel = nullptr;
	m_uploadPopup = nullptr;
	m_actionFinished = false;
}

// 0x3626f0
ShareCommentLayer::~ShareCommentLayer()
{
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x363f40
ShareCommentLayer* ShareCommentLayer::create(std::string title, int charLimit, CommentType type, int id)
{
	ShareCommentLayer* pRet = new ShareCommentLayer();
	if (pRet && pRet->init(title, charLimit, type, id))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

// 0x363310
bool ShareCommentLayer::init(std::string title, int charLimit, CommentType type, int id)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);

	m_id = id;
	m_charLimit = charLimit;
	m_commentType = type;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	bool friendRequest = (int)m_commentType == 2;

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	float height = friendRequest ? 160.0f : 130.0f;
	bg->setContentSize(CCSize(400, height));
	m_internalLayer->addChild(bg, -1);
	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f + (friendRequest ? 40.0f : 80.0f));
	bg->setPosition(center);

	float halfHeight = 0.5f * height;
	CCLabelBMFont* titleLabel = CCLabelBMFont::create(title.c_str(), "bigFont.fnt");
	titleLabel->setPosition(ccp(center.x, halfHeight + center.y - 16.0f));
	m_internalLayer->addChild(titleLabel);
	titleLabel->setScale(0.6f);

	if (friendRequest) {
		int userID = GameLevelManager::sharedState()->userIDForAccountID(m_id);
		std::string userName = GameLevelManager::sharedState()->userNameForUserID(userID);
		if (userName.size() != 0 && userName != std::string("-")) {
			CCLabelBMFont* nameLabel = CCLabelBMFont::create((std::string("Send friend request to ") + userName).c_str(), "goldFont.fnt");
			nameLabel->setPosition(titleLabel->getPosition() + ccp(0.0f, -20.0f));
			m_internalLayer->addChild(nameLabel);
			nameLabel->setScale(0.6f);
		}
	}

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCArray* buttons = CCArray::create();

	CCMenuItemSpriteExtra* cancelBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(ShareCommentLayer::onClose));
	m_buttonMenu->addChild(cancelBtn);
	buttons->addObject(cancelBtn);

	CCMenuItemSpriteExtra* submitBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Submit"), nullptr, this, menu_selector(ShareCommentLayer::onShare));
	m_buttonMenu->addChild(submitBtn);
	buttons->addObject(submitBtn);

	float buttonY = center.y - halfHeight + 22.0f;
	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(center.x, buttonY + m_internalLayer->getPosition().y)));

	CCRect rect = CCRect(0, 0, 80, 80);
	CCPoint inputPos = ccp(center.x, center.y + (friendRequest ? -5.0f : 7.0f));

	CCScale9Sprite* inputBg = CCScale9Sprite::create("square02b_001.png", rect);
	inputBg->setOpacity(100);
	inputBg->setContentSize(CCSize(360, 60));
	m_internalLayer->addChild(inputBg, 1);
	inputBg->setPosition(inputPos);
	inputBg->setColor(ccc3(0, 0, 0));

	m_placeholder = friendRequest ? "[Optional Message]" : "Insert comment";

	m_commentInput = CCTextInputNode::create(360, 50, m_placeholder.c_str(), "Thonburi", 24, nullptr);
	m_commentInput->setProfanityFilter(false);
	m_internalLayer->addChild(m_commentInput, 20);
	m_commentInput->setDelegate(this);
	m_commentInput->setPosition(inputPos);
	m_commentInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,-!?:;)(/\\\"'`*=+-_%[]<>|@&^#{}%$~");
	m_commentInput->setCharLimit(m_charLimit);
	m_commentInput->getTextField()->setVisible(false);

	m_descText = TextArea::create("", "chatFont.fnt", 1.0f, 295.0f, ccp(0.5f, 0.5f), 20.0f, true);
	m_internalLayer->addChild(m_descText, 2);
	m_descText->setPosition(inputPos);

	m_charCountLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_charLimit)->getCString(), "chatFont.fnt");
	m_internalLayer->addChild(m_charCountLabel, 2);
	m_charCountLabel->setAnchorPoint(ccp(1.0f, 0.5f));
	m_charCountLabel->setPosition(center.x + 200.0f - 10.0f, halfHeight + center.y - 14.0f);

	updateDescText("");

	return true;
}

// 0x362580
void ShareCommentLayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -500, true);
}

// 0x362470
void ShareCommentLayer::onClose(CCObject* sender)
{
	m_commentInput->onClickTrackNode(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x3624d0
void ShareCommentLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x362a80
void ShareCommentLayer::onShare(CCObject* sender)
{
	if ((int)m_commentType == 2) {
		GameLevelManager::sharedState()->setUActionDelegate(this);
		if (GameLevelManager::sharedState()->uploadFriendRequest(m_id, m_commentText)) {
			m_uploadPopup = UploadActionPopup::create(this, "Sending...");
			m_uploadPopup->show();
			return;
		}
	} else if (m_commentText != "") {
		if (m_commentType == CommentType::Level)
			GameLevelManager::sharedState()->uploadLevelComment(m_id, m_commentText);
		else if (m_commentType == CommentType::Account)
			GameLevelManager::sharedState()->uploadAccountComment(m_commentText);
	}
	onClose(nullptr);
}

// 0x362f20
void ShareCommentLayer::updateDescText(const char* text)
{
	m_commentText = text;
	if (std::string(text) != "")
	{
		m_descText->setString(text);
		m_descText->colorAllCharactersTo(ccc3(255, 255, 255));
	}
	else
	{
		m_descText->setString(m_placeholder.c_str());
		m_descText->colorAllCharactersTo(ccc3(200, 200, 200));
	}
	updateCharCountLabel();
}

// 0x362df0
void ShareCommentLayer::updateCharCountLabel()
{
	int length = m_commentText.size();
	if ((float)m_charLimit * 0.7f > (float)length) {
		m_charCountLabel->setOpacity(125);
		m_charCountLabel->setColor(ccc3(0, 0, 0));
	} else if ((float)m_charLimit * 0.9f > (float)length) {
		m_charCountLabel->setOpacity(255);
		m_charCountLabel->setColor(ccc3(0, 0, 0));
	} else {
		m_charCountLabel->setOpacity(255);
		m_charCountLabel->setColor(ccc3(255, 0, 0));
	}
	m_charCountLabel->setString(CCString::createWithFormat("%i", m_charLimit - length)->getCString());
}

// 0x3629b0
void ShareCommentLayer::uploadActionFinished(int id, int type)
{
	if (m_id != id || !m_uploadPopup)
		return;
	m_uploadPopup->showSuccessMessage("Friend request sent!");
	m_actionFinished = true;
}

// 0x3628e0
void ShareCommentLayer::uploadActionFailed(int id, int type)
{
	if (m_id != id || !m_uploadPopup)
		return;
	m_uploadPopup->showFailMessage("Failed. Please try again later.");
}

// 0x362510
void ShareCommentLayer::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	if (m_uploadPopup == popup)
		m_uploadPopup = nullptr;
	if (m_actionFinished)
		onClose(nullptr);
}

// 0x3625e0
void ShareCommentLayer::textInputOpened(CCTextInputNode* input)
{
	m_descText->setString(input->getString().c_str());
}

// 0x363260
void ShareCommentLayer::textInputClosed(CCTextInputNode* input)
{
	std::string text = input->getString();
	m_commentText = text;
	updateDescText(text.c_str());
}

// 0x3631b0
void ShareCommentLayer::textChanged(CCTextInputNode* input)
{
	updateDescText(input->getString().c_str());
}
