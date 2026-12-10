#include "GJColorSetupLayer.h"
#include "LevelSettingsObject.h"
#include "GJEffectManager.h"
#include "ColorChannelSprite.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into GJColorSetupLayer::create @0x3dbd10 (0x1dc, 0x1e0, 0x1e8, 0x1f0 and 0x1f4 are left to init)
GJColorSetupLayer::GJColorSetupLayer()
{
	m_settings = NULL;
	m_unkDict1d4 = NULL;
	m_unkDict1d8 = NULL;
	m_page = 0;
	m_pageCount = 0;
	m_closeOnSelect = false;
	m_delegate = NULL;
	m_colorID = 0;
}

// 0x3daf90
GJColorSetupLayer::~GJColorSetupLayer()
{
	CC_SAFE_RELEASE(m_unkDict1d4);
	CC_SAFE_RELEASE(m_settings);
	CC_SAFE_RELEASE(m_unkDict1d8);
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
}

// 0x3dbd10
GJColorSetupLayer* GJColorSetupLayer::create(LevelSettingsObject* settings)
{
	GJColorSetupLayer* pRet = new GJColorSetupLayer();
	if (pRet && pRet->init(settings))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

// 0x3db3c0
bool GJColorSetupLayer::init(LevelSettingsObject* settings)
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 150)))
		return false;

	m_showInstant = true;
	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	m_settings = settings;
	settings->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setOpacity(255);
	bg->setContentSize(CCSize(450, 300));
	m_internalLayer->addChild(bg, -2);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	m_unkDict1d4 = CCDictionary::create();
	m_unkDict1d4->retain();
	m_unkDict1d8 = CCDictionary::create();
	m_unkDict1d8->retain();
	m_colorLabels = CCArray::create();
	m_colorLabels->retain();
	m_colorSprites = CCArray::create();
	m_colorSprites->retain();

	m_colorsPerPage = 24;
	m_pageCount = 0x1046; // TODO: 4166 pages in 2.011 (24 channels each); why this value is unclear

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCLabelBMFont* title = CCLabelBMFont::create("Select Custom Color:", "goldFont.fnt");
	title->setScale(0.8f);
	m_internalLayer->addChild(title);
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 130.f));

	CCPoint start((float)(winSize.width * 0.5f - 132.5), winSize.height * 0.5f + 100.f);

	for (int i = 1; i <= m_colorsPerPage; i++) {
		CCLabelBMFont* label = CCLabelBMFont::create(" ", "bigFont.fnt");
		label->setScale(0.3f);
		m_internalLayer->addChild(label);
		m_colorLabels->addObject(label);

		int row = (i - 1) / 6;
		int col = (i - 1) - row * 6;
		label->setPosition(start + CCPoint(col * 53.f, -(int)floorf(row) * 53.f));

		ColorChannelSprite* sprite = ColorChannelSprite::create();
		sprite->setScale(0.8f);
		sprite->setColor(ccc3(255, 255, 255));
		m_colorSprites->addObject(sprite);

		CCMenuItemSpriteExtra* btn = CCMenuItemSpriteExtra::create(sprite, NULL, this, menu_selector(GJColorSetupLayer::onColor));
		m_buttonMenu->addChild(btn);
		btn->setPosition(m_buttonMenu->convertToNodeSpace(label->getPosition() + CCPoint(0, -22)));
		btn->setTag(i);
	}

	updateSpriteColors();

	CCPoint center = m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCSprite* prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	prevSpr->setScale(1.f);
	m_prevPageBtn = CCMenuItemSpriteExtra::create(prevSpr, NULL, this, menu_selector(GJColorSetupLayer::onPage));
	m_buttonMenu->addChild(m_prevPageBtn);
	m_prevPageBtn->setPosition(center + CCPoint(-190, 0));
	m_prevPageBtn->setSizeMult(2.f);
	m_prevPageBtn->setTag(1);

	CCSprite* nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	nextSpr->setScale(1.f);
	nextSpr->setFlipX(true);
	m_nextPageBtn = CCMenuItemSpriteExtra::create(nextSpr, NULL, this, menu_selector(GJColorSetupLayer::onPage));
	m_buttonMenu->addChild(m_nextPageBtn);
	m_nextPageBtn->setPosition(center + CCPoint(190, 0));
	m_nextPageBtn->setSizeMult(2.f);
	m_nextPageBtn->setTag(0);

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(
		ButtonSprite::create("OK", 40, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 30.f),
		NULL, this, menu_selector(GJColorSetupLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	okBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 126.f)));

	m_page = m_settings->getLastColorPage();
	showPage(m_page);
	return true;
}

// 0x3dae10
void GJColorSetupLayer::onClose(CCObject* sender)
{
	if (m_delegate && m_colorID > 0)
		m_delegate->colorSetupClosed(m_colorID);
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x3dae80
void GJColorSetupLayer::keyBackClicked()
{
	onClose(NULL);
}

// 0x3daeb0
void GJColorSetupLayer::onColor(CCObject* sender)
{
	int colorID = m_page * m_colorsPerPage + ((CCNode*)sender)->getTag();
	if (m_closeOnSelect) {
		m_colorID = colorID;
		onClose(NULL);
		return;
	}
	ColorSelectPopup* popup = ColorSelectPopup::create(m_settings->getColorManager()->getColorAction(colorID));
	popup->setDelegate(this);
	popup->setZValue(106);
	popup->show();
}

// 0x3db0f0
void GJColorSetupLayer::updateSpriteColor(ColorChannelSprite* sprite, CCLabelBMFont* label, int colorID)
{
	label->setString(CCString::createWithFormat("Col %i", colorID)->getCString());
	if (m_settings->getColorManager()->colorExists(colorID))
		sprite->updateValues(m_settings->getColorManager()->getColorAction(colorID));
	else
		sprite->updateValues(NULL);
}

// 0x3db1d0
void GJColorSetupLayer::updateSpriteColors()
{
	int first = m_page * m_colorsPerPage;
	for (unsigned int i = 0; i < m_colorSprites->count(); i++) {
		updateSpriteColor((ColorChannelSprite*)m_colorSprites->objectAtIndex(i),
			(CCLabelBMFont*)m_colorLabels->objectAtIndex(i), first + i + 1);
	}
}

// 0x3db280
void GJColorSetupLayer::colorSelectClosed(ColorSelectPopup* popup)
{
	updateSpriteColors();
}

// 0x3db2b0
void GJColorSetupLayer::showPage(int page)
{
	m_prevPageBtn->setVisible(page != 0);
	m_nextPageBtn->setVisible(m_pageCount - 1 != page);
	m_settings->setLastColorPage(page);
	updateSpriteColors();
}

// 0x3db350 (tag 0 = next page, tag 1 = previous)
void GJColorSetupLayer::onPage(CCObject* sender)
{
	int page = ((CCNode*)sender)->getTag() == 0 ? m_page + 1 : m_page - 1;
	if (page < 0)
		page = 0;
	if (page > m_pageCount - 1)
		page = m_pageCount - 1;
	m_page = page;
	showPage(page);
}
