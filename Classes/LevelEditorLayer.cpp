#include "LevelEditorLayer.h"
#include "AppDelegate.h"
#include "GameManager.h"
#include "EditorUI.h"
#include "DrawGridLayer.h"
#include "UndoObject.h"
#include "ObjectToolbox.h"
#include "LevelTools.h"
#include <cstdlib>

#include "SimpleAudioEngine.h"
using namespace CocosDenshion;
USING_NS_CC;

// 0x1520e4 (static helper without a symbol; splits on ';')
static CCArray* splitToCCArray(std::string str)
{
	CCArray* arr = CCArray::create();
	size_t start = 0;
	size_t end = str.find(";", 0);
	size_t len = str.length();
	while (true) {
		std::string token = str.substr(start, end - start);
		if (token.length() != 0 || start != len)
			arr->addObject(CCString::create(std::string(token.c_str())));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find(";", start);
	}
	return arr;
}

// inlined into LevelEditorLayer::create @0x153b78
LevelEditorLayer::LevelEditorLayer()
{
	m_batchNode = nullptr;
	m_sections = nullptr;
	m_undoList = nullptr;
	m_redoList = nullptr;
	m_objectCount = 0;
	m_gridLayer = nullptr;
	m_gameLayer = nullptr;
	m_level = nullptr;
	m_levelSettings = nullptr;
	m_levelDistance = 0;
}

// 0x151304
LevelEditorLayer::~LevelEditorLayer()
{
	CCLog("Level Editor released!");
	CC_SAFE_RELEASE(m_sections);
	CC_SAFE_RELEASE(m_undoList);
	CC_SAFE_RELEASE(m_redoList);
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_levelSettings);
	GameManager::sharedState()->setEditMode(false);
}

// 0x153bf8
CCScene* LevelEditorLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	LevelEditorLayer* layer = LevelEditorLayer::create(level);
	scene->addChild(layer);
	scene->setObjType(CCObjectType::LevelEditorLayer);
	return scene;
}

