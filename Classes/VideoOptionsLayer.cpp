#include "VideoOptionsLayer.h"
#include "MoreVideoOptionsLayer.h"
#include "MenuLayer.h"
#include "GameManager.h"
#include "PlatformToolbox.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCMenuItemToggler.h"
USING_NS_CC;
USING_NS_CC_EXT;

VideoOptionsLayer::~VideoOptionsLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_resolutions);
}

VideoOptionsLayer* VideoOptionsLayer::create()
{
	VideoOptionsLayer* pRet = new VideoOptionsLayer();
	pRet->m_resolutions = NULL;
	pRet->m_fullscreen = false;
	pRet->m_resolutionIndex = 0;
	if (pRet->init())
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

bool VideoOptionsLayer::init()
{
	if (!CCLayerColor::initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	m_resolutions = CCArray::createWithCapacity(1);
	m_resolutions->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	m_fullscreen = !GameManager::sharedState()->getGameVariable("0025");

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0.0f, 0.0f, 80.0f, 80.0f));
	bg->setContentSize(CCSize(360.0f, 260.0f));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Video Options", "goldFont.fnt");
	title->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 130.0f - 16.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.8f);

	m_controlTouchID = -1;

	// the resolutions that fit on this display
	CCSize displaySize = PlatformToolbox::getDisplaySize();
	int currentResolution = GameManager::sharedState()->getResolution();
	m_resolutionIndex = -1;
	for (int i = 1; i < 28; i++)
	{
		CCSize size = GameManager::sharedState()->resolutionForKey(i);
		if (displaySize.width >= size.width && displaySize.height >= size.height)
		{
			m_resolutions->addObject(CCString::createWithFormat("%i", i));
			if (i == currentResolution)
				m_resolutionIndex = m_resolutions->count() - 1;
		}
	}
	if (m_resolutions->count() == 0)
		m_resolutions->addObject(CCString::createWithFormat("%i", 99));
	if (m_resolutionIndex == -1)
		m_resolutionIndex = m_resolutions->count() - 1;

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCPoint togglePos(winSize.width * 0.5f - 70.0f, winSize.height * 0.5f + 70.0f);
	createToggleButton("Fullscreen", menu_selector(VideoOptionsLayer::onFullscreen), !GameManager::sharedState()->getGameVariable("0025"),
		m_buttonMenu, togglePos, 0.8f, 120.0f, false);

	m_resolutionLabel = CCLabelBMFont::create("9999x9999", "bigFont.fnt");
	m_internalLayer->addChild(m_resolutionLabel);
	m_resolutionLabel->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f + 2.0f));

	m_qualityLabel = CCLabelBMFont::create("Quality", "bigFont.fnt");
	m_internalLayer->addChild(m_qualityLabel);
	m_qualityLabel->setPosition(CCPoint(winSize.width * 0.5f, winSize.height * 0.5f - 66.0f));

	CCLabelBMFont* qualityTitle = CCLabelBMFont::create("Texture Quality", "goldFont.fnt");
	m_internalLayer->addChild(qualityTitle);
	qualityTitle->setPosition(m_qualityLabel->getPosition() + CCPoint(0.0f, 25.0f));

	m_resolutionTitle = CCLabelBMFont::create("Windowed Resolution", "goldFont.fnt");
	m_internalLayer->addChild(m_resolutionTitle);
	m_resolutionTitle->setPosition(m_resolutionLabel->getPosition() + CCPoint(0.0f, 25.0f));

	qualityTitle->setScale(0.8f);
	m_resolutionTitle->setScale(0.8f);

	m_resPrev = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png"), NULL, this, menu_selector(VideoOptionsLayer::onResolutionPrev));
	m_buttonMenu->addChild(m_resPrev);
	m_resPrev->setPosition(m_buttonMenu->convertToNodeSpace(m_resolutionLabel->getPosition() + CCPoint(-70.0f, 0.0f)));
	m_resPrev->setSizeMult(2.0f);

	m_resNext = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png"), NULL, this, menu_selector(VideoOptionsLayer::onResolutionNext));
	m_buttonMenu->addChild(m_resNext);
	m_resNext->setPosition(m_buttonMenu->convertToNodeSpace(m_resolutionLabel->getPosition() + CCPoint(70.0f, 0.0f)));
	m_resNext->setSizeMult(2.0f);

	CCMenuItemSpriteExtra* qualityPrev = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("edit_leftBtn_001.png"), NULL, this, menu_selector(VideoOptionsLayer::onTextureQualityPrev));
	m_buttonMenu->addChild(qualityPrev);
	qualityPrev->setPosition(m_buttonMenu->convertToNodeSpace(m_qualityLabel->getPosition() + CCPoint(-70.0f, 0.0f)));
	qualityPrev->setSizeMult(2.0f);

	CCMenuItemSpriteExtra* qualityNext = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("edit_rightBtn_001.png"), NULL, this, menu_selector(VideoOptionsLayer::onTextureQualityNext));
	m_buttonMenu->addChild(qualityNext);
	qualityNext->setPosition(m_buttonMenu->convertToNodeSpace(m_qualityLabel->getPosition() + CCPoint(70.0f, 0.0f)));
	qualityNext->setSizeMult(2.0f);

	CCPoint bottom(winSize.width * 0.5f, winSize.height * 0.5f - 130.0f + 23.0f);

	CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Back", 80, 0, 1.0f, true), NULL, this, menu_selector(VideoOptionsLayer::onClose));
	m_buttonMenu->addChild(backBtn);

	CCMenuItemSpriteExtra* applyBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Apply", 80, 0, 1.0f, true), NULL, this, menu_selector(VideoOptionsLayer::onApply));
	m_buttonMenu->addChild(applyBtn);

	backBtn->setPosition(m_buttonMenu->convertToNodeSpace(bottom + CCPoint(-55.0f, 0.0f)));
	applyBtn->setPosition(m_buttonMenu->convertToNodeSpace(bottom + CCPoint(55.0f, 0.0f)));

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), NULL, this, menu_selector(VideoOptionsLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f - 180.0f + 5.0f, winSize.height * 0.5f + 130.0f - 5.0f)));

	updateTextureQuality(GameManager::sharedState()->getTexQuality());
	updateResolution(m_resolutionIndex);

	CCMenuItemSpriteExtra* advancedBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Advanced", 60, 0, 0.6f, false, "goldFont.fnt", "GJ_button_04.png", 25.0f),
		NULL, this, menu_selector(VideoOptionsLayer::onAdvanced));
	m_buttonMenu->addChild(advancedBtn);
	advancedBtn->setPosition(m_buttonMenu->convertToNodeSpace(CCPoint(winSize.width * 0.5f + 180.0f - 48.0f, winSize.height * 0.5f + 130.0f - 20.0f)));

	return true;
}

