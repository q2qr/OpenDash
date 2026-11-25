#include "CommentCell.h"
#include "GJComment.h"
#include "GameLevelManager.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "LikeItemLayer.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

CommentCell::CommentCell(const char* identifier, float width, float height)
	: CCTableViewCell(identifier, width, height)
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

	std::string userName = GameLevelManager::sharedState()->userNameForID(CCString::createWithFormat("%i", m_comment->getUserID())->getCString());
	CCLabelBMFont* nameLabel = CCLabelBMFont::create(userName.c_str(), "goldFont.fnt");
	m_mainLayer->addChild(nameLabel);

	if (nameLabel->getContentSize().width > 100.0f)
		nameLabel->setScale(MIN(1.0f, 100.0f / nameLabel->getContentSize().width));
	nameLabel->setScale(MIN(nameLabel->getScale(), 0.7f));
	nameLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	nameLabel->setPosition(ccp(10.0f, m_height - 18.0f));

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

	TextArea* textArea = TextArea::create(text.c_str(), (m_width - 10.0f - 40.0f) / scale, 0, ccp(0.0f, 1.0f), "chatFont.fnt");
	m_mainLayer->addChild(textArea);
	textArea->setAnchorPoint(ccp(0.0f, 0.5f));
	textArea->setPosition(ccp(10.0f, m_height * 0.5f - 1.0f));
	textArea->setScale(scale);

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

	CCMenu* menu = CCMenu::create();
	m_mainLayer->addChild(menu);

	CCPoint likePos = m_likeSprite->getPosition();
	// the binary resets the sprite to a file-static CCPoint in .bss (0x75fa5c) with no initializer found, i.e. (0, 0)
	m_likeSprite->setPosition(CCPointZero);
	CCMenuItemSpriteExtra* likeBtn = CCMenuItemSpriteExtra::create(m_likeSprite, nullptr, this, menu_selector(CommentCell::onLike));
	likeBtn->setSizeMult(2.0f);
	menu->addChild(likeBtn);
	likeBtn->setPosition(menu->convertToNodeSpace(likePos));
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

void CommentCell::onLike(CCObject*)
{
	if (!m_comment)
		return;
	if (GameLevelManager::sharedState()->hasLikedItem(LikeItemType::Comment, m_comment->getCommentID()))
		return;
	LikeItemLayer* layer = LikeItemLayer::create(LikeItemType::Comment, m_comment->getCommentID());
	layer->setDelegate(this);
	layer->show();
}
