#include "DrawGridLayer.h"
#include "LevelEditorLayer.h"
#include "LevelSettingsObject.h"
#include "GameManager.h"
#include "EditorUI.h"
#include "PlayerObject.h"
#include "NodePoint.h"
#include "SpeedObject.h"
#include "LevelTools.h"
#include "FMODAudioEngine.h"
#include <vector>
#include <cmath>
#include <cstdlib>
USING_NS_CC;

// 0x235560 (static helper without a symbol, shared with LevelEditorLayer.cpp; splits str on delim,
// skips the empty token at the very end)
static std::vector<std::string> splitToVector(std::string const& str, char const* delim)
{
	std::vector<std::string> result;
	size_t start = 0;
	size_t end = str.find(delim, 0);
	size_t len = str.length();
	while (true) {
		std::string token = str.substr(start, end - start);
		if (token.length() != 0 || start != len)
			result.push_back(token);
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = str.find(delim, start);
	}
	return result;
}

// 0x1cd8f0 (global `xPosCompare(void const*, void const*)` in the binary, not in gd_sigs; qsort comparator
// used by sortSpeedObjects)
static int xPosCompare(void const* a, void const* b)
{
	GameObject* objA = *(GameObject**)a;
	GameObject* objB = *(GameObject**)b;
	float xA = objA->getPosition().x - objA->getObjectRect().size.width * 0.5f;
	float xB = objB->getPosition().x - objB->getObjectRect().size.width * 0.5f;
	return (int)(xA - xB);
}

// inlined into DrawGridLayer::create (0x1d0310)
DrawGridLayer::DrawGridLayer()
{
	m_gameLayer = NULL;
	m_timeMarkers = NULL;
	m_effectObjects = NULL;
	m_guideObjects = NULL;
	m_speedObjects = NULL;
	m_playerPoints = NULL;
	m_player2Points = NULL;
	m_playbackX = 0.0f;
	m_guidelineSpacing = 0.0f;
	m_bpmSpacing = 0.0;
	m_timeNeedsUpdate = false;
	m_activeGridNodeSize = 30.0f;
}

// 0x223cf0
DrawGridLayer::~DrawGridLayer()
{
	CC_SAFE_RELEASE(m_timeMarkers);
	CC_SAFE_RELEASE(m_effectObjects);
	CC_SAFE_RELEASE(m_guideObjects);
	CC_SAFE_RELEASE(m_speedObjects);
	CC_SAFE_RELEASE(m_playerPoints);
	CC_SAFE_RELEASE(m_player2Points);
}

