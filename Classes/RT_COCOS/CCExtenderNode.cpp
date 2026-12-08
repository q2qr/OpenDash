#include "CCExtenderNode.h"
USING_NS_CC;

void CCExtenderNode::setOpacity(unsigned int opacity)
{
	CCArray* children = getChildren();
	for (unsigned int i = 0; i < children->count(); i++)
		static_cast<CCNodeRGBA*>(children->objectAtIndex(i))->setOpacity(opacity);
}
