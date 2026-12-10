#include "EditLevelLayer.h"
#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "GameManager.h"
#include "GameLevelManager.h"
#include "GameSoundManager.h"
#include "GameToolbox.h"
#include "LevelTools.h"
#include "LevelBrowserLayer.h"
#include "LevelEditorLayer.h"
#include "LocalLevelManager.h"
#include "PlatformToolbox.h"
#include "PlayLayer.h"
#include "TextArea.h"
#include "ShareLevelLayer.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary
EditLevelLayer::EditLevelLayer()
{
	m_buttonMenu = nullptr;
	m_level = nullptr;
	m_descText = nullptr;
	m_textInputs = nullptr;
	m_isBusy = false;
	m_levelType = 0;
	m_uploadPopup = nullptr;
}

// 0x2eb640
EditLevelLayer::~EditLevelLayer()
{
	CC_SAFE_RELEASE(m_textInputs);
	CC_SAFE_RELEASE(m_level);
	if (m_uploadPopup)
		m_uploadPopup->setDelegate(nullptr);
	if (GameLevelManager::sharedState()->getUActionDelegate() == this)
		GameLevelManager::sharedState()->setUActionDelegate(nullptr);
}

EditLevelLayer* EditLevelLayer::create(GJGameLevel* level)
{
	EditLevelLayer* pRet = new EditLevelLayer();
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

CCScene* EditLevelLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(EditLevelLayer::create(level));
	return scene;
}

