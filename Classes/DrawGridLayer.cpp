#include "DrawGridLayer.h"
#include "GameManager.h"
#include <cmath>
USING_NS_CC;

// 0x1520e4 (static helper without a symbol, same TU as DrawGridLayer; splits on ';')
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

// inlined into DrawGridLayer::create (0x151164, a memset of the whole object)
DrawGridLayer::DrawGridLayer()
{
	m_gameLayer = NULL;
	m_timeMarkers = NULL;
	m_effectObjects = NULL;
	m_bpmSpacing = 0.0;
	m_guidelineSpacing = 0.0f;
}

// 0x1511f0
DrawGridLayer::~DrawGridLayer()
{
	CCLog("Draw grid released!");
	CC_SAFE_RELEASE(m_timeMarkers);
	CC_SAFE_RELEASE(m_effectObjects);
}

// 0x151164
DrawGridLayer* DrawGridLayer::create(CCNode* gameLayer)
{
	DrawGridLayer* pRet = new DrawGridLayer();
	if (pRet && pRet->init(gameLayer))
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

// 0x151124
bool DrawGridLayer::init(CCNode* gameLayer)
{
	if (!CCLayer::init())
		return false;

	m_gameLayer = gameLayer;
	m_timeMarkers = NULL;

	m_effectObjects = CCArray::create();
	m_effectObjects->retain();

	m_guidelineSpacing = 311.5801f; // 0x439bca41

	return true;
}

// 0x151104
void DrawGridLayer::addToEffects(GameObject* obj)
{
	if (!m_effectObjects->containsObject(obj))
		m_effectObjects->addObject(obj);
}

// 0x1510c0
void DrawGridLayer::removeFromEffects(GameObject* obj)
{
	m_effectObjects->removeObject(obj, true);
}

// 0x15228c
void DrawGridLayer::loadTimeMarkers(std::string str)
{
	if (m_timeMarkers) {
		m_timeMarkers->release();
		m_timeMarkers = NULL;
	}

	m_timeMarkers = CCArray::create();
	m_timeMarkers->retain();

	CCArray* arr = splitToCCArray(str.c_str());
	for (unsigned int i = 0; i < arr->count(); i += 2) {
		float time = ((CCString*)arr->objectAtIndex(i))->floatValue();
		float value = ((CCString*)arr->objectAtIndex(i + 1))->floatValue();
		if (value >= 0.8f) {
			m_timeMarkers->addObject(CCString::createWithFormat("%.03f", time * m_guidelineSpacing));
			m_timeMarkers->addObject(CCString::createWithFormat("%.03f", value));
		}
	}
}

// 0x152410 (stores the split string as is, without the time -> x conversion of loadTimeMarkers)
void DrawGridLayer::loadMarkers(std::string str)
{
	if (m_timeMarkers) {
		m_timeMarkers->release();
		m_timeMarkers = NULL;
	}
	m_timeMarkers = splitToCCArray(str.c_str());
	m_timeMarkers->retain();
}

// 0x1502d0
void DrawGridLayer::loadBPM(float bpm)
{
	m_bpmSpacing = 60.0f / bpm * m_guidelineSpacing;
}

// 0x1509fc
void DrawGridLayer::draw()
{
	ccDrawColor4B(0, 0, 0, 150);
	glLineWidth(1.0f);

	CCPoint pos = m_gameLayer->getPosition(); // read but never used in 1.3
	CC_UNUSED_PARAM(pos);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	float minX = m_gameLayer->convertToNodeSpace(ccp(0, 0)).x;
	float maxX = minX + winSize.width / m_gameLayer->getScale();
	float minY = m_gameLayer->convertToNodeSpace(ccp(0, 0)).y;
	float maxY = minY + winSize.height / m_gameLayer->getScale();

	// vertical grid lines, x 300..30000 (the two edges highlighted)
	int i = (int)floor(minX / 30.0f);
	float x = 0.0f;
	while (x < maxX) {
		x = i * 30.0f;
		if (x >= 300.0f && x <= 30000.0f) {
			if (x == 300.0f || x == 30000.0f)
				ccDrawColor4B(255, 255, 255, 150);
			ccDrawLine(ccp(x, MAX(minY, 90.0f)), ccp(x, MIN(maxY, 1290.0f)));
			if (x == 300.0f || x == 30000.0f)
				ccDrawColor4B(0, 0, 0, 150);
		}
		i++;
	}

	// horizontal grid lines, y 90..1290 (ground line and top edge highlighted)
	int j = (int)floor(minY / 30.0f);
	float y = 0.0f;
	while (y < maxY) {
		y = j * 30.0f;
		if (y >= 90.0f && y <= 1290.0f) {
			if (y == 90.0f || y == 1290.0f)
				ccDrawColor4B(255, 255, 255, 150);
			ccDrawLine(ccp(MAX(minX, 300.0f), y), ccp(MIN(maxX, 30000.0f), y));
			if (y == 90.0f || y == 1290.0f)
				ccDrawColor4B(0, 0, 0, 150);
		}
		j++;
	}

	// song (time) markers
	if (GameManager::sharedState()->getShowSongMarkers() && m_timeMarkers) {
		ccDrawColor4B(0, 255, 0, 100);
		for (unsigned int k = 0; k < m_timeMarkers->count(); k += 2) {
			float markerX = ((CCString*)m_timeMarkers->objectAtIndex(k))->floatValue();
			if (markerX >= 300.0f) {
				float value = ((CCString*)m_timeMarkers->objectAtIndex(k + 1))->floatValue();
				if (value == 0.8f)
					ccDrawColor4B(255, 127, 0, 255);
				else if (value == 0.9f)
					ccDrawColor4B(255, 255, 0, 255);
				else if (value == 1.0f)
					ccDrawColor4B(127, 255, 0, 255);

				if (markerX >= minX && markerX <= maxX)
					ccDrawLine(ccp(markerX, MAX(minY, 90.0f)), ccp(markerX, MIN(maxY, 1290.0f)));

				if (markerX > maxX)
					break;
			}
		}
	}

	// BPM lines
	if (GameManager::sharedState()->getShowBPMMarkers()) {
		glLineWidth(1.0f);
		ccDrawColor4B(177, 177, 255, 255);
		float bpmX = (int)(minX / m_bpmSpacing) * m_bpmSpacing;
		while (bpmX < maxX && bpmX >= 0.0f) {
			ccDrawLine(ccp(bpmX, MAX(minY, 90.0f)), ccp(bpmX, MIN(maxY, 1290.0f)));
			bpmX += m_bpmSpacing;
		}
	}

	// effect (trigger) lines
	glLineWidth(1.0f);
	ccDrawColor4B(0, 255, 255, 150);
	for (unsigned int k = 0; k < m_effectObjects->count(); k++) {
		GameObject* obj = (GameObject*)m_effectObjects->objectAtIndex(k);
		float objX = obj->getPosition().x;
		if (objX >= minX && objX <= maxX)
			ccDrawLine(ccp(objX, MAX(minY, 90.0f)), ccp(objX, MIN(maxY, 1290.0f)));
	}
}
