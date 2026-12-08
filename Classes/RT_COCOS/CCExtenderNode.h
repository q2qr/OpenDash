#ifndef __CCEXTENDERNODE_H__
#define __CCEXTENDERNODE_H__

#include "cocos2d.h"

// no vtable, typeinfo or callers in the binary; only setOpacity is exported
class CCExtenderNode : public cocos2d::CCNode {
public:
	void setOpacity(unsigned int opacity);
};

#endif