CCMenuItemToggler* VideoOptionsLayer::createToggleButton(std::string text, SEL_MenuHandler callback, bool toggled, CCMenu* menu,
	CCPoint position, float checkScale, float maxLabelWidth, bool labelAbove)
{
	CCSprite* onSprite = CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png");
	CCSprite* offSprite = CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png");
	onSprite->setScale(checkScale);
	offSprite->setScale(checkScale);

	// 1.93 passes the off sprite first here (OptionsLayer::createToggleButton passes the on sprite first)
	CCMenuItemToggler* toggler = CCMenuItemToggler::create(offSprite, onSprite, this, callback);
	toggler->toggle(toggled);
	menu->addChild(toggler);
	toggler->setPosition(menu->convertToNodeSpace(position));
	toggler->setSizeMult(1.5f);

	CCLabelBMFont* label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
	m_internalLayer->addChild(label);
	if (!labelAbove)
	{
		label->setAnchorPoint(CCPoint(0.0f, 0.5f));
		label->setPosition(position + CCPoint(onSprite->getContentSize().width * 0.5f * checkScale + 8.0f, 0.0f));
	}
	else
	{
		label->setAnchorPoint(CCPoint(0.5f, 0.0f));
		label->setPosition(position + CCPoint(0.0f, onSprite->getContentSize().height * 0.5f * checkScale + 6.0f));
	}
	label->limitLabelWidth(maxLabelWidth, 0.0f, 0.0f);

	return toggler;
}

