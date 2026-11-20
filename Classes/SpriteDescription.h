#ifndef __SPRITEDESCRIPTION_H__
#define __SPRITEDESCRIPTION_H__

#include "cocos2d.h"

// size 0x2c; filled by SpriteDescription::getTransformValues, passed by value to CCPartAnimSprite::transformSprite
struct frameValues {
	cocos2d::CCPoint position; // 0x0
	cocos2d::CCPoint scale; // 0x8
	cocos2d::CCPoint flipped; // 0x10
	float rotation; // 0x18
	int zValue; // 0x1c
	int tag; // 0x20
	bool usesCustomTag; // 0x24
	cocos2d::CCSpriteFrame* texture; // 0x28
};

// size 0x44 (operator new(0x44) in createDescription)
class SpriteDescription : public cocos2d::CCObject {
public:
	SpriteDescription();
	virtual ~SpriteDescription();

	static SpriteDescription* createDescription(DS_Dictionary* dict);
	static SpriteDescription* createDescription(cocos2d::CCDictionary* dict);

	bool initDescription(DS_Dictionary* dict);
	bool initDescription(cocos2d::CCDictionary* dict);
	void getTransformValues(frameValues* values);

	cocos2d::CCPoint m_position; // 0x18
	cocos2d::CCPoint m_scale; // 0x20
	cocos2d::CCPoint m_flipped; // 0x28
	float m_rotation; // 0x30
	int m_zValue; // 0x34
	int m_tag; // 0x38
	bool m_usesCustomTag; // 0x3c
	cocos2d::CCSpriteFrame* m_texture; // 0x40
};

#endif // __SPRITEDESCRIPTION_H__
