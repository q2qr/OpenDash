#include "CreateGuidelinesLayer.h"
#include "LevelSettingsObject.h"
#include "GJGameLevel.h"
#include "GameSoundManager.h"
#include "FMODAudioEngine.h"
#include "ButtonSprite.h"
#include "TextArea.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "RT_COCOS/CCTextInputNode.h"

USING_NS_CC;
USING_NS_CC_EXT;

// inlined into create in the binary (0x1ce970)
CreateGuidelinesLayer::CreateGuidelinesLayer()
{
	m_settingsObject = nullptr;
	m_time = 0;
	m_recording = false;
	m_unk1dd = false;
}

// 0x1cc900
CreateGuidelinesLayer::~CreateGuidelinesLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
	CC_SAFE_RELEASE(m_settingsObject);
	CC_SAFE_RELEASE(m_idleItems);
	CC_SAFE_RELEASE(m_recordingItems);
}

// 0x1ce970
CreateGuidelinesLayer* CreateGuidelinesLayer::create(LevelSettingsObject* settings)
{
	CreateGuidelinesLayer* pRet = new CreateGuidelinesLayer();
	if (pRet->init(settings)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// 0x1cd7c0
bool CreateGuidelinesLayer::init(LevelSettingsObject* settings)
{
	if (!initWithColor(ccc4(0, 0, 0, 75)))
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_settingsObject = settings;
	CC_SAFE_RETAIN(settings);
	setTouchEnabled(true);
	setKeypadEnabled(true);

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	m_internalLayer = CCLayer::create();
	addChild(m_internalLayer);

	m_idleItems = CCArray::create();
	m_idleItems->retain();
	m_recordingItems = CCArray::create();
	m_recordingItems->retain();

	m_buttonMenu = CCMenu::create();
	m_internalLayer->addChild(m_buttonMenu, 10);

	CCScale9Sprite* bg = CCScale9Sprite::create("GJ_square01.png", CCRect(0, 0, 80, 80));
	bg->setContentSize(CCSize(440, 290));
	m_internalLayer->addChild(bg, -1);
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));

	const char* font = "bigFont.fnt";
	float top = winSize.height * 0.5f + 145.0f;

	CCLabelBMFont* title = CCLabelBMFont::create("Guideline Creator", font);
	title->setPosition(ccp(winSize.width * 0.5f, top - 20.0f));
	m_internalLayer->addChild(title);
	title->setScale(0.8f);
	m_idleItems->addObject(title);

	CCLabelBMFont* recordingLabel = CCLabelBMFont::create("\xe2\x80\xa2Recording\xe2\x80\xa2", font);
	recordingLabel->setPosition(ccp(winSize.width * 0.5f, top - 20.0f));
	m_internalLayer->addChild(recordingLabel);
	recordingLabel->setScale(0.8f);
	m_recordingItems->addObject(recordingLabel);
	recordingLabel->setColor(ccc3(255, 150, 0));
	recordingLabel->runAction(CCRepeatForever::create(CCSequence::create(
		CCTintTo::create(1.0f, 255, 100, 0), CCTintTo::create(1.0f, 255, 150, 0), nullptr)));

	TextArea* idleText = TextArea::create("- Create guidelines for custom songs.\n- Each tap will be shown as a line in the editor.\n"
		"- Multiple recordings will be merged into one.\n- Use the clear button to reset the guidelines.",
		"goldFont.fnt", 1.0f, 9999.0f, ccp(0, 1), 28.0f, false);
	idleText->setScale(0.5f);
	idleText->setAnchorPoint(ccp(0, 1));
	m_internalLayer->addChild(idleText);
	idleText->setPosition(title->getPosition() + ccp(-155, -20));
	m_idleItems->addObject(idleText);

	TextArea* recordingText = TextArea::create("- Tap on the screen to create markers.\n- Tap on the stop button to finish.",
		"goldFont.fnt", 1.0f, 9999.0f, ccp(0, 1), 28.0f, false);
	recordingText->setScale(0.5f);
	recordingText->setAnchorPoint(ccp(0, 1));
	m_internalLayer->addChild(recordingText);
	recordingText->setPosition(title->getPosition() + ccp(-155, -20));
	m_recordingItems->addObject(recordingText);

	CCMenuItemSpriteExtra* clearBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Clear", 100, 0, 0.6f, false), nullptr, this, menu_selector(CreateGuidelinesLayer::onClearGuidelines));
	m_buttonMenu->addChild(clearBtn);
	m_idleItems->addObject(clearBtn);
	clearBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 75.0f, winSize.height * 0.5f)));

	CCPoint offsetPos = ccp(winSize.width * 0.5f + 75.0f, winSize.height * 0.5f);
	CCLabelBMFont* offsetLabel = CCLabelBMFont::create("Start Offset", font);
	offsetLabel->setScale(0.4f);
	offsetLabel->setPosition(offsetPos + ccp(0, 25));
	m_internalLayer->addChild(offsetLabel);
	m_idleItems->addObject(offsetLabel);

	CCScale9Sprite* offsetBG = CCScale9Sprite::create("square02_small.png", CCRect(0, 0, 40, 40));
	offsetBG->setOpacity(100);
	offsetBG->setContentSize(CCSize(100, 30));
	m_internalLayer->addChild(offsetBG, -1);
	offsetBG->setPosition(offsetPos);
	m_idleItems->addObject(offsetBG);

	m_offsetInput = CCTextInputNode::create(100, 50, "Seconds", "Thonburi", 24, font);
	m_internalLayer->addChild(m_offsetInput, 20);
	m_offsetInput->setPosition(offsetPos);
	m_offsetInput->setMaxLabelScale(0.7f);
	m_offsetInput->setMaxLabelWidth(200.0f);
	m_offsetInput->getTextField()->setVisible(false);
	m_offsetInput->setCharLimit(3);
	m_offsetInput->setAllowedChars("0123456789.");
	m_offsetInput->setLabelPlaceholderColor(ccc3(120, 170, 240));
	m_offsetInput->setLabelPlaceholderScale(0.5f);
	m_idleItems->addObject(m_offsetInput);

	CCMenuItemSpriteExtra* recordBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Record", 120, 0, 0.8f, true, font, "GJ_button_01.png"), nullptr, this, menu_selector(CreateGuidelinesLayer::onRecord));
	m_buttonMenu->addChild(recordBtn);
	m_idleItems->addObject(recordBtn);
	recordBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 145.0f + 50.0f)));

	CCMenuItemSpriteExtra* stopBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Stop", 100, 0, 0.6f, false, font, "GJ_button_02.png"), nullptr, this, menu_selector(CreateGuidelinesLayer::onStop));
	m_buttonMenu->addChild(stopBtn);
	m_recordingItems->addObject(stopBtn);
	stopBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 40.0f, top - 25.0f)));

	m_statusLabel = CCLabelBMFont::create("", font);
	m_statusLabel->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f - 145.0f + 90.0f));
	m_internalLayer->addChild(m_statusLabel);
	m_statusLabel->setScale(0.5f);
	m_statusLabel->setColor(ccc3(0, 255, 0));
	m_idleItems->addObject(m_statusLabel);

	m_tapIndicator = CCSprite::createWithSpriteFrameName("d_ball_01_001.png");
	m_tapIndicator->setPosition(ccp(winSize.width * 0.5f - 220.0f + 30.0f, top - 30.0f));
	m_tapIndicator->setScale(0.8f);
	m_internalLayer->addChild(m_tapIndicator);
	m_recordingItems->addObject(m_tapIndicator);

	m_controlTouchID = -1;

	CCMenuItemSpriteExtra* closeBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png"), nullptr, this, menu_selector(CreateGuidelinesLayer::onClose));
	closeBtn->setSizeMult(1.5f);
	m_buttonMenu->addChild(closeBtn);
	m_idleItems->addObject(closeBtn);
	closeBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f - 220.0f + 10.0f, top - 10.0f)));

	CCMenuItemSpriteExtra* infoBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_infoIcon_001.png"), nullptr, this, menu_selector(CreateGuidelinesLayer::onInfo));
	infoBtn->setSizeMult(2.0f);
	m_buttonMenu->addChild(infoBtn);
	infoBtn->setPosition(m_buttonMenu->convertToNodeSpace(ccp(winSize.width * 0.5f + 220.0f - 17.0f, top - 17.0f)));
	m_idleItems->addObject(infoBtn);

	toggleItems(false);
	return true;
}

