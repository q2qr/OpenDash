#include "CustomizeObjectLayer.h"
#include "GameObject.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x2f2a60)
CustomizeObjectLayer::CustomizeObjectLayer()
{
	m_object = NULL;
	m_objects = NULL;
	m_colorButtons = NULL;
}

// 0x2f1950
CustomizeObjectLayer::~CustomizeObjectLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
	CC_SAFE_RELEASE(m_objects);
	CC_SAFE_RELEASE(m_colorButtons);
}

// 0x2f2a60
CustomizeObjectLayer* CustomizeObjectLayer::create(GameObject* object, CCArray* objects)
{
	CustomizeObjectLayer* ret = new CustomizeObjectLayer();
	if (ret->init(object, objects)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x2f1c30
bool CustomizeObjectLayer::init(GameObject* object, CCArray* objects)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	if (object) {
		m_object = object;
	}
	else {
		m_objects = objects;
		m_objects->retain();
	}

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio();
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(360, 180));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	CCLabelBMFont* title = CCLabelBMFont::create("Use Color", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), NULL, this, menu_selector(CustomizeObjectLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f));

	CCPoint center = m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	m_colorButtons = CCArray::create();
	m_colorButtons->retain();

	// buttons in creation order; the tag is the GJCustomColorMode the button selects
	const char* captions[8] = { "P-Col 1", "P-Col 2", "Light BG", "Col 1", "Col 2", "Col 3", "Col 4", "Default" };
	const int modes[8] = { kColorModePlayerCol1, kColorModePlayerCol2, kColorModeLightBG, kColorModeCol1,
		kColorModeCol2, kColorModeCol3, kColorModeCol4, kColorModeDefault };
	const CCPoint offsets[8] = { ccp(-135, 20), ccp(-45, 20), ccp(45, 20), ccp(-120, -20),
		ccp(-40, -20), ccp(40, -20), ccp(120, -20), ccp(135, 20) };
	ButtonSprite* sprites[8]; // indexed by mode
	CCMenuItemSpriteExtra* items[8];
	for (int i = 0; i < 8; i++) {
		ButtonSprite* spr = ButtonSprite::create(captions[i], 220, 0, 0.4f, false, "bigFont.fnt", "GJ_button_04.png", 25.0f);
		items[i] = CCMenuItemSpriteExtra::create(spr, NULL, this, menu_selector(CustomizeObjectLayer::onSelectColor));
		items[i]->setTag(modes[i]);
		m_buttonMenu->addChild(items[i]);
		sprites[modes[i]] = spr;
	}
	for (int i = 0; i < 8; i++)
		m_colorButtons->addObject(sprites[modes[i]]);
	for (int i = 0; i < 8; i++)
		items[i]->setPosition(center + offsets[i]);

	// highlight the current mode; a mixed selection highlights Default
	int mode;
	if (m_object) {
		mode = m_object->getCustomColorMode();
	}
	else {
		mode = -1;
		for (unsigned int i = 0; i < m_objects->count(); i++) {
			GameObject* obj = (GameObject*)m_objects->objectAtIndex(i);
			if (mode == -1) {
				mode = obj->getCustomColorMode();
			}
			else if (mode != obj->getCustomColorMode()) {
				mode = -1;
				break;
			}
		}
		if (mode == -1)
			mode = kColorModeDefault;
	}
	if (mode >= 0 && mode <= 7)
		highlightSelected(sprites[mode]);
	return true;
}

// 0x2f18c0
void CustomizeObjectLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x2f1910
void CustomizeObjectLayer::keyBackClicked()
{
	onClose(NULL);
}

// 0x2f1a80
void CustomizeObjectLayer::highlightSelected(ButtonSprite* sprite)
{
	for (unsigned int i = 0; i < m_colorButtons->count(); i++)
		((ButtonSprite*)m_colorButtons->objectAtIndex(i))->updateBGImage("GJ_button_04.png");
	sprite->updateBGImage("GJ_button_02.png");
}

// 0x2f1b00
void CustomizeObjectLayer::onSelectColor(CCObject* sender)
{
	CCMenuItemSpriteExtra* item = (CCMenuItemSpriteExtra*)sender;
	GJCustomColorMode mode = (GJCustomColorMode)item->getTag();
	if (m_object) {
		if (mode == kColorModeDefault)
			m_object->resetCustomColorMode();
		else
			m_object->updateCustomColorMode(mode, false);
	}
	else {
		for (unsigned int i = 0; i < m_objects->count(); i++) {
			GameObject* obj = (GameObject*)m_objects->objectAtIndex(i);
			if (mode == kColorModeDefault)
				obj->resetCustomColorMode();
			else
				obj->updateCustomColorMode(mode, false);
		}
	}
	highlightSelected((ButtonSprite*)item->getNormalImage());
}
