#include "LevelEditorLayer.h"
#include "AppDelegate.h"
#include "GameManager.h"
#include "EditorUI.h"
#include "DrawGridLayer.h"
#include "UndoObject.h"
#include "ObjectToolbox.h"
#include "LevelTools.h"

#include "SimpleAudioEngine.h"
using namespace CocosDenshion;
USING_NS_CC;

// 0x1cee00 (static helper without a symbol; splits on ';')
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

// inlined into LevelEditorLayer::create @0x1d6640
LevelEditorLayer::LevelEditorLayer()
{
	m_bgSprite = nullptr;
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

// 0x1ce3d0
LevelEditorLayer::~LevelEditorLayer()
{
	CC_SAFE_RELEASE(m_sections);
	CC_SAFE_RELEASE(m_undoList);
	CC_SAFE_RELEASE(m_redoList);
	CC_SAFE_RELEASE(m_level);
	CC_SAFE_RELEASE(m_levelSettings);
	GameManager::sharedState()->setEditMode(false);
}

// 0x1d6770
CCScene* LevelEditorLayer::scene(GJGameLevel* level)
{
	CCScene* scene = CCScene::create();
	AppDelegate::get()->setScenePointer(scene);
	LevelEditorLayer* layer = LevelEditorLayer::create(level);
	scene->addChild(layer);
	scene->setObjType(CCObjectType::LevelEditorLayer);
	return scene;
}

// 0x1d6640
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

// 0x1d61b0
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

	CCSize winSize = CCDirector::sharedDirector()->getWinSize(); // unused in the binary

	m_gameLayer = CCLayer::create();
	addChild(m_gameLayer, 1);

	m_batchNode = CCSpriteBatchNode::createWithTexture(
		CCTextureCache::sharedTextureCache()->addImage("GJ_GameSheet.png"), 29);
	m_gameLayer->addChild(m_batchNode);

	m_gridLayer = DrawGridLayer::create(m_gameLayer, this);
	m_gameLayer->addChild(m_gridLayer, -1);

	EditorUI* editorUI = EditorUI::create(this);
	addChild(editorUI, 100);

	m_gridLayer->setBlockTimeMarkers(true);
	createObjectsFromSetup(m_level->getLevelString());

	if (!m_levelSettings) {
		m_levelSettings = LevelSettingsObject::create();
		m_levelSettings->retain();
	}

	m_gridLayer->setBlockTimeMarkers(false);
	m_gridLayer->sortSpeedObjects();
	createBackground();

	if (m_level->getLastCameraPos().x != CCPointZero.x || m_level->getLastCameraPos().y != CCPointZero.y) {
		m_gameLayer->setPosition(m_level->getLastCameraPos());
		editorUI->updateSlider();
	}

	if (m_level->getLastEditorZoom() != 0.f) {
		m_gameLayer->setScale(m_level->getLastEditorZoom());
		editorUI->updateSlider();
	}

	m_gridLayer->loadTimeMarkers(LevelTools::getAudioString(m_level->getAudioTrack()));
	m_gridLayer->loadBPM((float)LevelTools::getAudioBPM(m_level->getAudioTrack()));
	m_gridLayer->setBpmOffset(LevelTools::offsetBPMForTrack(m_level->getAudioTrack()));

	return true;
}

