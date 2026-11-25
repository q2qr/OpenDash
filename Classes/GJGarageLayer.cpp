#include "GJGarageLayer.h"

#include "cocos-ext.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "MenuLayer.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "AchievementManager.h"
#include "GameToolbox.h"
USING_NS_CC;
USING_NS_CC_EXT;

GJGarageLayer::GJGarageLayer()
{
	m_playerObject = NULL;
	m_iconSelect = NULL;
	m_colorSelect1 = NULL;
	m_colorSelect2 = NULL;
	m_rateSprite = NULL;
	m_barHeight = 0.0f;
	m_barTop = 0.0f;
}

GJGarageLayer::~GJGarageLayer()
{
	GM->setRateDelegate(NULL);
}

CCScene* GJGarageLayer::scene()
{
    // 'scene' is an autorelease object
    CCScene* scene = CCScene::create();
    AppDelegate* pApp = AppDelegate::get();
    
    pApp->setScenePointer(scene);
    
    // 'layer' is an autorelease object
    GJGarageLayer* layer = GJGarageLayer::node();
    
    // add layer as a child to scene
    scene->addChild(layer);
    
    // return the scene
    return scene;
}

bool GJGarageLayer::init()
{
    if (!CCLayer::init())
        return false;

	GM->setMainMenuActive(true);
	GM->setLastScene(LastGameScene::unk0);
    setKeypadEnabled(true);

	CCDirector* director = CCDirector::sharedDirector();
	CCSize winSize = director->getWinSize();
	float floorY = winSize.height * 0.5f + 45.0f;

    CCSprite* bgSprite = CCSprite::create("GJ_gradientBG.png");
	bgSprite->setAnchorPoint(ccp(0.0f, 0.0f));
	addChild(bgSprite, -2);
	bgSprite->setScaleX((winSize.width + 10.0f) / bgSprite->getTextureRect().size.width);
	bgSprite->setScaleY((winSize.height + 10.0f) / bgSprite->getTextureRect().size.height);
	bgSprite->setPosition(ccp(-5.0f, -5.0f));
	bgSprite->setColor(ccc3(175, 175, 175));

    CCSprite* sideArtLeft = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtLeft->setAnchorPoint(ccp(0.0f, 1.0f));
	sideArtLeft->setPosition(ccp(director->getScreenLeft() - 1.0f, director->getScreenTop() + 1.0f));
    sideArtLeft->setFlipY(true);
    addChild(sideArtLeft, -1);
    
    CCSprite* sideArtRight = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtRight->setAnchorPoint(ccp(1.0f, 1.0f));
	sideArtRight->setPosition(ccp(director->getScreenRight() + 1.0f, director->getScreenTop() + 1.0f));
    sideArtRight->setFlipY(true);
    sideArtRight->setFlipX(true);
    addChild(sideArtRight, -1);

	CCTextInputNode* nameInput = CCTextInputNode::create(200.0f, 50.0f, "Player", "Thonburi", 24, "bigFont.fnt");
	nameInput->setProfanityFilter(true);
	addChild(nameInput, 20);
	nameInput->setDelegate(this);
	nameInput->setPosition(ccp(winSize.width * 0.5f, director->getScreenTop() - 35.0f));
	nameInput->getTextField()->setVisible(false);
	nameInput->setCharLimit(20);
	nameInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	nameInput->setLabelPlaceholderScale(0.7f);
	if (GM->getPlayerName() != "")
		nameInput->setString(GM->getPlayerName().c_str());

	if (!GM->getClickedName()) {
		CCSprite* nameTxt = CCSprite::createWithSpriteFrameName("GJ_nameTxt_001.png");
		addChild(nameTxt);
		nameTxt->setPosition(nameInput->getPosition() + ccp(-125.0f, 10.0f));
	}

    CCSprite* floorLine = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	addChild(floorLine, 0);
    floorLine->setPosition(ccp(winSize.width * 0.5f, floorY));
	ccBlendFunc blend = { GL_SRC_ALPHA, GL_ONE };
	floorLine->setBlendFunc(blend);

	CCSprite* editBar = CCSprite::create("edit_barBG_001.png");
	editBar->setScaleX((winSize.width + 2.0f) / editBar->getTextureRect().size.width);
	editBar->setAnchorPoint(ccp(0.0f, 0.0f));
	editBar->setPosition(ccp(director->getScreenLeft() - 1.0f, director->getScreenBottom() - 1.0f));
	m_barHeight = editBar->getTextureRect().size.height;
	m_barTop = editBar->getPosition().y + m_barHeight;
	addChild(editBar, -1);

	m_playerObject = PlayerObject::create(GM->getPlayerFrame(), this);
	addChild(m_playerObject, 0);
	m_playerObject->setScale(1.6f);
	m_playerObject->setPosition(floorLine->getPosition() + ccp(0.0f, m_playerObject->getScale() * 30.0f * 0.5f + 1.0f));
	updatePlayerColors();

	setupPlayerSelect();
	setupColorSelect();

    CCSprite* backBtnSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(backBtnSprite, NULL, this, menu_selector(GJGarageLayer::onBack));
    backBtn->setSizeMult(2.0f);
    CCMenu* backMenu = CCMenu::create(backBtn, NULL);
    addChild(backMenu, 1);
	backMenu->setPosition(ccp(director->getScreenLeft() + 24.0f, director->getScreenTop() - 23.0f));

    CCSprite* starIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
    addChild(starIcon);
	starIcon->setPosition(ccp(director->getScreenRight() - 40.0f, director->getScreenTop() - 40.0f));

    CCLabelBMFont* starsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", GameStatsManager::sharedState()->getStat("6"))->getCString(), "bigFont.fnt");
    addChild(starsLabel);
    starsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
    starsLabel->setPosition(starIcon->getPosition() + ccp(-18.0f, 0.0f));
    starsLabel->setScale(0.5f);

    return true;
}

