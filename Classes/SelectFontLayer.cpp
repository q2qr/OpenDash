#include "SelectFontLayer.h"
#include "LevelEditorLayer.h"
#include "LevelSettingsObject.h"
#include "GameManager.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h" // TODO(InfoAlertButton::create): needed here (social group, 2.011 class)
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into SelectFontLayer::create @0x3ee4c0
SelectFontLayer::SelectFontLayer()
{
	m_fontIdx = -1;
	m_editorLayer = NULL;
	m_fontLabel = NULL;
}

// 0x3ebcb0
SelectFontLayer::~SelectFontLayer()
{
	removeAllChildrenWithCleanup(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x3ee4c0
SelectFontLayer* SelectFontLayer::create(LevelEditorLayer* editorLayer)
{
	SelectFontLayer* pRet = new SelectFontLayer();
	if (pRet && pRet->init(editorLayer))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3edd30
bool SelectFontLayer::init(LevelEditorLayer* editorLayer)
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_showInstant = true;
	m_editorLayer = editorLayer;
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(300, 200));
	m_internalLayer->addChild(bg, -2);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Select Font", "goldFont.fnt");
	addChild(title);
	title->setScale(0.8f);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 100.f - 16.f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.f),
		NULL, this, menu_selector(SelectFontLayer::onClose));
	m_buttonMenu = CCMenu::create(okBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 100.f + 24.f));

	InfoAlertButton* infoBtn = InfoAlertButton::create("Help", "Choose a font that will be used in this level.\nYou can only use one font at a time.", 1.f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 150.f + 18.f, winSize.height * 0.5f + 100.f - 18.f)));

	m_controlTouchID = -1;

	CCPoint center(winSize.width * 0.5f, winSize.height * 0.5f);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setFlipX(true);
	nextSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* nextBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(SelectFontLayer::onChangeFont));
	m_buttonMenu->addChild(nextBtn);
	nextBtn->setTag(1);
	nextBtn->setPosition(m_buttonMenu->convertToNodeSpace(center + CCPoint(110, 0)));
	nextBtn->setSizeMult(2.f);
	nextBtn->setTag(1);

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	prevSpr->setScale(0.8f);
	CCMenuItemSpriteExtra* prevBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(SelectFontLayer::onChangeFont));
	m_buttonMenu->addChild(prevBtn);
	prevBtn->setTag(2);
	prevBtn->setPosition(m_buttonMenu->convertToNodeSpace(center + CCPoint(-110, 0)));
	prevBtn->setSizeMult(2.f);
	prevBtn->setTag(0);

	updateFontLabel();
	return true;
}

// 0x3edb10
void SelectFontLayer::updateFontLabel()
{
	int fontIdx = m_editorLayer->getLevelSettings()->getFontIdx();
	if (fontIdx == m_fontIdx)
		return;

	if (m_fontLabel) {
		m_fontLabel->removeFromParent();
		m_fontLabel = NULL;
	}
	m_fontIdx = fontIdx;

	const char* text = CCString::createWithFormat("Font %i", fontIdx + 1)->getCString();
	m_fontLabel = CCLabelBMFont::create(text, GameManager::sharedState()->getFontFile(GameManager::sharedState()->getLoadedFontIdx()));
	addChild(m_fontLabel);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_fontLabel->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));
}

// 0x3edc60 (clamped to fonts 0..11)
void SelectFontLayer::onChangeFont(CCObject* sender)
{
	int fontIdx = m_editorLayer->getLevelSettings()->getFontIdx();
	int newIdx = ((CCNode*)sender)->getTag() == 1 ? fontIdx + 1 : fontIdx - 1;
	if (newIdx < 0)
		newIdx = 0;
	if (newIdx > 11)
		newIdx = 11;

	if (m_fontIdx == newIdx)
		return;

	if (m_fontLabel) {
		m_fontLabel->removeFromParent();
		m_fontLabel = NULL;
	}
	m_editorLayer->updateLevelFont(newIdx); // TODO(LevelEditorLayer::updateLevelFont): needed here
	updateFontLabel();
}

// 0x3eba10
void SelectFontLayer::onClose(CCObject* sender)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x3eba90
void SelectFontLayer::keyBackClicked()
{
	onClose(NULL);
}
