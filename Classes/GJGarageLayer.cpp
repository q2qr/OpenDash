#include "GJGarageLayer.h"

#include "cocos-ext.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "MenuLayer.h"
#include "GameManager.h"
#include "GameStatsManager.h"
#include "AchievementManager.h"
#include "GameToolbox.h"
#include "GaragePage.h"
#include "CCCircleWave.h"
#include "GJAccountManager.h"
#include "PlatformToolbox.h"
USING_NS_CC;
USING_NS_CC_EXT;

GJGarageLayer::GJGarageLayer()
{
	// the binary leaves m_nameInput, m_playerSelectedItem and m_specialTab uninitialised
	m_playerObject = NULL;
	m_playerSelect = NULL;
	m_colorSelect1 = NULL;
	m_colorSelect2 = NULL;
	m_selectedColor1 = NULL;
	m_selectedColor2 = NULL;
	unk_0x148 = 0;
	m_likeSprite = NULL;
	m_pages = NULL;
	m_barHeight = 0.0f;
	m_barTop = 0.0f;
	m_cubeTab = NULL;
	m_shipTab = NULL;
	m_ballTab = NULL;
	m_birdTab = NULL;
	m_dartTab = NULL;
	m_robotTab = NULL;
	m_rateSprite = NULL;
	m_doSelect = false;
}

