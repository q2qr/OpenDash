#include "GJSearchObject.h"
#include "GameLevelManager.h"
USING_NS_CC;

// inlined into create in the binary
GJSearchObject::GJSearchObject()
{
	m_type = SearchType::Search;
	m_page = 0;
	m_star = false;
	m_noStar = false;
	m_total = 0;
	m_uncompleted = false;
	m_featured = false;
	m_song = 0;
	m_original = false;
	m_twoP = false;
	m_coins = false;
	m_customSong = false;
	m_songFilter = false;
}

GJSearchObject* GJSearchObject::create(SearchType type)
{
	return GJSearchObject::create(type, "", "-", "-", 0, false, false, false, 0, false, false, false, false, false, false);
}

GJSearchObject* GJSearchObject::create(SearchType type, std::string string)
{
	return GJSearchObject::create(type, string, "-", "-", 0, false, false, false, 0, false, false, false, false, false, false);
}

GJSearchObject* GJSearchObject::create(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star, bool uncompleted, bool featured, int song, bool original, bool twoP, bool customSong, bool songFilter, bool noStar, bool coins)
{
	GJSearchObject* pRet = new GJSearchObject();
	if (pRet && pRet->init(type, string, difficultyStr, lengthStr, page, star, uncompleted, featured, song, original, twoP, customSong, songFilter, noStar, coins))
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
	bool uncompleted = static_cast<CCString*>(parts->objectAtIndex(6))->boolValue();
	bool featured = static_cast<CCString*>(parts->objectAtIndex(7))->boolValue();
	int song = static_cast<CCString*>(parts->objectAtIndex(8))->intValue();
	bool original = static_cast<CCString*>(parts->objectAtIndex(9))->boolValue();
	bool twoP = static_cast<CCString*>(parts->objectAtIndex(10))->boolValue();
	bool customSong = static_cast<CCString*>(parts->objectAtIndex(11))->boolValue();
	bool songFilter = static_cast<CCString*>(parts->objectAtIndex(12))->boolValue();
	bool noStar = static_cast<CCString*>(parts->objectAtIndex(13))->boolValue();
	bool coins = parts->stringAtIndex(14)->boolValue(); // 2.011

	return GJSearchObject::create(type, string, difficultyStr, lengthStr, page, star, uncompleted, featured, song, original, twoP, customSong, songFilter, noStar, coins);
}

bool GJSearchObject::init(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star, bool uncompleted, bool featured, int song, bool original, bool twoP, bool customSong, bool songFilter, bool noStar, bool coins)
{
	m_type = type;
	m_string = string;
	m_difficultyStr = difficultyStr;
	m_lengthStr = lengthStr;
	m_page = page;
	m_star = star;
	m_uncompleted = uncompleted;
	m_featured = featured;
	m_song = song;
	m_original = original;
	m_twoP = twoP;
	m_customSong = customSong;
	m_songFilter = songFilter;
	m_noStar = noStar;
	m_coins = coins;
	return true;
}

char const* GJSearchObject::getSearchKey(SearchType type, std::string string, std::string difficultyStr, std::string lengthStr, int page, bool star, bool uncompleted, bool featured, int song, bool original, bool twoP, bool customSong, bool songFilter, bool noStar, bool coins)
{
	// TODO: search type 14 has no SearchType name yet; its key is only type, string and page
	if ((int)type == 14)
		return CCString::createWithFormat("%i_%s_%i", 14, string.c_str(), page)->getCString();
	return CCString::createWithFormat("%i_%s_%s_%s_%i_%i_%i_%i_%i_%i_%i_%i_%i_%i_%i",
		(int)type, string.c_str(), difficultyStr.c_str(), lengthStr.c_str(), page, star, uncompleted, featured, song, original, twoP, customSong, songFilter, noStar, coins)->getCString();
}

char const* GJSearchObject::getKey()
{
	return getSearchKey(m_type, m_string, m_difficultyStr, m_lengthStr, m_page, m_star, m_uncompleted, m_featured, m_song, m_original, m_twoP, m_customSong, m_songFilter, m_noStar, m_coins);
}

char const* GJSearchObject::getNextPageKey()
{
	return getSearchKey(m_type, m_string, m_difficultyStr, m_lengthStr, m_page + 1, m_star, m_uncompleted, m_featured, m_song, m_original, m_twoP, m_customSong, m_songFilter, m_noStar, m_coins);
}

GJSearchObject* GJSearchObject::getNextPageObject()
{
	GJSearchObject* obj = GJSearchObject::create(m_type, m_string, m_difficultyStr, m_lengthStr, m_page + 1, m_star, m_uncompleted, m_featured, m_song, m_original, m_twoP, m_customSong, m_songFilter, m_noStar, m_coins);
	obj->setTotal(m_total);
	return obj;
}

GJSearchObject* GJSearchObject::getPrevPageObject()
{
	int page = m_page > 0 ? m_page - 1 : 0;
	GJSearchObject* obj = GJSearchObject::create(m_type, m_string, m_difficultyStr, m_lengthStr, page, m_star, m_uncompleted, m_featured, m_song, m_original, m_twoP, m_customSong, m_songFilter, m_noStar, m_coins);

	obj->setTotal(m_total);
	return obj;
}
