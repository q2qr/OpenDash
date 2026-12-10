#include "ShareLevelLayer.h"
#include "ShareLevelSettingsLayer.h"
#include "UploadPopup.h"
#include "GJGameLevel.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "ButtonSprite.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x2f21c0)
ShareLevelLayer::ShareLevelLayer()
{
	m_level = nullptr;
	m_stars = 0;
	m_starButtons = nullptr;
}

// 0x2f06b0
ShareLevelLayer::~ShareLevelLayer()
{
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_starButtons);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x2f21c0
ShareLevelLayer* ShareLevelLayer::create(GJGameLevel* level)
{
	ShareLevelLayer* pRet = new ShareLevelLayer();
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

// 0x2f1310
bool ShareLevelLayer::init(GJGameLevel* level)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);

	m_level = level;
	m_level->retain();
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(420, 300));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "goldFont.fnt");
	m_internalLayer->addChild(nameLabel);
	nameLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 150.0f - 20.0f));

	TextArea* nameInfo = TextArea::create("<cy>You can't change the name once it's shared.</c>", "chatFont.fnt", 1.0f, 400.0f, ccp(0.5f, 1.0f), 20.0f, false);
	m_internalLayer->addChild(nameInfo);
	nameInfo->setPosition(nameLabel->getPosition() + ccp(0, -20));
	nameInfo->setScale(0.8f);

	CCPoint descPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 60.0f);

	CCScale9Sprite* descBg = CCScale9Sprite::create("square02b_001.png", CCRect(0, 0, 80, 80));
	descBg->setContentSize(CCSize(380, 50));
	m_internalLayer->addChild(descBg, -1);
	descBg->setPosition(descPos);
	descBg->setColor(ccc3(130, 64, 33));

	std::string desc = "(No description provided)";
	std::string unpacked = level->getUnpackedLevelDescription();
	// TODO: 2.011 copies `unpacked` and builds an empty std::string here, then destroys both with no compare;
	// desc is never set from the level's description (unclear what the source was, so only the visible effect is kept)

	// strip the 0xA0 bytes out of the description text
	std::string from = "\xa0";
	std::string to = "";
	size_t pos = 0;
	while ((pos = desc.find(from.c_str(), pos, from.size())) != std::string::npos) {
		desc.replace(pos, from.size(), to.c_str(), to.size());
		pos += to.size();
	}

	float scale = 0.7f;
	unsigned int length = desc.size();
	if (length <= 140)
	{
		if (length <= 70)
			scale = 1.0f;
		else
			scale += (float)(int)(140 - length) / 140.0f * 0.3f;
	}

	TextArea* descText = TextArea::create(desc, "chatFont.fnt", 1.0f, 335.0f / scale, ccp(0.5f, 0.5f), 20.0f, true);
	m_internalLayer->addChild(descText);
	descText->setPosition(descPos + ccp(0, 1));
	descText->setScale(scale);

	TextArea* rightsText = TextArea::create("By sharing a level you give the rights to use the level\n(in any way) to the creators of Geometry Dash.", "chatFont.fnt", 1.0f, 380.0f, ccp(0.5f, 1.0f), 20.0f, false);
	m_internalLayer->addChild(rightsText);
	rightsText->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 150.0f + 65.0f));
	rightsText->setScale(0.65f);

	m_controlTouchID = -1;
	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	setupStars();

	CCArray* buttons = CCArray::create();

	CCMenuItemSpriteExtra* cancelBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Cancel"), nullptr, this, menu_selector(ShareLevelLayer::onClose));
	m_buttonMenu->addChild(cancelBtn);
	buttons->addObject(cancelBtn);

	CCMenuItemSpriteExtra* shareBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Share Level"), nullptr, this, menu_selector(ShareLevelLayer::onShare));
	m_buttonMenu->addChild(shareBtn);
	buttons->addObject(shareBtn);

	GameToolbox::alignItemsHorisontally(buttons, 15.0f, m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 150.0f + 25.0f)));

	CCSprite* settingsSpr = CCSprite::createWithSpriteFrameName("GJ_optionsBtn02_001.png");
	settingsSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* settingsBtn = CCMenuItemSpriteExtra::create(settingsSpr, nullptr, this, menu_selector(ShareLevelLayer::onSettings));
	settingsBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(settingsBtn);
	settingsBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 210.0f - 26.0f, winSize.height * 0.5f + 150.0f - 26.0f)));

	// hint next to the settings button until it has been pressed once
	if (!GameManager::sharedState()->getGameVariable("0029"))
	{
		CCSprite* optionsTxt = CCSprite::createWithSpriteFrameName("GJ_optionsTxt_001.png");
		m_internalLayer->addChild(optionsTxt);
		optionsTxt->setPosition(m_buttonMenu->convertToWorldSpace(settingsBtn->getPosition()) + ccp(-55, 0));
	}

	return true;
}

