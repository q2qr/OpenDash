#include "UILayer.h"
#include "GameManager.h"
#include "GameToolbox.h"
#include "PlatformToolbox.h"
#include "PlayLayer.h"
USING_NS_CC;

UILayer::UILayer()
{
	m_unk188 = 0;
	m_checkpointMenu = nullptr;
	m_pauseBtn = nullptr;
	m_unk194 = false;
	m_unk1a5 = false;
	m_p1KeyDown = false;
	m_p2KeyDown = false;
	m_checkKeyDown = false;
	m_touchIDPlayer1 = -1;
	m_touchIDPlayer2 = -1;
	m_clkTimer = 0.0f;
}

bool UILayer::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 0)))
		return false;

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);
	this->setKeyboardEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* pauseSpr = CCSprite::createWithSpriteFrameName("GJ_pauseBtn_clean_001.png");
	pauseSpr->setOpacity(75);
	m_pauseBtn = CCMenuItemSpriteExtra::create(pauseSpr, nullptr, this, menu_selector(UILayer::onPause));
	m_pauseBtn->setVolume(0.0f);
	m_pauseBtn->setSizeMult(4.0f);
	CCMenu* pauseMenu = CCMenu::create(m_pauseBtn, nullptr);
	this->addChild(pauseMenu, 16);
	float pauseX = CCDirector::sharedDirector()->getScreenRight();
	if (GameManager::sharedState()->getGameVariable("0015"))
		pauseX = CCDirector::sharedDirector()->getScreenLeft() + 15.0f;
	else
		pauseX = pauseX - 15.0f;
	pauseMenu->setPosition(pauseX, CCDirector::sharedDirector()->getScreenTop() - 15.0f);

	m_checkpointMenu = CCMenu::create();
	this->addChild(m_checkpointMenu, 16);

	CCSprite* checkSpr = CCSprite::createWithSpriteFrameName("GJ_checkpointBtn_001.png");
	CCMenuItemSpriteExtra* checkBtn = CCMenuItemSpriteExtra::create(checkSpr, nullptr, this, menu_selector(UILayer::onCheck));
	m_checkpointMenu->addChild(checkBtn);
	checkBtn->setScaleVar(1.1f);

	CCSprite* deleteSpr = CCSprite::createWithSpriteFrameName("GJ_removeCheckBtn_001.png");
	CCMenuItemSpriteExtra* deleteCheckBtn = CCMenuItemSpriteExtra::create(deleteSpr, nullptr, this, menu_selector(UILayer::onDeleteCheck));
	m_checkpointMenu->addChild(deleteCheckBtn);
	deleteCheckBtn->setScaleVar(1.1f);

	CCArray* checkButtons = CCArray::create();
	checkButtons->addObject(checkBtn);
	checkButtons->addObject(deleteCheckBtn);
	CCPoint checkPos = m_checkpointMenu->convertToNodeSpace(
		ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 40.0f));
	GameToolbox::alignItemsHorisontally(checkButtons, 10.0f, checkPos);
	checkBtn->setSizeMult(1.5f);
	deleteCheckBtn->setSizeMult(1.5f);
	m_checkpointMenu->setEnabled(true);

	this->toggleCheckpointsMenu(false);

	if (PlatformToolbox::isControllerConnected()) {
		CCSprite* bBtn = CCSprite::createWithSpriteFrameName("controllerBtn_B_001.png");
		deleteSpr->addChild(bBtn);
		bBtn->setPosition(ccp(deleteSpr->getContentSize().width * 0.5f, deleteSpr->getContentSize().height * 0.5f - 25.0f));
		bBtn->setScale(0.8f);
		CCSprite* xBtn = CCSprite::createWithSpriteFrameName("controllerBtn_X_001.png");
		checkSpr->addChild(xBtn);
		xBtn->setPosition(ccp(checkSpr->getContentSize().width * 0.5f, checkSpr->getContentSize().height * 0.5f - 25.0f));
		xBtn->setScale(0.8f);
	}
	return true;
}

void UILayer::draw()
{
}

// @0x1990f0: jump table on sender->getTag() (1..6)
void UILayer::pCommand(CCNode* sender)
{
	PlayerObject* player = PLAY_LAYER->getPlayer();
	switch (sender->getTag()) {
	case 1:
		player->speedUp();
		break;
	case 2:
		player->speedDown();
		break;
	case 3:
		player->gravityUp();
		break;
	case 4:
		player->gravityDown();
		break;
	case 5:
		player->yStartUp();
		break;
	case 6:
		player->yStartDown();
		break;
	default:
		break;
	}
}

