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
#include "EditorUI.h"
#include "EditorOptionsLayer.h"
#include "support/zip_support/ZipUtils.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

USING_NS_CC;

// inlined into create @0x3347a0
EditorPauseLayer::EditorPauseLayer()
{
	m_saved = false;
	m_songOnBtn = nullptr;
	m_songOffBtn = nullptr;
	m_editorLayer = nullptr;
}

// 0x333da0
EditorPauseLayer::~EditorPauseLayer()
{
	CCDirector::sharedDirector()->getTouchDispatcher()->decrementForcePrio(2);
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

// 0x334350
bool EditorPauseLayer::init(LevelEditorLayer* editorLayer)
{
	if (!CCBlockLayer::init())
		return false;

	CCDirector::sharedDirector()->getTouchDispatcher()->incrementForcePrio(2);
	m_editorLayer = editorLayer;

	CCLabelBMFont* objectCountLabel = CCLabelBMFont::create(
		CCString::createWithFormat("Objects: %i/%i", editorLayer->getObjectCount(), 30000)->getCString(), "goldFont.fnt");
	objectCountLabel->setAnchorPoint(ccp(0.0f, 1.0f));
	addChild(objectCountLabel);
	float top = CCDirector::sharedDirector()->getScreenTop();
	float left = CCDirector::sharedDirector()->getScreenLeft();
	objectCountLabel->setPosition(ccp(left + 10.0f, top - 5.0f));
	objectCountLabel->setScale(0.5f);

	float lastX = m_editorLayer->getLastObjectX();
	float seconds = m_editorLayer->getGridLayer()->timeForXPos(lastX + 340.0f);
	int minutes = (int)floorf(seconds / 60.0f);
	int secs = (int)(seconds - (float)(minutes * 60));
	const char* lengthText = minutes > 0
		? CCString::createWithFormat("Length: %imin %is", minutes, secs)->getCString()
		: CCString::createWithFormat("Length: %i seconds", secs)->getCString();
	CCLabelBMFont* lengthLabel = CCLabelBMFont::create(lengthText, "goldFont.fnt");
	lengthLabel->setAnchorPoint(ccp(0.0f, 1.0f));
	addChild(lengthLabel);
	lengthLabel->setPosition(objectCountLabel->getPosition() + ccp(0.0f, -20.0f));
	lengthLabel->setScale(0.5f);

	CCLabelBMFont* lengthKeyLabel = CCLabelBMFont::create(GJGameLevel::lengthKeyToString(GJGameLevel::getLengthKey((int)seconds)).c_str(), "goldFont.fnt");
	lengthKeyLabel->setAnchorPoint(ccp(0.0f, 1.0f));
	addChild(lengthKeyLabel);
	lengthKeyLabel->setPosition(lengthLabel->getPosition() + ccp(0.0f, -20.0f));
	lengthKeyLabel->setScale(0.5f);
	return true;
}

// 0x334a70
void EditorPauseLayer::customSetup()
{
	setOpacity(175);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCMenu* menu = CCMenu::create();
	addChild(menu);

	menu->addChild(CCMenuItemSpriteExtra::create(ButtonSprite::create("Resume", 180, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 28.0f), nullptr, this, menu_selector(EditorPauseLayer::onResume)));
	menu->addChild(CCMenuItemSpriteExtra::create(ButtonSprite::create("Save and Play", 180, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 28.0f), nullptr, this, menu_selector(EditorPauseLayer::onSaveAndPlay)));
	menu->addChild(CCMenuItemSpriteExtra::create(ButtonSprite::create("Save and Exit", 180, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 28.0f), nullptr, this, menu_selector(EditorPauseLayer::onSaveAndExit)));
	menu->addChild(CCMenuItemSpriteExtra::create(ButtonSprite::create("Exit", 180, 0, 0.8f, true, "goldFont.fnt", "GJ_button_01.png", 28.0f), nullptr, this, menu_selector(EditorPauseLayer::onExitNoSave)));
	menu->alignItemsVerticallyWithPadding(14.0f);

	CCMenu* toggleMenu = CCMenu::create();
	addChild(toggleMenu);

	m_songOnBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_audioOnBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onSong));
	m_songOffBtn = CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_audioOffBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onSong));
	toggleMenu->addChild(m_songOnBtn);

	toggleMenu->addChild(CCMenuItemSpriteExtra::create(CCSprite::createWithSpriteFrameName("GJ_helpBtn_001.png"), nullptr, this, menu_selector(EditorPauseLayer::onHelp)));
	toggleMenu->alignItemsHorizontally();
	toggleMenu->setPosition(ccp(winSize.width * 0.5f, CCDirector::sharedDirector()->getScreenBottom() + 28.0f));

	// the "off" buttons sit on top of the "on" buttons, only one of each pair is visible
	toggleMenu->addChild(m_songOffBtn);
	m_songOffBtn->setPosition(m_songOnBtn->getPosition());

	updateSongButton();

	CCMenuItemSpriteExtra* uncheckBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Uncheck\nPortals", 50, 0, 0.4f, true, "bigFont.fnt", "GJ_button_04.png", 30.0f), nullptr, this, menu_selector(EditorPauseLayer::uncheckAllPortals));
	toggleMenu->addChild(uncheckBtn);
	uncheckBtn->setPosition(toggleMenu->convertToNodeSpace(ccp(CCDirector::sharedDirector()->getScreenRight() - 50.0f, CCDirector::sharedDirector()->getScreenBottom() + 30.0f)));

	CCMenuItemSpriteExtra* resetBtn = CCMenuItemSpriteExtra::create(ButtonSprite::create("Reset\nUnused", 50, 0, 0.4f, true, "bigFont.fnt", "GJ_button_04.png", 30.0f), nullptr, this, menu_selector(EditorPauseLayer::onResetUnusedColors));
	toggleMenu->addChild(resetBtn);
	resetBtn->setPosition(uncheckBtn->getPosition() + ccp(0.0f, 40.0f));

	float left = CCDirector::sharedDirector()->getScreenLeft() + 25.0f;
	CCPoint labelOffset = ccp(8.0f, 0.0f);
	GameToolbox::createToggleButton("Follow Player", menu_selector(EditorPauseLayer::toggleFollowPlayer), GameManager::sharedState()->getGameVariable("0001"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 78.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Playtest Music", menu_selector(EditorPauseLayer::togglePlaytestMusic), GameManager::sharedState()->getGameVariable("0002"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 52.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Ignore Damage", menu_selector(EditorPauseLayer::toggleIgnoreDamage), GameManager::sharedState()->getGameVariable("0009"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 26.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Effect lines", menu_selector(EditorPauseLayer::toggleEffectLines), GameManager::sharedState()->getGameVariable("0043"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 104.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Show Object Info", menu_selector(EditorPauseLayer::toggleShowObjectInfo), GameManager::sharedState()->getGameVariable("0041"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 130.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Show Grid", menu_selector(EditorPauseLayer::toggleEditorGrid), GameManager::sharedState()->getGameVariable("0038"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 156.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Grid on top", menu_selector(EditorPauseLayer::toggleGridOnTop), GameManager::sharedState()->getGameVariable("0039"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 182.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Show Ground", menu_selector(EditorPauseLayer::toggleEditorGround), GameManager::sharedState()->getGameVariable("0037"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 208.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);
	GameToolbox::createToggleButton("Preview Mode", menu_selector(EditorPauseLayer::toggleEditorColorMode), GameManager::sharedState()->getGameVariable("0036"), toggleMenu,
		ccp(left, CCDirector::sharedDirector()->getScreenBottom() + 234.0f), this, this, 0.55f, 0.42f, 85.0f, labelOffset, "bigFont.fnt", false, 0);

	CCSprite* optionsSprite = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
	optionsSprite->setScale(0.6f);
	CCMenuItemSpriteExtra* optionsBtn = CCMenuItemSpriteExtra::create(optionsSprite, nullptr, this, menu_selector(EditorPauseLayer::onOptions));
	toggleMenu->addChild(optionsBtn);
	optionsBtn->setPosition(resetBtn->getPosition() + ccp(0.0f, 80.0f));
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

// 0x3364b0
void EditorPauseLayer::FLAlert_Clicked(FLAlertLayer* layer, bool btn2)
{
	if (layer->getTag() == 1) {
		if (btn2)
			onExitEditor(nullptr);
	}
	else if (layer->getTag() == 2) {
		if (btn2)
			doResetUnused();
	}
	else if (layer->getTag() == 3) {
		if (btn2)
			saveLevel();
	}
}

// 0x28c570
void EditorPauseLayer::onHelp(CCObject* sender)
{
	GameManager::sharedState()->openEditorGuide();
}

// 0x334150
void EditorPauseLayer::onExitNoSave(CCObject* sender)
{
	if (m_saved)
		return;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Exit", "<cy>Exit</c> without saving? All unsaved changes will be <cr>lost</c>!", "NO", "YES", 300.0f);
	alert->setTag(1);
	alert->show();
}

// 0x334250
void EditorPauseLayer::onResetUnusedColors(CCObject* sender)
{
	if (m_saved)
		return;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Reset Unused Colors",
		"Reset all unused color channels?\n<cy>This will make those channels available as 'next free'</c>", "NO", "YES", 300.0f);
	alert->setTag(2);
	alert->show();
}

// 0x3348c0
void EditorPauseLayer::doResetUnused()
{
	m_editorLayer->resetUnusedColorChannels();
}

// 0x336350
void EditorPauseLayer::onSave(CCObject* sender)
{
	if (m_saved)
		return;
	FLAlertLayer* alert = FLAlertLayer::create(this, "Save", "<cy>Save</c> the level?", "NO", "YES", 300.0f);
	alert->setTag(3);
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

// 0x334920
void EditorPauseLayer::toggleDebugDraw(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0045");
}

// 0x333d20
void EditorPauseLayer::toggleEditorColorMode(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0036");
	m_editorLayer->updateEditorMode();
}

// 0x333ab0
void EditorPauseLayer::toggleEditorGrid(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0038");
}

// 0x333cb0
void EditorPauseLayer::toggleEditorGround(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0037");
	m_editorLayer->toggleGround(GameManager::sharedState()->getGameVariable("0037"));
}

// 0x333ae0
void EditorPauseLayer::toggleEffectLines(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0043");
}

// 0x333bf0
void EditorPauseLayer::toggleGridOnTop(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0039");
	bool onTop = GameManager::sharedState()->getGameVariable("0039");
	m_editorLayer->getGridLayer()->getParent()->reorderChild(m_editorLayer->getGridLayer(), onTop ? 9 : -100);
}

// 0x333ba0
void EditorPauseLayer::toggleShowObjectInfo(CCObject* sender)
{
	GameManager::sharedState()->toggleGameVariable("0041");
	m_editorLayer->getUILayer()->toggleObjectInfoLabel();
}

// 0x333d60
void EditorPauseLayer::onOptions(CCObject* sender)
{
	EditorOptionsLayer::create()->show();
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

// 0x335e10
void EditorPauseLayer::saveLevel()
{
	GJGameLevel* level = m_editorLayer->getLevel();
	std::string oldLevelString = m_editorLayer->getOldLevelString();
	std::string newLevelString = m_editorLayer->getLevelString();

	if (oldLevelString.compare(newLevelString) != 0)
		level->levelWasAltered();

	level->setLevelString(ZipUtils::compressString(newLevelString, false, 11));
	level->setAudioTrack(m_editorLayer->getLevel()->getAudioTrack());
	level->setTwoPlayerMode(m_editorLayer->getLevelSettings()->getTwoPlayerMode());
	float lastX = m_editorLayer->getLastObjectX();
	level->setLevelLength(GJGameLevel::getLengthKey((int)m_editorLayer->getGridLayer()->timeForXPos(lastX + 340)));
	level->setObjectCount(m_editorLayer->getObjectCount());
	level->setCoins(m_editorLayer->getCoinCount());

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