// 0x1cf000
void LevelEditorLayer::createBackground()
{
	if (m_bgSprite)
		removeBackground();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	CCSprite* bgSprite = CCSprite::create(GameManager::sharedState()->getBGTexture(m_levelSettings->getBGIdx()));
	bgSprite->setPosition(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
	addChild(bgSprite, -1);
	bgSprite->setScale(CCDirector::sharedDirector()->getScreenScaleFactorMax());
	// TODO: the binary never assigns bgSprite to m_bgSprite (0x110), so removeBackground never removes it
}

// 0x1cefd0
void LevelEditorLayer::removeBackground()
{
	if (m_bgSprite) {
		m_bgSprite->removeFromParent();
		m_bgSprite = nullptr;
	}
}

// 0x1d33c0
void LevelEditorLayer::levelSettingsUpdated()
{
	m_gridLayer->loadTimeMarkers(LevelTools::getAudioString(m_levelSettings->getAudioTrack()));
	m_gridLayer->loadBPM((float)LevelTools::getAudioBPM(m_level->getAudioTrack()));
	m_gridLayer->setBpmOffset(LevelTools::offsetBPMForTrack(m_level->getAudioTrack()));
}

// 0x1cf2d0
int LevelEditorLayer::sectionForPos(CCPoint pos)
{
	return (int)floorf(pos.x / 100.f);
}

// 0x1cf310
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

// 0x1cf400
CCPoint LevelEditorLayer::getGridPos(CCPoint pos)
{
	return CCPoint(pos.x / 30.f, pos.y / 30.f);
}

// 0x1cf460
bool LevelEditorLayer::typeExistsAtPosition(std::string frame, CCPoint pos, bool flipX, bool flipY, float rotation)
{
	CCPoint gridPos = getGridPos(pos);
	int section = sectionForPos(pos);

	for (int i = section - 1; i <= section + 1; i++) {
		if (i < 0 || (unsigned int)i >= m_sections->count())
			continue;
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (obj->getFrame() == frame
				&& obj->getRotation() == rotation
				&& obj->isFlipX() == flipX
				&& obj->isFlipY() == flipY) {
				CCSize size(obj->getTextureRect().size.width * obj->getScaleX(),
					obj->getTextureRect().size.height * obj->getScaleY());
				CCRect rect(obj->getPosition().x - size.width * 0.5f,
					obj->getPosition().y - size.height * 0.5f,
					size.width, size.height);
				CCPoint objGridPos = getGridPos(obj->getPosition());
				if (rect.containsPoint(pos) && gridPos.x == objGridPos.x && gridPos.y == objGridPos.y)
					return true;
			}
		}
	}
	return false;
}

// 0x1cf910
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

// 0x1cfb90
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

// 0x1cfe90
void LevelEditorLayer::removeObjectFromSection(GameObject* obj)
{
	((CCArray*)m_sections->objectAtIndex(obj->getSectionIdx()))->removeObject(obj, true);
	m_objectCount--;
}

// 0x1cff00
void LevelEditorLayer::reorderObjectSection(GameObject* obj)
{
	removeObjectFromSection(obj);
	addToSection(obj);
}

// 0x1cff50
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

// 0x1d0000
void LevelEditorLayer::addToRedoList(UndoObject* obj)
{
	if (m_redoList->count() > 99)
		m_redoList->removeObjectAtIndex(0, true);
	m_redoList->addObject(obj);
}

// 0x1d0070
void LevelEditorLayer::addToUndoList(UndoObject* obj)
{
	if (m_undoList->count() > 99)
		m_undoList->removeObjectAtIndex(0, true);
	m_undoList->addObject(obj);
}

// 0x1d00e0
int LevelEditorLayer::getSectionCount()
{
	return m_sections->count() > 1 ? m_sections->count() : 1;
}

// 0x1d2620
void LevelEditorLayer::removeSpecial(GameObject* obj)
{
	if (obj->getHasColor())
		obj->getColorSprite()->removeFromParentAndCleanup(true);

	if (obj->getType() == Decoration && obj->getShouldSpawn()) { // type 7
		m_gridLayer->removeFromEffects(obj);
	}
	else if (obj->getEditorSelected()) {
		int key = atoi(ObjectToolbox::sharedState()->frameToKey(obj->getFrame().c_str()));
		switch (key) {
		case 13:
		case 47:
		case 111:
			m_gridLayer->removeFromGuides(obj);
			break;
		case 200:
		case 201:
		case 202:
		case 203:
			m_gridLayer->removeFromSpeedObjects(obj);
			break;
		}
	}
}

// 0x1d27d0
void LevelEditorLayer::removeObject(GameObject* obj)
{
	if (!obj)
		return;
	m_redoList->removeAllObjects();
	addToUndoList(UndoObject::create(obj, kUndoCommandDelete));
	removeObjectFromSection(obj);
	removeSpecial(obj);
	obj->removeFromParentAndCleanup(true);
}

// 0x1d2860
void LevelEditorLayer::removeAllObjectsOfType(int type)
{
	CCArray* toRemove = CCArray::create();
	for (unsigned int i = 0; i < m_sections->count(); i++) {
		CCArray* objects = (CCArray*)m_sections->objectAtIndex(i);
		for (unsigned int j = 0; j < objects->count(); j++) {
			GameObject* obj = (GameObject*)objects->objectAtIndex(j);
			if (obj->getObjectKey() == type)
				toRemove->addObject(obj);
		}
	}
	for (unsigned int i = 0; i < toRemove->count(); i++)
		removeObject((GameObject*)toRemove->objectAtIndex(i));
}