// 0x153b78
LevelEditorLayer* LevelEditorLayer::create(GJGameLevel* level)
{
	LevelEditorLayer* pRet = new LevelEditorLayer();
	if (pRet && pRet->init(level))
	{
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// 0x1537e4
bool LevelEditorLayer::init(GJGameLevel* level)
{
	if (!CCLayer::init())
		return false;

	m_objectCount = 0;
	SimpleAudioEngine::sharedEngine()->stopBackgroundMusic(false);
	GameManager::sharedState()->resetMusic();

	m_level = level;
	m_level->retain();
	GameManager::sharedState()->setEditMode(true);

	m_sections = CCArray::create();
	m_sections->retain();
	m_undoList = CCArray::create();
	m_undoList->retain();
	m_redoList = CCArray::create();
	m_redoList->retain();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	m_gameLayer = CCLayer::create();
	addChild(m_gameLayer, 1);

	m_batchNode = CCSpriteBatchNode::createWithTexture(
		CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet.png"), 29); // 1.3 binary: cocos2d-x 2.0.1 CCSpriteBatchNode::create(CCTexture2D*, unsigned int)
	m_gameLayer->addChild(m_batchNode);

	CCSprite* bg = CCSprite::create("game_bg_01_001.png");
	bg->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	addChild(bg, 0);
	bg->setScale(CCDirector::sharedDirector()->getScreenScaleFactorMax() / CCDirector::sharedDirector()->getScreenScaleFactor());

	m_gridLayer = DrawGridLayer::create(m_gameLayer);
	m_gameLayer->addChild(m_gridLayer, -1);
	m_gridLayer->loadTimeMarkers(LevelTools::getAudioString(m_level->getAudioTrack()));
	m_gridLayer->loadBPM((float)LevelTools::getAudioBPM(m_level->getAudioTrack()));

	EditorUI* editorUI = EditorUI::create(this);
	addChild(editorUI, 100);

	createObjectsFromSetup(m_level->getLevelString());

	if (!m_levelSettings) {
		m_levelSettings = LevelSettingsObject::create();
		m_levelSettings->retain();
	}

	if (m_level->getLastCameraPos().x != CCPointZero.x || m_level->getLastCameraPos().y != CCPointZero.y) {
		m_gameLayer->setPosition(m_level->getLastCameraPos());
		editorUI->updateSlider();
	}

	if (m_level->getLastEditorZoom() != 0.f)
		m_gameLayer->setScale(m_level->getLastEditorZoom());

	return true;
}

// 0x15238c
void LevelEditorLayer::levelSettingsUpdated()
{
	m_gridLayer->loadTimeMarkers(LevelTools::getAudioString(m_levelSettings->getAudioTrack()));
	m_gridLayer->loadBPM((float)LevelTools::getAudioBPM(m_level->getAudioTrack()));
}

// 0x1515b4
int LevelEditorLayer::sectionForPos(CCPoint pos)
{
	return (int)floorf(pos.x / 100.f);
}

// 0x1515cc
void LevelEditorLayer::addToSection(GameObject* obj)
{
	int section = sectionForPos(obj->getPosition());
	while (m_sections->count() < (unsigned int)(section + 1))
		m_sections->addObject(CCArray::create());

	((CCArray*)m_sections->objectAtIndex(section))->addObject(obj);
	obj->setSectionIdx(section);
	m_objectCount++;

	int x = (int)obj->getPosition().x;
	if (x > m_levelDistance)
		m_levelDistance = x;
}

// 0x151e14
bool LevelEditorLayer::typeExistsAtPosition(std::string frame, CCPoint pos, bool flipX, bool flipY, float rotation)
{
	int section = sectionForPos(pos);

	for (int i = section - 1; i <= section + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (obj->getFrame() == frame) {
				CCSize size(obj->getTextureRect().size.width * obj->getScaleX(),
					obj->getTextureRect().size.height * obj->getScaleY());
				CCRect rect(obj->getPosition().x - size.width * 0.5f,
					obj->getPosition().y - size.height * 0.5f,
					size.width, size.height);
				if (rect.containsPoint(pos)
					&& obj->getRotation() == rotation
					&& obj->isFlipX() == flipX
					&& obj->isFlipY() == flipY)
					return true;
			}
		}
	}
	return false;
}

// 0x151bf0
GameObject* LevelEditorLayer::objectAtPosition(CCPoint pos)
{
	int section = sectionForPos(pos);

	for (int i = section - 1; i <= section + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			CCSize size(obj->getTextureRect().size.width * obj->getScaleX(),
				obj->getTextureRect().size.height * obj->getScaleY());
			size.width = MAX(size.width, 30.f);
			size.height = MAX(size.height, 30.f);
			if (obj->getIsRotated()) {
				float w = size.width;
				size.width = size.height;
				size.height = w;
			}
			CCRect rect(obj->getPosition().x - size.width * 0.5f,
				obj->getPosition().y - size.height * 0.5f,
				size.width, size.height);
			if (rect.containsPoint(pos))
				return obj;
		}
	}
	return nullptr;
}

// 0x1519a0
CCArray* LevelEditorLayer::objectsInRect(CCRect rect)
{
	int startSection = sectionForPos(CCPoint(rect.origin.x, 0.f)) - 1;
	int endSection = sectionForPos(CCPoint(rect.origin.x + rect.size.width, 0.f)) + 1;
	CCArray* result = CCArray::create();

	for (int i = startSection; i <= endSection; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			CCSize size(obj->getTextureRect().size.width * obj->getScaleX(),
				obj->getTextureRect().size.height * obj->getScaleY());
			size.width = MAX(size.width, 30.f);
			size.height = MAX(size.height, 30.f);
			if (obj->getIsRotated()) {
				float w = size.width;
				size.width = size.height;
				size.height = w;
			}
			CCRect objRect(obj->getPosition().x - size.width * 0.5f,
				obj->getPosition().y - size.height * 0.5f,
				size.width, size.height);
			if (rect.intersectsRect(objRect))
				result->addObject(obj);
		}
	}
	return result;
}

// 0x1510d0
void LevelEditorLayer::removeObjectFromSection(GameObject* obj)
{
	((CCArray*)m_sections->objectAtIndex(obj->getSectionIdx()))->removeObject(obj, true);
	m_objectCount--;
}

// 0x151828
void LevelEditorLayer::reorderObjectSection(GameObject* obj)
{
	removeObjectFromSection(obj);
	addToSection(obj);
}

// 0x1514e4
void LevelEditorLayer::removeAllObjects()
{
	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++)
			((GameObject*)objects->objectAtIndex(j))->removeFromParentAndCleanup(true);
	}
	m_sections->removeAllObjects();
	m_objectCount = 0;
}

// 0x1514b8
void LevelEditorLayer::addToRedoList(UndoObject* obj)
{
	if (m_redoList->count() > 99)
		m_redoList->removeObjectAtIndex(0, true);
	m_redoList->addObject(obj);
}

