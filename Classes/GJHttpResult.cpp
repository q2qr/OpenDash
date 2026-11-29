#include "GJHttpResult.h"
USING_NS_CC;

// inlined into create in the binary
GJHttpResult::GJHttpResult()
{
	m_success = false;
	m_type = GJHttpType::Unknown;
}

GJHttpResult::~GJHttpResult()
{
}

GJHttpResult* GJHttpResult::create(bool success, std::string result, std::string requestTag, GJHttpType type)
{
	GJHttpResult* pRet = new GJHttpResult();
	if (pRet && pRet->init(success, result, requestTag, type)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

bool GJHttpResult::init(bool success, std::string result, std::string requestTag, GJHttpType type)
{
	if (!CCNode::init())
		return false;
	m_success = success;
	m_result = result;
	m_requestTag = requestTag;
	m_type = type;
	return true;
}
