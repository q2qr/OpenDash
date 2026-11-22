#include "FileSaveManager.h"
USING_NS_CC;

static FileSaveManager* s_sharedFileSaveManager = NULL;

// inlined into sharedState (0x171750)
FileSaveManager::FileSaveManager()
{
	m_shopItems = NULL;
}

// @0x171640
FileSaveManager::~FileSaveManager()
{
	s_sharedFileSaveManager = NULL;
	CC_SAFE_RELEASE(m_shopItems);
}

// @0x171750
FileSaveManager* FileSaveManager::sharedState()
{
	if (!s_sharedFileSaveManager) {
		s_sharedFileSaveManager = new FileSaveManager();
		s_sharedFileSaveManager->init();
	}
	return s_sharedFileSaveManager;
}

// @0x171600
bool FileSaveManager::init()
{
	m_saveFile = "CCData.dat";
	return true;
}

// @0x171810: the file name is ignored
void FileSaveManager::loadDataFromFile(char const* file)
{
	firstLoad();
}

// @0x171830
CCDictionary* FileSaveManager::getStoreData()
{
	return NULL;
}

// @0x171840: flattens every "group" item's sub-dictionaries into the top level, then drops the group.
// getStoreData() returns NULL in 1.71, so this would crash on the retain if it were ever called (it isn't).
void FileSaveManager::firstLoad()
{
	CCDictionary* storeData = getStoreData();
	storeData->retain();
	m_shopItems = storeData;

	CCArray* keys = storeData->allKeys();
	for (unsigned int i = 0; i < keys->count(); i++) {
		const char* key = static_cast<CCString*>(keys->objectAtIndex(i))->getCString();
		CCDictionary* item = static_cast<CCDictionary*>(m_shopItems->objectForKey(key));
		const char* category = static_cast<CCString*>(item->objectForKey("category"))->getCString();
		if (std::string(category) == std::string("group")) {
			CCArray* groupKeys = item->allKeys();
			for (unsigned int j = 0; j < groupKeys->count(); j++) {
				const char* groupKey = static_cast<CCString*>(groupKeys->objectAtIndex(j))->getCString();
				CCObject* obj = item->objectForKey(groupKey);
				if (dynamic_cast<CCDictionary*>(obj))
					m_shopItems->setObject(obj, groupKey);
			}
			m_shopItems->removeObjectForKey(key);
		}
	}
}