// 0x1d29d0
void LevelEditorLayer::addSpecial(GameObject* obj)
{
	if (obj->getHasColor())
		m_batchNode->addChild(obj->getColorSprite());

	if (obj->getType() == Decoration && obj->getShouldSpawn()) { // type 7
		m_gridLayer->addToEffects(obj);
	}
	else if (obj->getEditorSelected()) {
		int key = atoi(ObjectToolbox::sharedState()->frameToKey(obj->getFrame().c_str()));
		switch (key) {
		case 13:
		case 47:
		case 111:
			m_gridLayer->addToGuides(obj);
			break;
		case 200:
		case 201:
		case 202:
		case 203:
			m_gridLayer->addToSpeedObjects(obj);
			break;
		}
	}
}

// 0x1d2b80
void LevelEditorLayer::undoLastAction()
{
	if (m_undoList->count() == 0)
		return;

	UndoObject* undo = (UndoObject*)m_undoList->lastObject();
	if (undo->getCommand() == kUndoCommandDelete) {
		GameObject* obj = undo->getObject();
		m_batchNode->addChild(obj);
		addToSection(obj);
		addToRedoList(undo);
		addSpecial(obj);
	}
	else if (undo->getCommand() == kUndoCommandNew) {
		GameObject* obj = undo->getObject();
		removeObjectFromSection(obj);
		removeSpecial(obj);
		obj->removeFromParentAndCleanup(true);
		addToRedoList(undo);
	}
	m_undoList->removeLastObject(true);
}

// 0x1d2cb0
void LevelEditorLayer::redoLastAction()
{
	if (m_redoList->count() == 0)
		return;

	UndoObject* redo = (UndoObject*)m_redoList->lastObject();
	if (redo->getCommand() == kUndoCommandDelete) {
		GameObject* obj = redo->getObject();
		removeObjectFromSection(obj);
		removeSpecial(obj);
		obj->removeFromParentAndCleanup(true);
		addToUndoList(redo);
	}
	else if (redo->getCommand() == kUndoCommandNew) {
		GameObject* obj = redo->getObject();
		m_batchNode->addChild(obj);
		addToSection(obj);
		addToUndoList(redo);
		addSpecial(obj);
	}
	m_redoList->removeLastObject(true);
}

// 0x1d2de0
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
	obj->addColorSprite();
	addSpecial(obj);
	m_redoList->removeAllObjects();
	addToUndoList(UndoObject::create(obj, kUndoCommandNew));
	return obj;
}

// 0x1d2f00
GameObject* LevelEditorLayer::addObjectFromString(std::string str)
{
	GameObject* obj = GameObject::objectFromString(str);
	if (obj) {
		m_batchNode->addChild(obj);
		addToSection(obj);
		addSpecial(obj);
	}
	return obj;
}

// 0x1d2fd0
CCArray* LevelEditorLayer::createObjectsFromString(std::string str)
{
	if (str == " " || str == "")
		return nullptr;

	m_redoList->removeAllObjects();
	CCArray* result = CCArray::create();
	CCArray* objectStrings = splitToCCArray(str);
	for (unsigned int i = 0; i < objectStrings->count(); i++) {
		// note: the binary adds the result even if addObjectFromString returned NULL
		GameObject* obj = addObjectFromString(((CCString*)objectStrings->objectAtIndex(i))->getCString());
		result->addObject(obj);
		addToUndoList(UndoObject::create(obj, kUndoCommandNew));
	}
	return result;
}

// 0x1d4b00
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

// 0x1d5dd0
void LevelEditorLayer::createObjectsFromSetup(std::string str)
{
	if (str == " " || str == "")
		return;

	CCArray* objectStrings = splitToCCArray(str);
	m_levelSettings = LevelSettingsObject::objectFromString(((CCString*)objectStrings->objectAtIndex(0))->getCString());
	m_levelSettings->retain();

	for (unsigned int i = 1; i < objectStrings->count(); i++)
		addObjectFromString(((CCString*)objectStrings->objectAtIndex(i))->getCString());
}