bool EditLevelLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	m_level = level;
	m_level->retain();
	if (!m_level->getLevelName().empty())
		m_level->setTempName(m_level->getLevelName());
	m_levelName = m_level->getLevelName();
	m_levelType = (int)level->getLevelType();
	GameManager::sharedState()->setLastLevelID(m_level->getM_ID());

	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* bg = CCSprite::create("GJ_gradientBG.png");
	bg->setAnchorPoint(ccp(0, 0));
	addChild(bg, -2);
	bg->setScaleX((winSize.width + 10.0f) / bg->getTextureRect().size.width);
	bg->setScaleY((winSize.height + 10.0f) / bg->getTextureRect().size.height);
	bg->setPosition(ccp(-5, -5));
	bg->setColor(ccc3(0, 102, 255));

	CCSprite* sideArtL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtL->setAnchorPoint(ccp(0, 0));
	sideArtL->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	addChild(sideArtL, 1);

	CCSprite* sideArtR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtR->setAnchorPoint(ccp(1, 0));
	sideArtR->setPosition(ccp(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	sideArtR->setFlipX(true);
	addChild(sideArtR, 1);

	m_textInputs = CCArray::create();
	m_textInputs->retain();

	CCRect bgRect(0, 0, 80, 80);

	// level name
	CCPoint namePos = ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenTop() - 30.0f);
	CCScale9Sprite* nameBg = CCScale9Sprite::create("square02b_001.png", bgRect);
	nameBg->setOpacity(255);
	nameBg->setContentSize(CCSize(365, 40));
	addChild(nameBg, -1);
	nameBg->setPosition(namePos);
	nameBg->setColor(ccc3(0, 56, 141));

	if (m_level->getLevelVersion() > 1 || m_level->getIsUploaded())
	{
		CCLabelBMFont* nameLabel = CCLabelBMFont::create(m_level->getLevelName().c_str(), "goldFont.fnt");
		addChild(nameLabel, 20);
		nameLabel->setPosition(namePos);
	}
	else
	{
		CCTextInputNode* nameInput = CCTextInputNode::create(300, 50, "Level Name", "Thonburi", 24, "bigFont.fnt");
		addChild(nameInput, 18);
		nameInput->setDelegate(this);
		nameInput->setTag(1);
		nameInput->setPosition(namePos);
		nameInput->setCharLimit(20);
		nameInput->setProfanityFilter(true);
		if (m_level->getLevelName() != "")
			nameInput->setString(level->getLevelName());
		nameInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
		nameInput->setLabelPlaceholderScale(0.7f);
		m_textInputs->addObject(nameInput);
	}

	// description
	CCPoint descPos = ccp(winSize.width * 0.5f, winSize.height * 0.5f + 65.0f);
	CCScale9Sprite* descBg = CCScale9Sprite::create("square02b_001.png", bgRect);
	descBg->setOpacity(255);
	descBg->setContentSize(CCSize(365, 60));
	addChild(descBg, -1);
	descBg->setPosition(descPos);
	descBg->setColor(ccc3(0, 56, 141));

	CCTextInputNode* descInput = CCTextInputNode::create(365, 50, "Description [Optional]", "Thonburi", 24, nullptr);
	descInput->setProfanityFilter(false);
	addChild(descInput, 20);
	descInput->setDelegate(this);
	descInput->setTag(2);
	descInput->setPosition(descPos);
	descInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,-!?:;)(/\\\"'`*=+-_%[]<>|@&^#{}%$~");
	descInput->setCharLimit(140);
	m_textInputs->addObject(descInput);
	descInput->getTextField()->setVisible(false);
	descInput->setScale(0.9f);

	m_descText = TextArea::create("", "chatFont.fnt", 1.0f, 315.0f, ccp(0.5f, 0.5f), 20.0f, false);
	addChild(m_descText);
	m_descText->setPosition(descPos);
	updateDescText("");

	if (m_level->getUnpackedLevelDescription() != "")
		descInput->setString(level->getUnpackedLevelDescription());

	// edit / play / share
	m_buttonMenu = CCMenu::create();
	addChild(m_buttonMenu);

	CCMenuItemSpriteExtra* editBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_editBtn_001.png"), nullptr, this, menu_selector(EditLevelLayer::onEdit));
	m_buttonMenu->addChild(editBtn);
	CCSprite* playSpr = CCSprite::createWithSpriteFrameName("GJ_playBtn2_001.png");
	CCMenuItemSpriteExtra* playBtn = CCMenuItemSpriteExtra::create(playSpr, nullptr, this, menu_selector(EditLevelLayer::onPlay));
	m_buttonMenu->addChild(playBtn);
	CCMenuItemSpriteExtra* shareBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_shareBtn_001.png"), nullptr, this, menu_selector(EditLevelLayer::onShare));
	m_buttonMenu->addChild(shareBtn);
	m_buttonMenu->alignItemsHorizontallyWithPadding(20.0f);
	m_buttonMenu->setPosition(ccp(m_buttonMenu->getPosition().x, winSize.height * 0.5f - 25.0f));

	setupLevelInfo();

	if (m_level->getLevelVersion() > 1 || m_level->getIsUploaded())
	{
		CCMenuItemSpriteExtra* updateBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_updateBtn_001.png"), nullptr, this, menu_selector(EditLevelLayer::onUpdateDescription));
		m_buttonMenu->addChild(updateBtn);
		updateBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(30.0f, descPos.y)));
	}

	// side buttons
	CCMenu* sideMenu = CCMenu::create();
	addChild(sideMenu);

	CCPoint deletePos = ccp(CCDirector::sharedDirector()->getScreenRight() - 30.0f, CCDirector::sharedDirector()->getScreenTop() - 30.0f);
	CCSprite* deleteSpr = CCSprite::createWithSpriteFrameName("GJ_deleteBtn_001.png");
	CCMenuItemSpriteExtra* deleteBtn = CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(EditLevelLayer::confirmDelete));
	sideMenu->addChild(deleteBtn);
	deleteBtn->setPosition(sideMenu->convertToNodeSpace(deletePos));

	CCSprite* helpSpr = CCSprite::createWithSpriteFrameName("GJ_helpBtn_001.png");
	helpSpr->setScale(deleteSpr->getContentSize().width / helpSpr->getContentSize().width);
	CCMenuItemSpriteExtra* helpBtn = CCMenuItemSpriteExtra::create(helpSpr, nullptr, this, menu_selector(EditLevelLayer::onHelp));
	sideMenu->addChild(helpBtn);
	helpBtn->setPosition(deleteBtn->getPosition() + ccp(0, -60));

	CCMenuItemSpriteExtra* cloneBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_duplicateBtn_001.png"), nullptr, this, menu_selector(EditLevelLayer::confirmClone));
	sideMenu->addChild(cloneBtn);
	cloneBtn->setPosition(helpBtn->getPosition() + ccp(0, -60));

	CCMenuItemSpriteExtra* moveToTopBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_orderUpBtn_001.png"), nullptr, this, menu_selector(EditLevelLayer::confirmMoveToTop));
	sideMenu->addChild(moveToTopBtn);
	moveToTopBtn->setPosition(cloneBtn->getPosition() + ccp(0, -60));

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(EditLevelLayer::onBack));
	backBtn->setSizeMult(2.0f);
	CCMenu* backMenu = CCMenu::create(backBtn, NULL);
	addChild(backMenu, 1);
	backMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));

	CCMenu* infoMenu = CCMenu::create();
	addChild(infoMenu, 2);
	CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"), nullptr, this, menu_selector(EditLevelLayer::onLevelInfo));
	infoBtn->setSizeMult(2.0f);
	infoMenu->addChild(infoBtn);
	infoMenu->setPosition(ccp(CCDirector::sharedDirector()->getScreenLeft() + 30.0f, CCDirector::sharedDirector()->getScreenBottom() + 30.0f));

	if (PlatformToolbox::isControllerConnected())
	{
		GameToolbox::addBackButton(this, backBtn);
		CCSprite* startSpr = CCSprite::createWithSpriteFrameName("controllerBtn_Start_001.png");
		playSpr->addChild(startSpr);
		startSpr->setPosition(ccp(playSpr->getContentSize().width * 0.5f, playSpr->getContentSize().height * 0.5f - 40.0f));
	}

	return true;
}

