
#ifndef __GeometryDash__GameObject__
#define __GeometryDash__GameObject__

#include "cocos2d.h"
#include "RT_COCOS/CCSpritePlus.h"
#include "OBB2D.h"
#include <stdio.h>

// values as set by GameObject::customSetup (0x203b10); the object keys that get each value are listed
enum GameObjectType : int32_t {
	None = 0, // default; also keys 90-96, 146, 147, 204, 206, 207-210, 212, 213, 247-275 (color blocks)
	Hazard = 2, // keys 8, 9, 39, 61, 88, 89, 98, 103, 135, 144, 145, 177-179, 183-188, 205, 216-218, 243, 244
	InvertGravityPortal = 3, // key 11
	NormalGravityPortal = 4, // key 10
	ShipPortal = 5, // key 13
	CubePortal = 6, // key 12
	Decoration = 7,
	unk8 = 8, // keys 37, 50-54, 60, 148, 149
	YellowPad = 9, // key 35
	GravityPad = 10, // key 140 (binary: type 10 is key 140, key 67 is type 11)
	unk11 = 11, // key 67
	unk12 = 12, // key 36
	unk13 = 13, // key 141
	unk14 = 14, // key 84
	unk15 = 15, // key 45
	unk16 = 16, // key 46
	unk17 = 17, // key 47
	unk18 = 18, // key 99
	unk19 = 19, // key 101
	unk20 = 20, // key 111
	unk21 = 21, // keys 200-203, and any object with m_touchTriggered
	unk22 = 22, // key 143
	SecretCoin = 23, // key 142
	unk24 = 24, // key 286
	unk25 = 25, // key 287
	unk26 = 26 // slopes (289, 291, ...) and keys 309, 311, 331, 333, 363, 364, 366, 367
};

/**
 @brief  Represents an object in a level
 */
class GameObject : public CCSpritePlus {
public:
	// inlined in the binary (LevelEditorLayer::getRelativeOffset reads CCSprite+0x14c directly); name is ours
	cocos2d::CCPoint getUnflippedOffsetPositionFromCenter() { return m_obUnflippedOffsetPositionFromCenter; }
	GameObject();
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
	void addColorSprite();
	void removeGlow();
	void disableObject();
	const char* getBallFrame(int idx);
	void customScaleMod(const char* frame);
	void customSetup();
	void updateState();
	void destroyObject();
	void playShineEffect();
	void reorderColorSprite();
	void setupCoinAnimation();
	cocos2d::CCRepeatForever* createRotateAction(float angle);
	void setMyAction(cocos2d::CCAction* action);
	cocos2d::CCParticleSystemQuad* createAndAddParticle(int objType, char const* file, int zOrder, cocos2d::tCCPositionType positionType);

	void setGlowOpacity(GLubyte opacity);
	void setGlowColor(cocos2d::ccColor3B color);
	void setObjectColor(cocos2d::ccColor3B color);
	void setChildColor(cocos2d::ccColor3B color);
	void selectObject(cocos2d::ccColor3B color);
	void deselectObject();

	virtual void setFlipX(bool flipX);
	virtual void setFlipY(bool flipY);
	virtual void resetObject();
	virtual void triggerObject();
	virtual void activateObject();
	virtual void deactivateObject();
	virtual cocos2d::CCRect getObjectRect();
	virtual cocos2d::CCRect getObjectRect(float scaleModX, float scaleModY);
	virtual cocos2d::CCRect getObjectRect2(float scaleModX, float scaleModY);
	virtual cocos2d::CCRect getObjectTextureRect();
	virtual cocos2d::CCPoint getRealPosition();
	virtual void setStartPos(cocos2d::CCPoint position);
	virtual void updateStartValues();
	virtual std::string getSaveString();
	virtual void calculateSpawnXPos();
	virtual void triggerActivated();
	virtual void powerOnObject();
	virtual void powerOffObject();
	virtual OBB2D* getOrientedBox();

	void activatedByPlayer(GameObject* player);
	bool hasBeenActivated();
	bool hasBeenActivatedByPlayer(GameObject* player);
	void calculateOrientedBox();
	void updateOrientedBox();
	cocos2d::CCRect getOuterObjectRect();
	bool canRotateFree();
	void determineSlopeDirection();
	bool isFacingDown();
	bool slopeFloorTop();
	bool slopeWallLeft();
	float slopeYPos(GameObject* object);
	float slopeYPos(cocos2d::CCRect rect);
	float slopeYPos(float x);
	static bool isColorObject(const char* frame);