// 0x15148c
void LevelEditorLayer::addToUndoList(UndoObject* obj)
{
	if (m_undoList->count() > 99)
		m_undoList->removeObjectAtIndex(0, true);
	m_undoList->addObject(obj);
}

// 0x1508a0
int LevelEditorLayer::getSectionCount()
{
	return m_sections->count() > 1 ? m_sections->count() : 1;
}

// 0x151550
void LevelEditorLayer::removeObject(GameObject* obj)
{
	if (!obj)
		return;
	m_redoList->removeAllObjects();
	addToUndoList(UndoObject::create(obj, kUndoCommandDelete));
	removeObjectFromSection(obj);
	if (obj->getType() == Decoration && obj->getShouldSpawn()) // type 7
		m_gridLayer->removeFromEffects(obj);
	obj->removeFromParentAndCleanup(true);
}

// 0x151670
void LevelEditorLayer::undoLastAction()
{
	if (m_undoList->count() == 0)
		return;

	UndoObject* undo = (UndoObject*)m_undoList->lastObject();
	if (undo->getCommand() == kUndoCommandDelete) {
		// 1.3 doesn't put a restored trigger back into the grid layer's effect list
		GameObject* obj = undo->getObject();
		m_batchNode->addChild(obj);
		addToSection(obj);
		addToRedoList(undo);
	}
	else if (undo->getCommand() == kUndoCommandNew) {
		GameObject* obj = undo->getObject();
		removeObjectFromSection(obj);
		if (obj->getType() == Decoration && obj->getShouldSpawn()) // type 7
			m_gridLayer->removeFromEffects(obj);
		obj->removeFromParentAndCleanup(true);
		addToRedoList(undo);
	}
	m_undoList->removeLastObject(true);
}

// 0x15174c
void LevelEditorLayer::redoLastAction()
{
	if (m_redoList->count() == 0)
		return;

	UndoObject* redo = (UndoObject*)m_redoList->lastObject();
	if (redo->getCommand() == kUndoCommandDelete) {
		GameObject* obj = redo->getObject();
		removeObjectFromSection(obj);
		if (obj->getType() == Decoration && obj->getShouldSpawn()) // type 7
			m_gridLayer->removeFromEffects(obj);
		obj->removeFromParentAndCleanup(true);
		addToUndoList(redo);
	}
	else if (redo->getCommand() == kUndoCommandNew) {
		// 1.3 doesn't put a re-added trigger back into the grid layer's effect list
		GameObject* obj = redo->getObject();
		m_batchNode->addChild(obj);
		addToSection(obj);
		addToUndoList(redo);
	}
	m_redoList->removeLastObject(true);
}

// 0x15183c
GameObject* LevelEditorLayer::createObject(char const* frame, CCPoint pos)
{
	GameObject* obj = GameObject::createObject(frame);
	m_batchNode->addChild(obj);
	obj->setPosition(pos);
	addToSection(obj);
	obj->setObjectKey(atoi(ObjectToolbox::sharedState()->frameToKey(frame)));
	if (obj->getObjectKey() == 9)
		obj->setObjectZ(2);
	obj->customSetup();
	if (obj->getType() == Decoration && obj->getShouldSpawn()) // type 7
		m_gridLayer->addToEffects(obj);
	m_redoList->removeAllObjects();
	addToUndoList(UndoObject::create(obj, kUndoCommandNew));
	return obj;
}

// 0x15278c
std::string LevelEditorLayer::getLevelString()
{
	std::string levelString = "";
	levelString += m_levelSettings->getSaveString();
	levelString += ";";

	m_levelDistance = 0;
	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			levelString += obj->getSaveString();
			levelString += ";";
			int x = (int)obj->getPosition().x;
			if (x > m_levelDistance)
				m_levelDistance = x;
		}
	}
	return levelString;
}

// 0x153568
void LevelEditorLayer::createObjectsFromSetup(std::string str)
{
	if (str == " " || str == "")
		return;

	CCArray* objectStrings = splitToCCArray(str);
	m_levelSettings = LevelSettingsObject::objectFromString(((CCString*)objectStrings->objectAtIndex(0))->getCString());
	m_levelSettings->retain();

	for (unsigned int i = 1; i < objectStrings->count(); i++) {
		GameObject* obj = GameObject::objectFromString(((CCString*)objectStrings->objectAtIndex(i))->getCString());
		if (obj) {
			m_batchNode->addChild(obj);
			addToSection(obj);
			if (obj->getType() == Decoration && obj->getShouldSpawn()) // type 7
				m_gridLayer->addToEffects(obj);
		}
	}
}
