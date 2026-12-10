#include "DrawGridLayer.h"
#include "LevelEditorLayer.h"
#include "LevelSettingsObject.h"
#include "GameManager.h"
#include "EditorUI.h"
#include "PlayerObject.h"
#include "NodePoint.h"
#include "EffectGameObject.h"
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

// 0x294f40 (global `xPosCompare2(void const*, void const*)` in the binary; qsort comparator for the
// SpeedObjects in sortSpeedObjects)
static int xPosCompare2(void const* a, void const* b)
{
	SpeedObject* objA = *(SpeedObject**)a;
	SpeedObject* objB = *(SpeedObject**)b;
	return (int)(objA->getXPos() - objB->getXPos());
}

// 0x294db0 (global `xComp2(void const*, void const*)` in the binary, shared with LevelEditorLayer.cpp; qsort
// comparator of m_effectObjects in draw: spawn x position, then effect order)
static int xComp2(void const* a, void const* b)
{
	EffectGameObject* objA = *(EffectGameObject**)a;
	EffectGameObject* objB = *(EffectGameObject**)b;
	int posA = (int)objA->getSpawnXPos();
	int posB = (int)objB->getSpawnXPos();
	if (posA == posB) {
		posA += objA->getEffectOrder();
		posB += objB->getEffectOrder();
	}
	return posA - posB;
}

// inlined into DrawGridLayer::create (0x29f9f0); 0x150 and 0x158 are left to init
DrawGridLayer::DrawGridLayer()
{
	m_playbackX = 0.0f;
	m_effectSortDirty = false;
	m_gameLayer = NULL;
	m_timeMarkers = NULL;
	m_effectObjects = NULL;
	m_guideObjects = NULL;
	m_speedObjects = NULL;
	m_playerPoints = NULL;
	m_bpmSpacing = 0.0;
	m_guidelineSpacing = 0.0f;
	m_timeNeedsUpdate = false;
	m_activeGridNodeSize = 30.0f;
}

// 0x296cc0
DrawGridLayer::~DrawGridLayer()
{
	CC_SAFE_RELEASE(m_timeMarkers);
	CC_SAFE_RELEASE(m_effectObjects);
	CC_SAFE_RELEASE(m_guideObjects);
	CC_SAFE_RELEASE(m_speedObjects);
	CC_SAFE_RELEASE(m_speedObjectsData);
	CC_SAFE_RELEASE(m_playerPoints);
	CC_SAFE_RELEASE(m_player2Points);
	CC_SAFE_DELETE_ARRAY(m_gridLinePoints);
	CC_SAFE_DELETE_ARRAY(m_markerPoints09);
	CC_SAFE_DELETE_ARRAY(m_markerPoints10);
}

// 0x29f9f0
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

// 0x29f730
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
	m_speedObjectsData = CCArray::create();
	m_speedObjectsData->retain();
	m_playerPoints = CCArray::create();
	m_playerPoints->retain();
	m_player2Points = CCArray::create();
	m_player2Points->retain();

	m_slowGuidelineSpacing = 251.16008f; // 0x437b28fb
	m_normalGuidelineSpacing = 311.5801f; // 0x439bca41
	m_fastGuidelineSpacing = 387.42014f; // 0x43c1b5c7
	m_fasterGuidelineSpacing = 468.00015f; // 0x43ea0005
	m_guidelineSpacing = 311.5801f; // 0x439bca41

	m_gridLinePoints = new CCPoint[400];
	memset(m_gridLinePoints, 0, sizeof(CCPoint) * 400);
	m_markerPoints09 = new CCPoint[100];
	memset(m_markerPoints09, 0, sizeof(CCPoint) * 100);
	m_markerPoints10 = new CCPoint[100];
	memset(m_markerPoints10, 0, sizeof(CCPoint) * 100);

	scheduleUpdate();
	return true;
}

