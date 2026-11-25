#include "MoreGamesManager.h"
#include "cocos-ext.h"
#include "PlatformToolbox.h"
#include "GameToolbox.h"
#include <time.h>
USING_NS_CC;
USING_NS_CC_EXT;

static MoreGamesManager* gMGM = NULL;

// unnamed file-local function in the binary (0x181e40): splits a "_"-separated string into a CCArray of CCStrings
static CCArray* splitMoreGamesString(std::string str)
{
	CCArray* array = CCArray::create();
	size_t start = 0;
	size_t end = str.find("_", start);
	while (true)
	{
		std::string token = str.substr(start, end - start);
		if (token.length() != 0 || start != str.length())
			array->addObject(CCString::create(token.c_str()));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find("_", start);
	}
	return array;
}

MoreGamesManager::~MoreGamesManager()
{
	gMGM = NULL;
}

MoreGamesManager* MoreGamesManager::sharedState()
{
	if (!gMGM)
	{
		gMGM = new MoreGamesManager();
		gMGM->init();
	}

	return gMGM;
}

bool MoreGamesManager::init()
{
	firstLoad();
	return true;
}

void MoreGamesManager::firstLoad()
{
	m_moreGamesString = "mu_boom_mm";
	m_lastDay = -1;
	m_lastMonth = -1;
	m_hasNewGames = false;
}

void MoreGamesManager::dataLoaded(DS_Dictionary* dict)
{
	std::string moreGamesString = dict->getStringForKey("moreGamesString");
	if (moreGamesString.length() != 0)
		m_moreGamesString = moreGamesString;
	else
		m_moreGamesString = "mu_boom_mm";
	m_hasNewGames = dict->getBoolForKey("hasNewGames");
	m_lastDay = dict->getIntegerForKey("lastDay");
	m_lastMonth = dict->getIntegerForKey("lastMonth");
}

void MoreGamesManager::encodeDataTo(DS_Dictionary* dict)
{
	dict->setStringForKey("moreGamesString", m_moreGamesString);
	dict->setBoolForKey("hasNewGames", m_hasNewGames);
	dict->setIntegerForKey("lastDay", m_lastDay);
	dict->setIntegerForKey("lastMonth", m_lastMonth);
}

bool MoreGamesManager::shouldCheckMoreGames()
{
	time_t now;
	time(&now);
	struct tm* local = localtime(&now);
	if (m_lastDay == -1 || local->tm_mday != m_lastDay || local->tm_mon != m_lastMonth)
	{
		m_lastDay = local->tm_mday;
		m_lastMonth = local->tm_mon;
		return true;
	}
	return false;
}

void MoreGamesManager::checkMoreGames()
{
	if (!PlatformToolbox::isNetworkAvailable())
		return;
	if (!shouldCheckMoreGames())
		return;

	CCHttpRequest* request = new CCHttpRequest();
	std::string url;
	if (GameToolbox::isIOS())
		url = "http://www.robtopgames.com/checkMoreGames.php";
	else
		url = "http://www.robtopgames.com/checkMoreGamesAndroid.php";
	request->setUrl(url.c_str());
	request->setRequestType(CCHttpRequest::kHttpGet);
	request->setResponseCallback(this, callfuncND_selector(MoreGamesManager::onCheckMoreGamesCompleted));
	request->setTag("GET test");
	CCHttpClient::getInstance()->send(request);
	request->release();
}

void MoreGamesManager::onCheckMoreGamesCompleted(CCNode* sender, void* data)
{
	CCHttpResponse* response = static_cast<CCHttpResponse*>(data);
	if (!response)
	{
		m_lastDay = -1;
		return;
	}

	char statusString[64] = {};
	sprintf(statusString, "HTTP Status Code: %d, tag = %s", response->getResponseCode(), response->getHttpRequest()->getTag());

	if (!response->isSucceed())
	{
		m_lastDay = -1;
		return;
	}

	std::vector<char>* buffer = response->getResponseData();
	std::string responseString(buffer->begin(), buffer->end());
	if (responseString.length() == 0)
		m_lastDay = -1;
	else
		handleMoreGamesResponse(responseString);
}

void MoreGamesManager::handleMoreGamesResponse(std::string response)
{
	std::string oldString = m_moreGamesString;
	CCArray* oldGames = splitMoreGamesString(oldString.c_str());
	m_moreGamesString = response;
	CCLog("%s", response.c_str());
	CCArray* newGames = splitMoreGamesString(response.c_str());

	for (unsigned int i = 0; i < newGames->count(); i++)
	{
		const char* game = static_cast<CCString*>(newGames->objectAtIndex(i))->getCString();
		if (std::string(game) == std::string("gj"))
			continue;

		const char* fileName;
		if (PlatformToolbox::isHD())
			fileName = CCString::createWithFormat("promo_%s-hd.png", game)->getCString();
		else
			fileName = CCString::createWithFormat("promo_%s.png", game)->getCString();

		if (PlatformToolbox::doesFileExist(fileName))
		{
			CCLog("File exists! %s", fileName);
			bool isOldGame = false;
			for (unsigned int j = 0; j < oldGames->count(); j++)
			{
				if (std::string(game) == std::string(static_cast<CCString*>(oldGames->objectAtIndex(j))->getCString()))
				{
					isOldGame = true;
					break;
				}
			}
			if (!isOldGame)
				m_hasNewGames = true;
		}
		else
		{
			CCLog("File does NOT exists! %s", fileName);
			PlatformToolbox::downloadAndSavePromoImage(fileName, game);
		}
	}
}

void MoreGamesManager::promoImageDownloaded(std::string fileName)
{
	CCLog("Downloaded %s", fileName.c_str());
	m_hasNewGames = true;
}

CCArray* MoreGamesManager::getMoreGamesList()
{
	CCArray* list = CCArray::create();
	CCArray* games = splitMoreGamesString(m_moreGamesString.c_str());

	for (unsigned int i = 0; i < games->count(); i++)
	{
		CCString* game = static_cast<CCString*>(games->objectAtIndex(i));
		std::string fileName;
		if (PlatformToolbox::isHD())
			fileName = CCString::createWithFormat("promo_%s-hd.png", game->getCString())->getCString();
		else
			fileName = CCString::createWithFormat("promo_%s.png", game->getCString())->getCString();

		// the binary (0x182c58) really compares "gj" with "gj" here (always equal), so "gjl" is always left out
		if (std::string("gj") != std::string(game->getCString())
			&& !(std::string("gj") == std::string("gj") && std::string(game->getCString()) == std::string("gjl"))
			&& PlatformToolbox::doesFileExist(fileName.c_str()))
			list->addObject(game);
	}

	return list;
}
