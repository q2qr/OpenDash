#ifndef _CUSTOMIZE_OBJECT_LAYER_H_
#define _CUSTOMIZE_OBJECT_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class GameObject;
class ButtonSprite;

// 1.93: size 0x1c8 (operator new in CustomizeObjectLayer::create @0x2f2a60; ctor inlined there)
class CustomizeObjectLayer : public FLAlertLayer {
public:
	CustomizeObjectLayer();
	virtual ~CustomizeObjectLayer();
	static CustomizeObjectLayer* create(GameObject* object, cocos2d::CCArray* objects);
	bool init(GameObject* object, cocos2d::CCArray* objects);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onSelectColor(cocos2d::CCObject* sender);
	void highlightSelected(ButtonSprite* sprite);

	GameObject* m_object; // 0x1bc (not retained)
	cocos2d::CCArray* m_objects; // 0x1c0 (retained; only set when m_object is NULL)
	cocos2d::CCArray* m_colorButtons; // 0x1c4 (retained; the ButtonSprites)
};

#endif