void EditLevelLayer::setupLevelInfo()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCArray* items = CCArray::create();

	CCNode* timeNode = CCNode::create();
	addChild(timeNode);
	CCNode* songNode = CCNode::create();
	addChild(songNode);
	CCNode* infoNode = CCNode::create();
	addChild(infoNode);

	CCSprite* timeIcon = CCSprite::createWithSpriteFrameName("GJ_timeIcon_001.png");
	timeNode->addChild(timeIcon);
	CCSprite* noteIcon = CCSprite::createWithSpriteFrameName("GJ_noteIcon_001.png");
	songNode->addChild(noteIcon);
	CCSprite* infoIcon = CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png");
	infoNode->addChild(infoIcon);

	CCLabelBMFont* lengthLabel = CCLabelBMFont::create(GJGameLevel::lengthKeyToString(m_level->getLevelLength()).c_str(), "bigFont.fnt");
	timeNode->addChild(lengthLabel);
	lengthLabel->setScale(100.0f / lengthLabel->getContentSize().width > 0.5f ? 0.5f : 100.0f / lengthLabel->getContentSize().width);

	CCLabelBMFont* songLabel = CCLabelBMFont::create(m_level->getSongName().c_str(), "bigFont.fnt");
	songNode->addChild(songLabel);
	songLabel->setScale(100.0f / songLabel->getContentSize().width > 0.5f ? 0.5f : 100.0f / songLabel->getContentSize().width);

	std::string status;
	if (m_level->getIsUploaded())
		status = "Uploaded";
	else if (m_level->getIsVerified())
		status = "Verified";
	else
	{
		status = "Unverified";
		if (m_level->getCoins() > 0)
		{
			status = "Unverified\nReq. Coins: ";
			bool first = true;
			if (!m_level->getCoin1Verified())
			{
				status.append("1");
				first = false;
			}
			if (m_level->getCoins() > 1 && !m_level->getCoin2Verified())
			{
				if (!first)
					status.append(", ");
				status.append("2");
				first = false;
			}
			if (m_level->getCoins() > 2 && !m_level->getCoin3Verified())
			{
				if (!first)
					status.append(", ");
				status.append("3");
			}
		}
	}
	CCLabelBMFont* statusLabel = CCLabelBMFont::create(status.c_str(), "bigFont.fnt");
	infoNode->addChild(statusLabel);
	statusLabel->limitLabelWidth(100.0f, 0.5f, 0.0f);

	infoIcon->setPosition(infoIcon->getPosition() + ccp(0, 2));

	// the offset is a file-static CCPoint in .bss (0x75fc34) with no initializer found, i.e. (0, 0)
	items->removeAllObjects();
	items->addObject(timeIcon);
	items->addObject(lengthLabel);
	GameToolbox::alignItemsHorisontally(items, 4.0f, CCPointZero);

	items->removeAllObjects();
	items->addObject(noteIcon);
	items->addObject(songLabel);
	GameToolbox::alignItemsHorisontally(items, 4.0f, CCPointZero);

	items->removeAllObjects();
	items->addObject(infoIcon);
	items->addObject(statusLabel);
	GameToolbox::alignItemsHorisontally(items, 4.0f, CCPointZero);

	items->removeAllObjects();
	items->addObject(timeNode);
	items->addObject(songNode);
	items->addObject(infoNode);
	GameToolbox::alignItemsHorisontally(items, 140.0f, ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 55.0f));

	CCLabelBMFont* versionLabel = CCLabelBMFont::create(CCString::createWithFormat("Version: %i", m_level->getLevelVersion())->getCString(), "goldFont.fnt");
	addChild(versionLabel);

	const char* idText = "ID: na";
	if (m_level->getLevelID())
		idText = CCString::createWithFormat("ID: %i", m_level->getLevelID())->getCString();
	if (m_level->getOriginalLevel())
		idText = CCString::createWithFormat("%s (%i)", idText, m_level->getOriginalLevel())->getCString();
	CCLabelBMFont* idLabel = CCLabelBMFont::create(idText, "goldFont.fnt");
	addChild(idLabel);

	CCPoint bottomPos = ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 14.0f);
	versionLabel->setPosition(bottomPos + ccp(-75, 0));
	idLabel->setPosition(bottomPos + ccp(75, 0));
	versionLabel->setScale(0.6f);
	if (idLabel->getContentSize().width > 150.0f)
		idLabel->setScale(150.0f / idLabel->getContentSize().width);
	idLabel->setScale(0.6f > idLabel->getScale() ? idLabel->getScale() : 0.6f);
}

