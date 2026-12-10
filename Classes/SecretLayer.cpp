#include "SecretLayer.h"
#include "AppDelegate.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "GameStatsManager.h"
#include "GameSoundManager.h"
#include "AchievementManager.h"
#include "PlatformToolbox.h"
#include "MenuLayer.h"
#include "CCCircleWave.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary
SecretLayer::SecretLayer()
{
	m_basicMessageIdx = -1;
	m_threadID = 0;
	m_threadStep = 0;
	m_basicMessageCount = 0;
	m_codeStep = 0;
	m_textInput = nullptr;
	m_messageLabel = nullptr;
	m_threads = nullptr;
}

SecretLayer::~SecretLayer()
{
	CC_SAFE_RELEASE(m_threads);
}

SecretLayer* SecretLayer::create()
{
	SecretLayer* ret = new SecretLayer();
	if (ret->init())
	{
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

CCScene* SecretLayer::scene()
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	scene->addChild(SecretLayer::create());
	return scene;
}

bool SecretLayer::init()
{
	if (!CCLayer::init())
		return false;

	GameManager::sharedState()->fadeInMusic("secretLoop.mp3");
	setKeypadEnabled(true);
	setKeyboardEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_threads = CCDictionary::create();
	m_threads->retain();

	// a thread stays available until its achievement is earned
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret06"))
		m_threads->setObject(nodeWithTag(6), 6);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret07"))
		m_threads->setObject(nodeWithTag(7), 7);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret08"))
		m_threads->setObject(nodeWithTag(8), 8);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret09"))
		m_threads->setObject(nodeWithTag(9), 9);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret10"))
		m_threads->setObject(nodeWithTag(10), 10);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret13"))
		m_threads->setObject(nodeWithTag(13), 13);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret14"))
		m_threads->setObject(nodeWithTag(14), 14);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret15"))
		m_threads->setObject(nodeWithTag(15), 15);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret16"))
		m_threads->setObject(nodeWithTag(16), 16);
	if (!AchievementManager::sharedState()->isAchievementEarned("geometry.ach.secret17"))
		m_threads->setObject(nodeWithTag(17), 17);
	m_threads->setObject(nodeWithTag(1), 1);
	m_threads->setObject(nodeWithTag(2), 2);
	m_threads->setObject(nodeWithTag(3), 3);
	m_threads->setObject(nodeWithTag(4), 4);
	m_threads->setObject(nodeWithTag(5), 5);
	m_threads->setObject(nodeWithTag(20), 20);
	m_threads->setObject(nodeWithTag(21), 21);

	CCSprite* bg = CCSprite::create("GJ_gradientBG.png");
	bg->setAnchorPoint(CCPoint(0.0f, 0.0f));
	addChild(bg, -3);
	bg->setScaleX((winSize.width + 10.0f) / bg->getTextureRect().size.width);
	bg->setScaleY((winSize.height + 10.0f) / bg->getTextureRect().size.height);
	bg->setPosition(CCPoint(-5.0f, -5.0f));
	bg->setColor(ccc3(0, 75, 100));

	CCRect rect = CCRect(0.0f, 0.0f, 40.0f, 40.0f);

	CCLabelBMFont* title = CCLabelBMFont::create("The Vault", "goldFont.fnt");
	title->setScale(1.0f);
	addChild(title);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height - 24.0f));

	CCPoint inputPos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f);

	m_messageLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	addChild(m_messageLabel);
	m_messageLabel->setPosition(inputPos + CCPoint(0.0f, 40.0f));
	updateMessageLabel(getMessage());

	CCScale9Sprite* inputBg = CCScale9Sprite::create("square02b_small.png", rect);
	inputBg->setOpacity(100);
	inputBg->setContentSize(CCSize(200.0f, 40.0f));
	addChild(inputBg, -2);
	inputBg->setPosition(inputPos);
	inputBg->setColor(ccc3(0, 0, 0));

	m_textInput = CCTextInputNode::create(180.0f, 50.0f, "...", "Thonburi", 24, "bigFont.fnt");
	addChild(m_textInput, 20);
	m_textInput->setDelegate(this);
	m_textInput->setPosition(inputPos);
	m_textInput->setMaxLabelScale(0.7f);
	m_textInput->setMaxLabelWidth(180.0f);
	m_textInput->getTextField()->setVisible(false);
	m_textInput->setCharLimit(20);
	m_textInput->setAllowedChars(" abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789");
	updateSearchLabel("");

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), nullptr, this, menu_selector(SecretLayer::onBack));
	backBtn->setSizeMult(1.5f);
	CCMenu* menu = CCMenu::create(backBtn, nullptr);
	addChild(menu, 1);
	menu->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));

	if (PlatformToolbox::isControllerConnected())
		GameToolbox::addBackButton(this, backBtn);

	m_submitButton = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_secretLock_001.png"), nullptr, this, menu_selector(SecretLayer::onSubmit));
	menu->addChild(m_submitButton);
	m_submitButton->setPosition(menu->convertToNodeSpace(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 20.0f)));
	m_submitButton->setSizeMult(0.7f);

	return true;
}

