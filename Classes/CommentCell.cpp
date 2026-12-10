#include "CommentCell.h"
#include "GJComment.h"
#include "GJGameLevel.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "TextArea.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "LikeItemLayer.h"
#include "GJAccountManager.h"
#include "ProfilePage.h"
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

	m_accountComment = m_comment->getLevelID() == 0 ? m_comment->getAccountID() > 0 : false;

	m_mainLayer->removeAllChildrenWithCleanup(true);

	if (m_comment->getDeleted())
		return;

	CCMenu* menu = CCMenu::create();
	m_mainLayer->addChild(menu);

	std::string userName = GameLevelManager::sharedState()->userNameForUserID(m_comment->getUserID());
	if (m_accountComment) {
		int userID = GameLevelManager::sharedState()->userIDForAccountID(m_comment->getAccountID());
		userName = GameLevelManager::sharedState()->userNameForUserID(userID);
	}
	m_comment->setUserName(userName);

	int accountID = m_comment->getAccountID();
	if (!m_accountComment && accountID == 0) {
		accountID = GameLevelManager::sharedState()->accountIDForUserID(m_comment->getUserID());
		m_comment->setAccountID(accountID);
	}

	bool isRobTop = m_comment->getAccountID() == 71;

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(userName.c_str(), "goldFont.fnt");
	nameLabel->limitLabelWidth(100.0f, 0.7f, 0.0f);
	if (accountID && !isRobTop && !m_accountComment) {
		CCMenuItemSpriteExtra* nameBtn = CCMenuItemSpriteExtra::create(nameLabel, nullptr, this, menu_selector(CommentCell::onViewProfile));
		menu->addChild(nameBtn);
		nameBtn->setPosition(menu->convertToNodeSpace(ccp(nameLabel->getContentSize().width * 0.5f * nameLabel->getScale() + 10.0f, m_height - 18.0f)));
	} else {
		m_mainLayer->addChild(nameLabel);
		nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));
		nameLabel->setPosition(ccp(10.0f, m_height - 18.0f));
		if (!isRobTop && !m_accountComment)
			nameLabel->setColor(ccc3(90, 255, 255));
	}

	CCPoint center = ccp(m_width * 0.5f, m_height * 0.5f);
	CCScale9Sprite* bg = CCScale9Sprite::create("square02b_001.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setContentSize(CCSize(m_width - 10.0f, m_height - 12.0f));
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

	// account comments allow longer text before they get scaled down
	unsigned int maxLength = m_accountComment ? 140 : 100;
	float minLength = m_accountComment ? 70.0f : 50.0f;
	unsigned int length = text.size() > maxLength ? maxLength : text.size();
	float scale = 1.0f;
	if ((float)length > minLength)
		scale = 0.7f + (float)(maxLength - length) / (float)maxLength * 0.3f;

	if (m_comment->getIsHidden())
		text.assign("<cy>Comment flagged as spam</c>", 31);

	bool isHidden = m_comment->getIsHidden();
	TextArea* textArea = TextArea::create(text.c_str(), "chatFont.fnt", 1.0f, (m_width - 10.0f - 45.0f) / scale, ccp(0.0f, 1.0f), 20.0f, !isHidden);
	m_mainLayer->addChild(textArea);
	textArea->setAnchorPoint(ccp(0.0f, 0.5f));
	textArea->setPosition(ccp(10.0f, 0.5f * m_height));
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
		menu->setPosition(ccp(m_width - 0.5f * showSpr->getContentSize().width - 9.0f, m_height * 0.5f));
		return;
	}

	m_likeSprite = CCSprite::createWithSpriteFrameName("GJ_likesIcon_001.png");
	m_likeSprite->setPosition(ccp(m_width - 35.0f - (m_accountComment ? 12.0f : 0.0f), m_height - 20.0f));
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
	m_likeLabel->limitLabelWidth(m_accountComment ? 28.0f : 20.0f, 0.4f, 0.0f);
	m_likeSprite->setPosition(m_likeSprite->getPosition() + ccp(0.0f, 2.0f));

	CCPoint likePos = m_likeSprite->getPosition();
	// the binary resets the sprite to a file-static CCPoint in .bss with no initializer found, i.e. (0, 0)
	m_likeSprite->setPosition(CCPointZero);
	CCMenuItemSpriteExtra* likeBtn = CCMenuItemSpriteExtra::create(m_likeSprite, nullptr, this, menu_selector(CommentCell::onLike));
	likeBtn->setSizeMult(2.0f);
	menu->addChild(likeBtn);
	likeBtn->setPosition(menu->convertToNodeSpace(m_mainLayer->convertToWorldSpace(likePos)));

	// own comments, comments on own account, or (not RobTop's) comments on the player's own saved level can be deleted
	GJGameLevel* level = GameLevelManager::sharedState()->getSavedLevel(m_comment->getLevelID());
	bool canDelete = false;
	if (m_accountComment && m_comment->getAccountID() == GJAccountManager::sharedState()->getAccountID())
		canDelete = true;
	else if (GameManager::sharedState()->getPlayerUserID() > 0 && GameManager::sharedState()->getPlayerUserID() == m_comment->getUserID())
		canDelete = true;
	else if (!isRobTop && level && GameManager::sharedState()->getPlayerUserID() == level->getUserID() && GameManager::sharedState()->getPlayerUserID() > 0)
		canDelete = true;
	if (canDelete) {
		CCSprite* deleteSpr = CCSprite::createWithSpriteFrameName("GJ_deleteIcon_001.png");
		deleteSpr->setScale(0.75f);
		CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(CommentCell::onConfirmDelete));
		deleteBtn->setSizeMult(2.0f);
		menu->addChild(deleteBtn);
		deleteBtn->setPosition(likeBtn->getPosition() + ccp(-24.0f, -1.0f));
	}

	if (m_comment->getCommentDate().size() != 0) {
		CCLabelBMFont* dateLabel = CCLabelBMFont::create(CCString::createWithFormat("%s ago", m_comment->getCommentDate().c_str())->getCString(), "chatFont.fnt");
		m_mainLayer->addChild(dateLabel, 1);
		dateLabel->setAnchorPoint(ccp(1.0f, 0.5f));
		dateLabel->setScale(0.5f);
		dateLabel->setColor(ccc3(0, 0, 0));
		dateLabel->setOpacity(125);
		dateLabel->setPosition(ccp(m_width - 11.0f, 14.0f));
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
	LikeItemType type = m_accountComment ? LikeItemType::AccountComment : LikeItemType::Comment;
	if (!m_comment)
		return;
	if (GameLevelManager::sharedState()->hasLikedItemFullCheck(type, m_comment->getCommentID(), m_comment->getAccountID()))
		return;
	if (m_comment->getUserID() == GameManager::sharedState()->getPlayerUserID())
		return;
	if (m_comment->getAccountID() != 0 && m_comment->getAccountID() == GJAccountManager::sharedState()->getAccountID())
		return;
	LikeItemLayer* layer = LikeItemLayer::create(type, m_comment->getCommentID(), m_comment->getAccountID());
	layer->setDelegate(this);
	layer->show();
}

void CommentCell::onViewProfile(CCObject* sender)
{
	if (!m_comment)
		return;
	ProfilePage::create(m_comment->getAccountID(), false)->show();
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
	if (m_accountComment)
		GameLevelManager::sharedState()->deleteAccountComment(m_comment->getCommentID());
	else
		GameLevelManager::sharedState()->deleteLevelComment(m_comment->getLevelID(), m_comment->getCommentID());
	m_comment->setDeleted(true);
	loadFromComment(m_comment);
}

void CommentCell::onUndelete()
{
	if (!m_comment)
		return;
	m_comment->setDeleted(false);
	loadFromComment(m_comment);
}

void CommentCell::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (layer->getTag() == 0 && button2Clicked)
		onDelete();
}