GJGarageLayer::~GJGarageLayer()
{
	GM->setRateDelegate(NULL);
	CC_SAFE_RELEASE(m_pages);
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
	setKeyboardEnabled(true);

	CCDirector* director = CCDirector::sharedDirector();
	CCSize winSize = director->getWinSize();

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

	// 2.011: no profanity filter, limit 15
	m_nameInput = CCTextInputNode::create(200.0f, 50.0f, "Player", "Thonburi", 24, "bigFont.fnt");
	addChild(m_nameInput, 20);
	m_nameInput->setDelegate(this);
	m_nameInput->setPosition(ccp(winSize.width * 0.5f, director->getScreenTop() - 34.0f));
	m_nameInput->getTextField()->setVisible(false);
	m_nameInput->setCharLimit(15);
	m_nameInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_nameInput->setLabelPlaceholderScale(0.7f);
	m_nameInput->setAllowedChars("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");

	if (GJAccountManager::sharedState()->getAccountID() != 0) {
		// 1.93: logged in, the name is the account name and can't be edited
		m_nameInput->setString(GJAccountManager::sharedState()->getAccountUserName());
		m_nameInput->setTouchEnabled(false);

		CCSprite* lock = CCSprite::createWithSpriteFrameName("GJ_lockGray_001.png");
		addChild(lock, 2);
		lock->setPosition(m_nameInput->getPosition() + ccp(m_nameInput->getLabel()->getContentSize().width * 0.5f + 8.0f, 10.0f));
		lock->setScale(0.6f);
		m_nameInput->getLabel()->setColor(ccc3(255, 170, 50));
	}
	else {
		if (GM->getPlayerName() != "")
			m_nameInput->setString(GM->getPlayerName());

		if (!GM->getClickedName()) {
			CCSprite* nameTxt = CCSprite::createWithSpriteFrameName("GJ_nameTxt_001.png");
			addChild(nameTxt);
			nameTxt->setPosition(m_nameInput->getPosition() + ccp(-125.0f, 10.0f));
		}
	}

    CCSprite* floorLine = CCSprite::createWithSpriteFrameName("floorLine_001.png");
	addChild(floorLine, 0);
    floorLine->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f));
	ccBlendFunc blend = { GL_SRC_ALPHA, GL_ONE };
	floorLine->setBlendFunc(blend);

	CCSprite* editBar = CCSprite::create("edit_barBG_001.png");
	editBar->setScaleX((winSize.width + 2.0f) / editBar->getTextureRect().size.width);
	editBar->setAnchorPoint(ccp(0.0f, 0.0f));
	editBar->setPosition(ccp(director->getScreenLeft() - 1.0f, director->getScreenBottom() - 1.0f));
	editBar->setScaleY(0.8f);
	m_barHeight = editBar->getTextureRect().size.height * editBar->getScaleY();
	m_barTop = editBar->getPosition().y + m_barHeight;
	addChild(editBar, -1);

	m_playerObject = SimplePlayer::create(GM->getPlayerFrame());
	addChild(m_playerObject, 0);
	m_playerObject->setScale(1.6f);
	m_playerObject->setPosition(floorLine->getPosition() + ccp(0.0f, m_playerObject->getScale() * 30.0f * 0.5f + 1.0f));
	m_playerObject->setSpecial(GM->getPlayerStreak());
	updatePlayerColors();

	switch (GM->getPlayerIconType()) {
	case IconType::Ship:
		m_playerObject->updatePlayerFrame(GM->getPlayerShip(), IconType::Ship);
		break;
	case IconType::Ball:
		m_playerObject->updatePlayerFrame(GM->getPlayerBall(), IconType::Ball);
		break;
	case IconType::UFO:
		m_playerObject->updatePlayerFrame(GM->getPlayerBird(), IconType::UFO);
		break;
	case IconType::Dart:
		m_playerObject->updatePlayerFrame(GM->getPlayerDart(), IconType::Dart);
		break;
	case IconType::Robot:
		m_playerObject->updatePlayerFrame(GM->getPlayerRobot(), IconType::Robot);
		break;
	default:
		break;
	}

	setupIconSelect();
	setupColorSelect();

    CCSprite* backBtnSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(backBtnSprite, NULL, this, menu_selector(GJGarageLayer::onBack));
    backBtn->setSizeMult(2.0f);
    CCMenu* backMenu = CCMenu::create(backBtn, NULL);
    addChild(backMenu, 1);
	backMenu->setPosition(ccp(director->getScreenLeft() + 24.0f, director->getScreenTop() - 23.0f));

    CCSprite* starIcon = CCSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
    addChild(starIcon);
	starIcon->setPosition(ccp(director->getScreenRight() - 40.0f, director->getScreenTop() - 38.0f));

    CCLabelBMFont* starsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", GameStatsManager::sharedState()->getStat("6"))->getCString(), "bigFont.fnt");
    addChild(starsLabel);
    starsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
    starsLabel->setPosition(starIcon->getPosition() + ccp(-18.0f, 0.0f));
    starsLabel->setScale(0.5f);

    CCSprite* coinIcon = CCSprite::createWithSpriteFrameName("GJ_coinsIcon_001.png");
    addChild(coinIcon);
    coinIcon->setPosition(starIcon->getPosition() + ccp(0.0f, -26.0f));
    coinIcon->setScale(0.85f);

    CCLabelBMFont* coinsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", GameStatsManager::sharedState()->getStat("8"))->getCString(), "bigFont.fnt");
    addChild(coinsLabel);
    coinsLabel->setAnchorPoint(ccp(1.0f, 0.5f));
    coinsLabel->setPosition(coinIcon->getPosition() + ccp(-18.0f, 0.0f));
    coinsLabel->setScale(0.5f);

    // 2.011: user coins
    CCSprite* coinIcon2 = CCSprite::createWithSpriteFrameName("GJ_coinsIcon2_001.png");
    addChild(coinIcon2);
    coinIcon2->setPosition(coinIcon->getPosition() + ccp(0.0f, -26.0f));
    coinIcon2->setScale(0.85f);

    CCLabelBMFont* coins2Label = CCLabelBMFont::create(CCString::createWithFormat("%i", GameStatsManager::sharedState()->getStat("12"))->getCString(), "bigFont.fnt");
    addChild(coins2Label);
    coins2Label->setAnchorPoint(ccp(1.0f, 0.5f));
    coins2Label->setPosition(coinIcon2->getPosition() + ccp(-18.0f, 0.0f));
    coins2Label->setScale(0.5f);


	if (GM->getPlayerUserID() != 0) {
		CCSprite* infoSprite = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
		infoSprite->setScale(0.8f);
		CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(infoSprite, NULL, this, menu_selector(GJGarageLayer::onInfo));
		infoBtn->setSizeMult(2.0f);
		backMenu->addChild(infoBtn);
		infoBtn->setPosition(backMenu->convertToNodeSpace(ccp(director->getScreenRight() - 15.0f, director->getScreenTop() - 15.0f)));
	}

	if (PlatformToolbox::isControllerConnected())
		GameToolbox::addBackButton(this, backBtn);

    return true;
}