void GJGarageLayer::setupPlayerSelect()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCMenu* menu = CCMenu::create();
	addChild(menu, 2);

	m_iconSelect = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
	m_iconSelect->setScale(1.0f);
	addChild(m_iconSelect, 1);

	float y = winSize.height * 0.5f - 65.0f;
	CCArray* row1 = CCArray::create();
	CCArray* row2 = CCArray::create();
	CCMenuItemSpriteExtra* selected = NULL;

	for (int i = 1; i != 27; i++) {
		CCSprite* icon;
		if (GM->isIconUnlocked(i)) {
			icon = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("player_%02d_001.png", i)->getCString());
			CCSprite* secondIcon = CCSprite::createWithSpriteFrameName(CCString::createWithFormat("player_%02d_2_001.png", i)->getCString());
			icon->addChild(secondIcon, -1);
			secondIcon->setPosition(ccp(icon->getTextureRect().size.width * 0.5f, icon->getTextureRect().size.height * 0.5f));
			icon->setColor(ccc3(175, 175, 175));
			secondIcon->setColor(ccc3(255, 255, 255));
		}
		else {
			icon = CCSprite::createWithSpriteFrameName("playerSquare_001.png");
			CCSprite* lock = CCSprite::createWithSpriteFrameName("GJ_lock_001.png");
			icon->addChild(lock);
			lock->setPosition(ccp(icon->getTextureRect().size.width * 0.5f, icon->getTextureRect().size.height * 0.5f));
			icon->setColor(ccc3(175, 175, 175));
			if (i == 13)
				m_rateSprite = icon;
		}

		CCMenuItemSpriteExtra* item = CCMenuItemSpriteExtra::create(icon, NULL, this, menu_selector_t(GJGarageLayer, onPlayerIcon));
		item->setTag(i);
		menu->addChild(item);

		if (i > 13)
			row2->addObject(item);
		else
			row1->addObject(item);

		if (i == GM->getPlayerFrame())
			selected = item;
	}

	GameToolbox::alignItemsHorisontally(row1, 6.0f, menu->convertToNodeSpace(ccp(winSize.width * 0.5f, y)));
	GameToolbox::alignItemsHorisontally(row2, 6.0f, menu->convertToNodeSpace(ccp(winSize.width * 0.5f, y - 35.0f)));

	if (selected)
		m_iconSelect->setPosition(menu->convertToWorldSpace(selected->getPosition()));

	CCScale9Sprite* bg = CCScale9Sprite::create("square02_001.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setOpacity(75);
	CCSize bgSize = CCSize(480.0f, 78.0f);
	bg->setContentSize(bgSize);
	addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, y - 17.5f));

	CCSprite* unlockTxt = CCSprite::createWithSpriteFrameName("GJ_unlockTxt_001.png");
	addChild(unlockTxt);
	unlockTxt->setAnchorPoint(ccp(0.5f, 0.5f));
	unlockTxt->setPosition(bg->getPosition() + ccp(0.0f, bgSize.height * 0.5f + 12.0f));
}

