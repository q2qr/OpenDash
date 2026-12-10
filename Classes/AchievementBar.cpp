#include "AchievementBar.h"
#include "AchievementNotifier.h"
#include "GameLevelManager.h"
#include "GameManager.h"
#include "SimplePlayer.h"
#include "TextArea.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create @0x22bcb0
AchievementBar::AchievementBar()
{
	m_layerColor = nullptr;
	m_screenOffset = 0.0f;
	m_targetScene = nullptr;
}

// @0x22aa60
AchievementBar::~AchievementBar()
{
}

// @0x22bcb0
AchievementBar* AchievementBar::create(char const* title, char const* description, char const* icon)
{
	AchievementBar* pRet = new AchievementBar();
	if (pRet && pRet->init(title, description, icon))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// @0x22aae0
bool AchievementBar::init(char const* title, char const* description, char const* icon)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	// m_screenOffset is still 0 here, so the layer has zero height
	m_layerColor = CCLayerColor::create(ccc4(0, 0, 0, 0), winSize.width, m_screenOffset);
	addChild(m_layerColor);
	m_layerColor->setPosition(ccp(0.0f, CCDirector::sharedDirector()->getScreenTop() + 2.0f));

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setContentSize(CCSize(300.0f, 70.0f));
	m_layerColor->addChild(bg, 1);
	bg->setPosition(ccp(winSize.width * 0.5f, 35.0f));

	CCPoint iconPos = ccp(40.0f, 35.0f);
	CCSprite* colorSprite = CCSprite::createWithSpriteFrameName("playerSquare_001.png");

	CCNode* iconNode = nullptr;
	char const* desc = nullptr;
	bool hasIcon = false;

	if (icon)
	{
		// the binary inlines the same split loop as splitToCCArray here
		CCArray* parts = splitToCCArray(icon, "_");
		if (parts->count() > 1)
		{
			hasIcon = true;
			char const* type = static_cast<CCString*>(parts->objectAtIndex(0))->getCString();
			int idx = static_cast<CCString*>(parts->objectAtIndex(1))->intValue();

			if (std::string(type) == "color" || std::string(type) == "color2")
			{
				colorSprite->setColor(GameManager::sharedState()->colorForIdx(idx - 1));
				iconNode = colorSprite;
				desc = "Unlocked new Color!";
			}
			else if (std::string(type) == "special")
			{
				// 2.011
				iconNode = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("player_special_%02d_001.png", idx)->getCString());
				desc = "Unlocked new Trail!";
			}
			else
			{
				char const* typeName;
				IconType iconType;
				if (std::string(type).compare("ship") == 0) {
					typeName = "Ship";
					iconType = IconType::Ship;
				}
				else if (std::string(type).compare("ball") == 0) {
					typeName = "Ball";
					iconType = IconType::Ball;
				}
				else if (std::string(type).compare("bird") == 0) {
					typeName = "UFO";
					iconType = IconType::UFO;
				}
				else if (std::string(type).compare("dart") == 0) {
					typeName = "Wave";
					iconType = IconType::Dart;
				}
				else if (std::string(type).compare("robot") == 0) {
					typeName = "Robot";
					iconType = IconType::Robot;
				}

				else {
					typeName = "Icon";
					iconType = IconType::Cube;
				}

				desc = CCString::createWithFormat("Unlocked new %s!", typeName)->getCString();
				SimplePlayer* player = SimplePlayer::create(1);
				player->updatePlayerFrame(idx, iconType);
				player->setColor(ccc3(175, 175, 175));
				player->setSecondColor(ccc3(255, 255, 255));
				iconNode = player;
			}
		}
	}

	if (!hasIcon)
	{
		CCSprite* gkIcon = CCSprite::create("gk-icon.png");
		gkIcon->setColor(ccc3(0, 0, 0));
		gkIcon->setOpacity(100);
		iconNode = gkIcon;
	}

	iconNode->setPosition(iconPos);
	m_layerColor->addChild(iconNode, 3);

	CCNode* textNode = CCNode::create();
	m_layerColor->addChild(textNode, 2);

	CCLabelBMFont* titleLabel = CCLabelBMFont::create(title, "bigFont.fnt");
	textNode->addChild(titleLabel);
	titleLabel->setAnchorPoint(ccp(0.0f, 0.5f));
	titleLabel->setScale(0.7f);
	if (titleLabel->getContentSize().width > 200.0f)
		titleLabel->setScale(200.0f / titleLabel->getContentSize().width);
	titleLabel->setScale(MIN(0.7f, titleLabel->getScale()));

	if (!desc)
		desc = description;

	TextArea* textArea = TextArea::create(desc, "chatFont.fnt", 1.0f, 200.0f, ccp(0.0f, 1.0f), 20.0f, false);
	textNode->addChild(textArea);
	textArea->setAnchorPoint(ccp(0.0f, 0.5f));
	textArea->setPosition(ccp(0.0f, 5.0f));
	textArea->setLineSpace(16.0f);

	float titleHeight = titleLabel->getContentSize().height;
	float textHeight = textArea->getContentSize().height + 17.0f;
	float halfHeight = (titleHeight + textHeight) * 0.5f;
	// the binary builds throwaway ccp(0, 1) / ccp(0, -1) temporaries and adds their x/y
	// components in; folded here with the same evaluation order
	titleLabel->setPosition(ccp(0.0f, halfHeight - titleHeight * 0.5f + 1.0f + 2.0f));
	textArea->setPosition(ccp(1.0f, 15.0f - (halfHeight - textHeight * 0.5f) - 1.0f - 1.0f));

	colorSprite->setScale(1.0f);
	iconNode->setScale(1.0f);

	// binary reads CCSprite::m_obRect.size.width (0x138) of playerSquare_001, whatever the icon is
	float iconWidth = colorSprite->getTextureRect().size.width * colorSprite->getScale();
	float width = MAX(titleLabel->getContentSize().width * titleLabel->getScale(), textArea->getSizeWidth()) + 5.0f;

	iconNode->setPosition(ccp(winSize.width * 0.5f - (width + iconWidth * 0.5f + 30.0f) * 0.5f + iconWidth * 0.5f, 35.0f));
	textNode->setPosition(ccp(iconNode->getPosition().x + 30.0f, 35.0f));

	m_screenOffset = 74.0f;
	return true;
}

// @0x22bd70
void AchievementBar::show()
{
	CCDirector* director = CCDirector::sharedDirector();
	CCNode* scene = m_targetScene;
	if (!scene)
		scene = director->getRunningScene();
	scene->addChild(this, 1000);


	CCEaseInOut* moveIn = CCEaseInOut::create(CCMoveBy::create(1.0f, ccp(0.0f, -m_screenOffset)), 2.0f);
	CCDelayTime* delay = CCDelayTime::create(1.5f);
	CCEaseInOut* moveOut = CCEaseInOut::create(CCMoveBy::create(1.0f, ccp(0.0f, m_screenOffset)), 2.0f);
	CCCallFunc* finished = CCCallFunc::create(AchievementNotifier::sharedState(), callfunc_selector(AchievementNotifier::achievementDisplayFinished));
	m_layerColor->runAction(CCSequence::create(moveIn, delay, moveOut, finished, NULL));
}
