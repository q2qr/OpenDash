#include "OBB2D.h"
USING_NS_CC;

// 0x1aacd0
OBB2D::~OBB2D()
{
}

// 0x1ab4d0
OBB2D* OBB2D::create(CCPoint center, float width, float height, float angle)
{
	OBB2D* ret = new OBB2D();
	if (ret->init(center, width, height, angle)) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x1ab450
bool OBB2D::init(CCPoint center, float width, float height, float angle)
{
	if (!CCNode::init())
		return false;
	calculateWithCenter(center, width, height, angle);
	return true;
}

// 0x1ab110
void OBB2D::calculateWithCenter(CCPoint center, float width, float height, float angle)
{
	m_center = center;
	float s = (float)sin(angle);
	float c = (float)cos(angle);
	CCPoint x = CCPoint(c, s);
	CCPoint y = CCPoint(-s, c);
	x = x * (width * 0.5f);
	y = y * (height * 0.5f);
	m_corners[0] = center - x - y;
	m_corners[1] = center + x - y;
	m_corners[2] = center + x + y;
	m_corners[3] = center - x + y;
	computeAxes();
	orderCorners();
}

// 0x1aad50
void OBB2D::computeAxes()
{
	m_axis[0] = m_corners[1] - m_corners[0];
	m_axis[1] = m_corners[3] - m_corners[0];
	for (int i = 0; i < 2; i++) {
		m_axis[i] = m_axis[i] * (1.f / (m_axis[i].x * m_axis[i].x + m_axis[i].y * m_axis[i].y));
		m_origin[i] = m_corners[0].x * m_axis[i].x + m_corners[0].y * m_axis[i].y;
	}
}

// 0x1aae70
void OBB2D::orderCorners()
{
	// two highest corners (ties on y: the one with the smaller x)
	CCPoint top1, top2;
	top1 = top2 = m_corners[0];
	for (int i = 0; i < 4; i++) {
		CCPoint& p = m_corners[i];
		if (p.y > top1.y) {
			top2 = top1;
			top1 = p;
		} else if (p.y > top2.y || (p.y == top2.y && top2.x > p.x)) {
			top2 = p;
		}
	}
	if (top1.x > top2.x) {
		m_orderedCorners[0] = top2;
		m_orderedCorners[1] = top1;
	} else {
		m_orderedCorners[0] = top1;
		m_orderedCorners[1] = top2;
	}

	// two lowest corners (ties on y: the one with the larger x)
	CCPoint bot1, bot2;
	bot1 = bot2 = m_corners[0];
	for (int i = 0; i < 4; i++) {
		CCPoint& p = m_corners[i];
		if (bot1.y > p.y) {
			bot2 = bot1;
			bot1 = p;
		} else if (bot2.y > p.y || (p.y == bot2.y && p.x > bot2.x)) {
			bot2 = p;
		}
	}
	if (bot1.x > bot2.x) {
		m_orderedCorners[2] = bot1;
		m_orderedCorners[3] = bot2;
	} else {
		m_orderedCorners[2] = bot2;
		m_orderedCorners[3] = bot1;
	}
}

// 0x1ab6d0
bool OBB2D::overlaps(OBB2D* other)
{
	return overlaps1Way(other) && other->overlaps1Way(this);
}

// 0x1ab5f0
bool OBB2D::overlaps1Way(OBB2D* other)
{
	for (int a = 0; a < 2; a++) {
		double t = other->m_corners[0].x * m_axis[a].x + other->m_corners[0].y * m_axis[a].y;
		double tMin = t;
		double tMax = t;
		for (int c = 1; c < 4; c++) {
			t = other->m_corners[c].x * m_axis[a].x + other->m_corners[c].y * m_axis[a].y;
			if (tMin > t)
				tMin = t;
			else
				tMax = MAX(tMax, t);
		}
		if (tMin > 1 + m_origin[a] || m_origin[a] > tMax)
			return false;
	}
	return true;
}

// 0x1ab730
CCRect OBB2D::getBoundingRect()
{
	float minX = 0, minY = 0, maxX = 0, maxY = 0;
	for (int i = 0; i < 4; i++) {
		CCPoint p = m_corners[i];
		maxX = MAX(maxX, p.x);
		if (minX > p.x || minX == 0)
			minX = p.x;
		maxY = MAX(maxY, p.y);
		if (minY > p.y || minY == 0)
			minY = p.y;
	}
	return CCRect(minX, minY, maxX - minX, maxY - minY);
}
