#ifndef __GeometryDash__GameObject__
#define __GeometryDash__GameObject__

#include "cocos2d.h"
#include <stdio.h>

// values as set by the 1.3 GameObject::customSetup (0x14ea74, jump table 0x39a498 for keys 5-84); the object keys
// that get each value are listed
enum GameObjectType : int32_t {
	None = 0, // default (keys without a case whose frame has no "edit_e")
	Hazard = 2, // keys 8, 9, 39, 61
	InvertGravityPortal = 3, // key 11
	NormalGravityPortal = 4, // key 10
	ShipPortal = 5, // key 13
	CubePortal = 6, // key 12
	Decoration = 7, // keys 5, 15-21, 38, 41, 44, 48, 49, 73, 80 and every "edit_e" frame
	unk8 = 8, // keys 37, 50-54, 60
	YellowPad = 9, // key 35 (bump_01_001.png)
	GravityPad = 10, // key 67 (gravbump_01_001.png)
	YellowRing = 11, // key 36 (ring_01_001.png)
	GravityRing = 12, // key 84 (gravring_01_001.png)
	unk13 = 13, // key 45 (portal_05_front_001.png)
	unk14 = 14, // key 46 (portal_06_front_001.png)
	unk15 = 15 // key 47 (portal_07_front_001.png)
};

/**
 @brief  Represents an object in a level
 */
// 1.3: sizeof == 0x32c and the base class is CCSprite (GameObject::create @0x14f590: operator new(0x32c), memset to 0,
// CCSprite::CCSprite(), then the GameObject vtables; the GameObject vtable continues straight from CCSprite's).
// There is no user-provided constructor: `new GameObject()` value-initializes, like the memset.
// Offsets below are the 1.3 ARM offsets (cocos2d-x 2.0.1 base classes).
class GameObject : public cocos2d::CCSprite {
public:
	virtual ~GameObject();
	static GameObject* objectFromString(std::string objString);
	static GameObject* create(const char* spriteName);
	static GameObject* createObject(const char* frame);
	bool init(const char* spriteName);

	virtual void update(float dt);
	virtual void setScaleX(float scaleX);
	virtual void setScaleY(float scaleY);
	virtual void setScale(float scale);
	virtual void setPosition(cocos2d::CCPoint const &position);
	virtual void setVisible(bool visible);
	virtual void setRotation(float rotation);
	virtual void setOpacity(GLubyte opacity);

	void addGlow();
	void removeGlow();
	const char* getBallFrame(int idx);
	void customScaleMod(const char* frame);
	void customSetup();
	void updateState();
	cocos2d::CCParticleSystemQuad* createAndAddParticle(int objType, char const* file, int zOrder, cocos2d::tCCPositionType positionType);
	void setObjectColor(cocos2d::ccColor3B color);

	// 1.3 vtable order after CCSprite's: resetObject 0x1b8 ... powerOffObject 0x1f0
	virtual void resetObject();
	virtual void triggerObject();
	virtual void activateObject();
	virtual void deactivateObject();
	virtual cocos2d::CCRect getObjectRect();
	virtual cocos2d::CCRect getObjectRect(float scaleModX, float scaleModY);
	virtual cocos2d::CCPoint getRealPosition();
	virtual void setStartPos(cocos2d::CCPoint position);
	virtual std::string getSaveString();
	virtual void setFlipX(bool flipX);
	virtual void setFlipY(bool flipY);
	virtual void calculateSpawnXPos();
	virtual void triggerActivated();
	virtual void powerOnObject();
	virtual void powerOffObject();

	cocos2d::CCSprite* m_glowSprite; // 0x26c
	bool unk_0x1c8; // 0x270 (triggerObject only runs when set)
	bool unk_0x1c9; // 0x271 (activateObject registers the object as a state object when set)
	bool m_poweredOn; // 0x272
	float unk_0x1d4; // 0x274 (object width used by getObjectRect)
	float unk_0x1d8; // 0x278 (object height used by getObjectRect)
	bool m_isActive; // 0x27c (1.3 has no getter)
	bool m_hasGlow; // 0x27d
	cocos2d::CCParticleSystemQuad* m_particleSystem; // 0x280
	std::string m_particleString; // 0x284
	bool m_particleAdded; // 0x288
	cocos2d::CCPoint unk_0x1ec; // 0x28c (particle offset)
	CC_SYNTHESIZE_READONLY(bool, m_isRotated, IsRotated); // 0x2ac
	CC_SYNTHESIZE(float, m_scaleModX, ScaleModX); // 0x2b0
	CC_SYNTHESIZE(float, m_scaleModY, ScaleModY); // 0x2b4
	CC_SYNTHESIZE(int, m_ID, M_ID); // 0x2b8
	CC_SYNTHESIZE_READONLY(GameObjectType, m_type, Type); // 0x2bc
	CC_SYNTHESIZE(int, m_sectionIdx, SectionIdx); // 0x2c0
	CC_SYNTHESIZE_READONLY(bool, m_shouldSpawn, ShouldSpawn); // 0x2c4
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_startPos, StartPos); // 0x2c8
	CC_SYNTHESIZE_READONLY(std::string, m_frame, Frame); // 0x2e8
	CC_SYNTHESIZE_READONLY(bool, m_blendAdditive, BlendAdditive); // 0x2ec
	CC_SYNTHESIZE_READONLY(bool, m_usePlayerColor, UsePlayerColor); // 0x2ed
	CC_SYNTHESIZE_READONLY(bool, m_usePlayerColor2, UsePlayerColor2); // 0x2ee
	CC_SYNTHESIZE_READONLY(bool, m_isDisabled, IsDisabled); // 0x2ef
	CC_SYNTHESIZE(bool, m_useAudioScale, UseAudioScale); // 0x2f0
	CC_SYNTHESIZE(float, m_startRotation, StartRotation); // 0x2f4
	CC_SYNTHESIZE(float, m_startScaleX, StartScaleX); // 0x2f8
	CC_SYNTHESIZE(float, m_startScaleY, StartScaleY); // 0x2fc
	CC_SYNTHESIZE(bool, m_shouldHide, ShouldHide); // 0x300
	CC_SYNTHESIZE_READONLY(float, m_spawnXPos, SpawnXPos); // 0x304
	CC_SYNTHESIZE_READONLY(bool, m_isInvisible, IsInvisible); // 0x308
	CC_SYNTHESIZE(float, m_enterAngle, EnterAngle); // 0x30c
	CC_SYNTHESIZE(int, m_enterEffect, EnterEffect); // 0x310
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_tintColor, TintColor); // 0x314
	CC_SYNTHESIZE(float, m_tintDuration, TintDuration); // 0x318
	CC_SYNTHESIZE(int, m_objectKey, ObjectKey); // 0x31c
	CC_SYNTHESIZE(bool, m_dontTransform, DontTransform); // 0x320
	CC_SYNTHESIZE_READONLY(bool, m_hasBeenActivated, HasBeenActivated); // 0x321
	CC_SYNTHESIZE(bool, m_stateVar, StateVar); // 0x322
	CC_SYNTHESIZE(int, m_objectZ, ObjectZ); // 0x324
	CC_SYNTHESIZE(cocos2d::CCNode*, m_objectParent, ObjectParent); // 0x328
};

#endif