void GJGarageLayer::onInfo(CCObject* sender)
{
	FLAlertLayer::create(NULL, "User Info", CCString::createWithFormat("<cy>UserID:</c> %i", GM->getPlayerUserID())->getCString(), "OK", NULL, 300.0f)->show();
}

void GJGarageLayer::setupIconSelect()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	float baseYPos = winSize.height * 0.5f - 5.0f;

	CCScale9Sprite* base = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
	base->setOpacity(75);
	CCSize baseSize(385.0f, 100.0f);
	base->setContentSize(baseSize);
	addChild(base, -1);
	base->setPosition(ccp(winSize.width * 0.5f, baseYPos - 31.0f));

	CCSprite* unlockTxt = CCSprite::createWithSpriteFrameName("GJ_unlockTxt_001.png");
	addChild(unlockTxt);
	unlockTxt->setAnchorPoint(ccp(0.5f, 0.5f));
	unlockTxt->setPosition(base->getPosition() + ccp(120.0f, baseSize.height * 0.5f + 12.0f));

	CCMenu* tabMenu = CCMenu::create();
	addChild(tabMenu, 100);

	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("gj_iconBtn_on_001.png");
	m_cubeTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("gj_iconBtn_off_001.png"), onSprite, this, menu_selector(GJGarageLayer::onSelectTab));
	m_cubeTab->setSizeMult(1.2f);
	tabMenu->addChild(m_cubeTab);
	m_cubeTab->setTag((int)IconType::Cube);

	onSprite = CCSprite::createWithSpriteFrameName("gj_shipBtn_on_001.png");
	m_shipTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("gj_shipBtn_off_001.png"), onSprite, this, menu_selector(GJGarageLayer::onSelectTab));
	m_shipTab->setSizeMult(1.2f);
	tabMenu->addChild(m_shipTab);
	m_shipTab->setTag((int)IconType::Ship);

	onSprite = CCSprite::createWithSpriteFrameName("gj_ballBtn_on_001.png");
	m_ballTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("gj_ballBtn_off_001.png"), onSprite, this, menu_selector(GJGarageLayer::onSelectTab));
	m_ballTab->setSizeMult(1.2f);
	tabMenu->addChild(m_ballTab);
	m_ballTab->setTag((int)IconType::Ball);

	onSprite = CCSprite::createWithSpriteFrameName("gj_birdBtn_on_001.png");
	m_birdTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("gj_birdBtn_off_001.png"), onSprite, this, menu_selector(GJGarageLayer::onSelectTab));
	m_birdTab->setSizeMult(1.2f);
	tabMenu->addChild(m_birdTab);
	m_birdTab->setTag((int)IconType::UFO);

	onSprite = CCSprite::createWithSpriteFrameName("gj_dartBtn_on_001.png");
	m_dartTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("gj_dartBtn_off_001.png"), onSprite, this, menu_selector(GJGarageLayer::onSelectTab));
	m_dartTab->setSizeMult(1.2f);
	tabMenu->addChild(m_dartTab);
	m_dartTab->setTag((int)IconType::Dart);

	onSprite = CCSprite::createWithSpriteFrameName("gj_robotBtn_on_001.png");
	m_robotTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("gj_robotBtn_off_001.png"), onSprite, this, menu_selector(GJGarageLayer::onSelectTab));
	m_robotTab->setSizeMult(1.2f);
	tabMenu->addChild(m_robotTab);
	m_robotTab->setTag((int)IconType::Robot);

	onSprite = CCSprite::createWithSpriteFrameName("gj_streakBtn_on_001.png");
	m_specialTab = CCMenuItemToggler::create(CCSprite::createWithSpriteFrameName("gj_streakBtn_off_001.png"), onSprite, this, menu_selector(GJGarageLayer::onSelectTab));
	m_specialTab->setSizeMult(1.2f);
	tabMenu->addChild(m_specialTab);
	m_specialTab->setTag((int)IconType::Special);

	tabMenu->alignItemsHorizontallyWithPadding(0.0f);
	tabMenu->setPosition(base->getPosition() + ccp(-90.0f, baseSize.height * 0.5f + 18.0f));

	m_pages = CCArray::create();
	m_pages->retain();

	GaragePage* page = GaragePage::create(IconType::Cube, this, menu_selector(GJGarageLayer::onPlayerIcon));
	addChild(page, 100);
	m_pages->addObject(page);

	page = GaragePage::create(IconType::Ship, this, menu_selector(GJGarageLayer::onShipIcon));
	addChild(page, 100);
	m_pages->addObject(page);

	page = GaragePage::create(IconType::Ball, this, menu_selector(GJGarageLayer::onBallIcon));
	addChild(page, 100);
	m_pages->addObject(page);

	page = GaragePage::create(IconType::UFO, this, menu_selector(GJGarageLayer::onBirdIcon));
	addChild(page, 100);
	m_pages->addObject(page);

	page = GaragePage::create(IconType::Dart, this, menu_selector(GJGarageLayer::onDartIcon));
	addChild(page, 100);
	m_pages->addObject(page);

	page = GaragePage::create(IconType::Robot, this, menu_selector(GJGarageLayer::onRobotIcon));
	addChild(page, 100);
	m_pages->addObject(page);


	page = GaragePage::create(IconType::Special, this, menu_selector(GJGarageLayer::onSpecialIcon));
	addChild(page, 100);
	m_pages->addObject(page);

	selectPage(IconType::Cube);
}

