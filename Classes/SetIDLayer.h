#ifndef _SET_ID_LAYER_H_
#define _SET_ID_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class GameObject;

// size 0x1ac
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

	cocos2d::CCLabelBMFont* m_idLabel; // 0x1a4
	GameObject* m_object; // 0x1a8 (not retained)
};

#endif
