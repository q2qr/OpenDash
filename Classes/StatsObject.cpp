#include "StatsObject.h"
#include <string>
USING_NS_CC;

StatsObject* StatsObject::create(const char* key, int value)
{
	StatsObject* pRet = new StatsObject();
	if (pRet->init(key, value)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

bool StatsObject::init(const char* key, int value)
{
	m_key = CCString::create(std::string(key))->getCString();
	m_value = value;
	return true;
}