CCNode* SecretLayer::nodeWithTag(int tag)
{
	CCNode* node = CCNode::create();
	node->setTag(tag);
	return node;
}

void SecretLayer::selectAThread()
{
	m_threadID = static_cast<CCNode*>(m_threads->randomObject())->getTag();
	m_threadStep = 0;
}

std::string SecretLayer::getMessage()
{
	int count = m_basicMessageCount;
	if (m_threadID == 0)
	{
		if (m_codeStep > 0)
			return getBasicMessage();
		if (CCRANDOM_0_1() > 1.0f - count * 0.03f)
			selectAThread();
		if (m_threadID == 0)
			return getBasicMessage();
	}
	return getThreadMessage();
}

std::string SecretLayer::getBasicMessage()
{
	m_basicMessageCount++;
	if (m_basicMessageIdx < 0)
		m_basicMessageIdx = (int)roundf(CCRANDOM_0_1() * 10.0f);
	else
		m_basicMessageIdx++;

	if (m_basicMessageIdx > 29)
	{
		m_basicMessageIdx = 0;
		return "How did you get in here?!";
	}

	switch (m_basicMessageIdx)
	{
	case 0: return "How did you get in here?!";
	case 1: return "What are you poking around for?";
	case 2: return "Don't you have better things to do?";
	case 3: return "There is no spoon";
	case 4: return "Go away!";
	case 5: return "I should have hid this room better...";
	case 6: return "You're not supposed to be in here...";
	case 7: return "RubRub won't like this...";
	case 8: return "zzzZZZZ...";
	case 10: return "Why U touch my stuff?";
	case 11: return "RubRub better not find you in here...";
	case 12: return "Can't you just leave?";
	case 13: return "This is not the room you are looking for...";
	case 14: return "Sneaky sneaky...";
	case 15: return "It's my precious...";
	case 16: return "You shall not pass!";
	case 17: return "Don't push the button!";
	case 18: return "You're gonna get me in trouble...";
	case 19: return "This is getting ridiculus...";
	case 20: return "Go collect some stars";
	case 21: return "Maybe there are new levels?";
	case 22: return "Just, stop bothering me";
	case 23: return "I'm gonna stop talking";
	case 24: return "...";
	case 25: return "......";
	case 26: return "GAH!";
	case 27: return "Your hopeless...";
	case 28: return "Really, still here?";
	case 29: return "Fine, press the button";
	case 9:
	default: return "Don't touch that!";
	}
}

