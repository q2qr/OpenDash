#include "HardStreak.h"
#include "PointNode.h"
USING_NS_CC;

// inlined into HardStreak::create (0x2e8940)
HardStreak::HardStreak()
{
	m_pointArray = nullptr;
	m_strokeScale = 1.0f;
	m_strokeScaleMod = 1.0f;
	m_disableDual = false;
}

// @0x2e8840
HardStreak::~HardStreak()
{
	CC_SAFE_RELEASE(m_pointArray);
}

// @0x2e8940
HardStreak* HardStreak::create()
{
	HardStreak* ret = new HardStreak();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// @0x2e9880
bool HardStreak::init()
{
	if (!CCDrawNode::init())
		return false;
	m_pointArray = CCArray::create();
	m_pointArray->retain();
	firstSetup();
	return true;
}

// @0x2e97e0
void HardStreak::firstSetup()
{
	addPoint(CCPointZero);
	m_endPoint = ccp(10.0f, 10.0f);
	updateStroke(0.0f);
	visit();
	reset();
}

// @0x2e9780
void HardStreak::addPoint(CCPoint point)
{
	m_pointArray->addObject(PointNode::create(point));
}

// @0x2e8af0
void HardStreak::clearBehindXPos(float x)
{
	// drops the oldest point while the next one is already behind x
	while (m_pointArray->count() > 1) {
		CCPoint next = static_cast<PointNode*>(m_pointArray->objectAtIndex(1))->getPoint();
		if (!(x > next.x))
			return;
		m_pointArray->removeObjectAtIndex(0, true);
	}
}

// @0x2e8a10
void HardStreak::reset()
{
	clear();
	m_pointArray->removeAllObjects();
}

// @0x2e8a50
void HardStreak::stopStroke()
{
	reset();
	unschedule(schedule_selector(HardStreak::updateStroke));
}

// @0x2e8aa0
void HardStreak::resumeStroke()
{
	unschedule(schedule_selector(HardStreak::updateStroke));
	schedule(schedule_selector(HardStreak::updateStroke));
}

// @0x2e8b90
double HardStreak::normalizeAngle(double angle)
{
	if (angle > 360.0)
		return angle - 360.0;
	if (0.0 > angle)
		return angle + 360.0;
	return angle;
}

// @0x2e8bf0
CCPoint HardStreak::quadCornerOffset(CCPoint from, CCPoint to, float width)
{
	if (1.0f > width)
		return CCPointZero;
	double angle = normalizeAngle(atan2((double)(to.y - from.y), (double)(to.x - from.x)) * 180.0 / M_PI + 90.0);
	double rad = angle * M_PI / 180.0;
	double half = width * 0.5f;
	return CCPoint((float)(cos(rad) * half), (float)(sin(rad) * half));
}

// @0x2e8d60
void HardStreak::updateStroke(float dt)
{
	clear();
	if (m_pointArray->count() == 0)
		return;
	if (!getOpacity())
		return;

	// pass 0 draws the coloured outer stroke, pass 1 the thinner white core
	int passes = m_disableDual ? 1 : 2;
	for (int pass = 0; pass < passes; pass++) {
		for (unsigned int i = 1; i - 1 < m_pointArray->count(); i++) {
			unsigned int idx = i - 1;
			CCPoint p0 = static_cast<PointNode*>(m_pointArray->objectAtIndex(idx))->getPoint();
			CCPoint p1;
			bool lastSegment = !(m_pointArray->count() - 1 > idx);
			if (!lastSegment)
				p1 = static_cast<PointNode*>(m_pointArray->objectAtIndex(i))->getPoint();
			else
				p1 = m_endPoint; // the last segment runs to the player
			CCPoint quad[4];

			float width;
			if (pass == 0)
				width = 6.0f * m_strokeScale * m_strokeScaleMod;
			else
				width = (m_strokeScale + m_strokeScale) * m_strokeScaleMod;
			CCPoint off = quadCornerOffset(p0, p1, width);
			float ax = fabsf(off.x);
			float t = tanf(asinf(ax / (width * 0.5f)));
			float bx = fabsf(off.x * t);

			bool isEnd = false;
			if (lastSegment && pass == 0) {
				if (fabsf(ccpDistance(p0, p1)) > 10.0f) {
					p1.x -= 4.0f;
					float dy = fabsf(t * 4.0f);
					if (p1.y > p0.y)
						p1.y -= dy;
					else
						p1.y = dy + p1.y;
				}
				isEnd = true;
			}

			CCPoint a = p0;
			CCPoint b = p1;
			a.x -= ax;
			b.x += ax;
			if (pass != 0) {
				p0.x += ax;
				p1.x -= ax;
			}
			if (b.y > a.y) {
				a.y -= bx;
				b.y += bx;
				if (pass != 0) {
					p0.y += bx;
					p1.y -= bx;
				}
				quad[0] = a - off;
				quad[1] = p0 + off;
				quad[2] = isEnd ? p1 + off : b + off;
				quad[3] = p1 - off;
			} else {
				a.y += bx;
				b.y -= bx;
				if (pass != 0) {
					p0.y -= bx;
					p1.y = bx + p1.y;
				}
				quad[0] = p0 - off;
				quad[1] = a + off;
				quad[2] = p1 + off;
				quad[3] = (isEnd ? p1 : b) - off;
			}

			ccColor4F fill;
			if (pass == 0) {
				const ccColor3B& color = getColor();
				fill = ccc4f(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, getOpacity() / 255.0f);
			} else {
				fill = ccc4f(1.0f, 1.0f, 1.0f, getOpacity() / 255.0f * 0.65f);
			}
			ccColor4F border = ccc4f(0.0f, 0.0f, 0.0f, 0.0f);
			drawPolygon(quad, 4, fill, 0.0f, border);
		}
	}
}
