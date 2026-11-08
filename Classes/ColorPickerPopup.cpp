#include "ColorPickerPopup.h"
#include "GameManager.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x215ca0); m_custom/m_custom2/toggles are set by init
ColorPickerPopup::ColorPickerPopup()
{
	m_colorPicker = nullptr;
	m_unk1b0 = false;
	m_unk1b4 = 0;
	m_delegate = nullptr;
}

// 0x214d20
ColorPickerPopup::~ColorPickerPopup()
{
	removeAllChildrenWithCleanup(true);
}

// 0x215ca0
ColorPickerPopup* ColorPickerPopup::create(int tag, int custom, int custom2)
{
	ColorPickerPopup* pRet = new ColorPickerPopup();
	if (pRet && pRet->init(tag, custom, custom2))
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

// 0x215310
bool ColorPickerPopup::init(int tag, int custom, int custom2)
{
	if (!initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_custom = custom;
	m_custom2 = custom2;
	setTag(tag);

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

	CCPoint togglePos = ccp(CCDirector::sharedDirector()->getScreenLeft() + 30.0f, winSize.height * 0.5f - 90.0f);

	m_playerColor1Toggle = createToggleButton("Player\nColor 1", menu_selector(ColorPickerPopup::onPlayerColor1), m_custom != 1, m_buttonMenu, togglePos);
	m_playerColor2Toggle = createToggleButton("Player\nColor 2", menu_selector(ColorPickerPopup::onPlayerColor2), m_custom != 2, m_buttonMenu, togglePos + ccp(0, -40));

	if (getTag() == 4)
		createToggleButton("Use Blending", menu_selector(ColorPickerPopup::onToggleTintMode), m_custom2 != 1, m_buttonMenu, togglePos + ccp(0, 40));

	return true;
}

// 0x215070
CCMenuItemToggler* ColorPickerPopup::createToggleButton(std::string label, SEL_MenuHandler selector, bool toggled, CCMenu* menu, CCPoint pos)
{
	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSprite->setScale(0.8f);
	offSprite->setScale(0.8f);

	CCMenuItemToggler* toggler = CCMenuItemToggler::create(onSprite, offSprite, this, selector);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(pos));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* labelNode = CCLabelBMFont::create(label.c_str(), "bigFont.fnt");
	addChild(labelNode);
	labelNode->setAnchorPoint(ccp(0, 0.5f));
	labelNode->setPosition(pos + ccp(onSprite->getContentSize().width * 0.5f * 0.8f + 6.0f, 0));

	if (labelNode->getContentSize().width > 110.0f)
		labelNode->setScale(110.0f / labelNode->getContentSize().width);
	labelNode->setScale(labelNode->getScale() > 0.5f ? 0.5f : labelNode->getScale());
	// the binary sets 0.35 right after the clamp above
	labelNode->setScale(0.35f);

	return toggler;
}

// 0x214e90
void ColorPickerPopup::closeColorSelect(CCObject* sender)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(false);
	setKeypadEnabled(false);
	if (m_delegate)
		m_delegate->colorPickerClosed(this);
	removeFromParentAndCleanup(true);
}

// 0x214f20
void ColorPickerPopup::keyBackClicked()
{
	closeColorSelect(nullptr);
}

// 0x214f50
void ColorPickerPopup::show()
{
	CCNode* scene = m_targetScene;
	if (!scene)
		scene = CCDirector::sharedDirector()->getRunningScene();
	if (!m_zOrderPriority)
		m_zOrderPriority = 105;
	scene->addChild(this, m_zOrderPriority);
}

// 0x214fc0
void ColorPickerPopup::onPlayerColor2(CCObject* sender)
{
	m_playerColor1Toggle->toggle(true);
	m_custom = (m_custom != 2) ? 2 : 0;
}

// 0x215020
void ColorPickerPopup::onPlayerColor1(CCObject* sender)
{
	m_playerColor2Toggle->toggle(true);
	m_custom = (m_custom != 1) ? 1 : 0;
}

// 0x214cf0
void ColorPickerPopup::onToggleTintMode(CCObject* sender)
{
	m_custom2 = (m_custom2 != 1) ? 1 : 0;
}

// 0x215de0
void ColorPickerPopup::selectColor(ccColor3B color)
{
	// TODO(CCControlColourPicker::setColorValue): binary calls vtable 0x280 setColorValue(ccColor3B const&), which the fork lacks; setColor is the fork's equivalent
	m_colorPicker->setColor(color);
}

// 0x215e70
ccColor3B ColorPickerPopup::getColorValue()
{
	// TODO(CCControlColourPicker::getColorValue): binary calls vtable 0x27c getColorValue() const, which the fork lacks; getColor is the fork's equivalent
	return m_colorPicker->getColor();
}

// 0x215eb0
void ColorPickerPopup::onCopy(CCObject* sender)
{
	GameManager::sharedState()->setStoredColor(getColorValue());
}

// 0x215e10
void ColorPickerPopup::onPaste(CCObject* sender)
{
	selectColor(GameManager::sharedState()->getStoredColor());
}
