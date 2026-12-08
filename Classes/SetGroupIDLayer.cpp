#include "SetGroupIDLayer.h"
#include "GameObject.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x300bb0)
SetGroupIDLayer::SetGroupIDLayer()
{
	m_object = NULL;
	m_objects = NULL;
	m_groupIDLabel = NULL;
	m_groupID = 0;
}

// 0x3002f0
SetGroupIDLayer::~SetGroupIDLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio();
	CC_SAFE_RELEASE(m_objects);
}

// 0x300bb0
SetGroupIDLayer* SetGroupIDLayer::create(GameObject* object, CCArray* objects)
{
	SetGroupIDLayer* ret = new SetGroupIDLayer();
	if (ret->init(object, objects)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return NULL;
}

// 0x3005a0
bool SetGroupIDLayer::init(GameObject* object, CCArray* objects)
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

	CCLabelBMFont* title = CCLabelBMFont::create("Set Group ID", "bigFont.fnt");
	title->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f + 90.0f - 20.0f));
	m_internalLayer->addChild(title);

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);
	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* okBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("OK"), NULL, this, menu_selector(SetGroupIDLayer::onClose));
	m_buttonMenu->addChild(okBtn);
	m_buttonMenu->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 90.0f + 25.0f));

	CCPoint center = ccp(winSize.width * 0.5f, winSize.height * 0.5f);

	m_groupIDLabel = CCLabelBMFont::create(" ", "bigFont.fnt");
	m_internalLayer->addChild(m_groupIDLabel);
	m_groupIDLabel->setPosition(center);

	const char* arrowFrame = "GJ_arrow_02_001.png";
	CCMenuItemSpriteExtra* downBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(arrowFrame), NULL, this, menu_selector(SetGroupIDLayer::onDown));
	m_buttonMenu->addChild(downBtn);
	downBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(center.x - 100.0f, center.y)));
	downBtn->setRotation(-90.0f);
	downBtn->setSizeMult(4.0f);

	CCMenuItemSpriteExtra* upBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName(arrowFrame), NULL, this, menu_selector(SetGroupIDLayer::onUp));
	m_buttonMenu->addChild(upBtn);
	upBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(center.x + 100.0f, center.y)));
	upBtn->setRotation(90.0f);
	upBtn->setSizeMult(4.0f);

	if (m_object) {
		m_groupID = m_object->getGroupID();
	}
	else {
		// the shared group of the selection, -1 when it is mixed (or empty)
		int group = -1;
		for (unsigned int i = 0; i < m_objects->count(); i++) {
			GameObject* obj = (GameObject*)m_objects->objectAtIndex(i);
			if (group == -1) {
				group = obj->getGroupID();
			}
			else if (group != obj->getGroupID()) {
				group = -1;
				break;
			}
		}
		m_groupID = group;
	}
	updateLabel();
	return true;
}

// 0x300260
void SetGroupIDLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x3002b0
void SetGroupIDLayer::keyBackClicked()
{
	onClose(NULL);
}

// 0x300410
void SetGroupIDLayer::updateGroupID()
{
	if (m_object) {
		m_object->setGroupID(m_groupID);
		return;
	}
	for (unsigned int i = 0; i < m_objects->count(); i++)
		((GameObject*)m_objects->objectAtIndex(i))->setGroupID(m_groupID);
}

// 0x3004a0
void SetGroupIDLayer::updateLabel()
{
	const char* str = "Mixed";
	if (m_groupID >= 0)
		str = CCString::createWithFormat("%i", m_groupID)->getCString();
	m_groupIDLabel->setString(str);
}

// 0x300510
void SetGroupIDLayer::onDown(CCObject* sender)
{
	m_groupID = m_groupID >= 2 ? m_groupID - 1 : 0;
	updateLabel();
	updateGroupID();
}

// 0x300560
void SetGroupIDLayer::onUp(CCObject* sender)
{
	m_groupID++;
	updateLabel();
	updateGroupID();
}