void EditLevelLayer::closeTextInputs()
{
	for (unsigned int i = 0; i < m_textInputs->count(); i++)
		static_cast<CCTextInputNode*>(m_textInputs->objectAtIndex(i))->onClickTrackNode(false);
}

void EditLevelLayer::updateDescText(char const* text)
{
	if (std::string(text) == std::string(""))
	{
		m_descText->setString("Description [Optional]");
		m_descText->colorAllCharactersTo(ccc3(120, 170, 240));
	}
	else
	{
		m_descText->setString(text);
		m_descText->colorAllCharactersTo(ccWHITE);
	}
}

void EditLevelLayer::textChanged(CCTextInputNode* input)
{
	if (input->getTag() == 1)
		m_level->setLevelName(input->getString().c_str());
	else if (input->getTag() == 2)
		updateDescText(input->getString().c_str());
}

void EditLevelLayer::textInputOpened(CCTextInputNode* input)
{
	std::string str = input->getString();
	if (input->getTag() == 1)
	{
		if (str == "")
			input->updateLabel(" ");
	}
	else if (input->getTag() == 2)
	{
		m_descText->setString(str.c_str());
	}
}

void EditLevelLayer::textInputClosed(CCTextInputNode* input)
{
	switch (input->getTag())
	{
	case 1:
	{
		std::string str = input->getString();
		m_level->setLevelName(str);
		input->updateLabel(input->getString().c_str());
		break;
	}
	case 2:
	{
		std::string str = input->getString();
		m_level->setLevelDesc(LevelTools::base64EncodeString(str));
		updateDescText(str.c_str());
		break;
	}
	case 3:
	{
		std::string str = input->getString();
		GameManager::sharedState()->setPlayerName(str);
		break;
	}
	}
}

// 0x2ef6e0 (2.011: no editor guide prompt any more)
void EditLevelLayer::onEdit(CCObject* sender)
{
	if (CCDirector::sharedDirector()->getIsTransitioning())
		return;
	if (m_isBusy)
		return;
	closeTextInputs();
	setKeypadEnabled(false);
	m_isBusy = true;
	GameManager::sharedState()->setLastScene(LastGameScene::unk3);
	verifyLevelName();
	GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, LevelEditorLayer::scene(m_level)));
}

// 0x2ef830
void EditLevelLayer::onPlay(CCObject* sender)
{
	if (CCDirector::sharedDirector()->getIsTransitioning())
		return;
	if (m_isBusy)
		return;
	closeTextInputs();
	setKeypadEnabled(false);
	m_isBusy = true;
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	GameSoundManager::sharedManager()->playEffect("playSound_01.ogg", 1.0f, 0.0f, 0.3f);
	verifyLevelName();
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(EditLevelLayer::playStep2)), NULL));
}