	OBB2D* m_orientedBox; // 0x1c4
	CC_SYNTHESIZE_READONLY(bool, m_isOriented, IsOriented); // 0x1c8
	cocos2d::CCSprite* m_glowSprite; // 0x1cc
	bool unk_0x1d0; // 0x1d0 (triggerObject only runs when set)
	bool unk_0x1d1; // 0x1d1 (activateObject/deactivateObject (un)register the object as a state object)
	cocos2d::CCAction* m_myAction; // 0x1d4
	bool unk_0x1d8; // 0x1d8 (activateObject runs m_myAction when set)
	bool m_poweredOn; // 0x1d9
	float unk_0x1dc; // 0x1dc (object width used by getObjectRect)
	float unk_0x1e0; // 0x1e0 (object height used by getObjectRect)
	CC_SYNTHESIZE_READONLY(bool, m_isActive, IsActive); // 0x1e4
	bool m_hasGlow; // 0x1e5
	bool unk_0x1e6; // 0x1e6 (set by destroyObject, cleared by resetObject)
	cocos2d::CCParticleSystemQuad* m_particleSystem; // 0x1e8
	std::string m_particleString; // 0x1ec
	bool m_particleAdded; // 0x1f0
	cocos2d::CCPoint unk_0x1f4; // 0x1f4 (particle offset)
	cocos2d::CCRect unk_0x1fc; // 0x1fc (cached getObjectTextureRect)
	bool unk_0x20c; // 0x20c (unk_0x1fc dirty)
	cocos2d::CCRect unk_0x210; // 0x210 (cached getObjectRect2)
	CC_SYNTHESIZE(bool, m_objectRectDirty, ObjectRectDirty); // 0x220 (unk_0x210 dirty)
	bool m_orientedBoxDirty; // 0x221
	bool m_hasBeenActivated; // 0x222 (activatedByPlayer: player whose getM_ID() == 1)
	bool m_hasBeenActivatedP2; // 0x223 (activatedByPlayer: any other player)
	CC_SYNTHESIZE_READONLY(bool, m_hasColor, HasColor); // 0x224
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_colorSprite, ColorSprite); // 0x228
	CC_SYNTHESIZE(bool, m_ignoreScreenCheck, IgnoreScreenCheck); // 0x22c
	CC_SYNTHESIZE_READONLY(float, m_radius, Radius); // 0x230
	CC_SYNTHESIZE_READONLY(bool, m_isRotated, IsRotated); // 0x234
	CC_SYNTHESIZE(float, m_scaleModX, ScaleModX); // 0x238
	CC_SYNTHESIZE(float, m_scaleModY, ScaleModY); // 0x23c
	CC_SYNTHESIZE(int, m_ID, M_ID); // 0x240
	CC_SYNTHESIZE(GameObjectType, m_type, Type); // 0x244
	CC_SYNTHESIZE(int, m_sectionIdx, SectionIdx); // 0x248
	CC_SYNTHESIZE_READONLY(bool, m_shouldSpawn, ShouldSpawn); // 0x24c
	CC_SYNTHESIZE(bool, m_touchTriggered, TouchTriggered); // 0x24d
	// getStartPos and getRealPosition both return this
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_startPos, StartPos); // 0x250
	CC_SYNTHESIZE_READONLY(std::string, m_frame, Frame); // 0x258
	CC_SYNTHESIZE_READONLY(bool, m_blendAdditive, BlendAdditive); // 0x25c
	CC_SYNTHESIZE_READONLY(bool, m_usePlayerColor, UsePlayerColor); // 0x25d
	CC_SYNTHESIZE_READONLY(bool, m_usePlayerColor2, UsePlayerColor2); // 0x25e
	CC_SYNTHESIZE(bool, m_isDisabled, IsDisabled); // 0x25f
	CC_SYNTHESIZE(bool, m_useAudioScale, UseAudioScale); // 0x260
	CC_SYNTHESIZE_READONLY(bool, m_isSleeping, IsSleeping); // 0x261
	CC_SYNTHESIZE(float, m_startRotation, StartRotation); // 0x264
	CC_SYNTHESIZE(float, m_startScaleX, StartScaleX); // 0x268
	CC_SYNTHESIZE(float, m_startScaleY, StartScaleY); // 0x26c
	CC_SYNTHESIZE(bool, m_startFlipX, StartFlipX); // 0x270
	CC_SYNTHESIZE(bool, m_startFlipY, StartFlipY); // 0x271
	CC_SYNTHESIZE(bool, m_shouldHide, ShouldHide); // 0x272
	CC_SYNTHESIZE_READONLY(float, m_spawnXPos, SpawnXPos); // 0x274
	CC_SYNTHESIZE_READONLY(bool, m_isInvisible, IsInvisible); // 0x278
	CC_SYNTHESIZE(float, m_enterAngle, EnterAngle); // 0x27c
	CC_SYNTHESIZE(int, m_enterEffect, EnterEffect); // 0x280
	CC_SYNTHESIZE(cocos2d::ccColor3B, m_tintColor, TintColor); // 0x284
	CC_SYNTHESIZE(float, m_tintDuration, TintDuration); // 0x288
	CC_SYNTHESIZE(bool, m_tintGround, TintGround); // 0x28c
	CC_SYNTHESIZE(int, m_objectKey, ObjectKey); // 0x290
	CC_SYNTHESIZE(bool, m_dontTransform, DontTransform); // 0x294
	CC_SYNTHESIZE(bool, m_dontFade, DontFade); // 0x295
	CC_SYNTHESIZE(bool, m_dontFadeTinted, DontFadeTinted); // 0x296
	CC_SYNTHESIZE(bool, m_isTintObject, IsTintObject); // 0x297
	CC_SYNTHESIZE(bool, m_stateVar, StateVar); // 0x298
	CC_SYNTHESIZE(int, m_objectZ, ObjectZ); // 0x29c
	CC_SYNTHESIZE(cocos2d::CCNode*, m_objectParent, ObjectParent); // 0x2a0
	CC_SYNTHESIZE_READONLY(bool, m_customAudioScale, CustomAudioScale); // 0x2a4
	CC_SYNTHESIZE_READONLY(float, m_minAudioScale, MinAudioScale); // 0x2a8
	CC_SYNTHESIZE_READONLY(float, m_maxAudioScale, MaxAudioScale); // 0x2ac
	CC_SYNTHESIZE(int, m_uniqueID, UniqueID); // 0x2b0
	CC_SYNTHESIZE_READONLY(bool, m_invisibleMode, InvisibleMode); // 0x2b4
	CC_SYNTHESIZE_READONLY(bool, m_glowUseBGColor, GlowUseBGColor); // 0x2b5
	CC_SYNTHESIZE_READONLY(bool, m_useBGColor, UseBGColor); // 0x2b6
	CC_SYNTHESIZE_READONLY(bool, m_useSpecialLight, UseSpecialLight); // 0x2b7
	CC_SYNTHESIZE_READONLY(bool, m_glowUseReverseColor, GlowUseReverseColor); // 0x2b8 (only the ctor writes it)
	CC_SYNTHESIZE_READONLY(bool, m_isColorObject, IsColorObject); // 0x2b9
	CC_SYNTHESIZE(float, m_opacityMod, OpacityMod); // 0x2bc
	CC_SYNTHESIZE(float, m_glowOpacityMod, GlowOpacityMod); // 0x2c0
	CC_SYNTHESIZE(bool, m_dontShow, DontShow); // 0x2c4
	CC_SYNTHESIZE_READONLY(bool, m_upSlope, UpSlope); // 0x2c5
	CC_SYNTHESIZE_READONLY(int, m_slopeType, SlopeType); // 0x2c8 (0-7, set by determineSlopeDirection)
	CC_SYNTHESIZE_READONLY(float, m_slopeAngle, SlopeAngle); // 0x2cc
	CC_SYNTHESIZE_READONLY(bool, m_damaging, Damaging); // 0x2d0
	CC_SYNTHESIZE(bool, m_editorSelected, EditorSelected); // 0x2d1
	CC_SYNTHESIZE(bool, m_copyPlayerColor1, CopyPlayerColor1); // 0x2d2
	CC_SYNTHESIZE(bool, m_copyPlayerColor2, CopyPlayerColor2); // 0x2d3
	CC_SYNTHESIZE(bool, m_tintObjectsUseBlend, TintObjectsUseBlend); // 0x2d4
	CC_SYNTHESIZE(bool, m_wasSelected, WasSelected); // 0x2d5
	CC_SYNTHESIZE(bool, m_isSelected, IsSelected); // 0x2d6
	CC_SYNTHESIZE(int, m_editorSelectIdx, EditorSelectIdx); // 0x2d8
	CC_SYNTHESIZE(cocos2d::CCPoint, m_storedPosition, StoredPosition); // 0x2dc
};

#endif
