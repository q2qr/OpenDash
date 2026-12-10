#include "HSVWidgetPopup.h"
#include "ConfigureHSVWidget.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into HSVWidgetPopup::create @0x3fbdf0
HSVWidgetPopup::HSVWidgetPopup()
{
	// 2.011 leaves 0x1c8 / 0x1cc to init
}

// 0x3fa700
HSVWidgetPopup::~HSVWidgetPopup()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x3fbdf0
HSVWidgetPopup* HSVWidgetPopup::create(ccHSVValue hsv, HSVWidgetPopupDelegate* delegate, std::string title)
{
	HSVWidgetPopup* pRet = new HSVWidgetPopup();
	if (pRet && pRet->init(hsv, delegate, title))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3fb980
bool HSVWidgetPopup::init(ccHSVValue hsv, HSVWidgetPopupDelegate* delegate, std::string title)
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	m_showInstant = true;
	m_delegate = delegate;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);
	setOpacity(200);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 250));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	if (title.empty())
		title = "Setup HSV";

	CCLabelBMFont* titleLabel = CCLabelBMFont::create(title.c_str(), "goldFont.fnt");
	titleLabel->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 125.f - 23.f));
	m_internalLayer->addChild(titleLabel);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu);
	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK", 90, 0, 1.f, false), NULL, this, menu_selector(HSVWidgetPopup::onClose));
	m_buttonMenu->addChild(okBtn);
	m_buttonMenu->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 125.f + 25.f));

	m_widget = ConfigureHSVWidget::create(hsv, false);
	m_internalLayer->addChild(m_widget, 1);
	m_widget->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	return true;
}

// 0x3fa590
void HSVWidgetPopup::onClose(CCObject* sender)
{
	if (!m_widget->getIsMixed() && m_delegate)
		m_delegate->hsvPopupClosed(this, m_widget->getHSVVal());
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x3fa650
void HSVWidgetPopup::keyBackClicked()
{
	onClose(NULL);
}
