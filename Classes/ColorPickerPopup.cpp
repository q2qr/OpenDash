#include "ColorPickerPopup.h"
#include "GameManager.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x16eb14, a memset of the whole object)
ColorPickerPopup::ColorPickerPopup()
{
	m_colorPicker = nullptr;
	m_unk1b0 = false;
	m_unk1b4 = 0;
	m_delegate = nullptr;
}

// 0x16e878
ColorPickerPopup::~ColorPickerPopup()
{
	removeAllChildrenWithCleanup(true);
}

// 0x16eb14
ColorPickerPopup* ColorPickerPopup::create()
{
	ColorPickerPopup* pRet = new ColorPickerPopup();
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

// 0x16ec48
bool ColorPickerPopup::init()
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->setTargetPrio((int)0x80000000);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("square02_001.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(250, 250));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_colorPicker = CCControlColourPicker::create();
	addChild(m_colorPicker);
	m_colorPicker->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Select Color", "goldFont.fnt");
	addChild(title);
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 125.0f - 20.0f));

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), nullptr, this, menu_selector(ColorPickerPopup::closeColorSelect));
	m_buttonMenu = CCMenu::create(okBtn, nullptr);
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 125.0f + 20.0f));

	ButtonSprite* copySprite = ButtonSprite::create("Copy", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.0f);
	ButtonSprite* pasteSprite = ButtonSprite::create("Paste", 40, 0, 0.6f, true, "goldFont.fnt", "GJ_button_04.png", 30.0f);

	CCMenuItemSpriteExtra* copyBtn = CCMenuItemSpriteExtra::create(copySprite, nullptr, this, menu_selector(ColorPickerPopup::onCopy));
	m_buttonMenu->addChild(copyBtn);
	CCMenuItemSpriteExtra* pasteBtn = CCMenuItemSpriteExtra::create(pasteSprite, nullptr, this, menu_selector(ColorPickerPopup::onPaste));
	m_buttonMenu->addChild(pasteBtn);

	float screenTop = CCDirector::sharedDirector()->getScreenTop();
	float screenRight = CCDirector::sharedDirector()->getScreenRight();
	copyBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(screenRight - 50.0f, screenTop - 30.0f)));
	pasteBtn->setPosition(copyBtn->getPosition() + ccp(0, -40));

	m_controlTouchID = -1;

	return true;
}

// 0x16eabc
void ColorPickerPopup::closeColorSelect(CCObject*)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	if (m_delegate)
		m_delegate->colorPickerClosed(this);
	removeFromParentAndCleanup(true);
}

// 0x16eb0c
void ColorPickerPopup::keyBackClicked()
{
	closeColorSelect();
}

// 0x16ea10
void ColorPickerPopup::show()
{
	CCNode* scene = m_targetScene;
	if (!scene)
		scene = CCDirector::sharedDirector()->getRunningScene();
	if (!m_zOrderPriority)
		m_zOrderPriority = 105;
	scene->addChild(this, m_zOrderPriority);
}

// 0x16e80c
void ColorPickerPopup::selectColor(ccColor3B color)
{
	m_colorPicker->setColorValue(color);
}

// 0x16e828
ccColor3B ColorPickerPopup::getColorValue()
{
	return m_colorPicker->getColorValue();
}

// 0x16ea7c
void ColorPickerPopup::onCopy(CCObject*)
{
	GameManager::sharedState()->setStoredColor(getColorValue());
}

// 0x16ea40
void ColorPickerPopup::onPaste(CCObject*)
{
	selectColor(GameManager::sharedState()->getStoredColor());
}