void GJGarageLayer::setupColorSelect()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCMenu* menu = CCMenu::create();
	addChild(menu, 2);

	m_colorSelect1 = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
	m_colorSelect1->setScale(1.0f);
	addChild(m_colorSelect1, 1);

	m_colorSelect2 = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
	m_colorSelect2->setScale(1.0f);
	addChild(m_colorSelect2, 1);

	float y = m_barTop - 25.0f;
	CCArray* items = CCArray::create();
	CCMenuItemSpriteExtra* selected = NULL;

	for (int col = 0; col != 13; col++) {
		CCSprite* square = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
		square->setColor(GM->colorForIdx(col));

		CCMenuItemSpriteExtra* item = CCMenuItemSpriteExtra::create(square, NULL, this, menu_selector_t(GJGarageLayer, onPlayerColor1));
		item->setTag(col);
		menu->addChild(item);
		items->addObject(item);

		if (!GM->isColorUnlocked(col, true)) {
			CCSprite* lock = CCSprite::createWithSpriteFrameName("GJ_lockGray_001.png");
			square->addChild(lock);
			lock->setPosition(ccp(square->getTextureRect().size.width * 0.5f, square->getTextureRect().size.height * 0.5f));
		}

		if (col == GM->getPlayerColor())
			selected = item;
	}

	GameToolbox::alignItemsHorisontally(items, 6.0f, menu->convertToNodeSpace(ccp(winSize.width * 0.5f, y)));
	if (selected)
		m_colorSelect1->setPosition(menu->convertToWorldSpace(selected->getPosition()));

	items->removeAllObjects();
	selected = NULL;

	for (int col = 0; col != 13; col++) {
		CCSprite* square = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
		square->setColor(GM->colorForIdx(col));

		CCMenuItemSpriteExtra* item = CCMenuItemSpriteExtra::create(square, NULL, this, menu_selector_t(GJGarageLayer, onPlayerColor2));
		item->setTag(col);
		menu->addChild(item);
		items->addObject(item);

		if (!GM->isColorUnlocked(col, false)) {
			CCSprite* lock = CCSprite::createWithSpriteFrameName("GJ_lockGray_001.png");
			square->addChild(lock);
			lock->setPosition(ccp(square->getTextureRect().size.width * 0.5f, square->getTextureRect().size.height * 0.5f));
		}

		if (col == GM->getPlayerColor2())
			selected = item;
	}

	GameToolbox::alignItemsHorisontally(items, 6.0f, menu->convertToNodeSpace(ccp(winSize.width * 0.5f, y - 37.0f)));
	if (selected)
		m_colorSelect2->setPosition(menu->convertToWorldSpace(selected->getPosition()));
}

void GJGarageLayer::updatePlayerColors()
{
	m_playerObject->setColor(GM->colorForIdx(GM->getPlayerColor()));
	m_playerObject->setSecondColor(GM->colorForIdx(GM->getPlayerColor2()));
}

void GJGarageLayer::updatePlayerName(char const* name)
{

}

void GJGarageLayer::textChanged(CCTextInputNode* input)
{

}

void GJGarageLayer::textInputOpened(CCTextInputNode* input)
{
	GM->setClickedName(true);
	std::string name = input->getString();
	if (name == "Player") {
		updatePlayerName("");
		input->setString("");
		input->updateLabel(" ");
	}
}

void GJGarageLayer::textInputClosed(CCTextInputNode* input)
{
	std::string name = input->getString();
	if (name == "")
		name = "Player";

	GM->setPlayerScoreValid(false);
	GM->setPlayerName(name);
	updatePlayerName(name.c_str());
	input->setString(name.c_str());
}

void GJGarageLayer::onBack(CCObject* sender)
{
	setKeypadEnabled(false);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, MenuLayer::scene()));
}

void GJGarageLayer::keyBackClicked()
{
	onBack();
}

void GJGarageLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (!button2Clicked)
		return;

	if (layer->getTag() == 1) {
		GM->setRateDelegate(this);
		GM->rateGame();
	}
}

void GJGarageLayer::updateRate()
{
	if (GM->getDidRateGame() && m_rateSprite) {
		const char* firstFrame = CCString::createWithFormat("player_%02d_001.png", 13)->getCString();
		const char* secondFrame = CCString::createWithFormat("player_%02d_2_001.png", 13)->getCString();
		m_rateSprite->removeAllChildrenWithCleanup(true);
		m_rateSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(firstFrame));

		CCSprite* secondSprite = CCSprite::createWithSpriteFrameName(secondFrame);
		m_rateSprite->addChild(secondSprite, -1);
		secondSprite->setPosition(ccp(m_rateSprite->getTextureRect().size.width * 0.5f, m_rateSprite->getTextureRect().size.height * 0.5f));
		m_rateSprite->setColor(ccc3(175, 175, 175));
		secondSprite->setColor(ccc3(255, 255, 255));
		GM->setRateDelegate(NULL);
	}
}

