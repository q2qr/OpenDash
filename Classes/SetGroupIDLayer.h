#ifndef _SET_GROUP_ID_LAYER_H_
#define _SET_GROUP_ID_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class GameObject;

// 1.93: size 0x1cc (operator new in SetGroupIDLayer::create @0x300bb0; ctor inlined there)
class SetGroupIDLayer : public FLAlertLayer {
public:
	SetGroupIDLayer();
	virtual ~SetGroupIDLayer();
	static SetGroupIDLayer* create(GameObject* object, cocos2d::CCArray* objects);
	bool init(GameObject* object, cocos2d::CCArray* objects);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onDown(cocos2d::CCObject* sender);
	void onUp(cocos2d::CCObject* sender);
	void updateGroupID();
	void updateLabel();

	GameObject* m_object; // 0x1bc (not retained)
	cocos2d::CCArray* m_objects; // 0x1c0 (retained; only set when m_object is NULL)
	cocos2d::CCLabelBMFont* m_groupIDLabel; // 0x1c4
	int m_groupID; // 0x1c8 (-1: the selection has mixed groups)
};

#endif