void GJGarageLayer::setupColorSelect()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_colorSelect1 = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
	m_colorSelect1->setScale(0.8f);
	addChild(m_colorSelect1, 1);

	m_colorSelect2 = CCSprite::createWithSpriteFrameName("GJ_select_001.png");
	m_colorSelect2->setScale(0.8f);
	addChild(m_colorSelect2, 1);

	float barTop = m_barTop;
	float barHeight = m_barHeight;
	CCArray* items1 = CCArray::create();
	CCArray* items2 = CCArray::create();
	int selectedPos = 0;
	float itemSize;

	// both colour rows go into one two-row ListButtonBar, 12 colours per row and page (2.011: 28 colours)
	for (int pos = 0; pos != 28; pos++) {
		int col = GM->colorForPos(pos);
		for (int j = 0; j != 2; j++) {
			bool first = j == 0;
			CCSprite* square = CCSprite::createWithSpriteFrameName("whiteSquare60_001.png");
			square->setScale(0.8f);
			square->setColor(GM->colorForIdx(col));
			itemSize = square->getTextureRect().size.width * 0.8f;

			CCMenuItemSpriteExtra* item;
			if (first) {
				item = CCMenuItemSpriteExtra::create(square, NULL, this, menu_selector(GJGarageLayer::onPlayerColor1));
				item->setTag(col);
				items1->addObject(item);
			}
			else {
				item = CCMenuItemSpriteExtra::create(square, NULL, this, menu_selector(GJGarageLayer::onPlayerColor2));
				item->setTag(col);
				items2->addObject(item);
			}

			if (!GM->isColorUnlocked(col, first)) {
				std::string lockFrame("GJ_lockGray_001.png");
				CCSprite* lock = CCSprite::createWithSpriteFrameName(lockFrame.c_str());
				lock->setScale(0.8f);
				square->addChild(lock);
				lock->setPosition(ccp(square->getTextureRect().size.width * 0.5f, square->getTextureRect().size.height * 0.5f));
			}

			if (first) {
				if (col == GM->getPlayerColor()) {
					selectedPos = pos;
					m_selectedColor1 = item;
				}
			}
			else if (col == GM->getPlayerColor2()) {
				m_selectedColor2 = item;
			}
		}
	}

	CCArray* items = CCArray::create();
	while (items1->count() != 0) {
		for (int i = 12; i != 0 && items1->count() != 0; i--) {
			items->addObject(items1->objectAtIndex(0));
			items1->removeObjectAtIndex(0, true);
		}
		for (int i = 12; i != 0 && items2->count() != 0; i--) {
			// 2.011: an empty tag -2 node before the last 4 second-row colours
			if (items2->count() == 4) {
				CCNode* spacer = CCNode::create();
				spacer->setTag(-2);
				items->addObject(spacer);
			}
			items->addObject(items2->objectAtIndex(0));

			items2->removeObjectAtIndex(0, true);
		}
	}

	ListButtonBar* bar = ListButtonBar::create(items, ccp(winSize.width * 0.5f, barTop - barHeight * 0.5f + 5.0f), 12, 2, 5.0f, 5.0f, itemSize, 200.0f, 2);
	addChild(bar, 100);
	bar->setDelegate(this);
	bar->setTag(1);
	bar->goToPage(selectedPos / 12);
}

