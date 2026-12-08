#include "EditorPauseLayer.h"
#include "LevelEditorLayer.h"
#include "GameManager.h"
#include "LocalLevelManager.h"
#include "PlayLayer.h"
#include "ButtonSprite.h"
#include "GameToolbox.h"
#include "GameSoundManager.h"
#include "KeybindingsLayer.h"
#include "DrawGridLayer.h"
#include "GameObject.h"
#include "support/zip_support/ZipUtils.h"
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

// 0x28c6b0
EditorPauseLayer::~EditorPauseLayer()
{
}

// 0x28cc10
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

// 0x28cab0
bool EditorPauseLayer::init(LevelEditorLayer* editorLayer)
{
	if (!CCBlockLayer::init())
		return false;

	m_editorLayer = editorLayer;

	CCLabelBMFont* objectCountLabel = CCLabelBMFont::create(
		CCString::createWithFormat("%i/%i objects", editorLayer->getObjectCount(), 20000)->getCString(), "goldFont.fnt");
	objectCountLabel->setAnchorPoint(ccp(0.0f, 1.0f));
	addChild(objectCountLabel);

	float top = CCDirector::sharedDirector()->getScreenTop();
	float left = CCDirector::sharedDirector()->getScreenLeft();
	objectCountLabel->setPosition(ccp(left + 10.0f, top - 5.0f));
	objectCountLabel->setScale(0.5f);

	return true;
}

// 0x28ce80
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

	CCMenuItemSpriteExtra* uncheckBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Uncheck\nPortals", 50, 0, 0.4f, true, "bigFont.fnt", "GJ_button_04.png", 30.0f), nullptr, this, menu_selector(EditorPauseLayer::uncheckAllPortals));
	toggleMenu->addChild(uncheckBtn);
	uncheckBtn->setPosition(toggleMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenRight() - 50.0f, CCDirector::sharedDirector()->getScreenBottom() + 30.0f)));

	float left = CCDirector::sharedDirector()->getScreenLeft() + 30.0f;
	GameToolbox::createToggleButton("Follow Player", menu_selector(EditorPauseLayer::toggleFollowPlayer), GameManager::sharedState()->getGameVariable("0001"), toggleMenu, ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 90.0f), this, this);
	GameToolbox::createToggleButton("Playtest Music", menu_selector(EditorPauseLayer::togglePlaytestMusic), GameManager::sharedState()->getGameVariable("0002"), toggleMenu, ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 60.0f), this, this);
	GameToolbox::createToggleButton("Ignore Damage", menu_selector(EditorPauseLayer::toggleIgnoreDamage), GameManager::sharedState()->getGameVariable("0009"), toggleMenu, ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 30.0f), this, this);
}

// 0x28c7d0
void EditorPauseLayer::keyBackClicked()
{
	onResume(nullptr);
}

// 0x28c810 (0x3ed: the controller Start button)
void EditorPauseLayer::keyDown(enumKeyCodes key)
{
	if (key == 0x3ed)
		keyBackClicked();
}

// 0x28cd30
void EditorPauseLayer::onKeybindings(CCObject* sender)
{
	KeybindingsLayer::create()->show();
}

// 0x28c8d0 (13/47/111/660: the portal objects; their editor-selected flag shows them as guides)
void EditorPauseLayer::uncheckAllPortals(CCObject* sender)
{
	if (m_saved)
		return;
	CCArray* objects = m_editorLayer->getAllObjects();
	for (unsigned int i = 0; i < objects->count(); i++) {
		GameObject* obj = static_cast<GameObject*>(objects->objectAtIndex(i));
		int key = obj->getObjectKey();
		if ((key == 13 || key == 47 || key == 111 || key == 660) && obj->getEditorSelected()) {
			m_editorLayer->getGridLayer()->removeFromGuides(obj);
			obj->setEditorSelected(false);
		}
	}
}

// 0x28db60
void EditorPauseLayer::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (layer->getTag() == 1 && btn2)
		onExitEditor(nullptr);
}