void EditLevelLayer::playStep2()
{
	GameSoundManager::sharedManager()->playBackgroundMusic(m_level->getAudioFileName(), false, true);
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(EditLevelLayer::playStep3)), NULL));
}

void EditLevelLayer::playStep3()
{
	GameManager::sharedState()->setLastScene(LastGameScene::unk3);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
}

void EditLevelLayer::keyDown(enumKeyCodes key)
{
	// 0x20 = Space, 0x3ed = the controller Start button init() shows a hint for
	if (key == 0x20 || key == 0x3ed)
		onPlay(nullptr);
	else
		CCLayer::keyDown(key);
}

// 0x2ef030
void EditLevelLayer::onTest(CCObject* sender)
{
	closeTextInputs();
	GameManager::sharedState()->setLastScene(LastGameScene::unk3);
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_level)));
}

void EditLevelLayer::onShare(CCObject* sender)
{
	if (m_level->getLevelString().compare("") == 0)
	{
		FLAlertLayer::create(nullptr, "Empty", "You can't share an empty level.", "OK", nullptr, 300.0f)->show();
	}
	else if (m_level->getLevelName().compare("") == 0)
	{
		FLAlertLayer::create(nullptr, "No Name", "You must name your level before sharing it.", "OK", nullptr, 300.0f)->show();
	}
	else if (!m_level->getIsVerified())
	{
		FLAlertLayer::create(nullptr, "Unverified",
			"You can't share a level until you've <cg>completed</c> it. Complete the level in <cl>normal mode</c> to verify that it can be done!\n<cy>(A level cannot be verified if it contains a start pos)</c>",
			"OK", nullptr, 300.0f)->show();
	}
	else if (m_level->getIsUploaded())
	{
		FLAlertLayer::create(nullptr, "Uploaded", "This version has already been submitted", "OK", nullptr, 300.0f)->show();
	}
	else
	{
		closeTextInputs();
		ShareLevelLayer::create(m_level)->show();
	}
}

void EditLevelLayer::onHelp(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Editor Guide", "Do you want to open the editor guide now?", "NO", "YES", 300.0f);
	alert->setTag(6);
	alert->show();
}

void EditLevelLayer::onBack(CCObject* sender)
{
	if (CCDirector::sharedDirector()->getIsTransitioning())
		return;
	closeTextInputs();
	verifyLevelName();
	setKeypadEnabled(false);

	std::string key = GameLevelManager::sharedState()->getLastSearchKey();
	CCScene* scene = GameLevelManager::sharedState()->getSearchScene(key.c_str());
	if (GameLevelManager::sharedState()->getCreatedNewLevel() || !scene)
	{
		GameLevelManager::sharedState()->setCreatedNewLevel(false);
		scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::MyLevels));
	}
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, scene));
}

void EditLevelLayer::verifyLevelName()
{
	if (m_level->getLevelName().empty())
	{
		if (m_level->getTempName().empty())
			m_level->setLevelName("Unknown");
		else
			m_level->setLevelName(m_level->getTempName());
	}

	std::string oldName = m_levelName;
	if (m_level->getLevelName() == oldName)
		return;

	m_level->setLevelRev(0);
	CCArray* levels = LocalLevelManager::sharedState()->getAllLevelsWithName(m_level->getLevelName());
	if (levels->count() <= 1)
		return;

	int maxRev = 0;
	for (unsigned int i = 0; i < levels->count(); i++)
	{
		GJGameLevel* other = static_cast<GJGameLevel*>(levels->objectAtIndex(i));
		if (maxRev < other->getLevelRev())
			maxRev = other->getLevelRev();
	}
	m_level->setLevelRev(maxRev + 1);
}

void EditLevelLayer::onLevelInfo(CCObject* sender)
{
	std::string info = CCString::createWithFormat("<cy>%s</c>\n<cg>Total Attempts</c>: %i\n<cl>Total Jumps</c>: %i\n<cp>Objects</c>: %i",
		m_level->getLevelName().c_str(), m_level->getAttempts(), m_level->getJumps(), m_level->getObjectCount())->getCString();
	FLAlertLayer::create(nullptr, "Level Stats", info.c_str(), "OK", nullptr, 300.0f)->show();
}

void EditLevelLayer::keyBackClicked()
{
	onBack(nullptr);
}

void EditLevelLayer::confirmClone(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Clone Level", "Create a <cl>copy</c> of this <cg>level</c>?", "NO", "YES", 300.0f);
	alert->setTag(7);
	alert->show();
}

