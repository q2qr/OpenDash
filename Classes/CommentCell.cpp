#include "CommentCell.h"
#include "LevelBrowserLayer.h"
#include "GJSearchObject.h"
#include "GJComment.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "TextArea.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "LikeItemLayer.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

CommentCell::CommentCell(const char* identifier, float width, float height)
	: TableViewCell(identifier, width, height)
{
	init();
}

CommentCell::~CommentCell()
{
	CC_SAFE_RELEASE(m_comment);
}

bool CommentCell::init()
{
	m_likeSprite = nullptr;
	m_likeLabel = nullptr;
	m_comment = nullptr;
	return true;
}

void CommentCell::draw()
{
	CCSize size(m_width, m_height);

	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);

	ccDrawLine(ccp(1.0f, size.height), ccp(size.width - 1.0f, size.height));
	ccDrawLine(ccp(1.0f, 0.0f), ccp(size.width - 1.0f, 0.0f));
}

void CommentCell::loadFromComment(GJComment* comment)
{
	m_backgroundLayer->setOpacity(255);

	if (m_comment)
		m_comment->release();
	m_comment = comment;
	comment->retain();

	m_mainLayer->removeAllChildrenWithCleanup(true);

	// deleted comments (onDelete sets the ID to -1) leave an empty cell
	if (m_comment->getCommentID() == -1)
		return;

	std::string userName = GameLevelManager::sharedState()->userNameForID(m_comment->getUserID());
	int accountID = GameLevelManager::sharedState()->accountIDForID(m_comment->getUserID());
	m_comment->setUserName(userName);
	m_comment->setAccountID(accountID);

	bool isRobTop = false;
	if ((m_comment->getUserID() == 13 || m_comment->getUserID() == 16) && std::string(userName) == std::string("RobTop"))
		isRobTop = true;
	else if (std::string(userName) == std::string("RobTop"))
		isRobTop = m_comment->getAccountID() > 0;

	CCMenu* menu = CCMenu::create();
	m_mainLayer->addChild(menu);

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(userName.c_str(), "goldFont.fnt");
	nameLabel->limitLabelWidth(100.0f, 0.7f, 0.0f);
	if (accountID && !isRobTop) {
		CCMenuItemSpriteExtra* nameBtn = CCMenuItemSpriteExtra::create(nameLabel, nullptr, this, menu_selector(CommentCell::onConfirmMore));
		menu->addChild(nameBtn);
		nameBtn->setPosition(menu->convertToNodeSpace(ccp(nameLabel->getContentSize().width * 0.5f * nameLabel->getScale() + 10.0f, m_height - 18.0f)));
	} else {
		m_mainLayer->addChild(nameLabel);
		nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));
		nameLabel->setPosition(ccp(10.0f, m_height - 18.0f));
		if (!isRobTop)
			nameLabel->setColor(ccc3(90, 255, 255));
	}

	CCPoint center = ccp(m_width * 0.5f, m_height * 0.5f);
	CCScale9Sprite* bg = CCScale9Sprite::create("square02b_001.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setContentSize(CCSize(m_width - 10.0f, m_height - 14.0f));
	m_mainLayer->addChild(bg, -1);
	bg->setPosition(center);
	bg->setColor(ccc3(130, 64, 33));
	bg->setOpacity(100);

	// strip the 0xA0 bytes out of the comment text
	std::string text = m_comment->getComment().c_str();
	std::string from = "\xa0";
	std::string to = "";
	size_t pos = 0;
	while ((pos = text.find(from.c_str(), pos, from.size())) != std::string::npos) {
		text.replace(pos, from.size(), to.c_str(), to.size());
		pos += to.size();
	}

	float scale = 1.0f;
	if (text.size() > 69)
		scale = 0.7f + (100 - text.size()) / 30.0f * 0.3f;

	if (m_comment->getIsHidden())
		text.assign("<cy>Comment flagged as spam</c>", 31);

	TextArea* textArea = TextArea::create(text.c_str(), (m_width - 10.0f - 40.0f) / scale, 0, ccp(0.0f, 1.0f), "chatFont.fnt");
	m_mainLayer->addChild(textArea);
	textArea->setAnchorPoint(ccp(0.0f, 0.5f));
	textArea->setPosition(ccp(10.0f, m_height * 0.5f - 1.0f));
	textArea->setScale(scale);

	if (isRobTop) {
		textArea->colorAllCharactersTo(ccc3(50, 255, 255));
	} else {
		GJGameLevel* level = GameLevelManager::sharedState()->getSavedLevel(m_comment->getLevelID());
		if (level && level->getUserID() == m_comment->getUserID())
			textArea->colorAllCharactersTo(ccc3(255, 255, 75));
	}

	if (m_comment->getIsHidden()) {
		ButtonSprite* showSpr = ButtonSprite::create("Show", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.0f);
		CCMenuItemSpriteExtra* showBtn = CCMenuItemSpriteExtra::create(showSpr, nullptr, this, menu_selector(CommentCell::onUnhide));
		showBtn->setSizeMult(2.0f);
		menu->addChild(showBtn);
		menu->setPosition(ccp(m_width - showSpr->getContentSize().width * 0.5f - 9.0f, m_height * 0.5f));
		return;
	}

	m_likeSprite = CCSprite::createWithSpriteFrameName("GJ_likesIcon_001.png");
	m_likeSprite->setPosition(ccp(m_width - 35.0f, m_height - 20.0f));
	m_likeSprite->setScale(0.8f);

	int likes = m_comment->getLikes() - m_comment->getDislikes();
	if (likes < 0)
		m_likeSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_dislikesIcon_001.png"));
	else
		m_likeSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_likesIcon_001.png"));

	m_likeLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", likes)->getCString(), "bigFont.fnt");
	m_mainLayer->addChild(m_likeLabel);
	m_likeLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	m_likeLabel->setPosition(m_likeSprite->getPosition() + ccp(12.0f, 0.0f));
	m_likeLabel->setScale(0.4f);
	m_likeSprite->setPosition(m_likeSprite->getPosition() + ccp(0.0f, 2.0f));

	CCPoint likePos = m_likeSprite->getPosition();
	// the binary resets the sprite to a file-static CCPoint in .bss (0x75fa5c) with no initializer found, i.e. (0, 0)
	m_likeSprite->setPosition(CCPointZero);
	CCMenuItemSpriteExtra* likeBtn = CCMenuItemSpriteExtra::create(m_likeSprite, nullptr, this, menu_selector(CommentCell::onLike));
	likeBtn->setSizeMult(2.0f);
	menu->addChild(likeBtn);
	likeBtn->setPosition(menu->convertToNodeSpace(m_mainLayer->convertToWorldSpace(likePos)));

	// the owner of the (saved) level may also delete comments on it
	GJGameLevel* level = GameLevelManager::sharedState()->getSavedLevel(m_comment->getLevelID());
	if (GameManager::sharedState()->getPlayerUserID() == m_comment->getUserID()
		|| (!isRobTop && level && GameManager::sharedState()->getPlayerUserID() == level->getUserID())) {
		CCSprite* deleteSpr = CCSprite::createWithSpriteFrameName("GJ_deleteIcon_001.png");
		deleteSpr->setScale(0.75f);
		CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(CommentCell::onConfirmDelete));
		deleteBtn->setSizeMult(2.0f);
		menu->addChild(deleteBtn);
		deleteBtn->setPosition(likeBtn->getPosition() + ccp(-24.0f, -1.0f));
	}
}

void CommentCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
}

void CommentCell::updateLabelValues()
{
	int likes = m_comment->getLikes() - m_comment->getDislikes();
	m_likeLabel->setString(CCString::createWithFormat("%i", likes)->getCString());
	if (likes < 0)
		m_likeSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_dislikesIcon_001.png"));
	else
		m_likeSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("GJ_likesIcon_001.png"));
}

void CommentCell::incrementLikes()
{
	m_comment->setLikes(m_comment->getLikes() + 1);
	updateLabelValues();
}

void CommentCell::incrementDislikes()
{
	m_comment->setDislikes(m_comment->getDislikes() + 1);
	updateLabelValues();
}

void CommentCell::likedItem(LikeItemType type, int itemID, bool like)
{
	if (!m_comment || m_comment->getCommentID() != itemID)
		return;
	if (like)
		incrementLikes();
	else
		incrementDislikes();
}

void CommentCell::onLike(CCObject* sender)
{
	if (!m_comment)
		return;
	if (GameLevelManager::sharedState()->hasLikedItem(LikeItemType::Comment, m_comment->getCommentID()))
		return;
	if (m_comment->getUserID() == GameManager::sharedState()->getPlayerUserID())
		return;
	// 0x1b4dc1
	LikeItemLayer* layer = LikeItemLayer::create(LikeItemType::Comment, m_comment->getCommentID());
	layer->setDelegate(this);
	layer->show();
}

void CommentCell::onUnhide(CCObject* sender)
{
	m_comment->setIsHidden(false);
	loadFromComment(m_comment);
}

void CommentCell::onConfirmDelete(CCObject* sender)
{
	if (!m_comment)
		return;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Delete Comment", "Are you sure you want to <cr>delete</c> this comment?", "NO", "YES", 300.0f);
	alert->setTag(0);
	alert->show();
}

void CommentCell::onDelete()
{
	if (!m_comment)
		return;
	GameLevelManager::sharedState()->deleteComment(m_comment->getLevelID(), m_comment->getCommentID());
	m_comment->setCommentID(-1);
	loadFromComment(m_comment);
}

void CommentCell::onConfirmMore(CCObject* sender)
{
	if (!m_comment)
		return;
	FLAlertLayer* alert = FLAlertLayer::create(this, "More", CCString::createWithFormat("View levels created by <cg>%s</c>?", m_comment->getUserName().c_str())->getCString(), "NO", "YES", 300.0f);
	alert->setTag(1);
	alert->show();
}

void CommentCell::onMore()
{
	if (!m_comment)
		return;
	GJSearchObject* search = GJSearchObject::create((SearchType)5, CCString::createWithFormat("%i", m_comment->getUserID())->getCString());
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, LevelBrowserLayer::scene(search)));
}

void CommentCell::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (layer->getTag() == 0 && button2Clicked)
		onDelete();
	else if (layer->getTag() == 1 && button2Clicked)
		onMore();
}