std::string SecretLayer::getThreadMessage()
{
	m_basicMessageCount = 0;
	std::string message = "zzzzzzZZZZZZZZZ";

	switch (m_threadID)
	{
	case 1:
		switch (m_threadStep)
		{
		case 0: message = "So... whats up?"; break;
		case 1: message = "The back button is in the corner."; break;
		case 2: message = "Ready to leave yet?"; break;
		case 3: message = "Whenever you're ready..."; break;
		case 4: message = "Fine, I can wait."; m_threadID = 0; break;
		}
		break;
	case 2:
		switch (m_threadStep)
		{
		case 0: message = "I have an idea for a gamemode"; break;
		case 1: message = "You play as a cube"; break;
		case 2: message = "that can jump"; break;
		case 3: message = "...and there are spikes"; break;
		case 4: message = "nevermind..."; m_threadID = 0; break;
		}
		break;
	case 3:
		switch (m_threadStep)
		{
		case 0: message = "Look behind you!"; break;
		case 1: message = "I thought I saw something"; break;
		case 2: message = "Maybe it's just my imagination"; break;
		case 3: message = "Or was it?"; break;
		case 4: message = "DUN DUN DUN!"; m_threadID = 0; break;
		}
		break;
	case 4:
		switch (m_threadStep)
		{
		case 0: message = "Don't you get tired of clicking?"; break;
		case 1: message = "I mean, isn't it boring?"; break;
		case 2: message = "Click click click"; break;
		case 3: message = "Is that all you do?"; m_threadID = 0; break;
		}
		break;
	case 5:
		switch (m_threadStep)
		{
		case 0: message = "I heard a joke the other day"; break;
		case 1: message = "Two cubes walk into a bar"; break;
		case 2: message = "wait... did they walk or slide?"; break;
		case 3: message = "I don't think cubes can walk"; break;
		case 4: message = "Nevermind..."; m_threadID = 0; break;
		}
		break;
	case 6:
		switch (m_threadStep)
		{
		case 0: message = "Don't tell RubRub, but I stole an icon"; break;
		case 1: message = "He will never notice..."; break;
		case 2: message = "I hid it with my name as the password"; break;
		case 3: message = "Muahahaha!"; m_threadID = 0; break;
		}
		break;
	case 7:
		switch (m_threadStep)
		{
		case 0: message = "You're here for my gold, aren't you?"; break;
		case 1: message = "I had a secret coin once"; break;
		case 2: message = "It was so beautiful"; break;
		case 3: message = "I called it 'Sparky'"; m_threadID = 0; break;
		}
		break;
	case 8:
		switch (m_threadStep)
		{
		case 0: message = "You want a hint... don't you?"; break;
		case 1: message = "I've hidden a password in the game"; break;
		case 2: message = "I won't tell you where it is..."; break;
		case 3: message = "It's definitely not on the support page."; m_threadID = 0; break;
		}
		break;
	case 9:
		switch (m_threadStep)
		{
		case 0: message = "I like the new Robot mode"; break;
		case 1: message = "I even have my own Robot"; break;
		case 2: message = "RubRub gave it to me as a present"; break;
		case 3: message = "No, I won't give you a hint..."; break;
		case 4: message = "I said no..."; break;
		case 5: message = "You will have to ask RubRub..."; m_threadID = 0; break;
		}
		break;
	case 10:
		switch (m_threadStep)
		{
		case 0: message = "Ok, I will give you a hint."; break;
		case 1: message = "Without it, I'm dead."; break;
		case 2: message = "If I'm not, then I'm behind."; break;
		case 3: message = "What am I?"; break;
		case 4: message = "That didn't go very well..."; m_threadID = 0; break;
		}
		break;
	case 13:
		switch (m_threadStep)
		{
		case 0: message = "Why are you still here?"; break;
		case 1: message = "You're so stubborn"; break;
		case 2: message = "Stubborn as a Fox..."; break;
		case 3: message = "wait, that's not right"; break;
		case 4: message = "Gah, I forgot the word"; break;
		case 5: message = "Those animals that are stubborn"; break;
		case 6: message = "Nevermind..."; m_threadID = 0; break;
		}
		break;
	case 14:
		switch (m_threadStep)
		{
		case 0: message = "I have to admit";
			// falls through in the binary: step 0 ends up with step 1's message
		case 1: message = "It does get lonely sometimes"; break;
		case 2: message = "It's so quiet..."; break;
		case 3: message = "Except for the annoying music"; break;
		case 4: message = "Just keeps looping"; break;
		case 5: message = "Over and over and over"; break;
		case 6: message = "It never ends"; break;
		case 7: message = "It doesn't have an end"; break;
		case 8: message = "...no ending"; break;
		case 9: message = "That's like 5 hints"; m_threadID = 0; break;
		}
		break;
	case 15:
		switch (m_threadStep)
		{
		case 0: message = "There's a trail hidden somewhere"; break;
		case 1: message = "But RubRub didn't tell me where"; break;
		case 2: message = "...or what the password is"; break;
		case 3: message = "You will have to ask him"; break;
		case 4: message = "Fly, you fool!"; break;
		case 5: message = "...or use the force"; break;
		case 6: message = "Whichever comes first"; break;
		case 7: message = "Sneaky hobbitses..."; break;
		case 8: message = "Gryffindor!"; m_threadID = 0; break;
		}
		break;
	case 16:
		switch (m_threadStep)
		{
		case 0: message = "Secrets secrets secrets..."; break;
		case 1: message = "It's hard to keep track of"; break;
		case 2: message = "makes me feel Lost..."; break;
		case 3: message = "Maybe we are in a twilight zone?"; break;
		case 4: message = "Reminds me of a book I read"; break;
		case 5: message = "The pages were weird"; break;
		case 6: message = "Page one was page two"; break;
		case 7: message = "Page three was page six"; break;
		case 8: message = "Made it really hard to read"; m_threadID = 0; break;
		}
		break;
	case 17:
		switch (m_threadStep)
		{
		case 0: message = "I don't feel good about this..."; break;
		case 1: message = "RubRub will be back soon"; break;
		case 2: message = "...unless he's already here"; break;
		case 3: message = "Watching, waiting, lurking..."; break;
		case 4: message = "He knows every move I make"; break;
		case 5: message = "Every move YOU make"; break;
		case 6: message = "But maybe you can stop him?"; break;
		case 7: message = "Maybe you are the key?"; m_threadID = 0; break;
		}
		break;
	case 20:
		switch (m_threadStep)
		{
		case 0: message = "Are you always like this?"; break;
		case 1: message = "I mean, what's the point?"; break;
		case 2: message = "Let me guess, you're gonna push the button?"; break;
		case 3: message = "What a surprise..."; m_threadID = 0; break;
		}
		break;
	case 21:
		switch (m_threadStep)
		{
		case 0: message = "Roses are red"; break;
		case 1: message = "Violets are blue"; break;
		case 2: message = "Click the back button"; break;
		case 3: message = "So I get rid of you"; m_threadID = 0; break;
		}
		break;
	default:
		message = "zzzZZZZ";
		break;
	}

	m_threadStep++;
	return message;
}

