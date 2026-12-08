#include "ShareCommentLayer.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x2342e0)
ShareCommentLayer::ShareCommentLayer()
{
	m_level = nullptr;
	m_descText = nullptr;
	m_commentInput = nullptr;
}

// 0x233520
ShareCommentLayer::~ShareCommentLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
	CC_SAFE_RELEASE(m_level);
}

// 0x2342e0
ShareCommentLayer* ShareCommentLayer::create(GJGameLevel* level)
{
	ShareCommentLayer* pRet = new ShareCommentLayer();
	if (pRet && pRet->init(level))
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

// 0x233c00
bool ShareCommentLayer::init(GJGameLevel* level)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio();

	m_level = level;
	m_level->retain();
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(400, 130));
	m_internalLayer->addChild(bg, -1);
	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 80.0f);
	bg->setPosition(center);

	CCLabelBMFont* title = CCLabelBMFont::create("Add Comment", "bigFont.fnt");
	title->setPosition(ccp(center.x, center.y + 65.0f - 16.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.6f);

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

	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(center.x, center.y - 65.0f + 22.0f + m_internalLayer->getPosition().y)));

	CCPoint inputPos = ccp(center.x, center.y + 7.0f);

	CCScale9Sprite* inputBg = CCScale9Sprite::create("square02b_001.png", CCRect(0, 0, 80, 80));
	inputBg->setOpacity(100);
	inputBg->setContentSize(CCSize(360, 60));
	m_internalLayer->addChild(inputBg, 1);
	inputBg->setPosition(inputPos);
	inputBg->setColor(ccc3(0, 0, 0));

	m_commentInput = CCTextInputNode::create(360, 50, "Insert comment", "Thonburi", 24, nullptr);
	m_commentInput->setProfanityFilter(false);
	m_internalLayer->addChild(m_commentInput, 20);
	m_commentInput->setDelegate(this);
	m_commentInput->setPosition(inputPos);
	m_commentInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,-!?:)(/");
	m_commentInput->setCharLimit(100);
	m_commentInput->getTextField()->setVisible(false);

	m_descText = TextArea::create("", 300.0f, 0, ccp(0.5f, 0.5f), "chatFont.fnt");
	m_internalLayer->addChild(m_descText, 2);
	m_descText->setPosition(inputPos);

	updateDescText("");

	return true;
}

// 0x233410
void ShareCommentLayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, -2147483645, true);
}

// 0x233380
void ShareCommentLayer::onClose(CCObject* sender)
{
	m_commentInput->onClickTrackNode(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x2333e0
void ShareCommentLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x2336e0
void ShareCommentLayer::onShare(CCObject* sender)
{
	if (m_commentText != "")
		GameLevelManager::sharedState()->uploadComment(m_level->getLevelID(), m_commentText);
	onClose(nullptr);
}

// 0x2338a0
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
		m_descText->setString("Insert comment");
		m_descText->colorAllCharactersTo(ccc3(200, 200, 200));
	}
}

// 0x233470
void ShareCommentLayer::textInputOpened(CCTextInputNode* input)
{
	m_descText->setString(input->getString().c_str());
}

// 0x233b50
void ShareCommentLayer::textInputClosed(CCTextInputNode* input)
{
	std::string text = input->getString();
	m_commentText = text;
	updateDescText(text.c_str());
}

// 0x233aa0
void ShareCommentLayer::textChanged(CCTextInputNode* input)
{
	updateDescText(input->getString().c_str());
}
