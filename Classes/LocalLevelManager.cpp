#include "LocalLevelManager.h"
#include "GameLevelManager.h"
#include "RT_COCOS/CCContentManager.h"
USING_NS_CC;

static LocalLevelManager* s_sharedLocalLevelManager = nullptr;

LocalLevelManager::LocalLevelManager()
{
	m_mainLevels = nullptr;
	m_localLevels = nullptr;
}

LocalLevelManager::~LocalLevelManager()
{
	s_sharedLocalLevelManager = nullptr;
	CC_SAFE_RELEASE(m_localLevels);
	CC_SAFE_RELEASE(m_mainLevels);
}

LocalLevelManager* LocalLevelManager::sharedState()
{
	if (!s_sharedLocalLevelManager) {
		s_sharedLocalLevelManager = new LocalLevelManager();
		s_sharedLocalLevelManager->init();
	}
	return s_sharedLocalLevelManager;
}

bool LocalLevelManager::init()
{
	m_saveFile = "CCLocalLevels.dat";
	m_mainLevels = CCContentManager::sharedManager()->addDict("LevelData.plist", false);
	m_mainLevels->retain();
	return true;
}

std::string LocalLevelManager::getMainLevelString(int level)
{
	return m_mainLevels->valueForKey(CCString::createWithFormat("%i", level)->getCString())->getCString();
}

void LocalLevelManager::setup()
{
	GManager::setup();
}

void LocalLevelManager::firstLoad()
{
	GameLevelManager* glm = GameLevelManager::sharedState();
	if (glm->getLocalLevels() && glm->getLocalLevels()->count() != 0) {
		m_localLevels = GameLevelManager::sharedState()->getLocalLevels();
		m_localLevels->retain();
		return;
	}
	m_localLevels = CCArray::create();
	m_localLevels->retain();
}

void LocalLevelManager::dataLoaded(DS_Dictionary* dict)
{
	m_localLevels = dict->getArrayForKey("LLM_01");
	m_localLevels->retain();
}

void LocalLevelManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setArrayForKey("LLM_01", m_localLevels);
}
