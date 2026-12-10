#include "AchievementCell.h"
#include "AchievementManager.h"
#include "GameManager.h"
#include "SimplePlayer.h"
#include "TextArea.h"
#include <string>
USING_NS_CC;

AchievementCell::AchievementCell(const char* identifier, float width, float height)
	: TableViewCell(identifier, width, height)
{
	init();
}

bool AchievementCell::init()
{
	return true;
}

void AchievementCell::draw()
{
	CCSize size(m_width, m_height);

	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);

	ccDrawLine(ccp(1.0f, size.height), ccp(size.width - 1.0f, size.height));
	ccDrawLine(ccp(1.0f, 0.0f), ccp(size.width - 1.0f, 0.0f));
}

void AchievementCell::loadFromDict(CCDictionary* dict)
{
	m_backgroundLayer->setOpacity(255);
	m_mainLayer->removeAllChildrenWithCleanup(true);

	const char* identifier = static_cast<CCString*>(dict->objectForKey("identifier"))->getCString();
	bool earned = AchievementManager::sharedState()->isAchievementEarned(identifier);

	CCSprite* icon = NULL;
	bool hasIcon = false;

	if (dict->objectForKey("icon")) {
		std::string iconStr = static_cast<CCString*>(dict->objectForKey("icon"))->getCString();

		// split the icon string ("<type>_<id>") on '_'
		CCArray* parts = CCArray::create();
		size_t length = iconStr.size();
		size_t start = 0;
		size_t found = iconStr.find("_");
		while (true) {
			std::string part = iconStr.substr(start, found - start);
			if (part.size() != 0 || length != start)
				parts->addObject(CCString::create(std::string(part.c_str())));
			if (found == std::string::npos)
				break;
			start = found + 1;
			found = iconStr.find("_", start);
		}

		if (parts->count() > 1) {
			const char* iconType = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			int iconID = static_cast<CCString*>(parts->objectAtIndex(1))->intValue();

			bool isColor = std::string(iconType) == "color";
			if (!isColor)
				isColor = std::string(iconType) == "color2";

			if (isColor) {
				icon = CCSprite::createWithSpriteFrameName("playerSquare_001.png");
				icon->setColor(GameManager::sharedState()->colorForIdx(iconID - 1));

				if (!earned) {
					CCSprite* lock = CCSprite::createWithSpriteFrameName("GJ_lockGray_001.png");
					icon->addChild(lock);
					lock->setPosition(ccp(icon->getTextureRect().size.width * 0.5f, icon->getTextureRect().size.height * 0.5f));
				}
			}
			else if (std::string(iconType) == "special") {
				// 2.011: trails show their streak sprite
				icon = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("player_special_%02d_001.png", iconID)->getCString());
				if (!earned) {
					CCSprite* lock = CCSprite::createWithSpriteFrameName("GJ_lockGray_001.png");
					icon->addChild(lock);
					lock->setPosition(ccp(icon->getTextureRect().size.width * 0.5f, icon->getTextureRect().size.height * 0.5f));
				}
			}
			else if (!earned) {
				icon = CCSprite::createWithSpriteFrameName("playerSquare_001.png");
				CCSprite* lock = CCSprite::createWithSpriteFrameName("GJ_lock_001.png");
				icon->addChild(lock);
				lock->setPosition(ccp(icon->getTextureRect().size.width * 0.5f, icon->getTextureRect().size.height * 0.5f));
				icon->setColor(ccc3(175, 175, 175));
			}
			else {
				int type;
				if (std::string(iconType) == "ship")
					type = 1;
				else if (std::string(iconType) == "ball")
					type = 2;
				else if (std::string(iconType) == "bird")
					type = 3;
				else if (std::string(iconType) == "dart")
					type = 4;
				else
					type = std::string(iconType) == "robot" ? 5 : 0;


				SimplePlayer* player = SimplePlayer::create(1);
				player->updatePlayerFrame(iconID, static_cast<IconType>(type));
				player->setColor(ccc3(175, 175, 175));
				player->setSecondColor(ccc3(255, 255, 255));
				icon = player;
			}
		}
		else {
			hasIcon = true;
		}
	}

	if (!icon) {
		icon = CCSprite::create("gk-icon.png");
		if (!earned) {
			if (hasIcon)
				icon->setColor(ccc3(0, 0, 0));
			else
				icon->setColor(ccc3(75, 75, 75));
			icon->setOpacity(100);
		}
	}

	icon->setPosition(ccp(35.0f, 0.5f * m_height));
	m_mainLayer->addChild(icon);
	icon->setScale(1.0f);

	CCNode* textNode = CCNode::create();
	m_mainLayer->addChild(textNode);
	textNode->setPosition(ccp(icon->getPosition().x + 32.0f, 0.5f * m_height));

	CCLabelBMFont* title = CCLabelBMFont::create(static_cast<CCString*>(dict->objectForKey("title"))->getCString(), "goldFont.fnt");
	textNode->addChild(title);
	title->setAnchorPoint(ccp(0.0f, 0.5f));
	title->setScale(0.7f);
	if (title->getContentSize().width > 200.0f)
		title->setScale(200.0f / title->getContentSize().width);
	title->setScale(MIN(0.7f, title->getScale()));

	std::string description;
	if (earned)
		description = dict->valueForKey("achievedDescription")->getCString();
	else
		description = dict->valueForKey("unachievedDescription")->getCString();

	TextArea* descArea = TextArea::create(" ", "chatFont.fnt", 1.0f, 190.0f, ccp(0.0f, 1.0f), 20.0f, false);
	textNode->addChild(descArea);
	descArea->setAnchorPoint(ccp(0.0f, 0.5f));
	descArea->setPosition(ccp(0.0f, 5.0f));
	descArea->setLineSpace(16.0f);
	descArea->setString(description.c_str());

	float titleHeight = title->getContentSize().height;
	float descHeight = descArea->getContentSize().height + 17.0f;
	float totalHeight = (titleHeight + descHeight) * 0.5f;

	title->setPosition(ccp(0.0f, 3.0f + (totalHeight - titleHeight * 0.5f) + 2.0f));
	descArea->setPosition(ccp(0.0f, 16.0f - (totalHeight - descHeight * 0.5f) - 2.0f));

	int percent = AchievementManager::sharedState()->percentForAchievement(identifier);
	if (percent != 100 && percent != 0 && !earned) {
		CCLabelBMFont* percentLabel = CCLabelBMFont::create(CCString::createWithFormat("%i%%", percent)->getCString(), "goldFont.fnt");
		m_mainLayer->addChild(percentLabel, 10);
		percentLabel->setScale(0.6f);
		percentLabel->setPosition(icon->getPosition() + ccp(0.0f, -25.0f));
	}
	else if (earned) {
		CCSprite* completed = CCSprite::createWithSpriteFrameName("GJ_completesIcon_001.png");
		completed->setAnchorPoint(ccp(0.0f, 0.5f));
		m_mainLayer->addChild(completed);
		completed->setScale(0.8f);
		completed->setPosition(ccp(m_width - 40.0f, 0.5f * m_height));
	}
}

void AchievementCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
}
