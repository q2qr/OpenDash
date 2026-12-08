#ifndef _SET_ID_LAYER_H_
#define _SET_ID_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class GameObject;

// 1.93: size 0x1c4
class SetIDLayer : public FLAlertLayer {
public:
	SetIDLayer();
	virtual ~SetIDLayer();
	static SetIDLayer* create(GameObject* object);
	bool init(GameObject* object);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onDown(cocos2d::CCObject* sender);
	void onUp(cocos2d::CCObject* sender);
	void updateID();

	cocos2d::CCLabelBMFont* m_idLabel; // 0x1bc
	GameObject* m_object; // 0x1c0 (not retained)
};

#endif
