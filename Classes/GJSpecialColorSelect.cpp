#include "GJSpecialColorSelect.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "InfoAlertButton.h" // TODO(InfoAlertButton::create): needed here (social group, 2.011 class)
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into GJSpecialColorSelect::create @0x402500
GJSpecialColorSelect::GJSpecialColorSelect()
{
	m_delegate = NULL;
	m_colorID = 0;
	m_buttons = NULL;
}

// 0x4019f0
GJSpecialColorSelect::~GJSpecialColorSelect()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_buttons);
}

// 0x402500
GJSpecialColorSelect* GJSpecialColorSelect::create(int colorID, GJSpecialColorSelectDelegate* delegate)
{
	GJSpecialColorSelect* pRet = new GJSpecialColorSelect();
	if (pRet && pRet->init(colorID, delegate))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x401d10
bool GJSpecialColorSelect::init(int colorID, GJSpecialColorSelectDelegate* delegate)
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	m_delegate = delegate;
	m_colorID = colorID;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);
	setOpacity(200);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 200));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Special Color Select", "goldFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 100.f - 25.f));
	m_internalLayer->addChild(title);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_internalLayer->setPosition(CCPoint(0, -15));

	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), NULL, this, menu_selector(GJSpecialColorSelect::onClose));
	m_buttonMenu->addChild(okBtn);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 100.f + 25.f));

	InfoAlertButton* infoBtn = InfoAlertButton::create("Help", "Select a special color channel as the target color ID.", 1.f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(
		CCPoint(winSize.width * 0.5f + 180.f - 18.f, winSize.height * 0.5f + 100.f - 18.f))));

	CCPoint offset = m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 10.f));

	m_buttons = CCArray::create();
	m_buttons->retain();

	for (int i = 0; i != 8; i++) {
		int colorIdx;
		const char* text;
		switch (i) {
		default:
			colorIdx = 1000;
			text = textForColorIdx(colorIdx);
			break;
		case 1:
			colorIdx = 1001;
			text = textForColorIdx(colorIdx);
			break;
		case 2:
			colorIdx = 1009;
			text = textForColorIdx(colorIdx);
			break;
		case 3:
			colorIdx = 1002;
			text = "Line";
			break;
		case 4:
			colorIdx = 1004;
			text = textForColorIdx(colorIdx);
			break;
		case 5:
			colorIdx = 1003;
			text = textForColorIdx(colorIdx);
			break;
		case 6:
			colorIdx = 1005;
			text = textForColorIdx(colorIdx);
			break;
		case 7:
			colorIdx = 1006;
			text = textForColorIdx(colorIdx);
			break;
		}

		ButtonSprite* sprite = ButtonSprite::create(text, 40, 0, 0.4f, true, "bigFont.fnt", "GJ_button_04.png", 30.f);
		CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(sprite, NULL, this, menu_selector(GJSpecialColorSelect::onSelectColor));
		btn->setTag(colorIdx);
		sprite->setTag(colorIdx);
		m_buttonMenu->addChild(btn);
		m_buttons->addObject(sprite);

		float row = (int)floorf(i >> 2);
		btn->setPosition(offset + CCPoint((i & 3) * 70.f - 105.f, row * -50.f));
	}

	return true;
}

// 0x401940
void GJSpecialColorSelect::onClose(CCObject* sender)
{
	if (m_delegate)
		m_delegate->colorSelectClosed(this, m_colorID);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x4019b0
void GJSpecialColorSelect::keyBackClicked()
{
	onClose(NULL);
}

// 0x401b10
ButtonSprite* GJSpecialColorSelect::getButtonByTag(int tag)
{
	for (unsigned int i = 0; i < m_buttons->count(); i++) {
		ButtonSprite* button = (ButtonSprite*)m_buttons->objectAtIndex(i);
		if (button->getTag() == tag)
			return button;
	}
	return NULL;
}

// 0x401b80 (the "NA" channel 1008 gets the other background; no button in init uses it)
void GJSpecialColorSelect::highlightSelected(ButtonSprite* button)
{
	for (unsigned int i = 0; i < m_buttons->count(); i++) {
		ButtonSprite* other = (ButtonSprite*)m_buttons->objectAtIndex(i);
		other->updateBGImage(other->getTag() == 1008 ? "GJ_button_05.png" : "GJ_button_04.png");
	}
	if (button)
		button->updateBGImage("GJ_button_02.png");
}

// 0x401c20
void GJSpecialColorSelect::onSelectColor(CCObject* sender)
{
	CCMenuItemSpriteExtra* btn = (CCMenuItemSpriteExtra*)sender;
	m_colorID = btn->getTag();
	highlightSelected((ButtonSprite*)btn->getNormalImage());
}

// 0x401c80
const char* GJSpecialColorSelect::textForColorIdx(int colorIdx)
{
	switch (colorIdx) {
	case 1000: return "BG";
	case 1001: return "G1";
	case 1002: return "L";
	case 1003: return "3DL";
	case 1004: return "Obj";
	case 1005: return "P1";
	case 1006: return "P2";
	case 1007: return "LBG";
	case 1009: return "G2";
	case 1010: return "Black";
	case 1011: return "White";
	case 1012: return "Lighter";
	default: return "NA";
	}
}