void GJGarageLayer::updateColorSelect(CCNode* node, bool first)
{
	CCPoint pos = convertToNodeSpace(node->getParent()->convertToWorldSpace(node->getPosition()));
	if (first) {
		m_colorSelect1->setPosition(pos);
		m_colorSelect1->setVisible(true);
		m_selectedColor1 = node;
	}
	else {
		m_colorSelect2->setPosition(pos);
		m_colorSelect2->setVisible(true);
		m_selectedColor2 = node;
	}
}

void GJGarageLayer::listButtonBarSwitchedPage(ListButtonBar* bar, int page)
{
	if (bar->getTag() != 1)
		return;

	// the binary compares the colour IDs (not their positions) against 7
	m_colorSelect1->setVisible(GM->getPlayerColor() <= 7 ? page == 0 : page == 1);
	m_colorSelect2->setVisible(GM->getPlayerColor2() <= 7 ? page == 0 : page == 1);

	if (m_selectedColor1)
		updateColorSelect(m_selectedColor1, true);
	if (m_selectedColor2)
		updateColorSelect(m_selectedColor2, false);
}

void GJGarageLayer::updatePlayerSelect(CCNode* node)
{
	m_playerSelect->setPosition(convertToNodeSpace(node->getParent()->convertToWorldSpace(node->getPosition())));
	m_playerSelect->setVisible(true);
	m_playerSelectedItem = node;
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
	updatePlayerName(input->getString().c_str());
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
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, MenuLayer::scene(false)));
}

void GJGarageLayer::keyBackClicked()
{
	onBack(NULL);
}

void GJGarageLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (!button2Clicked)
		return;

	if (layer->getTag() == 1) {
		GM->setRateDelegate(this);
		GM->rateGame();
	}
	else if (layer->getTag() == 2) {
		GM->setRateDelegate(this);
		GM->likeFacebook();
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

	if (GM->getDidLikeFacebook() && m_likeSprite) {
		m_likeSprite->removeAllChildrenWithCleanup(true);
		GM->setRateDelegate(NULL);
	}
}

void GJGarageLayer::selectPage(IconType type)
{
	unsigned int index;
	switch (type) {
	case IconType::Cube: index = 0; break;
	case IconType::Ship: index = 1; break;
	case IconType::Ball: index = 2; break;
	case IconType::UFO: index = 3; break;
	case IconType::Dart: index = 4; break;
	case IconType::Robot: index = 5; break;
	case IconType::Special: index = 6; break;
	default: return;
	}

	for (unsigned int i = 0; i < m_pages->count(); i++)
		((CCNode*)m_pages->objectAtIndex(i))->setVisible(i == index);

	m_cubeTab->toggle(type == IconType::Cube);
	m_shipTab->toggle(type == IconType::Ship);
	m_ballTab->toggle(type == IconType::Ball);
	m_birdTab->toggle(type == IconType::UFO);
	m_dartTab->toggle(type == IconType::Dart);
	m_robotTab->toggle(type == IconType::Robot);
	m_specialTab->toggle(type == IconType::Special);

	m_cubeTab->setEnabled(type != IconType::Cube);
	m_shipTab->setEnabled(type != IconType::Ship);
	m_ballTab->setEnabled(type != IconType::Ball);
	m_birdTab->setEnabled(type != IconType::UFO);
	m_dartTab->setEnabled(type != IconType::Dart);
	m_robotTab->setEnabled(type != IconType::Robot);
	m_specialTab->setEnabled(type != IconType::Special);

}

void GJGarageLayer::onSelectTab(CCObject* sender)
{
	selectPage((IconType)((CCNode*)sender)->getTag());
}

