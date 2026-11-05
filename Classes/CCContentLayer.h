#ifndef __CC_CONTENT_LAYER_H__
#define __CC_CONTENT_LAYER_H__

#include "cocos2d.h"

// RobTop's global CCContentLayer: content layer of CCScrollLayerExt
class CCContentLayer : public cocos2d::CCLayerColor {
public:
	static CCContentLayer* create(const cocos2d::ccColor4B& color, float width, float height);
	virtual void setPosition(const cocos2d::CCPoint& pos);
};

#endif /* __CC_CONTENT_LAYER_H__ */