void SecretLayer::updateMessageLabel(std::string message)
{
	m_messageLabel->setString(message.c_str());
	m_messageLabel->limitLabelWidth(320.0f, 0.6f, 0.0f);
}

void SecretLayer::updateSearchLabel(const char* text)
{
	CCLabelBMFont* label = m_textInput->getLabel();
	if (std::string(text) == std::string("") || std::string(text) == std::string("..."))
	{
		m_textInput->updateLabel("...");
		label->setColor(ccc3(108, 153, 216));
	}
	else
	{
		label->setColor(ccc3(255, 255, 255));
	}
}

void SecretLayer::textInputOpened(CCTextInputNode* input)
{
	if (input->getString() == "")
		m_textInput->updateLabel(" ");
}

void SecretLayer::textInputClosed(CCTextInputNode* input)
{
	updateSearchLabel(input->getString().c_str());
}

void SecretLayer::textChanged(CCTextInputNode* input)
{
	updateSearchLabel(input->getString().c_str());
}

void SecretLayer::FLAlert_Clicked(FLAlertLayer* layer, bool button2Clicked)
{
}

void SecretLayer::onSubmit(CCObject* sender)
{
	std::string input = m_textInput->getString();
	for (unsigned int i = 0; i < input.size(); i++)
		input[i] = tolower(input[i]);

	std::string playerName = GameManager::sharedState()->getPlayerName();
	for (unsigned int i = 0; i < playerName.size(); i++)
		playerName[i] = tolower(playerName[i]);

	m_textInput->setString("");

	int codeStep = m_codeStep;
	m_codeStep = 0;

	AchievementManager* am = AchievementManager::sharedState();
	if (input == "lenny")
	{
		if (!am->isAchievementEarned("geometry.ach.secret05"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret05", 100, false);
			updateMessageLabel("Noooooo!!!!");
			m_threadID = 0;
			return;
		}
	}
	else if (input == "sparky")
	{
		if (!am->isAchievementEarned("geometry.ach.secret06"))
		{
			GameSoundManager::sharedManager()->playEffect("highscoreGet02.ogg", 1.0f, 0.0f, 1.0f);
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret06", 100, false);
			GameStatsManager::sharedState()->storeUniqueItem("secret06");
			GameStatsManager::sharedState()->incrementStat("8");
			updateMessageLabel("My coin.. NOOOOOO!!!");
			playCoinEffect();
			m_threadID = 0;
			return;
		}
	}
	else if (input == "spooky")
	{
		if (!am->isAchievementEarned("geometry.ach.secret07"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret07", 100, false);
			updateMessageLabel("WHAT!? How did you know my name!?!");
			m_threadID = 0;
			return;
		}
	}
	else if (input == "blockbite")
	{
		if (!am->isAchievementEarned("geometry.ach.secret08"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret08", 100, false);
			updateMessageLabel("How do you know my secrets!?");
			m_threadID = 0;
			return;
		}
	}
	else if (input == "robotop")
	{
		if (!am->isAchievementEarned("geometry.ach.secret09"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret09", 100, false);
			updateMessageLabel("So he told you?...");
			m_threadID = 0;
			return;
		}
	}
	else if (input == "ahead" || input == "a head")
	{
		if (!am->isAchievementEarned("geometry.ach.secret10"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret10", 100, false);
			updateMessageLabel("You learn quickly!");
			m_threadID = 0;
			return;
		}
	}
	else if (input == "mule")
	{
		if (!am->isAchievementEarned("geometry.ach.secret13"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret13", 100, false);
			updateMessageLabel("Ah, right you are.");
			m_threadID = 0;
			return;
		}
	}
	else if (input == "neverending")
	{
		if (!am->isAchievementEarned("geometry.ach.secret14"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret14", 100, false);
			updateMessageLabel("You're pretty good at this");
			m_threadID = 0;
			return;
		}
	}
	else if (input == "gandalfpotter")
	{
		if (!am->isAchievementEarned("geometry.ach.secret15"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret15", 100, false);
			updateMessageLabel("That was weird...");
			m_threadID = 0;
			return;
		}
	}
	else if (input == playerName)
	{
		if (!am->isAchievementEarned("geometry.ach.secret17"))
		{
			GameManager::sharedState()->reportAchievementWithID("geometry.ach.secret17", 100, false);
			updateMessageLabel("He could be watching right now...");
			m_threadID = 0;
			return;
		}
	}
	else
	{
		const char* achID = "geometry.ach.secret16";
		if (!am->isAchievementEarned(achID) && codeStep >= 0 && codeStep <= 5)
		{
			bool matched = false;
			bool white = false;
			switch (codeStep)
			{
			case 0:
				if (input == "8") { updateMessageLabel(getBasicMessage()); matched = true; white = true; }
				break;
			case 1:
				if (input == "16") { updateMessageLabel("..."); matched = true; white = true; }
				break;
			case 2:
				if (input == "30") { updateMessageLabel("What do you think you're doing?"); matched = true; }
				break;
			case 3:
				if (input == "32") { updateMessageLabel("Those numbers, aren't they..."); matched = true; }
				break;
			case 4:
				if (input == "46") { updateMessageLabel("NO NO NO NO!!!"); matched = true; }
				break;
			case 5:
				if (input == "84") { updateMessageLabel("GAH!! You have doomed us all!"); matched = true; }
				break;
			}
			if (matched)
			{
				m_codeStep = codeStep + 1;
				m_messageLabel->setColor(white ? ccc3(255, 255, 255) : ccc3(255, 100, 0));
				if (m_codeStep > 5)
				{
					m_codeStep = 0;
					GameManager::sharedState()->reportAchievementWithID(achID, 100, false);
				}
				m_threadID = 0;
				return;
			}
		}
	}

	// nothing matched (or that secret was already found): next vault message
	int threadID = m_threadID;
	updateMessageLabel(getMessage());
	if (threadID > 0 || m_threadID > 0)
		m_messageLabel->setColor(ccc3(0, 255, 0));
	else
		m_messageLabel->setColor(ccc3(255, 255, 255));
}

void SecretLayer::playCoinEffect()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint pos = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 50.0f);

	CCParticleSystemQuad* particles = CCParticleSystemQuad::create("coinPickupEffect.plist");
	particles->setAutoRemoveOnFinish(true);
	addChild(particles, 1);
	particles->setPosition(pos);

	CCCircleWave* wave = CCCircleWave::create(25.0f, 5.0f, 0.3f, false, false);
	wave->setColor(ccc3(255, 200, 0));
	wave->setPosition(pos);
	addChild(wave, 0);

	CCCircleWave* outline = CCCircleWave::create(5.0f, 60.0f, 0.3f, false);
	outline->setColor(ccc3(255, 255, 0));
	outline->setPosition(pos);
	addChild(outline, 0);
	outline->setCircleMode(CircleMode::Outline);
	outline->setLineWidth(4);

	CCSprite* coin = CCSprite::createWithSpriteFrameName("secretCoin_01_001.png");
	addChild(coin, 2);
	coin->setPosition(pos);

	CCArray* frames = CCArray::create();
	const char* name = "secretCoin";
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_01_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_02_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_03_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_04_001.png", name)->getCString()));
	coin->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, 0.05f))));

	CCPoint startPos = pos;
	CCPoint endPos = ccp(pos.x + CCRANDOM_MINUS1_1() * 50.0f, startPos.y - 60.0f);

	ccBezierConfig bezier;
	bezier.controlPoint_1 = ccp(startPos.x, startPos.y + 90.0f);
	bezier.controlPoint_2 = ccp(endPos.x, startPos.y + 180.0f);
	bezier.endPosition = ccp(endPos.x, endPos.y - 20.0f);

	coin->runAction(CCSequence::create(CCBezierTo::create(0.75f, bezier), CCCallFunc::create(coin, callfunc_selector(CCNode::removeMeAndCleanup)), NULL));
	coin->runAction(CCSequence::create(CCDelayTime::create(0.5f), CCFadeOut::create(0.3f), NULL));
}

void SecretLayer::onBack(CCObject* sender)
{
	m_textInput->onClickTrackNode(false);
	setKeypadEnabled(false);
	GameManager::sharedState()->fadeInMusic("menuLoop.mp3");
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, MenuLayer::scene(false)));
}

void SecretLayer::keyBackClicked()
{
	onBack(nullptr);
}
