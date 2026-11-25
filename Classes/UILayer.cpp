#include "UILayer.h"
#include "GameManager.h"
#include "GameToolbox.h"
USING_NS_CC;

// 1.3 @0x13878c
bool UILayer::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 0)))
		return false;

	this->setTouchEnabled(true);
	this->setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* pauseSpr = CCSprite::createWithSpriteFrameName("GJ_pauseBtn_clean_001.png");
	pauseSpr->setOpacity(75);
	m_pauseBtn = CCMenuItemSpriteExtra::create(pauseSpr, nullptr, this, menu_selector(UILayer::onPause));
	m_pauseBtn->setVolume(0.0f);
	m_pauseBtn->setSizeMult(4.0f);
	CCMenu* pauseMenu = CCMenu::create(m_pauseBtn, nullptr);
	this->addChild(pauseMenu, 16);
	// 1.3 binary: cocos2d-x 2.0.1 CCEGLView::getScreenRight / getScreenTop / getScreenBottom
	float screenTop = CCDirector::sharedDirector()->getScreenTop();
	pauseMenu->setPosition(CCDirector::sharedDirector()->getScreenRight() - 15.0f, screenTop - 15.0f);

	m_checkpointMenu = CCMenu::create();
	this->addChild(m_checkpointMenu, 16);

	CCMenuItemSpriteExtra* checkBtn = CCMenuItemSpriteExtra::create(
		CCSprite::createWithSpriteFrameName("GJ_checkpointBtn_001.png"), nullptr, this, menu_selector(UILayer::onCheck));
	m_checkpointMenu->addChild(checkBtn);
	checkBtn->setScaleVar(1.1f);

	CCMenuItemSpriteExtra* deleteCheckBtn = CCMenuItemSpriteExtra::create(
		CCSprite::createWithSpriteFrameName("GJ_removeCheckBtn_001.png"), nullptr, this, menu_selector(UILayer::onDeleteCheck));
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

	this->toggleCheckpointsMenu(false);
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

// 1.3 @0x1386d4 UILayer::onPause()
void UILayer::onPause(CCObject* sender)
{
	PLAY_LAYER->pauseGame();
}

// 1.3 @0x1386a4 UILayer::onCheck()
void UILayer::onCheck(CCObject* sender)
{
	PLAY_LAYER->markCheckpoint();
	PLAY_LAYER->getPlayer()->removePendingCheckpoint();
}

// 1.3 @0x13868c UILayer::onDeleteCheck()
void UILayer::onDeleteCheck(CCObject* sender)
{
	PLAY_LAYER->removeLastCheckpoint();
}

void UILayer::keyBackClicked()
{
	if (m_pauseBtn->isEnabled())
		this->onPause();
}

void UILayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

bool UILayer::ccTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	PLAY_LAYER->getPlayer()->pushButton(PlayerButton::Jump);
	return true;
}

void UILayer::ccTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{
}

void UILayer::ccTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
	PLAY_LAYER->getPlayer()->releaseButton(PlayerButton::Jump);
}

void UILayer::ccTouchCancelled(CCTouch* pTouch, CCEvent* pEvent)
{
	this->ccTouchEnded(pTouch, pEvent);
}