// 0x29fb40
void DrawGridLayer::addToEffects(EffectGameObject* obj)
{
	if (!m_effectObjects->containsObject(obj)) {
		m_effectObjects->addObject(obj);
		m_effectSortDirty = true;
	}
}

// 0x29fbb0
void DrawGridLayer::removeFromEffects(EffectGameObject* obj)
{
	m_effectObjects->removeObject(obj, true);
	m_effectSortDirty = true;
}

// 0x29fc00
void DrawGridLayer::addToGuides(GameObject* obj)
{
	if (!m_guideObjects->containsObject(obj))
		m_guideObjects->addObject(obj);
}

// 0x29fc60
void DrawGridLayer::removeFromGuides(GameObject* obj)
{
	m_guideObjects->removeObject(obj, true);
}

// 0x29fca0
void DrawGridLayer::addToSpeedObjects(GameObject* obj)
{
	if (m_speedObjects->containsObject(obj))
		return;
	m_speedObjects->addObject(obj);
	m_timeNeedsUpdate = true;
	// speed portals 200..203 -> speed mods {1, 0, 2, 3} (table in .rodata)
	static const int speedForKey[4] = { 1, 0, 2, 3 };
	int speed = 0;
	unsigned int idx = obj->getObjectKey() - 200;
	if (idx <= 3)
		speed = speedForKey[idx];
	float x = obj->getRealPosition().x;
	m_speedObjectsData->addObject(SpeedObject::create(speed, x - obj->getObjectRect().size.width * 0.5f));
}

// 0x2a05f0
void DrawGridLayer::removeFromSpeedObjects(GameObject* obj)
{
	if (!m_speedObjects->containsObject(obj))
		return;
	m_speedObjects->removeObject(obj, true);
	m_timeNeedsUpdate = true;
	for (unsigned int i = 0; i < m_speedObjectsData->count(); i++) {
		SpeedObject* speedObj = (SpeedObject*)m_speedObjectsData->objectAtIndex(i);
		if (speedObj->m_source == obj) {
			speedObj->setSource(NULL);
			m_speedObjectsData->removeObjectAtIndex(i, true);
			return;
		}
	}
}

// 0x2a15c0
void DrawGridLayer::sortSpeedObjects()
{
	if (m_speedObjects->count() != 0) {
		qsort(m_speedObjects->data->arr, m_speedObjects->data->num, sizeof(CCObject*), xPosCompare);
		qsort(m_speedObjectsData->data->arr, m_speedObjectsData->data->num, sizeof(CCObject*), xPosCompare2);
	}
}

// 0x2a16b0
CCPoint DrawGridLayer::getPortalMinMax(GameObject* obj)
{
	float height = 320.0f;
	if (obj->getType() == unkKey47) // ball portal
		height = 260.0f;
	float bottom = floorf((obj->getPosition().y - height * 0.5f + 10.0f) / 30.0f) * 30.0f;
	bottom = MAX(bottom, 90.0f);
	return CCPoint(bottom, bottom + height - 20.0f);
}

// 0x2a17b0
float DrawGridLayer::xPosForTime(float time)
{
	float spacing = m_normalGuidelineSpacing;
	if (m_levelEditorLayer->getLevelSettings()) {
		switch (m_levelEditorLayer->getLevelSettings()->getStartSpeed()) {
		case 2:
			spacing = m_fastGuidelineSpacing;
			break;
		case 3:
			spacing = m_fasterGuidelineSpacing;
			break;
		case 1:
			spacing = m_slowGuidelineSpacing;
			break;
		default:
			spacing = m_normalGuidelineSpacing;
			break;
		}
	}
	if (m_speedObjects->count() == 0)
		return time * spacing;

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

// 0x2b1ff0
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
			m_timeMarkers->addObject(CCString::createWithFormat("%.02f", xPosForTime(time - songOffset)));
			m_timeMarkers->addObject(CCString::createWithFormat("%.02f", value));
		}
	}
}