void VideoOptionsLayer::updateTextureQuality(int quality)
{
	if (quality > 3)
		quality = 0;
	else if (quality < 0)
		quality = 3;
	m_textureQuality = (TextureQuality)quality;

	if (quality == 2)
		m_qualityLabel->setString("Medium");
	else if (quality == 3)
		m_qualityLabel->setString("High");
	else if (quality == 1)
		m_qualityLabel->setString("Low");
	else
		m_qualityLabel->setString("Auto");

	m_qualityLabel->limitLabelWidth(100.0f, 0.75f, 0.0f);
}

void VideoOptionsLayer::onTextureQualityNext(CCObject* sender)
{
	updateTextureQuality(m_textureQuality + 1);
}

void VideoOptionsLayer::onTextureQualityPrev(CCObject* sender)
{
	updateTextureQuality(m_textureQuality - 1);
}

void VideoOptionsLayer::toggleResolution()
{
	ccColor3B color = m_fullscreen ? ccc3(166, 166, 166) : ccc3(255, 255, 255);
	m_resolutionLabel->setColor(color);
	m_resolutionTitle->setColor(color);
	m_resPrev->setEnabled(!m_fullscreen);
	m_resNext->setEnabled(!m_fullscreen);
	((CCSprite*)m_resPrev->getNormalImage())->setColor(color);
	((CCSprite*)m_resNext->getNormalImage())->setColor(color);
}

void VideoOptionsLayer::updateResolution(int index)
{
	int count = m_resolutions->count();
	if (count <= index)
		index = 0;
	else if (index < 0)
		index = count - 1;
	m_resolutionIndex = index;

	int key = m_resolutions->stringAtIndex(index)->intValue();
	CCSize size = GameManager::sharedState()->resolutionForKey(key);
	m_resolutionLabel->setString(CCString::createWithFormat("%ix%i", (int)size.width, (int)size.height)->getCString());
	m_resolutionLabel->limitLabelWidth(100.0f, 0.75f, 0.0f);

	toggleResolution();
}

void VideoOptionsLayer::onResolutionNext(CCObject* sender)
{
	updateResolution(m_resolutionIndex + 1);
}

void VideoOptionsLayer::onResolutionPrev(CCObject* sender)
{
	updateResolution(m_resolutionIndex - 1);
}

void VideoOptionsLayer::onFullscreen(CCObject* sender)
{
	m_fullscreen = !m_fullscreen;
	toggleResolution();
}

void VideoOptionsLayer::onInfo(CCObject* sender)
{
	FLAlertLayer::create(NULL, "Video Options", "No info yet", "OK", NULL, 360.0f)->show();
}

void VideoOptionsLayer::onApply(CCObject* sender)
{
	int key = m_resolutions->stringAtIndex(m_resolutionIndex)->intValue();
	CCSize size = GameManager::sharedState()->resolutionForKey(key);

	GameManager* gm = GameManager::sharedState();
	if (gm->getGameVariable("0025") != m_fullscreen
		&& gm->getResolution() == key
		&& gm->getTexQuality() == m_textureQuality)
	{
		FLAlertLayer::create(NULL, "Graphics", "No changes have been made.", "OK", NULL)->show();
		return;
	}

	GameManager::sharedState()->getResolution(); // result unused in 1.93
	GameManager::sharedState()->setResolution(key);
	GameManager::sharedState()->setTexQuality(m_textureQuality);
	PlatformToolbox::resizeWindow(size.width, size.height);

	bool windowed = GameManager::sharedState()->getGameVariable("0025");
	if (windowed == m_fullscreen)
	{
		GameManager::sharedState()->setGameVariable("0025", !windowed);
		PlatformToolbox::toggleFullScreen(m_fullscreen);
	}

	TextureQuality loaded = CCDirector::sharedDirector()->getLoadedTextureQuality();
	CCDirector::sharedDirector()->updateContentScale(m_textureQuality);
	if (loaded != CCDirector::sharedDirector()->getLoadedTextureQuality())
		GameManager::sharedState()->reloadAll(false, false, true);
	else
		CCDirector::sharedDirector()->replaceScene(MenuLayer::scene(true));
}

void VideoOptionsLayer::onAdvanced(CCObject* sender)
{
	MoreVideoOptionsLayer::create()->show();
}

void VideoOptionsLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

void VideoOptionsLayer::keyBackClicked()
{
	onClose(NULL);
}