void UILayer::toggleCheckpointsMenu(bool visible)
{
	m_checkpointMenu->setVisible(visible);
}

void UILayer::enableMenu()
{
	m_pauseBtn->setEnabled(true);
}

void UILayer::disableMenu()
{
	m_pauseBtn->setEnabled(false);
}

void UILayer::onPause(CCObject* sender)
{
	PLAY_LAYER->pauseGame(false);
}

void UILayer::onCheck(CCObject* sender)
{
	PLAY_LAYER->markCheckpoint();
	PLAY_LAYER->getPlayer()->removePendingCheckpoint();
}

void UILayer::onDeleteCheck(CCObject* sender)
{
	PLAY_LAYER->removeLastCheckpoint();
}

void UILayer::keyBackClicked()
{
	if (m_pauseBtn->isEnabled())
		this->onPause(nullptr);
}

void UILayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

// @0x1ca3c0
bool UILayer::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCPoint pos = pTouch->getLocation();
	pos = convertToNodeSpace(pos);

	if ((PLAY_LAYER->getDualMode() || GameManager::sharedState()->getGameVariable("0011"))
		&& !(winSize.width * 0.5f >= pos.x)) {
		if (m_touchIDPlayer2 == -1) {
			m_touchIDPlayer2 = pTouch->getID();
			PLAY_LAYER->pushButton(1, false);
		}
	} else if (m_touchIDPlayer1 == -1) {
		m_touchIDPlayer1 = pTouch->getID();
		PLAY_LAYER->pushButton(1, true);
	}
	return true;
}

void UILayer::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{
}

// @0x1ca300
void UILayer::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
	int id = pTouch->getID();
	if (id == m_touchIDPlayer1) {
		m_touchIDPlayer1 = -1;
		PLAY_LAYER->releaseButton(1, true);
	} else if (id == m_touchIDPlayer2) {
		m_touchIDPlayer2 = -1;
		PLAY_LAYER->releaseButton(1, false);
	}
}

// @0x1ca270
// @0x1d2750 (codes 0x3e9-0x3f0 are controller buttons; only 0x3ea and 0x3ee are named in enumKeyCodes)
void UILayer::keyDown(enumKeyCodes key)
{
	switch ((int)key) {
	case 0x20: // space
	case 0x3e9:
	case 0x3ef:
		if (!m_p1KeyDown) {
			m_p1KeyDown = true;
			PLAY_LAYER->pushButton(1, true);
		}
		break;
	case KEY_Up:
	case 0x3f0:
		if (!m_p2KeyDown) {
			m_p2KeyDown = true;
			PLAY_LAYER->pushButton(1, false);
		}
		break;
	case KEY_Escape:
	case 0x3ed:
		onPause(nullptr);
		break;
	case 0x5a: // 'Z'
	case 0x3ec:
		if (!m_checkKeyDown) {
			m_checkKeyDown = true;
			if (PLAY_LAYER->getPracticeMode())
				onCheck(nullptr);
			break;
		}
		// the binary falls through to the delete-checkpoint path while the key is still held
	case 0x58: // 'X'
	case KEY_Controller_B:
		if (PLAY_LAYER->getPracticeMode())
			onDeleteCheck(nullptr);
		break;
	default:
		break;
	}
}

// @0x1d2650
void UILayer::keyUp(enumKeyCodes key)
{
	switch ((int)key) {
	case 0x20: // space
	case 0x3e9:
	case 0x3ef:
		m_p1KeyDown = false;
		PLAY_LAYER->releaseButton(1, true);
		break;
	case KEY_Up:
	case 0x3f0:
		m_p2KeyDown = false;
		PLAY_LAYER->releaseButton(1, false);
		m_checkKeyDown = false; // the binary jumps to the 'Z' release here
		break;
	case 0x5a: // 'Z'
	case 0x3ec:
		m_checkKeyDown = false;
		break;
	default:
		break;
	}
}

void UILayer::ccTouchCancelled(CCTouch* pTouch, CCEvent* pEvent)
{
	this->ccTouchEnded(pTouch, pEvent);
}
