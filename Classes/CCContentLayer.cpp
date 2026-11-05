#include "CCContentLayer.h"
#include "CCTableViewCell.h"
USING_NS_CC;

CCContentLayer* CCContentLayer::create(const ccColor4B& color, float width, float height)
{
	CCContentLayer* pRet = new CCContentLayer();
	if (pRet->initWithColor(color, width, height)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return NULL;
}

void CCContentLayer::setPosition(const CCPoint& pos)
{
	CCNode::setPosition(pos);

	CCArray* children = getChildren();
	if (children) {
		for (unsigned int i = 0; i < children->count(); i++)
			static_cast<CCTableViewCell*>(children->objectAtIndex(i))->updateVisibility();
	}
}