// 0x1cc540
void CreateGuidelinesLayer::update(float dt)
{
	m_time += dt;
}

// 0x1cd0f0
void CreateGuidelinesLayer::toggleItems(bool recording)
{
	CCDirector::sharedDirector()->getTouchDispatcher()->setForcePrio(true);
	for (unsigned int i = 0; i < m_idleItems->count(); i++)
		static_cast<CCNode*>(m_idleItems->objectAtIndex(i))->setVisible(!recording);
	for (unsigned int i = 0; i < m_recordingItems->count(); i++)
		static_cast<CCNode*>(m_recordingItems->objectAtIndex(i))->setVisible(recording);
}

// 0x1cd560
void CreateGuidelinesLayer::onRecord(CCObject* sender)
{
	m_offsetInput->onClickTrackNode(false);
	float offset = (float)strtod(m_offsetInput->getString().c_str(), nullptr);
	toggleItems(true);
	m_offsetInput->setTouchEnabled(false);
	m_time = offset;
	m_recordString = "";
	m_recordCount = 0;
	m_tapIndicator->setColor(ccc3(255, 150, 0));
	m_tapIndicator->setScale(0.8f);
	GameSoundManager::sharedManager()->playBackgroundMusic(m_settingsObject->getLevel()->getAudioFileName(), false, false);
	FMODAudioEngine::sharedEngine()->setBackgroundMusicTime(m_time);
	m_recording = true;
	scheduleUpdate();
}