void GJGarageLayer::onPlayerIcon(CCNode* sender)
{
	int id = sender->getTag();
	if (!checkIcon(id))
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerFrame(id);
	m_playerObject->updatePlayerFrame(id);
	m_iconSelect->setPosition(convertToNodeSpace(sender->getParent()->convertToWorldSpace(sender->getPosition())));
}

void GJGarageLayer::onPlayerColor1(CCNode* sender)
{
	int col = sender->getTag();
	if (!checkColor(col, true))
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerColor(col);
	updatePlayerColors();
	m_colorSelect1->setPosition(convertToNodeSpace(sender->getParent()->convertToWorldSpace(sender->getPosition())));
}

void GJGarageLayer::onPlayerColor2(CCNode* sender)
{
	int col = sender->getTag();
	if (!checkColor(col, false))
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerColor2(col);
	updatePlayerColors();
	m_colorSelect2->setPosition(convertToNodeSpace(sender->getParent()->convertToWorldSpace(sender->getPosition())));
}

bool GJGarageLayer::checkIcon(int id)
{
	if (GM->isIconUnlocked(id))
		return true;
	showUnlockPopup(id, UnlockType::Cube);
	return false;
}

bool GJGarageLayer::checkColor(int col, bool first)
{
	if (GM->isColorUnlocked(col, first))
		return true;
	showUnlockPopup(col, first ? UnlockType::Col1 : UnlockType::Col2);
	return false;
}

std::string GJGarageLayer::descriptionForUnlock(int id, UnlockType type)
{
	if (type == UnlockType::Col1 || type == UnlockType::Col2)
		id += 1;

	const char* prefix;
	switch (type) {
	case UnlockType::Cube: prefix = "icon"; break;
	case UnlockType::Col1: prefix = "color"; break;
	case UnlockType::Col2: prefix = "color2"; break;
	default: prefix = " "; break;
	}

	std::string key = CCString::createWithFormat("%s_%02d", prefix, id)->getCString();
	CCArray* achievements = AchievementManager::sharedState()->getAllAchievements();
	for (unsigned int i = 0; i < achievements->count(); i++) {
		CCDictionary* ach = (CCDictionary*)achievements->objectAtIndex(i);
		CCObject* icon = ach->objectForKey("icon");
		if (icon && std::string(((CCString*)icon)->getCString()) == key)
			return ach->valueForKey("unachievedDescription")->getCString();
	}
	return "";
}

std::string GJGarageLayer::achievementForUnlock(int id, UnlockType type)
{
	if (type == UnlockType::Col1 || type == UnlockType::Col2)
		id += 1;

	const char* prefix;
	switch (type) {
	case UnlockType::Cube: prefix = "icon"; break;
	case UnlockType::Col1: prefix = "color"; break;
	case UnlockType::Col2: prefix = "color2"; break;
	default: prefix = " "; break;
	}

	std::string key = CCString::createWithFormat("%s_%02d", prefix, id)->getCString();
	CCArray* achievements = AchievementManager::sharedState()->getAllAchievements();
	for (unsigned int i = 0; i < achievements->count(); i++) {
		CCDictionary* ach = (CCDictionary*)achievements->objectAtIndex(i);
		CCObject* icon = ach->objectForKey("icon");
		if (icon && std::string(((CCString*)icon)->getCString()) == key)
			return ach->valueForKey("identifier")->getCString();
	}
	return "";
}

void GJGarageLayer::showUnlockPopup(int id, UnlockType type)
{
	std::string description = descriptionForUnlock(id, type);
	if (description == "")
		return;

	const char* typeName;
	switch (type) {
	case UnlockType::Cube: typeName = "icon"; break;
	case UnlockType::Col1:
	case UnlockType::Col2: typeName = "color"; break;
	default: typeName = " "; break;
	}

	std::string text = CCString::createWithFormat("%s to <cl>unlock</c> this <cg>%s</c>!", description.c_str(), typeName)->getCString();

	if (type == UnlockType::Cube && id == 13) {
		FLAlertLayer* alert = FLAlertLayer::create(this, "Locked", text.c_str(), "Close", "Rate Now!", 300.0f);
		alert->setTag(1);
		alert->show();
	}
	else {
		FLAlertLayer::create(this, "Locked", text.c_str(), "OK", NULL, 300.0f)->show();
	}
}