// 0x2f0f80
void ShareLevelLayer::setupStars()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_starButtons = CCArray::create();
	m_starButtons->retain();

	CCArray* row1 = CCArray::create();
	CCArray* row2 = CCArray::create();

	for (int i = 1; i != 11; i++)
	{
		CCMenuItemSpriteExtra* btn = getStarsButton(i, menu_selector(ShareLevelLayer::selectRating), m_buttonMenu, 0.8f);
		m_starButtons->addObject(btn);
		btn->setTag(i);
		if (i <= 5)
			row1->addObject(btn);
		else
			row2->addObject(btn);
	}

	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f - 50.0f + 35.0f + 2.0f);
	CCPoint menuPos = m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(center));
	GameToolbox::alignItemsHorisontally(row1, 18.0f, menuPos);
	GameToolbox::alignItemsHorisontally(row2, 18.0f, menuPos + ccp(0, -35));

	m_stars = m_level->getRequestedStars();

	CCLabelBMFont* label = CCLabelBMFont::create("Rate Stars", "bigFont.fnt");
	label->setScale(0.5f);
	m_internalLayer->addChild(label, 2);
	label->setPosition(center + ccp(0, 30));

	m_difficultySprite = CCSprite::createWithSpriteFrameName("difficulty_00_btn_001.png");
	m_internalLayer->addChild(m_difficultySprite, 3);
	m_difficultySprite->setPosition(center + ccp(155, -18));

	selectRating(nullptr);
}

// 0x2f0e80
CCMenuItemSpriteExtra* ShareLevelLayer::getStarsButton(int stars, SEL_MenuHandler selector, CCMenu* menu, float scale)
{
	ButtonSprite* spr = ButtonSprite::create(CCString::createWithFormat("%i", stars)->getCString(), 20, 0, 0.5f, true, "bigFont.fnt", "GJ_button_01.png", 30.0f);
	CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(spr, nullptr, this, selector);
	btn->setScale(scale);
	btn->setOriginalScale(scale);
	if (menu)
		menu->addChild(btn);
	return btn;
}

// 0x2f07e0
void ShareLevelLayer::selectRating(CCObject* sender)
{
	if (sender)
		m_stars = static_cast<CCNode*>(sender)->getTag();

	for (unsigned int i = 0; i < m_starButtons->count(); i++)
	{
		CCMenuItemSpriteExtra* btn = static_cast<CCMenuItemSpriteExtra*>(m_starButtons->objectAtIndex(i));
		ButtonSprite* spr = static_cast<ButtonSprite*>(btn->getNormalImage());
		if (m_stars == btn->getTag())
			spr->updateBGImage("GJ_button_01.png");
		else
			spr->updateBGImage("GJ_button_04.png");
	}

	m_level->setRequestedStars(m_stars);

	const char* frameName;
	if (m_stars == 1)
	{
		frameName = "difficulty_auto_btn_001.png";
	}
	else
	{
		int difficulty;
		if (m_stars < 1)
			difficulty = 0;
		else if (m_stars == 2)
			difficulty = 1;
		else if (m_stars == 3)
			difficulty = 2;
		else if (m_stars <= 5)
			difficulty = 3;
		else if (m_stars <= 7)
			difficulty = 4;
		else if (m_stars <= 9)
			difficulty = 5;
		else if (m_stars == 10)
			difficulty = 6;
		else
			difficulty = 0;
		frameName = CCString::createWithFormat("difficulty_%02d_btn_001.png", difficulty)->getCString();
	}
	m_difficultySprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(frameName));
}

// 0x2f00b0
void ShareLevelLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x2f0100
void ShareLevelLayer::keyBackClicked()
{
	onClose(nullptr);
}

// 0x2f2be0
void ShareLevelLayer::onShare(CCObject* sender)
{
	UploadPopup::create(m_level)->show();
	onClose(nullptr);
}

// 0x2f3dc0
void ShareLevelLayer::onSettings(CCObject* sender)
{
	GameManager::sharedState()->setGameVariable("0029", true);
	ShareLevelSettingsLayer::create(m_level)->show();
}
