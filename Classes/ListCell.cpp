#include "ListCell.h"
USING_NS_CC;

ListCell::ListCell(const char* identifier, float width, float height) : CCTableViewCell(identifier, width, height)
{
	init();
}

bool ListCell::init()
{
	return true;
}

void ListCell::draw()
{
	CCSize size = CCSize(m_width, m_height);
	ccDrawColor4B(m_lineColor.r, m_lineColor.g, m_lineColor.b, m_lineColor.a);
	glLineWidth(2.0f);
	ccDrawLine(CCPoint(1.0f, size.height), CCPoint(size.width - 1.0f, size.height));
}

void ListCell::loadFromObject(CCObject* object, int p1, int p2, int p3)
{
}

void ListCell::updateBGColor(int index)
{
}
