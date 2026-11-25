#include "GJSearchObject.h"
#include "GameLevelManager.h"
USING_NS_CC;

// inlined into create in the binary
GJSearchObject::GJSearchObject()
{
	m_type = SearchType::Search;
	m_page = 0;
	m_star = false;
}

GJSearchObject* GJSearchObject::create(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star)
{
	GJSearchObject* pRet = new GJSearchObject();
	if (pRet && pRet->init(type, string, difficultyStr, lengthStr, page, star))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

GJSearchObject* GJSearchObject::createFromKey(char const* key)
{
	CCArray* parts = splitToCCArray(key, "_");
	SearchType type = (SearchType)static_cast<CCString*>(parts->objectAtIndex(0))->intValue();
	std::string string = static_cast<CCString*>(parts->objectAtIndex(1))->getCString();
	std::string difficultyStr = static_cast<CCString*>(parts->objectAtIndex(2))->getCString();
	std::string lengthStr = static_cast<CCString*>(parts->objectAtIndex(3))->getCString();
	int page = static_cast<CCString*>(parts->objectAtIndex(4))->intValue();
	bool star = static_cast<CCString*>(parts->objectAtIndex(5))->boolValue();

	return GJSearchObject::create(type, string, difficultyStr, lengthStr, page, star);
}

bool GJSearchObject::init(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star)
{
	m_type = type;
	m_string = string;
	m_difficultyStr = difficultyStr;
	m_lengthStr = lengthStr;
	m_page = page;
	m_star = star;
	return true;
}

char const* GJSearchObject::getSearchKey(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star)
{
	return CCString::createWithFormat("%i_%s_%s_%s_%i_%i",
		(int)type, string.c_str(), difficultyStr.c_str(), lengthStr.c_str(), page, star)->getCString();
}

char const* GJSearchObject::getKey()
{
	return getSearchKey(m_type, m_string, m_difficultyStr, m_lengthStr, m_page, m_star);
}

char const* GJSearchObject::getNextPageKey()
{
	return getSearchKey(m_type, m_string, m_difficultyStr, m_lengthStr, m_page + 1, m_star);
}

GJSearchObject* GJSearchObject::getNextPageObject()
{
	return GJSearchObject::create(m_type, m_string, m_difficultyStr, m_lengthStr, m_page + 1, m_star);
}

GJSearchObject* GJSearchObject::getPrevPageObject()
{
	int page = m_page > 0 ? m_page - 1 : 0;
	return GJSearchObject::create(m_type, m_string, m_difficultyStr, m_lengthStr, page, m_star);
}