// 0x229050
DrawGridLayer* DrawGridLayer::create(CCNode* gameLayer, LevelEditorLayer* editorLayer)
{
	DrawGridLayer* pRet = new DrawGridLayer();
	if (pRet && pRet->init(gameLayer, editorLayer))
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

// 0x228f60
bool DrawGridLayer::init(CCNode* gameLayer, LevelEditorLayer* editorLayer)
{
	if (!CCLayer::init())
		return false;

	m_timeMarkers = NULL;
	m_gameLayer = gameLayer;
	m_levelEditorLayer = editorLayer;

	m_effectObjects = CCArray::create();
	m_effectObjects->retain();
	m_guideObjects = CCArray::create();
	m_guideObjects->retain();
	m_speedObjects = CCArray::create();
	m_speedObjects->retain();
	m_playerPoints = CCArray::create();
	m_playerPoints->retain();
	m_player2Points = CCArray::create();
	m_player2Points->retain();

	m_slowGuidelineSpacing = 251.16008f; // 0x437b28fb
	m_normalGuidelineSpacing = 311.5801f; // 0x439bca41
	m_fastGuidelineSpacing = 387.42014f; // 0x43c1b5c7
	m_fasterGuidelineSpacing = 468.00015f; // 0x43ea0005
	m_guidelineSpacing = 311.5801f; // 0x439bca41

	scheduleUpdate();
	return true;
}

// 0x2291a0
void DrawGridLayer::addToEffects(GameObject* obj)
{
	if (!m_effectObjects->containsObject(obj))
		m_effectObjects->addObject(obj);
}

// 0x229200
void DrawGridLayer::removeFromEffects(GameObject* obj)
{
	m_effectObjects->removeObject(obj, true);
}

// 0x229240
void DrawGridLayer::addToGuides(GameObject* obj)
{
	if (!m_guideObjects->containsObject(obj))
		m_guideObjects->addObject(obj);
}

// 0x2292a0
void DrawGridLayer::removeFromGuides(GameObject* obj)
{
	m_guideObjects->removeObject(obj, true);
}

// 0x2292e0
void DrawGridLayer::addToSpeedObjects(GameObject* obj)
{
	if (!m_speedObjects->containsObject(obj))
	{
		m_speedObjects->addObject(obj);
		m_timeNeedsUpdate = true;
	}
}

// 0x2296b0
void DrawGridLayer::removeFromSpeedObjects(GameObject* obj)
{
	if (m_speedObjects->containsObject(obj))
	{
		m_speedObjects->removeObject(obj, true);
		m_timeNeedsUpdate = true;
	}
}

// 0x22a0b0
void DrawGridLayer::sortSpeedObjects()
{
	if (m_speedObjects->count() != 0)
		qsort(m_speedObjects->data->arr, m_speedObjects->data->num, sizeof(CCObject*), xPosCompare);
}

// 0x22a170
CCPoint DrawGridLayer::getPortalMinMax(GameObject* obj)
{
	float height = 320.0f;
	if (obj->getType() == unk17) // key 47
		height = 260.0f;
	float bottom = floorf((obj->getPosition().y - height * 0.5f + 10.0f) / 30.0f) * 30.0f;
	bottom = MAX(bottom, 90.0f);
	return CCPoint(bottom, bottom + height - 20.0f);
}

// 0x22a270
float DrawGridLayer::xPosForTime(float time)
{
	if (m_speedObjects->count() == 0)
		return time * m_guidelineSpacing;

	float spacing = m_guidelineSpacing;
	float lastObjX = 0.0f;
	float xPos = 0.0f;
	float lastTime = 0.0f;
	for (unsigned int i = 0; i < m_speedObjects->count(); i++) {
		GameObject* obj = (GameObject*)m_speedObjects->objectAtIndex(i);
		float objX = obj->getPosition().x - obj->getObjectRect().size.width * 0.5f;
		float dx = objX - lastObjX;
		float objTime = dx / spacing + lastTime;
		if (objTime >= time)
			break;
		xPos += dx;
		int key = obj->getObjectKey();
		if (key == 202)
			spacing = m_fastGuidelineSpacing;
		else if (key == 203)
			spacing = m_fasterGuidelineSpacing;
		else if (key == 200)
			spacing = m_slowGuidelineSpacing;
		else
			spacing = m_normalGuidelineSpacing;
		lastObjX = objX;
		lastTime = objTime;
	}
	return (time - lastTime) * spacing + xPos;
}

// 0x236070
void DrawGridLayer::loadTimeMarkers(std::string str)
{
	m_guidelineString = str;
	if (m_timeMarkers) {
		m_timeMarkers->release();
		m_timeMarkers = NULL;
	}
	if (m_guidelineString.length() == 0)
		return;

	switch (m_levelEditorLayer->getLevelSettings()->getStartSpeed()) {
	case 1:
		m_guidelineSpacing = m_slowGuidelineSpacing;
		break;
	case 2:
		m_guidelineSpacing = m_fastGuidelineSpacing;
		break;
	case 3:
		m_guidelineSpacing = m_fasterGuidelineSpacing;
		break;
	default:
		m_guidelineSpacing = m_normalGuidelineSpacing;
		break;
	}

	// 1.93: markers are '~'-separated "time~value" pairs, shifted by the song offset; a value of 0 means 0.8
	std::vector<std::string> parts = splitToVector(str, "~");
	m_timeMarkers = CCArray::createWithCapacity(parts.size());
	m_timeMarkers->retain();

	float songOffset = m_levelEditorLayer->getLevelSettings()->getSongOffset();
	for (unsigned int i = 0; i < parts.size(); i += 2) {
		float time = (float)strtod(parts[i].c_str(), NULL);
		float value = (float)strtod(parts[i + 1].c_str(), NULL);
		if (value == 0.0f)
			value = 0.8f;
		if (value >= 0.8f) {
			m_timeMarkers->addObject(CCString::createWithFormat("%.03f", xPosForTime(time - songOffset)));
			m_timeMarkers->addObject(CCString::createWithFormat("%.03f", value));
		}
	}
}

// 0x2363a0
void DrawGridLayer::updateTimeMarkers()
{
	m_timeNeedsUpdate = false;
	sortSpeedObjects();
	loadTimeMarkers(m_guidelineString);
}

// 0x2237a0
void DrawGridLayer::update(float dt)
{
	if (!m_levelEditorLayer->getUILayer()->getMusicGuideActive())
		return;
	float time = FMODAudioEngine::sharedEngine()->getBackgroundMusicTime();
	// 1.93: also resyncs when the music time jumps by 100 or more
	if (m_lastMusicTime == -1.0f || !(fabsf(time - m_lastMusicTime) < 100.0f))
		m_playbackTime = time;
	else
		m_playbackTime += dt;
	m_lastMusicTime = time;
}

// 0x22c220
float DrawGridLayer::timeForXPos(float xPos)
{
	CCArray* speedObjects = CCArray::create();
	for (unsigned int i = 0; i < m_speedObjects->count(); i++)
	{
		GameObject* obj = (GameObject*)m_speedObjects->objectAtIndex(i);
		int speed;
		switch (obj->getObjectKey())
		{
		case 200: speed = 1; break;
		case 201: speed = 0; break;
		case 202: speed = 2; break;
		case 203: speed = 3; break;
		default: speed = 0; break;
		}
		float objX = obj->getRealPosition().x;
		speedObjects->addObject(SpeedObject::create(speed, objX - obj->getObjectRect().size.width * 0.5f));
	}
	return LevelTools::timeForXPos(xPos, speedObjects, m_levelEditorLayer->getLevelSettings()->getStartSpeed());
}

// 0x22cbe0
void DrawGridLayer::addPlayerPoint(CCPoint point)
{
	m_playerPoints->addObject(NodePoint::create(point));
}

// 0x22cb30
void DrawGridLayer::addPlayer2Point(CCPoint point, bool newSegment)
{
	NodePoint* nodePoint = NodePoint::create(point);
	CCArray* segment;
	if (newSegment || m_player2Points->count() == 0)
	{
		segment = CCArray::create();
		m_player2Points->addObject(segment);
	}
	else
	{
		segment = (CCArray*)m_player2Points->lastObject();
	}
	segment->addObject(nodePoint);
}

// 0x22a120
void DrawGridLayer::clearPlayerPoints()
{
	m_playerPoints->removeAllObjects();
	m_player2Points->removeAllObjects();
}

// 0x22a460
void DrawGridLayer::draw()
{
	ccDrawColor4B(0, 0, 0, 150);
	glLineWidth(1.0f);

	CCPoint pos = m_gameLayer->getPosition(); // read but never used in 1.71
	CC_UNUSED_PARAM(pos);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	float minX = m_gameLayer->convertToNodeSpace(ccp(0, 0)).x;
	float maxX = minX + winSize.width / m_gameLayer->getScale();
	float minY = m_gameLayer->convertToNodeSpace(ccp(0, 0)).y;
	float maxY = minY + winSize.height / m_gameLayer->getScale();

	// vertical grid lines, x 300..60000 (the two edges highlighted); 1.93: spacing is m_activeGridNodeSize
	int i = (int)floor(minX / m_activeGridNodeSize);
	float x = 0.0f;
	while (x < maxX) {
		x = i * m_activeGridNodeSize;
		if (x >= 300.0f && x <= 60000.0f) {
			if (x == 300.0f || x == 60000.0f)
				ccDrawColor4B(255, 255, 255, 150);
			ccDrawLine(ccp(x, MAX(minY, 90.0f)), ccp(x, MIN(maxY, 1590.0f)));
			if (x == 300.0f || x == 60000.0f)
				ccDrawColor4B(0, 0, 0, 150);
		}
		i++;
	}

	// horizontal grid lines, y 90..1590 (ground line and top edge highlighted)
	int j = (int)floor(minY / m_activeGridNodeSize);
	float y = 0.0f;
	while (y < maxY) {
		y = j * m_activeGridNodeSize;
		if (y >= 90.0f && y <= 1590.0f) {
			if (y == 90.0f || y == 1590.0f)
				ccDrawColor4B(255, 255, 255, 150);
			ccDrawLine(ccp(MAX(minX, 300.0f), y), ccp(MIN(maxX, 60000.0f), y));
			if (y == 90.0f || y == 1590.0f)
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
					ccDrawLine(ccp(markerX, MAX(minY, 90.0f)), ccp(markerX, MIN(maxY, 1590.0f)));

				if (markerX > maxX)
					break;
			}
		}
	}

	// effect (trigger) lines
	glLineWidth(1.0f);
	ccDrawColor4B(0, 255, 255, 150);
	for (unsigned int k = 0; k < m_effectObjects->count(); k++) {
		GameObject* obj = (GameObject*)m_effectObjects->objectAtIndex(k);
		float objX = obj->getPosition().x;
		if (objX >= minX && objX <= maxX)
			ccDrawLine(ccp(objX, MAX(minY, 90.0f)), ccp(objX, MIN(maxY, 1590.0f)));
	}

	// portal guide lines (bottom and top of the portal's play area); hidden while playtesting, kept while paused
	if (m_levelEditorLayer->getPlayerState() == 0 || m_levelEditorLayer->getPlayerState() == 2) {
		glLineWidth(2.0f);
		ccDrawColor4B(0, 255, 255, 255);
		for (unsigned int k = 0; k < m_guideObjects->count(); k++) {
			CCPoint minMax = getPortalMinMax((GameObject*)m_guideObjects->objectAtIndex(k));
			if (minMax.x >= 90.0f && minMax.x <= 1590.0f)
				ccDrawLine(ccp(MAX(minX, 300.0f), minMax.x), ccp(MIN(maxX, 60000.0f), minMax.x));
			if (minMax.y >= 90.0f && minMax.y <= 1590.0f)
				ccDrawLine(ccp(MAX(minX, 300.0f), minMax.y), ccp(MIN(maxX, 60000.0f), minMax.y));
		}
	}

	if (m_levelEditorLayer->getPlayerState() == 0) {
		// music playback guide line
		if (m_levelEditorLayer->getUILayer()->getMusicGuideActive()) {
			ccDrawColor4B(50, 255, 50, 255);
			glLineWidth(5.0f);
			m_playbackX = xPosForTime(m_playbackTime - m_levelEditorLayer->getLevelSettings()->getSongOffset());
		}
		else {
			ccDrawColor4B(50, 255, 50, 100);
			glLineWidth(3.0f);
			m_lastMusicTime = -1.0f;
		}
		if (m_playbackX >= minX && m_playbackX <= maxX)
			ccDrawLine(ccp(m_playbackX, MAX(minY, 90.0f)), ccp(m_playbackX, MIN(maxY, 1590.0f)));
	}
	else {
		m_playbackX = 0.0f;
	}

	// playtest paths
	if (m_playerPoints->count() != 0) {
		glLineWidth(2.0f);
		ccDrawColor4B(50, 255, 50, 255);
		CCPoint* points = new CCPoint[m_playerPoints->count()];
		for (unsigned int k = 0; k < m_playerPoints->count(); k++)
			points[k] = ((NodePoint*)m_playerPoints->objectAtIndex(k))->getPoint();
		ccDrawPoly(points, m_playerPoints->count(), false);
		delete[] points;

		if (m_player2Points->count() != 0) {
			ccDrawColor4B(50, 255, 255, 255);
			for (unsigned int k = 0; k < m_player2Points->count(); k++) {
				CCArray* segment = (CCArray*)m_player2Points->objectAtIndex(k);
				CCPoint* points2 = new CCPoint[segment->count()];
				for (unsigned int n = 0; n < segment->count(); n++)
					points2[n] = ((NodePoint*)segment->objectAtIndex(n))->getPoint();
				ccDrawPoly(points2, segment->count(), false);
				delete[] points2;
			}
		}
	}

	// floor/ceiling of the current flying/ball/dual section while playtesting
	if (m_levelEditorLayer->getPlayerState() != 0) {
		if (m_levelEditorLayer->getDualMode()
			|| m_levelEditorLayer->getPlayer()->isFlying()
			|| m_levelEditorLayer->getPlayer()->getRollMode()) {
			float minPortalY = m_levelEditorLayer->getMinPortalY();
			float maxPortalY = m_levelEditorLayer->getMaxPortalY();
			glLineWidth(2.0f);
			ccDrawColor4B(255, 175, 50, 255);
			if (minPortalY != 90.0f)
				ccDrawLine(ccp(MAX(minX, 300.0f), minPortalY), ccp(MIN(maxX, 60000.0f), minPortalY));
			ccDrawLine(ccp(MAX(minX, 300.0f), maxPortalY), ccp(MIN(maxX, 60000.0f), maxPortalY));
		}
	}
	glLineWidth(1.0f);
}
