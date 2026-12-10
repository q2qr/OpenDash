#include "EditorOptionsLayer.h"
#include "GameManager.h"
#include "LevelEditorLayer.h"
#include "EditorUI.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

// inlined into create in the binary (0x3f14a0); 0x1ec and 0x1f0 are left to setupOptions
EditorOptionsLayer::EditorOptionsLayer()
{
	m_buttonsPerRow = 0;
	m_buttonRows = 0;
}

// 0x3ec230
EditorOptionsLayer::~EditorOptionsLayer()
{
}

// 0x3f14a0
EditorOptionsLayer* EditorOptionsLayer::create()
{
	EditorOptionsLayer* pRet = new EditorOptionsLayer();
	if (pRet && pRet->init())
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

// 0x3f1470
bool EditorOptionsLayer::init()
{
	return GJOptionsLayer::init();
}

// 0x3f0310
void EditorOptionsLayer::setupOptions()
{
	addToggle("Draw trigger boxes", "0044", "Draws the hitbox for touch triggered objects.");
	addToggle("Hide UI on test", "0046", "Hides part of the editor UI during playtest.");

	m_buttonsPerRow = GameManager::sharedState()->getIntGameVariable("0049");
	m_buttonRows = GameManager::sharedState()->getIntGameVariable("0050");

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	// buttons per row: label, value and the two arrows (tag 1 = up)
	CCPoint perRowPos = ccp(winSize.width * 0.5f - 100.0f, winSize.height * 0.5f - 40.0f);

	CCLabelBMFont* perRowTitle = CCLabelBMFont::create("Buttons Per Row", "goldFont.fnt");
	perRowTitle->setScale(0.6f);
	m_internalLayer->addChild(perRowTitle, 2);
	perRowTitle->setPosition(perRowPos + ccp(0, 35));

	m_buttonsPerRowLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_buttonsPerRow)->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(m_buttonsPerRowLabel, 2);
	m_buttonsPerRowLabel->setPosition(perRowPos);

	CCSprite* perRowUpSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
	perRowUpSpr->setFlipX(true);
	perRowUpSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* perRowUp = CCMenuItemSpriteExtra::create(perRowUpSpr, nullptr, this, menu_selector(EditorOptionsLayer::onButtonsPerRow));
	m_buttonMenu->addChild(perRowUp);
	perRowUp->setPosition(m_buttonMenu->convertToNodeSpace(perRowPos + ccp(40, 0)));
	perRowUp->setSizeMult(2.0f);
	perRowUp->setTag(1);

	CCSprite* perRowDownSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
	perRowDownSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* perRowDown = CCMenuItemSpriteExtra::create(perRowDownSpr, nullptr, this, menu_selector(EditorOptionsLayer::onButtonsPerRow));
	m_buttonMenu->addChild(perRowDown);
	perRowDown->setPosition(m_buttonMenu->convertToNodeSpace(perRowPos + ccp(-40, 0)));
	perRowDown->setSizeMult(2.0f);
	perRowDown->setTag(0);

	// button rows
	CCPoint rowsPos = ccp(winSize.width * 0.5f + 100.0f, winSize.height * 0.5f - 40.0f);

	CCLabelBMFont* rowsTitle = CCLabelBMFont::create("Button Rows", "goldFont.fnt");
	rowsTitle->setScale(0.6f);
	m_internalLayer->addChild(rowsTitle, 2);
	rowsTitle->setPosition(rowsPos + ccp(0, 35));

	m_buttonRowsLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", m_buttonRows)->getCString(), "goldFont.fnt");
	m_internalLayer->addChild(m_buttonRowsLabel, 2);
	m_buttonRowsLabel->setPosition(rowsPos);

	CCSprite* rowsUpSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
	rowsUpSpr->setFlipX(true);
	rowsUpSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* rowsUp = CCMenuItemSpriteExtra::create(rowsUpSpr, nullptr, this, menu_selector(EditorOptionsLayer::onButtonRows));
	m_buttonMenu->addChild(rowsUp);
	rowsUp->setPosition(m_buttonMenu->convertToNodeSpace(rowsPos + ccp(40, 0)));
	rowsUp->setSizeMult(2.0f);
	rowsUp->setTag(1);

	CCSprite* rowsDownSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_02_001.png");
	rowsDownSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* rowsDown = CCMenuItemSpriteExtra::create(rowsDownSpr, nullptr, this, menu_selector(EditorOptionsLayer::onButtonRows));
	m_buttonMenu->addChild(rowsDown);
	rowsDown->setPosition(m_buttonMenu->convertToNodeSpace(rowsPos + ccp(-40, 0)));
	rowsDown->setSizeMult(2.0f);
	rowsDown->setTag(0);
}

// 0x3eb8b0
void EditorOptionsLayer::onButtonsPerRow(CCObject* sender)
{
	int perRow = static_cast<CCNode*>(sender)->getTag() == 1 ? m_buttonsPerRow + 1 : m_buttonsPerRow - 1;
	if (perRow < 6)
		perRow = 6;
	if (perRow > 12)
		perRow = 12;
	m_buttonsPerRow = perRow;
	m_buttonsPerRowLabel->setString(CCString::createWithFormat("%i", m_buttonsPerRow)->getCString());
}

// 0x3eb800
void EditorOptionsLayer::onButtonRows(CCObject* sender)
{
	int rows = static_cast<CCNode*>(sender)->getTag() == 1 ? m_buttonRows + 1 : m_buttonRows - 1;
	if (rows < 2)
		rows = 2;
	if (rows > 3)
		rows = 3;
	m_buttonRows = rows;
	m_buttonRowsLabel->setString(CCString::createWithFormat("%i", m_buttonRows)->getCString());
}

// 0x3ec820
void EditorOptionsLayer::onClose(CCObject* sender)
{
	// the editor buttons are rebuilt only when the layout changed
	int oldPerRow = GameManager::sharedState()->getIntGameVariable("0049");
	int oldRows = GameManager::sharedState()->getIntGameVariable("0050");
	if (oldPerRow != m_buttonsPerRow || oldRows != m_buttonRows) {
		GameManager::sharedState()->setIntGameVariable("0049", m_buttonsPerRow);
		GameManager::sharedState()->setIntGameVariable("0050", m_buttonRows);
		if (GameManager::sharedState()->getEditorLayer())
			GameManager::sharedState()->getEditorLayer()->getUILayer()->recreateButtonTabs();
	}
	GJOptionsLayer::onClose(sender);
}
