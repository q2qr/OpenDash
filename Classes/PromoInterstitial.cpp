#include "PromoInterstitial.h"
#include "GameManager.h"
#include <climits>
#include "PlatformToolbox.h"
#include "AdToolbox.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;

PromoInterstitial::PromoInterstitial()
{
	m_closeMenu = NULL;
	m_closeMenuTouched = false;
	m_enableBannerOnClose = false;
}

PromoInterstitial::~PromoInterstitial()
{
}

PromoInterstitial* PromoInterstitial::create()
{
	PromoInterstitial* pRet = new PromoInterstitial();
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool PromoInterstitial::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	setTouchEnabled(true);
	setKeypadEnabled(true);
	setup();
	m_controlTouchID = -1;
	setVisible(false);
	return true;
}

void PromoInterstitial::setup()
{
	m_url = CCString::createWithFormat("http://www.robtopgames.com/download/gj%i", 0)->getCString();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);
	m_internalLayer->setPosition(CCPoint(0.0f, 0.0f));

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* promoSprite = CCSprite::createWithSpriteFrameName("GJ_popup01_001.png");
	CCMenuItemSpriteExtra* promoBtn = CCMenuItemSpriteExtra::create(promoSprite, NULL, this, menu_selector(PromoInterstitial::onClick));
	promoBtn->setShouldAnimate(false);
	promoBtn->setDarkenClick(true);
	promoBtn->setSizeMult(0.9f);

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), NULL, this, menu_selector(PromoInterstitial::onClose));
	closeBtn->setSizeMult(2.0f);

	m_buttonMenu = CCMenu::create(promoBtn, NULL);
	m_internalLayer->addChild(m_buttonMenu, 1);

	m_closeMenu = CCMenu::create(closeBtn, NULL);
	m_internalLayer->addChild(m_closeMenu, 2);

	CCPoint center = CCPoint(winSize.width * 0.5f, winSize.height * 0.5f);
	promoBtn->setPosition(m_buttonMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(center)));

	// binary reads CCSprite::m_obRect.size (0x138 / 0x13c) of the popup sprite
	CCPoint closeOffset = CCPoint(10.0f - promoSprite->getTextureRect().size.width * 0.5f, promoSprite->getTextureRect().size.height * 0.5f - 10.0f);
	closeBtn->setPosition(m_closeMenu->convertToNodeSpace(m_internalLayer->convertToWorldSpace(center + closeOffset)));
}

void PromoInterstitial::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, INT_MIN, true);
}

void PromoInterstitial::show()
{
	GameManager::sharedState()->setShowingPromo(true);
	FLAlertLayer::show();
}

void PromoInterstitial::onClose(CCObject* sender)
{
	GameManager::sharedState()->setShowingPromo(false);
	if (m_enableBannerOnClose && GameManager::sharedState()->getPlayLayer())
		AdToolbox::enableBanner();
	removeFromParentAndCleanup(true);
}

void PromoInterstitial::onClick(CCObject* sender)
{
	PlatformToolbox::logEvent("gjl_store");
	CCApplication::sharedApplication()->openURL(m_url.c_str());
	onClose(NULL);
}

void PromoInterstitial::keyBackClicked()
{
	setKeypadEnabled(false);
	onClose(NULL);
}

bool PromoInterstitial::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (m_controlTouchID == -1)
	{
		if (m_closeMenu && m_closeMenu->ccTouchBegan(touch, event))
		{
			m_closeMenuTouched = true;
			m_controlTouchID = touch->getID();
		}
		else if (m_buttonMenu && m_buttonMenu->ccTouchBegan(touch, event))
		{
			m_closeMenuTouched = false;
			m_controlTouchID = touch->getID();
		}
	}
	return true;
}

void PromoInterstitial::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
	if (m_controlTouchID == touch->getID())
	{
		if (m_closeMenuTouched)
			m_closeMenu->ccTouchMoved(touch, event);
		else
			m_buttonMenu->ccTouchMoved(touch, event);
	}
}

void PromoInterstitial::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (m_controlTouchID == touch->getID())
	{
		if (m_closeMenuTouched)
			m_closeMenu->ccTouchEnded(touch, event);
		else
			m_buttonMenu->ccTouchEnded(touch, event);
		m_controlTouchID = -1;
	}
}

void PromoInterstitial::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	if (m_controlTouchID == touch->getID())
	{
		if (m_closeMenuTouched)
			m_closeMenu->ccTouchCancelled(touch, event);
		else
			m_buttonMenu->ccTouchCancelled(touch, event);
	}
}