// 0x1cd1c0
void CreateGuidelinesLayer::onStop(CCObject* sender)
{
	GameSoundManager::sharedManager()->stopBackgroundMusic();
	toggleItems(false);
	m_offsetInput->setTouchEnabled(true);
	if (m_recordString.empty()) {
		m_statusLabel->setString("");
	}
	else {
		m_statusLabel->setString("Guidelines saved");
		std::string current = m_settingsObject->getSongString();
		if (current.empty())
			m_settingsObject->setSongString(m_recordString);
		else
			m_settingsObject->setSongString(getMergedRecordString(current, m_recordString));
		m_settingsObject->setSongChanged(true);
	}
	if (m_recordCount > 1000)
		m_statusLabel->setString("Maximum limit exceeded");
	m_recordCount = 0;
	m_recording = false;
	unscheduleUpdate();
}

// static helper at 0x1cca80 (inlined twice into getMergedRecordString); drops only a trailing empty token
static CCArray* splitToCCArray(const std::string& str, const char* sep)
{
	CCArray* arr = CCArray::create();
	size_t start = 0;
	size_t end = str.find(sep, 0);
	while (true) {
		std::string token = str.substr(start, end - start);
		if (!token.empty() || str.size() != start)
			arr->addObject(CCString::create(token));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find(sep, start);
	}
	return arr;
}