// 0x28c570
void EditorPauseLayer::onHelp(CCObject* sender)
{
	GameManager::sharedState()->openEditorGuide();
}

// 0x28c840
void EditorPauseLayer::onExitNoSave(CCObject* sender)
{
	if (m_saved)
		return;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Exit", "<cy>Exit</c> without saving? All changes will be <cr>lost</c>!", "NO", "YES", 300.0f);
	alert->setTag(1);
	alert->show();
}

// 0x28c790
void EditorPauseLayer::onResume(CCObject* sender)
{
	if (m_saved)
		return;
	removeMeAndCleanup();
}

// 0x28ce10
void EditorPauseLayer::onSong(CCObject* sender)
{
	GameManager::sharedState()->setShowSongMarkers(!GameManager::sharedState()->getShowSongMarkers());
	updateSongButton();
}

// 0x28c670
void EditorPauseLayer::toggleFollowPlayer(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0001");
}

// 0x28c640
void EditorPauseLayer::togglePlaytestMusic(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0002");
}

// 0x28c610
void EditorPauseLayer::toggleIgnoreDamage(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0009");
}

// 0x28db00
void EditorPauseLayer::onExitEditor(CCObject* sender)
{
	GameManager::sharedState()->returnToLastScene(m_editorLayer->getLevel());
}

// 0x28dbd0
void EditorPauseLayer::onSaveAndExit(CCObject* sender)
{
	if (m_saved)
		return;
	setKeypadEnabled(false);
	m_saved = true;
	saveLevel();
	onExitEditor(nullptr);
}

// 0x28d9b0
void EditorPauseLayer::onSaveAndPlay(CCObject* sender)
{
	if (m_saved)
		return;
	setKeypadEnabled(false);
	m_saved = true;
	saveLevel();
	m_editorLayer->removeAllObjects();
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(EditorPauseLayer::playStep2)), nullptr));
}

// 0x28c9b0 (1.93: starts the level song paused before the scene switch)
void EditorPauseLayer::playStep2()
{
	GameSoundManager::sharedManager()->playBackgroundMusic(m_editorLayer->getLevel()->getAudioFileName(), false, true);
	runAction(CCSequence::create(CCDelayTime::create(0.0f), CCCallFunc::create(this, callfunc_selector(EditorPauseLayer::playStep3)), nullptr));
}

// 0x28c5a0
void EditorPauseLayer::playStep3()
{
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_editorLayer->getLevel())));
}

// 0x28da70 (identical to onSaveAndPlay in 1.71; not hooked to any button in customSetup)
void EditorPauseLayer::onSaveAndTest(CCObject* sender)
{
	if (m_saved)
		return;
	setKeypadEnabled(false);
	m_saved = true;
	saveLevel();
	CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.5f, PlayLayer::scene(m_editorLayer->getLevel())));
}

// 0x28d620
void EditorPauseLayer::saveLevel()
{
	GJGameLevel* level = m_editorLayer->getLevel();
	std::string oldLevelString = m_editorLayer->getOldLevelString();
	std::string newLevelString = m_editorLayer->getLevelString();

	if (oldLevelString.compare(newLevelString) != 0)
		level->levelWasAltered();

	level->setLevelString(ZipUtils::compressString(newLevelString, false));
	level->setAudioTrack(m_editorLayer->getLevel()->getAudioTrack());
	level->setTwoPlayerMode(m_editorLayer->getLevelSettings()->getTwoPlayerMode());
	level->setLevelLength(GJGameLevel::getLengthKey(m_editorLayer->getLevelDistance()));
	level->setObjectCount(m_editorLayer->getObjectCount());

	LocalLevelManager::sharedState()->save();
}

// 0x28cd60
void EditorPauseLayer::updateSongButton()
{
	bool on = GameManager::sharedState()->getShowSongMarkers();
	m_songOnBtn->setVisible(on);
	m_songOnBtn->setEnabled(on);
	m_songOffBtn->setVisible(!on);
	m_songOffBtn->setEnabled(!on);
}
