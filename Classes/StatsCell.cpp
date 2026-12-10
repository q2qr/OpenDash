#include "StatsCell.h"
#include <string>
USING_NS_CC;

StatsCell::StatsCell(const char* identifier, float width, float height)
	: TableViewCell(identifier, width, height)
{
	init();
}

bool StatsCell::init()
{
	return true;
}

void StatsCell::draw()
{
	CCSize size(m_width, m_height);

	ccDrawColor4B(0, 0, 0, 75);
	glLineWidth(2.0f);

	ccDrawLine(ccp(1.0f, size.height), ccp(size.width - 1.0f, size.height));
	ccDrawLine(ccp(1.0f, 0.0f), ccp(size.width - 1.0f, 0.0f));
}

const char* StatsCell::getTitleFromKey(const char* key)
{
	if (std::string(key) == "1")
		return "Total Jumps:";
	if (std::string(key) == "2")
		return "Total Attempts:";
	if (std::string(key) == "3")
		return "Completed Levels:";
	if (std::string(key) == "4")
		return "Completed Online Levels:";
	if (std::string(key) == "5")
		return "Completed Demon Levels:";
	if (std::string(key) == "6")
		return "Collected Stars:";
	if (std::string(key) == "8")
		return "Collected Secret Coins:";
	if (std::string(key) == "12")
		return "Collected User Coins:";

	if (std::string(key) == "7")
		return "Completed Map Packs:";
	if (std::string(key) == "9")
		return "Players destroyed:";
	if (std::string(key) == "10")
		return "Liked/Disliked Levels:";
	if (std::string(key) == "11")
		return "Rated Levels:";
	return key;
}

void StatsCell::loadFromObject(StatsObject* object)
{
	m_backgroundLayer->setOpacity(255);
	m_mainLayer->removeAllChildrenWithCleanup(true);

	const char* key = object->getKey();
	int value = object->getValue();

	CCLabelBMFont* title = CCLabelBMFont::create(getTitleFromKey(key), "goldFont.fnt");
	m_mainLayer->addChild(title);
	if (title->getContentSize().width > 200.0f)
		title->setScale(MIN(1.0f, 200.0f / title->getContentSize().width));

	CCLabelBMFont* valueLabel = CCLabelBMFont::create(CCString::createWithFormat("%i", value)->getCString(), "goldFont.fnt");
	m_mainLayer->addChild(valueLabel);
	if (valueLabel->getContentSize().width > 100.0f)
		valueLabel->setScale(MIN(1.0f, 100.0f / valueLabel->getContentSize().width));

	title->setScale(MIN(title->getScale(), 0.7f));
	valueLabel->setScale(MIN(valueLabel->getScale(), 0.7f));

	title->setAnchorPoint(ccp(0.0f, 0.5f));
	valueLabel->setAnchorPoint(ccp(1.0f, 0.5f));

	title->setPosition(ccp(20.0f, m_height * 0.5f - 1.0f));
	valueLabel->setPosition(ccp(330.0f, m_height * 0.5f - 1.0f));
}

void StatsCell::updateBGColor(int index)
{
	if (index & 1)
		m_backgroundLayer->setColor(ccc3(194, 114, 62));
	else
		m_backgroundLayer->setColor(ccc3(161, 88, 44));
}