// 0x1ccdb0 (merges two time-sorted "time~value~" lists)
std::string CreateGuidelinesLayer::getMergedRecordString(std::string oldString, std::string newString)
{
	CCArray* oldValues = splitToCCArray(oldString, "~");
	CCArray* newValues = splitToCCArray(newString, "~");
	CCArray* merged = CCArray::create();
	int count = 0;
	while (true) {
		float oldTime = 9999999.0f;
		if (oldValues->count() > 1)
			oldTime = oldValues->stringAtIndex(0)->floatValue();
		float newTime = 9999999.0f;
		if (newValues->count() > 1)
			newTime = newValues->stringAtIndex(0)->floatValue();
		float next = MIN(newTime, oldTime);
		if (next == 9999999.0f)
			break;
		CCArray* source;
		if (oldTime == next)
			source = oldValues;
		else if (newTime == next)
			source = newValues;
		else
			break;
		merged->addObject(source->objectAtIndex(0));
		merged->addObject(source->objectAtIndex(1));
		source->removeObjectAtIndex(0, true);
		source->removeObjectAtIndex(0, true);
		count++;
		if (count > 1000) {
			m_statusLabel->setString("Maximum limit exceeded");
			break;
		}
	}

	std::string result = "";
	for (unsigned int i = 0; i < merged->count(); i += 2) {
		float time = merged->stringAtIndex(i)->floatValue();
		merged->stringAtIndex(i + 1)->floatValue(); // read and discarded; the value is always written as 0
		result += CCString::createWithFormat("%0.2f~0~", time)->getCString();
	}
	return result;
}

// 0x1ccc50
void CreateGuidelinesLayer::doClearGuidelines()
{
	m_settingsObject->setSongString("");
	m_statusLabel->setString("Guidelines cleared");
	m_settingsObject->setSongChanged(true);
}

// 0x1cc700
void CreateGuidelinesLayer::onClearGuidelines(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Clear Guidelines", "<cr>Delete</c> the current <cl>guidelines</c>?", "No", "Yes");
	alert->setTag(1);
	alert->show();
}

// 0x1cc560
void CreateGuidelinesLayer::onClose(CCObject* sender)
{
	setKeypadEnabled(false);
	removeFromParentAndCleanup(true);
}

// 0x1cc6a0
void CreateGuidelinesLayer::onInfo(CCObject* sender)
{
	FLAlertLayer::create(nullptr, "Guidelines", "Guidelines can be used to make it easier to syncronize music and gameplay. "
		"Create your own custom song guidelines using this interface. Tap on record to start recording, then tap on the screen "
		"to create markings. Press on the stop button to stop recording and save your created guidelines.", "OK", nullptr, 400.0f)->show();
}

// 0x1ccd50
void CreateGuidelinesLayer::FLAlert_Clicked(FLAlertLayer* alert, bool btn2)
{
	if (alert->getTag() == 1 && btn2)
		doClearGuidelines();
}

// 0x1cc650
void CreateGuidelinesLayer::registerWithTouchDispatcher()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this, 0, true);
}

// 0x1cc5b0
void CreateGuidelinesLayer::keyBackClicked()
{
	if (!m_recording)
		onClose(nullptr);
}

// 0x1cc810
bool CreateGuidelinesLayer::ccTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (m_recording && m_recordCount <= 1000) {
		m_recordString += CCString::createWithFormat("%0.2f~0~", m_time)->getCString();
		m_tapIndicator->setColor(ccc3(255, 255, 0));
		m_tapIndicator->setScale(0.9f);
		m_recordCount++;
	}
	return true;
}

// 0x1cc600
void CreateGuidelinesLayer::ccTouchMoved(CCTouch* touch, CCEvent* event)
{
}

// 0x1cc790
void CreateGuidelinesLayer::ccTouchEnded(CCTouch* touch, CCEvent* event)
{
	if (m_recording) {
		m_tapIndicator->setColor(ccc3(255, 150, 0));
		m_tapIndicator->setScale(0.8f);
	}
}

// 0x1cc620
void CreateGuidelinesLayer::ccTouchCancelled(CCTouch* touch, CCEvent* event)
{
	ccTouchEnded(touch, event);
}