void EditLevelLayer::confirmDelete(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Delete Level", "Are you sure you want to <cr>delete</c> this level?\n<cy>(Cannot be undone)</c>", "NO", "YES", 340.0f);
	alert->setTag(4);
	alert->show();
}

void EditLevelLayer::onClone()
{
	if (CCDirector::sharedDirector()->getIsTransitioning() || m_isBusy)
		return;

	setKeypadEnabled(false);
	m_isBusy = true;
	GameManager::sharedState()->setLastScene(LastGameScene::EditorLevels);

	GJGameLevel* newLevel = GameLevelManager::sharedState()->createNewLevel();
	newLevel->setLevelString(m_level->getLevelString());
	verifyLevelName();

	std::string levelName = m_level->getLevelName();
	const char* name = levelName.c_str();
	if (strlen(name) <= 18)
		name = CCString::createWithFormat("%s 2", m_level->getLevelName().c_str())->getCString();
	newLevel->setLevelName(name);
	newLevel->setAudioTrack(m_level->getAudioTrack());
	newLevel->setSongID(m_level->getSongID());
	newLevel->setTwoPlayerMode(m_level->getTwoPlayerMode());
	newLevel->setOriginalLevel(m_level->getOriginalLevel() ? m_level->getOriginalLevel() : 0);

	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, EditLevelLayer::scene(newLevel)));
}

void EditLevelLayer::onDelete()
{
	m_buttonMenu->setEnabled(false);
	GameLevelManager::sharedState()->deleteLevel(m_level);
	onBack(nullptr);
}

void EditLevelLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
	if (layer->getTag() == 4 && button2Clicked)
	{
		onDelete();
	}
	else if (layer->getTag() == 7 && button2Clicked)
	{
		onClone();
	}
	else if (layer->getTag() == 8 && button2Clicked)
	{
		onMoveToTop();
	}
	else if (layer->getTag() == 5)
	{
		if (button2Clicked)
		{
			GameManager::sharedState()->openEditorGuide();
		}
		else
		{
			onEdit(nullptr);
		}
	}
	else if (layer->getTag() == 9 && button2Clicked)
	{
		closeTextInputs();
		GameLevelManager::sharedState()->setUActionDelegate(this);
		if (GameLevelManager::sharedState()->updateDescription(m_level->getLevelID(), m_level->getLevelDesc()))
		{
			if (m_uploadPopup)
			{
				m_uploadPopup->setDelegate(nullptr);
				m_uploadPopup = nullptr;
			}
			m_uploadPopup = UploadActionPopup::create(this, "Updating description...");
			m_uploadPopup->show();
		}
	}
	else if (layer->getTag() == 6 && button2Clicked)
	{
		GameManager::sharedState()->openEditorGuide();
	}
}

// 0x2eaef0
void EditLevelLayer::confirmMoveToTop(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Move to Top", "Move this level to the top of the created levels list?", "NO", "YES", 300.0f);
	alert->setTag(8);
	alert->show();
}

// 0x2ef0a0
void EditLevelLayer::onMoveToTop()
{
	LocalLevelManager::sharedState()->moveLevelToTop(m_level);
}

// 0x2eb270
void EditLevelLayer::onUpdateDescription(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Update Level Desc", "Do you want to <cg>update</c> the level <cl>description</c>?", "Cancel", "Update", 380.0f);
	alert->setTag(9);
	alert->show();
}

// 0x2eb810
void EditLevelLayer::uploadActionFinished(int id, int type)
{
	if (!m_level || m_level->getLevelID() != id)
		return;
	if (!m_uploadPopup)
		return;
	m_uploadPopup->showSuccessMessage(std::string("Description updated!"));
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}

// 0x2eb980
void EditLevelLayer::uploadActionFailed(int id, int type)
{
	if (!m_level || m_level->getLevelID() != id)
		return;
	if (!m_uploadPopup)
		return;
	m_uploadPopup->showFailMessage("Failed. Please try again later.");
	m_uploadPopup->setDelegate(nullptr);
	m_uploadPopup = nullptr;
}

// 0x2eae40
void EditLevelLayer::onClosePopup(UploadActionPopup* popup)
{
	popup->closePopup();
	m_uploadPopup = nullptr;
}
