#include "EditorPauseLayer.h"
#include "LevelEditorLayer.h"
#include "GameManager.h"
#include "LocalLevelManager.h"
#include "PlayLayer.h"
#include "ButtonSprite.h"
#include "GameToolbox.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

USING_NS_CC;

// inlined into create @0x217a90
EditorPauseLayer::EditorPauseLayer()
{
	m_saved = false;
	m_songOnBtn = nullptr;
	m_songOffBtn = nullptr;
	m_editorLayer = nullptr;
}

// @0x217860
EditorPauseLayer::~EditorPauseLayer()
{
}

// @0x217a90
EditorPauseLayer* EditorPauseLayer::create(LevelEditorLayer* editorLayer)
{
	EditorPauseLayer* pRet = new EditorPauseLayer();
	if (pRet->init(editorLayer))
	{
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// @0x217930
bool EditorPauseLayer::init(LevelEditorLayer* editorLayer)
{
	if (!CCBlockLayer::init())
		return false;

	m_editorLayer = editorLayer;

	CCLabelBMFont* objectCountLabel = CCLabelBMFont::create(
		CCString::createWithFormat("%i/%i objects", editorLayer->getObjectCount(), 12000)->getCString(), "goldFont.fnt");
	objectCountLabel->setAnchorPoint(ccp(0.0f, 1.0f));
	addChild(objectCountLabel);

	float top = CCDirector::sharedDirector()->getScreenTop();
	float left = CCDirector::sharedDirector()->getScreenLeft();
	objectCountLabel->setPosition(ccp(left + 10.0f, top - 5.0f));
	objectCountLabel->setScale(0.5f);

	return true;
}

// @0x217de0
void EditorPauseLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCMenu* menu = CCMenu::create();
	addChild(menu);

	menu->addChild(CCMenuItemSpriteExtra::create(ButtonSprite::create("Resume", 220, 0, 1.0f, true), nullptr, this, menu_selector(EditorPauseLayer::onResume)));
	menu->addChild(CCMenuItemSpriteExtra::create(ButtonSprite::create("Save and Play", 220, 0, 1.0f, true), nullptr, this, menu_selector(EditorPauseLayer::onSaveAndPlay)));
	menu->addChild(CCMenuItemSpriteExtra::create(ButtonSprite::create("Save and Exit", 220, 0, 1.0f, true), nullptr, this, menu_selector(EditorPauseLayer::onSaveAndExit)));
	menu->addChild(CCMenuItemSpriteExtra::create(ButtonSprite::create("Exit", 220, 0, 1.0f, true), nullptr, this, menu_selector(EditorPauseLayer::onExitNoSave)));
	menu->alignItemsVerticallyWithPadding(15.0f);

	CCMenu* toggleMenu = CCMenu::create();
	addChild(toggleMenu);

	m_songOnBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_audioOnBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onSong));
	m_songOffBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_audioOffBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onSong));
	toggleMenu->addChild(m_songOnBtn);

	toggleMenu->addChild(CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_helpBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onHelp)));
	toggleMenu->alignItemsHorizontally();
	toggleMenu->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 40.0f));

	// the "off" buttons sit on top of the "on" buttons, only one of each pair is visible
	toggleMenu->addChild(m_songOffBtn);
	m_songOffBtn->setPosition(m_songOnBtn->getPosition());

	updateSongButton();

	float left = CCDirector::sharedDirector()->getScreenLeft() + 30.0f;
	GameToolbox::createToggleButton("Follow Player", menu_selector(EditorPauseLayer::toggleFollowPlayer), GameManager::sharedState()->getGameVariable("0001"), toggleMenu, ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 90.0f), this, this);
	GameToolbox::createToggleButton("Playtest Music", menu_selector(EditorPauseLayer::togglePlaytestMusic), GameManager::sharedState()->getGameVariable("0002"), toggleMenu, ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 60.0f), this, this);
	GameToolbox::createToggleButton("Ignore Damage", menu_selector(EditorPauseLayer::toggleIgnoreDamage), GameManager::sharedState()->getGameVariable("0009"), toggleMenu, ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 30.0f), this, this);
}

// @0x217820
void EditorPauseLayer::keyBackClicked()
{
	onResume(nullptr);
}

// @0x218680
void EditorPauseLayer::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (layer->getTag() == 1 && btn2)
		onExitEditor(nullptr);
}

// @0x217730
void EditorPauseLayer::onHelp(CCObject* sender)
{
	// 0x217730
	GameManager::sharedState()->openEditorGuide();
}

// @0x217760
void EditorPauseLayer::onExitNoSave(CCObject* sender)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Exit", "<cy>Exit</c> without saving? All changes will be <cr>lost</c>!", "NO", "YES", 300.0f);
	alert->setTag(1);
	alert->show();
}

// @0x2177e0
void EditorPauseLayer::onResume(CCObject* sender)
{
	removeMeAndCleanup();
}

// @0x217c50
void EditorPauseLayer::onSong(CCObject* sender)
{
	GameManager::sharedState()->setShowSongMarkers(!GameManager::sharedState()->getShowSongMarkers());
	updateSongButton();
}

void EditorPauseLayer::toggleFollowPlayer(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0001");
}

void EditorPauseLayer::togglePlaytestMusic(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0002");
}

void EditorPauseLayer::toggleIgnoreDamage(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0009");
}

// @0x218620
void EditorPauseLayer::onExitEditor(CCObject* sender)
{
	GameManager::sharedState()->returnToLastScene(m_editorLayer->getLevel());
}

// @0x2186f0
void EditorPauseLayer::onSaveAndExit(CCObject* sender)
{
	if (m_saved)
		return;
	setKeypadEnabled(false);
	m_saved = true;
	saveLevel();
	onExitEditor(nullptr);
}

// @0x218500
void EditorPauseLayer::onSaveAndPlay(CCObject* sender)
{
	if (m_saved)
		return;
	setKeypadEnabled(false);
	m_saved = true;
	saveLevel();
	m_editorLayer->removeAllObjects();
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(EditorPauseLayer::goSaveAndPlay)), nullptr));
}

void EditorPauseLayer::goSaveAndPlay()
{
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_editorLayer->getLevel())));
}

// @0x218590 (identical to onSaveAndPlay in 1.71; not hooked to any button in customSetup)
void EditorPauseLayer::onSaveAndTest(CCObject* sender)
{
	if (m_saved)
		return;
	setKeypadEnabled(false);
	m_saved = true;
	saveLevel();
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_editorLayer->getLevel())));
}

// @0x218210
void EditorPauseLayer::saveLevel()
{
	GJGameLevel* level = m_editorLayer->getLevel();
	std::string oldLevelString = m_editorLayer->getLevel()->getLevelString();
	std::string newLevelString = m_editorLayer->getLevelString();

	if (oldLevelString.compare(newLevelString) != 0)
		level->levelWasAltered();

	level->setLevelString(newLevelString);
	level->setAudioTrack(m_editorLayer->getLevelSettings()->getAudioTrack());
	level->setLevelLength(GJGameLevel::getLengthKey(m_editorLayer->getLevelDistance()));

	LocalLevelManager::sharedState()->save();
}

// @0x217ba0
void EditorPauseLayer::updateSongButton()
{
	bool on = GameManager::sharedState()->getShowSongMarkers();
	m_songOnBtn->setVisible(on);
	m_songOnBtn->setEnabled(on);
	m_songOffBtn->setVisible(!on);
	m_songOffBtn->setEnabled(!on);
}