void GJGarageLayer::onPlayerIcon(CCObject* sender)
{
	int id = ((CCNode*)sender)->getTag();
	m_doSelect = checkIcon(id);
	if (!m_doSelect)
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerFrame(id);
	m_playerObject->updatePlayerFrame(id, IconType::Cube);
	GM->setPlayerIconType(IconType::Cube);
}

void GJGarageLayer::onShipIcon(CCObject* sender)
{
	int id = ((CCNode*)sender)->getTag();
	m_doSelect = checkShip(id);
	if (!m_doSelect)
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerShip(id);
	m_playerObject->updatePlayerFrame(id, IconType::Ship);
	GM->setPlayerIconType(IconType::Ship);
}

void GJGarageLayer::onBallIcon(CCObject* sender)
{
	int id = ((CCNode*)sender)->getTag();
	m_doSelect = checkBall(id);
	if (!m_doSelect)
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerBall(id);
	m_playerObject->updatePlayerFrame(id, IconType::Ball);
	GM->setPlayerIconType(IconType::Ball);
}

void GJGarageLayer::onBirdIcon(CCObject* sender)
{
	int id = ((CCNode*)sender)->getTag();
	m_doSelect = checkBird(id);
	if (!m_doSelect)
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerBird(id);
	m_playerObject->updatePlayerFrame(id, IconType::UFO);
	GM->setPlayerIconType(IconType::UFO);
}

void GJGarageLayer::onDartIcon(CCObject* sender)
{
	int id = ((CCNode*)sender)->getTag();
	m_doSelect = checkDart(id);
	if (!m_doSelect)
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerDart(id);
	m_playerObject->updatePlayerFrame(id, IconType::Dart);
	GM->setPlayerIconType(IconType::Dart);
}

void GJGarageLayer::onRobotIcon(CCObject* sender)
{
	int id = ((CCNode*)sender)->getTag();
	m_doSelect = checkRobot(id);
	if (!m_doSelect)
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerRobot(id);
	m_playerObject->updatePlayerFrame(id, IconType::Robot);
	GM->setPlayerIconType(IconType::Robot);
}

void GJGarageLayer::toggleGlow()
{
	GM->setPlayerGlow(!GM->getPlayerGlow());
	m_playerObject->setUseGlow(GM->getPlayerGlow());
	m_playerObject->updateColors();
	if (GM->getPlayerGlow())
		playRainbowEffect();
}

void GJGarageLayer::onSpecialIcon(CCObject* sender)
{
	int id = ((CCNode*)sender)->getTag();
	m_doSelect = checkSpecial(id);
	if (!m_doSelect)
		return;
	if (id == GM->getPlayerStreak())
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerStreak(id);
	m_playerObject->updateColors();
}

void GJGarageLayer::onPlayerColor1(CCObject* sender)
{
	CCNode* node = (CCNode*)sender;
	int col = node->getTag();
	if (!checkColor(col, true))
		return;
	if (col == GM->getPlayerColor())
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerColor(col);
	updatePlayerColors();
	updateColorSelect(node, true);
	if (col == 15)
		playShadowEffect();
}

void GJGarageLayer::onPlayerColor2(CCObject* sender)
{
	CCNode* node = (CCNode*)sender;
	int col = node->getTag();
	if (!checkColor(col, false))
		return;

	GM->setPlayerScoreValid(false);
	GM->setPlayerColor2(col);
	updatePlayerColors();
	updateColorSelect(node, false);
}

bool GJGarageLayer::checkIcon(int id)
{
	if (GM->isIconUnlocked(id, IconType::Cube))
		return true;
	showUnlockPopup(id, UnlockType::Cube);
	return false;
}

bool GJGarageLayer::checkShip(int id)
{
	if (GM->isIconUnlocked(id, IconType::Ship))
		return true;
	showUnlockPopup(id, UnlockType::Ship);
	return false;
}

bool GJGarageLayer::checkBall(int id)
{
	if (GM->isIconUnlocked(id, IconType::Ball))
		return true;
	showUnlockPopup(id, UnlockType::Ball);
	return false;
}

bool GJGarageLayer::checkBird(int id)
{
	if (GM->isIconUnlocked(id, IconType::UFO))
		return true;
	showUnlockPopup(id, UnlockType::Bird);
	return false;
}

