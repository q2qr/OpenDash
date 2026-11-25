#include "LocalLevelManager.h"
#include "GameLevelManager.h"
USING_NS_CC;

static LocalLevelManager* s_sharedLocalLevelManager = nullptr;

LocalLevelManager::LocalLevelManager()
{
	m_localLevels = nullptr;
}

LocalLevelManager::~LocalLevelManager()
{
	s_sharedLocalLevelManager = nullptr;
	CC_SAFE_RELEASE(m_localLevels);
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
	return true;
}

void LocalLevelManager::setup()
{
	GManager::setup();
}

void LocalLevelManager::firstLoad()
{
	CCLog("First time loading LLM");
	GameLevelManager* glm = GameLevelManager::sharedState();
	if (glm->getLocalLevels() && glm->getLocalLevels()->count() != 0) {
		CCLog("Use GLM local levels");
		m_localLevels = GameLevelManager::sharedState()->getLocalLevels();
		m_localLevels->retain();
		return;
	}
	CCLog("Create new local levels");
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
