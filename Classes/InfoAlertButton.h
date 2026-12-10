#ifndef _INFO_ALERT_BUTTON_H_
#define _INFO_ALERT_BUTTON_H_

#include "cocos2d.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"

// size 0x130 (2.011): an "i" button that opens an FLAlertLayer with its title and text
class InfoAlertButton : public CCMenuItemSpriteExtra {
public:
	static InfoAlertButton* create(std::string title, std::string description, float scale);
	bool init(std::string title, std::string description, float scale);

	virtual void activate();

	std::string m_title; // 0x128
	std::string m_description; // 0x12c
};

#endif