// 0x2b2320
void DrawGridLayer::updateTimeMarkers()
{
	m_timeNeedsUpdate = false;
	sortSpeedObjects();
	loadTimeMarkers(m_guidelineString);
}

// 0x296620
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

// 0x2a3600
float DrawGridLayer::timeForXPos(float xPos)
{
	return LevelTools::timeForXPos(xPos, m_speedObjectsData, m_levelEditorLayer->getLevelSettings()->getStartSpeed());
}

// 0x2a88b0
void DrawGridLayer::addPlayerPoint(CCPoint point)
{
	m_playerPoints->addObject(NodePoint::create(point));
}

// 0x2a8800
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

// 0x2a1660
void DrawGridLayer::clearPlayerPoints()
{
	m_playerPoints->removeAllObjects();
	m_player2Points->removeAllObjects();
}

// 0x2a1a20
void DrawGridLayer::draw()
{
	bool showGrid = GameManager::sharedState()->getGameVariable("0038");
	bool drawEffectLines = false;
	if (GameManager::sharedState()->getGameVariable("0043") && m_levelEditorLayer->getPlayerState() != 1) {
		drawEffectLines = true;
		if (m_effectSortDirty) {
			m_effectSortDirty = false;
			if (m_effectObjects && m_effectObjects->count() != 0)
				qsort(m_effectObjects->data->arr, m_effectObjects->data->num, sizeof(CCObject*), xComp2);
		}
	}

	ccGLBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
	ccDrawColor4B(0, 0, 0, 150);
	glLineWidth(1.0f);
	int lineCount = 0;

	bool hideGroundLine = GameManager::sharedState()->getGameVariable("0037");

	CCPoint pos = m_gameLayer->getPosition(); // read but never used
	CC_UNUSED_PARAM(pos);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	float minX = m_gameLayer->convertToNodeSpace(ccp(0, 0)).x;
	float maxX = minX + winSize.width / m_gameLayer->getScale();
	float minY = m_gameLayer->convertToNodeSpace(ccp(0, 0)).y;
	float maxY = minY + winSize.height / m_gameLayer->getScale();

	// vertical grid lines, x 0..90000: the two edges drawn white right away, the rest batched into m_gridLinePoints
	int i = (int)floor(minX / m_activeGridNodeSize);
	float x = 0.0f;
	while (x < maxX) {
		x = i * m_activeGridNodeSize;
		if (x >= 0.0f && x <= 90000.0f) {
			if (x == 0.0f || x == 90000.0f) {
				ccDrawColor4B(255, 255, 255, 150);
				ccDrawLine(ccp(x, MAX(minY, -90.0f)), ccp(x, MIN(maxY, 1890.0f)));
			}
			else if (showGrid && lineCount <= 397) {
				m_gridLinePoints[lineCount] = ccp(x, MAX(minY, -90.0f));
				m_gridLinePoints[lineCount + 1] = ccp(x, MIN(maxY, 1890.0f));
				lineCount += 2;
			}
		}
		i++;
	}

	// horizontal grid lines, y -90..1890 (the ground line and the top edge white, the ground line skipped with "0037")
	int j = (int)floor(minY / m_activeGridNodeSize);
	float y = 0.0f;
	while (y < maxY) {
		y = j * m_activeGridNodeSize;
		if (y >= -90.0f && y <= 1890.0f) {
			if (y == 90.0f || y == 1890.0f) {
				if (!hideGroundLine || y != 90.0f) {
					ccDrawColor4B(255, 255, 255, 150);
					glLineWidth(2.0f);
					ccDrawLine(ccp(MAX(minX, 0.0f), y), ccp(MIN(maxX, 90000.0f), y));
				}
			}
			else if (showGrid && lineCount <= 397) {
				m_gridLinePoints[lineCount] = ccp(MAX(minX, 0.0f), y);
				m_gridLinePoints[lineCount + 1] = ccp(MIN(maxX, 90000.0f), y);
				lineCount += 2;
			}
		}
		j++;
	}

	if (showGrid && lineCount != 0) {
		ccDrawColor4B(0, 0, 0, 150);
		glLineWidth(1.0f);
		ccDrawLines(m_gridLinePoints, lineCount);
	}

	// song (time) markers, batched per marker value: 0.9 -> m_markerPoints09, 1.0 -> m_markerPoints10,
	// anything else -> m_gridLinePoints (the grid is drawn already)
	if (GameManager::sharedState()->getShowSongMarkers() && m_timeMarkers) {
		int otherCount = 0;
		int count09 = 0;
		int count10 = 0;
		for (unsigned int k = 0; k < m_timeMarkers->count(); k += 2) {
			float markerX = ((CCString*)m_timeMarkers->objectAtIndex(k))->floatValue();
			if (markerX < 0.0f)
				continue;
			if (markerX >= minX && markerX <= maxX) {
				float value = ((CCString*)m_timeMarkers->objectAtIndex(k + 1))->floatValue();
				if (value == 0.9f) {
					if (count09 <= 97) {
						m_markerPoints09[count09] = ccp(markerX, MAX(minY, -90.0f));
						m_markerPoints09[count09 + 1] = ccp(markerX, MIN(maxY, 1890.0f));
						count09 += 2;
					}
				}
				else if (value == 1.0f) {
					if (count10 <= 97) {
						m_markerPoints10[count10] = ccp(markerX, MAX(minY, -90.0f));
						m_markerPoints10[count10 + 1] = ccp(markerX, MIN(maxY, 1890.0f));
						count10 += 2;
					}
				}
				else if (otherCount <= 397) {
					m_gridLinePoints[otherCount] = ccp(markerX, MAX(minY, -90.0f));
					m_gridLinePoints[otherCount + 1] = ccp(markerX, MIN(maxY, 1890.0f));
					otherCount += 2;
				}
			}
			if (markerX > maxX)
				break;
		}

		if (otherCount != 0) {
			ccDrawColor4B(255, 127, 0, 255);
			glLineWidth(1.0f);
			ccDrawLines(m_gridLinePoints, otherCount);
		}
		if (count09 != 0) {
			ccDrawColor4B(255, 255, 0, 255);
			glLineWidth(1.0f);
			ccDrawLines(m_markerPoints09, count09);
		}
		if (count10 != 0) {
			ccDrawColor4B(127, 255, 0, 255);
			glLineWidth(1.0f);
			ccDrawLines(m_markerPoints10, count10);
		}
	}
	glLineWidth(1.0f);

	// effect (trigger) lines ("0043"): one line per x, skipping touch- and spawn-triggered ones
	if (drawEffectLines) {
		ccDrawColor4B(0, 255, 255, 150);
		int effectCount = 0;
		float lastX = -1.0f;
		CCObject* obj;
		CCARRAY_FOREACH(m_effectObjects, obj) {
			EffectGameObject* effect = (EffectGameObject*)obj;
			float objX = effect->getPosition().x;
			if (objX >= minX && objX <= maxX) {
				if (!effect->getTouchTriggered() && !effect->getSpawnedByTrigger() && objX > lastX) {
					lastX = objX;
					if (effectCount <= 397) {
						m_gridLinePoints[effectCount] = ccp(objX, MAX(minY, -90.0f));
						m_gridLinePoints[effectCount + 1] = ccp(objX, MIN(maxY, 1890.0f));
						effectCount += 2;
					}
				}
			}
			else if (objX > maxX) {
				break;
			}
		}
		if (effectCount != 0) {
			ccDrawColor4B(0, 255, 255, 150);
			ccDrawLines(m_gridLinePoints, effectCount);
		}
	}

	// portal guide lines (bottom and top of the portal's play area); hidden while playtesting, kept while paused
	if (m_levelEditorLayer->getPlayerState() == 0 || m_levelEditorLayer->getPlayerState() == 2) {
		glLineWidth(2.0f);
		ccDrawColor4B(0, 255, 255, 255);
		for (unsigned int k = 0; k < m_guideObjects->count(); k++) {
			CCPoint minMax = getPortalMinMax((GameObject*)m_guideObjects->objectAtIndex(k));
			if (minMax.x >= -90.0f && minMax.x <= 1890.0f)
				ccDrawLine(ccp(MAX(minX, 0.0f), minMax.x), ccp(MIN(maxX, 90000.0f), minMax.x));
			if (minMax.y >= -90.0f && minMax.y <= 1890.0f)
				ccDrawLine(ccp(MAX(minX, 0.0f), minMax.y), ccp(MIN(maxX, 90000.0f), minMax.y));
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
			ccDrawLine(ccp(m_playbackX, MAX(minY, -90.0f)), ccp(m_playbackX, MIN(maxY, 1890.0f)));
	}
	else {
		m_playbackX = 0.0f;
	}

	// playtest paths: only the points from just left of the screen up to the first one past its right edge
	if (m_playerPoints->count() != 0) {
		glLineWidth(2.0f);
		ccDrawColor4B(50, 255, 50, 255);

		int first = -1;
		int count = 0;
		int index = 0;
		CCObject* pointObj;
		CCARRAY_FOREACH(m_playerPoints, pointObj) {
			NodePoint* point = (NodePoint*)pointObj;
			if (point->getPoint().x > minX - 30.0f) {
				if (first == -1)
					first = index;
				count++;
				if (point->getPoint().x > maxX)
					break;
			}
			index++;
		}
		if (count != 0) {
			CCPoint* points = new CCPoint[count];
			for (int n = first; n < first + count; n++)
				points[n - first] = ((NodePoint*)m_playerPoints->objectAtIndex(n))->getPoint();
			ccDrawPoly(points, count, false);
			CC_SAFE_DELETE_ARRAY(points);
		}

		if (m_player2Points->count() != 0) {
			ccDrawColor4B(50, 255, 255, 255);
			for (unsigned int k = 0; k < m_player2Points->count(); k++) {
				CCArray* segment = (CCArray*)m_player2Points->objectAtIndex(k);
				int first2 = -1;
				int count2 = 0;
				int index2 = 0;
				CCObject* pointObj2;
				CCARRAY_FOREACH(segment, pointObj2) {
					NodePoint* point = (NodePoint*)pointObj2;
					if (point->getPoint().x > minX - 30.0f) {
						if (first2 == -1)
							first2 = index2;
						count2++;
						if (point->getPoint().x > maxX)
							break;
					}
					index2++;
				}
				if (count2 != 0) {
					CCPoint* points2 = new CCPoint[count2];
					for (int n = first2; n < first2 + count2; n++)
						points2[n - first2] = ((NodePoint*)segment->objectAtIndex(n))->getPoint();
					ccDrawPoly(points2, count2, false);
					CC_SAFE_DELETE_ARRAY(points2);
				}
			}
		}
	}

	// center line of the screen ("0036"), not while playtesting
	if (m_levelEditorLayer->getPlayerState() != 1 && GameManager::sharedState()->getGameVariable("0036")) {
		CCPoint center = m_levelEditorLayer->getGameLayer()->convertToNodeSpace(ccp(winSize.width * 0.5f, winSize.height * 0.5f));
		ccDrawColor4B(50, 50, 50, 50);
		glLineWidth(2.0f);
		ccDrawLine(ccp(center.x, MAX(minY, -90.0f)), ccp(center.x, MIN(maxY, 1890.0f)));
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
				ccDrawLine(ccp(MAX(minX, 0.0f), minPortalY), ccp(MIN(maxX, 90000.0f), minPortalY));
			ccDrawLine(ccp(MAX(minX, 0.0f), maxPortalY), ccp(MIN(maxX, 90000.0f), maxPortalY));
		}
	}
	glLineWidth(1.0f);
}
