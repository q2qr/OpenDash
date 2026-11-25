#include "EditorPauseLayer.h"
#include "LevelEditorLayer.h"
#include "GameManager.h"
#include "LocalLevelManager.h"
#include "PlayLayer.h"
#include "ButtonSprite.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

USING_NS_CC;

// inlined into create @0x170428
EditorPauseLayer::EditorPauseLayer()
{
	m_songOnBtn = nullptr;
	m_songOffBtn = nullptr;
	m_bpmOnBtn = nullptr;
	m_bpmOffBtn = nullptr;
	m_editorLayer = nullptr;
}

// @0x1704f4
EditorPauseLayer::~EditorPauseLayer()
{
	CCLog("Editor Pause released!");
}

// @0x170428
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

// @0x16fefc
bool EditorPauseLayer::init(LevelEditorLayer* editorLayer)
{
	if (!CCBlockLayer::init())
		return false;

	m_editorLayer = editorLayer;

	return true;
}

// @0x170110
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

	m_bpmOnBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_BPMOnBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onBPM));
	m_bpmOffBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_BPMOffBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onBPM));
	toggleMenu->addChild(m_bpmOnBtn);

	toggleMenu->addChild(CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_helpBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onHelp)));
	toggleMenu->alignItemsHorizontally();
	toggleMenu->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 40.0f));

	// the "off" buttons sit on top of the "on" buttons, only one of each pair is visible
	toggleMenu->addChild(m_songOffBtn);
	m_songOffBtn->setPosition(m_songOnBtn->getPosition());
	toggleMenu->addChild(m_bpmOffBtn);
	m_bpmOffBtn->setPosition(m_bpmOnBtn->getPosition());

	updateSongButton();
	updateBPMButton();
}

// @0x170108
void EditorPauseLayer::keyBackClicked()
{
	onResume();
}

// @0x1700c8
void EditorPauseLayer::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (layer->getTag() == 1 && btn2)
		onExitEditor();
}

// @0x170030
void EditorPauseLayer::onHelp(CCObject*)
{
	GameManager::sharedState()->openEditorGuide();
}

// @0x17003c
void EditorPauseLayer::onExitNoSave(CCObject*)
{
	FLAlertLayer* alert = FLAlertLayer::create(this, "Exit", "<cy>Exit</c> without saving? All changes will be <cr>lost</c>!", "NO", "YES", 300.0f);
	alert->setTag(1);
	alert->show();
}

// @0x1700ec
void EditorPauseLayer::onResume(CCObject*)
{
	removeMeAndCleanup();
}

// @0x16fff8
void EditorPauseLayer::onSong(CCObject*)
{
	GameManager::sharedState()->setShowSongMarkers(!GameManager::sharedState()->getShowSongMarkers());
	updateSongButton();
}

// @0x16ff6c
void EditorPauseLayer::onBPM(CCObject*)
{
	GameManager::sharedState()->setShowBPMMarkers(!GameManager::sharedState()->getShowBPMMarkers());
	updateBPMButton();
}

// @0x170090
void EditorPauseLayer::onExitEditor(CCObject*)
{
	GameManager::sharedState()->returnToLastScene(m_editorLayer->getLevel());
}

// @0x170858
void EditorPauseLayer::onSaveAndExit(CCObject*)
{
	saveLevel();
	onExitEditor();
}

// @0x170868
void EditorPauseLayer::onSaveAndPlay(CCObject*)
{
	saveLevel();
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_editorLayer->getLevel())));
}

// @0x1708a8 (identical to onSaveAndPlay in 1.3; not hooked to any button in customSetup)
void EditorPauseLayer::onSaveAndTest(CCObject*)
{
	saveLevel();
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_editorLayer->getLevel())));
}

// @0x1706a0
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

// @0x16ffa4
void EditorPauseLayer::updateSongButton()
{
	bool on = GameManager::sharedState()->getShowSongMarkers();
	m_songOnBtn->setVisible(on);
	m_songOnBtn->setEnabled(on);
	m_songOffBtn->setVisible(!on);
	m_songOffBtn->setEnabled(!on);
}

// @0x16ff18
void EditorPauseLayer::updateBPMButton()
{
	bool on = GameManager::sharedState()->getShowBPMMarkers();
	m_bpmOnBtn->setVisible(on);
	m_bpmOnBtn->setEnabled(on);
	m_bpmOffBtn->setVisible(!on);
	m_bpmOffBtn->setEnabled(!on);
}