bool GJGarageLayer::checkSpecial(int id)
{
	if (GM->isIconUnlocked(id, IconType::Special))
		return true;
	showUnlockPopup(id, UnlockType::Special);
	return false;
}

bool GJGarageLayer::checkDart(int id)
{
	if (GM->isIconUnlocked(id, IconType::Dart))
		return true;
	showUnlockPopup(id, UnlockType::Dart);
	return false;
}

bool GJGarageLayer::checkRobot(int id)
{
	if (GM->isIconUnlocked(id, IconType::Robot))
		return true;
	showUnlockPopup(id, UnlockType::Robot);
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
	case UnlockType::Ship: prefix = "ship"; break;
	case UnlockType::Ball: prefix = "ball"; break;
	case UnlockType::Bird: prefix = "bird"; break;
	case UnlockType::Dart: prefix = "dart"; break;
	case UnlockType::Robot: prefix = "robot"; break;
	case UnlockType::Special: prefix = "special"; break;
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
	case UnlockType::Ship: prefix = "ship"; break;
	case UnlockType::Ball: prefix = "ball"; break;
	case UnlockType::Bird: prefix = "bird"; break;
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

std::string GJGarageLayer::getLockFrame(int id, UnlockType type)
{
	if (GameStatsManager::sharedState()->isLiteUnlockable(achievementForUnlock(id, type)))
		return "GJ_lock_001.png";
	return "GJ_lockGray_001.png";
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
	case UnlockType::Ship: typeName = "ship"; break;
	case UnlockType::Ball: typeName = "ball"; break;
	case UnlockType::Bird: typeName = "ufo"; break;
	case UnlockType::Dart: typeName = "wave"; break;
	case UnlockType::Robot: typeName = "robot"; break;
	case UnlockType::Special: typeName = "trail"; break;

	default: typeName = " "; break;
	}

	std::string text = CCString::createWithFormat("%s to <cl>unlock</c> this <cg>%s</c>!", description.c_str(), typeName)->getCString();

	bool isRate = id == 13 && type == UnlockType::Cube;
	const char* button1;
	const char* button2;
	if (isRate) {
		button1 = "Close";
		button2 = "Rate Now!";
	}
	else if (type == UnlockType::Col2 && id == 13) {
		button1 = "Close";
		button2 = "Like Now!";
	}
	else {
		button1 = "OK";
		button2 = NULL;
	}

	FLAlertLayer* alert = FLAlertLayer::create(this, "Locked", text.c_str(), button1, button2, 300.0f);
	if (isRate)
		alert->setTag(1);
	else if (type == UnlockType::Col2 && id == 13)
		alert->setTag(2);
	alert->show();
}

void GJGarageLayer::playShadowEffect()
{
	CCCircleWave* wave = CCCircleWave::create(20.0f, 60.0f, 0.3f, false);
	wave->setBlendAdditive(false);
	wave->setColor(ccc3(0, 0, 0));
	wave->setOpacityMod(0.5f);
	wave->setPosition(m_playerObject->getPosition());
	addChild(wave, -1);
}

void GJGarageLayer::playRainbowEffect()
{
	CCCircleWave* wave = CCCircleWave::create(4.0f, 64.0f, 0.5f, false);
	wave->setBlendAdditive(true);
	wave->setColor(ccc3(255, 0, 0));
	wave->setOpacityMod(0.8f);
	wave->setPosition(m_playerObject->getPosition());
	addChild(wave, -1);
	wave->setLineWidth(4);
	wave->setCircleMode(CircleMode::Outline);

	wave = CCCircleWave::create(1.0f, 60.0f, 0.5f, false);
	wave->setBlendAdditive(true);
	wave->setColor(ccc3(0, 255, 0));
	wave->setOpacityMod(0.8f);
	wave->setPosition(m_playerObject->getPosition());
	addChild(wave, -1);
	wave->setLineWidth(4);
	wave->setCircleMode(CircleMode::Outline);

	wave = CCCircleWave::create(20.0f, 60.0f, 0.5f, false);
	wave->setBlendAdditive(true);
	wave->setColor(ccc3(0, 0, 255));
	wave->setOpacityMod(1.0f);
	wave->setPosition(m_playerObject->getPosition());
	addChild(wave, -1);
	wave->setLineWidth(4);
}