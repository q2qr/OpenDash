#ifndef __GeometryDash__GameObject__
#define __GeometryDash__GameObject__

#include "cocos2d.h"
#include "RT_COCOS/CCSpritePlus.h"
#include "OBB2D.h"
#include <stdio.h>
#include <map>
#include <string>

class GJSpriteColor;
class GJEffectManager;
class ColorActionSprite;

// values set by GameObject::customSetup in 2.011 (keys per value from its jump table); names are ours.
// 2.011 dropped 1.93's type 8, so every 1.93 value from 9 up moved down by one.
enum GameObjectType : int32_t {
	None = 0, // default (most blocks and decorations)
	Hazard = 2, // spikes, saws, ... (8, 9, 39, 61, 88, 89, 98, 103, 135, 144, 145, 177-179, 183-188, 205, 216-218, ...)
	InvertGravityPortal = 3, // key 11
	NormalGravityPortal = 4, // key 10
	ShipPortal = 5, // key 13
	CubePortal = 6, // key 12
	Decoration = 7,
	YellowPad = 8, // key 35
	GravityPad = 9, // key 140
	unkKey67 = 10, // key 67
	unkKey36 = 11, // key 36
	unkKey141 = 12, // key 141
	unkKey84 = 13, // key 84
	unkKey45 = 14, // key 45
	unkKey46 = 15, // key 46
	unkKey47 = 16, // key 47
	unkKey99 = 17, // key 99
	unkKey101 = 18, // key 101
	unkKey111 = 19, // key 111
	unkTrigger = 20, // keys 22-33, 56-59, 105, 744, 899-901, 915, 1006, 1007, 1049, 1268 and 200-203
	unkKey143 = 21, // key 143
	SecretCoin = 22, // key 142
	unkKey286 = 23, // key 286
	unkKey287 = 24, // key 287
	Slope = 25, // slopes (289, 291, ...) and 309, 311, 331, 333, 363, 364, 366, 367, 522, 523, 665, 666, 673, 674
	unkKey660 = 26, // key 660
	unkKey745 = 27, // key 745
	unkKey747 = 28, // key 747
	unkKey1022 = 29, // key 1022
	unkKey1275 = 30, // key 1275 (key)
	unkKey1329 = 31 // key 1329 (user coin: setupCoinAnimation uses secretCoin_2)
};

// GameObject::setObjectClass; EffectGameObject::init sets 1. Names are ours.
enum GameObjectClass : int32_t {
	kGameObjectClassDefault = 0,
	kGameObjectClassEffect = 1,
	kGameObjectClassTeleport = 2
};

/**
 @brief  Represents an object in a level (2.011 layout, x86 offsets; size 0x3a4)
 */
class GameObject : public CCSpritePlus {
public:
	// inlined in the binary (LevelEditorLayer::getRelativeOffset reads CCSprite+0x14c directly); name is ours
	cocos2d::CCPoint getUnflippedOffsetPositionFromCenter() { return m_obUnflippedOffsetPositionFromCenter; }
	GameObject();
	virtual ~GameObject();
	static GameObject* objectFromString(std::string objString);
	static GameObject* createWithFrame(const char* frame);
	static GameObject* createWithKey(int key);
	static GameObject* createWithTexture(cocos2d::CCTexture2D* texture);
	bool init(const char* frame);
	void commonSetup();

	// cocos2d overrides
	virtual void update(float dt);
	virtual void setScaleX(float scaleX);
	virtual void setScaleY(float scaleY);
	virtual void setScale(float scale);
	virtual void setPosition(cocos2d::CCPoint const& position);
	virtual void setVisible(bool visible);
	virtual void setRotation(float rotation);
	virtual void setOpacity(GLubyte opacity);
	virtual bool initWithTexture(cocos2d::CCTexture2D* texture);
	virtual void setChildColor(cocos2d::ccColor3B const& color);
	virtual void setFlipX(bool flipX);
	virtual void setFlipY(bool flipY);

	// GameObject virtuals (vtable order)
	virtual void customSetup();
	virtual void resetObject();
	virtual void triggerObject();
	virtual void activateObject();
	virtual void deactivateObject(bool forceHide);
	virtual cocos2d::CCRect& getObjectRect();
	virtual cocos2d::CCRect getObjectRect(float scaleModX, float scaleModY);
	virtual cocos2d::CCRect& getObjectRect2(float scaleModX, float scaleModY);
	virtual cocos2d::CCRect& getObjectTextureRect();
	virtual cocos2d::CCPoint getRealPosition();
	virtual void setStartPos(cocos2d::CCPoint position);
	virtual void updateStartValues();
	virtual void customObjectSetup(std::map<std::string, std::string>* dict);
	virtual std::string getSaveString();
	virtual bool isFlipX();
	virtual bool isFlipY();
	virtual void setRScaleX(float scaleX);
	virtual void setRScaleY(float scaleY);
	virtual void setRScale(float scale);
	virtual float getRScaleX();
	virtual float getRScaleY();
	virtual void calculateSpawnXPos();
	virtual void triggerActivated();
	virtual void powerOnObject();
	virtual void powerOffObject();
	virtual void setObjectColor(cocos2d::ccColor3B const& color);
	virtual OBB2D* getOrientedBox();
	virtual void addToGroup(int group);
	virtual void removeFromGroup(int group);
	virtual float spawnXPosition();

	// creation / sprites
	void addGlow();
	void createGlow(std::string frame);
	std::string getGlowFrame(std::string frame);
	void addColorSprite();
	void removeColorSprite();
	void removeGlow();
	std::string getColorFrame(std::string frame);
	cocos2d::CCSprite* addCustomChild(std::string frame, cocos2d::CCPoint offset, int zOrder);
	cocos2d::CCSprite* addCustomColorChild(std::string frame);
	cocos2d::CCSprite* addCustomBlackChild(std::string frame, float opacity, bool colorChild);
	cocos2d::CCSprite* addInternalChild(cocos2d::CCSprite* parent, std::string frame, cocos2d::CCPoint offset);
	cocos2d::CCSprite* addInternalCustomColorChild(std::string frame, cocos2d::CCPoint offset);
	cocos2d::CCSprite* addInternalGlowChild(std::string frame, cocos2d::CCPoint offset);
	void setupCustomSprites();
	void setupCoinArt();
	void setupCoinAnimation();
	std::string perspectiveFrame(const char* frame, int idx);
	std::string perspectiveColorFrame(const char* frame, int idx);
	void customScaleMod(const char* frame);
	static const char* getBallFrame(int idx); // static: 2.011 PlayLayer::addObject calls it with only idx
	void updateTextObject(std::string text, bool defaultFont);
	void updateCustomScale(float scale);
	void updateSyncedAnimation(float dt);

	// state
	void updateState();
	void destroyObject();
	void playShineEffect();
	cocos2d::CCRepeatForever* createRotateAction(float angle, int direction);
	void setMyAction(cocos2d::CCAction* action);
	cocos2d::CCParticleSystemQuad* createAndAddParticle(int objType, char const* file, int zOrder, cocos2d::tCCPositionType positionType);
	void updateParticleColor(cocos2d::ccColor3B const& color);
	void setGlowOpacity(GLubyte opacity);
	void setGlowColor(cocos2d::ccColor3B const& color);
	void selectObject(cocos2d::ccColor3B color);
	void deselectObject();
	void updateObjectEditorColor();
	cocos2d::ccColor3B editorColorForMode(int mode);
	cocos2d::ccColor3B editorColorForCustomMode(int mode);
	bool ignoreFade();
	bool waitingForActivation();

	// position / rect
	void addToTempOffset(float x, float y);
	void setTempOffset(float x, float y);
	void quickUpdatePosition();
	void updateStartPos();
	float getObjectRadius();
	cocos2d::CCPoint getBoxOffset();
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

	// parents / z
	int getParentMode();
	cocos2d::CCNode* parentForZLayer(int zLayer, bool blend, int parentMode);
	void addMainSpriteToParent(bool reorder);
	void addColorSpriteToParent(bool reorder);
	void reorderColorSprite();
	int getObjectZLayer();
	int getObjectZOrder();

	// groups
	void createGroupContainer(int size);
	int getGroupID(int idx);
	void copyGroups(GameObject* object);
	bool getGroupDisabled();
	void groupWasEnabled();
	void groupWasDisabled();
	void resetGroupDisabled();
	float groupOpacityMod();
	std::string getGroupString();
	void loadGroupsFromString(std::string str);

	// colors (GJSpriteColor)
	void createSpriteColor(int idx);
	GJSpriteColor* getMainColor();
	GJSpriteColor* getSecondaryColor();
	GJSpriteColor* getRelativeSpriteColor(int idx);
	int getMainColorMode();
	int getSecondaryColorMode();
	void setMainColorMode(int mode);
	void setSecondaryColorMode(int mode);
	void setDefaultMainColorMode(int mode);
	void setDefaultSecondaryColorMode(int mode);
	void resetMainColorMode();
	void resetSecondaryColorMode();
	bool canChangeMainColor();
	bool canChangeSecondaryColor();
	bool canChangeCustomColor();
	bool hasSecondaryColor();
	bool isColorObject();
	bool shouldBlendColor(GJSpriteColor* color, bool mainColor);
	void saveActiveColors();
	void setupColorSprite(int mode, bool mainColor);
	cocos2d::ccColor3B const& colorForMode(int mode, bool mainColor);
	cocos2d::ccColor3B const& getActiveColorForMode(int mode, bool mainColor);
	cocos2d::ccColor3B const& groupColor(cocos2d::ccColor3B const& color, bool mainColor);
	float opacityModForMode(int mode, bool mainColor);
	void updateMainColor();
	void updateMainColor(cocos2d::ccColor3B const& color);
	void updateSecondaryColor();
	void updateSecondaryColor(cocos2d::ccColor3B const& color);
	void duplicateColorMode(GameObject* object);
	void duplicateAttributes(GameObject* object);
	void duplicateValues(GameObject* object);

	// key classification
	bool isTrigger();
	bool isSpawnableTrigger();
	bool isColorTrigger();
	bool isSpecialObject();
	bool shouldNotSave();
	bool dontCountTowardsLimit();
	int getColorIndex();

	// non-virtual reference accessors (return the member's address in the binary)
	cocos2d::CCPoint& getLastPosition();
	void setLastPosition(cocos2d::CCPoint const& position);
	int& getSectionIdx();
	void setSectionIdx(int const& idx);
	bool& getDidUpdateLastPosition();
	void setDidUpdateLastPosition(bool const& value);
	bool& getUpdateLastPos();
	void setUpdateLastPos(bool const& value);

	// accessors (CC_SYNTHESIZE: virtual, vtable 0x2e8-0x548, declared in member order)
	cocos2d::ccColor3B unk_0x1c2; // 0x1c2 (result buffer of groupColor / colorForMode / getActiveColorForMode)
	float unk_0x1c8; // 0x1c8 (updateSyncedAnimation: accumulated time)
	float unk_0x1cc; // 0x1cc (updateSyncedAnimation / resetObject sets -1)
	float unk_0x1d0; // 0x1d0 (updateSyncedAnimation)
	float unk_0x1d4; // 0x1d4 (updateSyncedAnimation / resetObject sets 0)
	bool unk_0x1d8; // 0x1d8 (resetObject, customSetup)
	float unk_0x1dc; // 0x1dc (ctor 1.0; updateSyncedAnimation speed)
	bool unk_0x1e0; // 0x1e0 (set by addCustomBlackChild: setObjectColor only recolors children tagged 997)
	bool unk_0x1e1; // 0x1e1 (setObjectColor skips setColor on the object itself when set)
	float unk_0x1e4; // 0x1e4 (addCustomBlackChild's opacity; setOpacity uses it for the children)
	bool m_editorEnabled; // 0x1e8 (commonSetup: GameManager::getEditMode)
	bool m_groupDisabled; // 0x1e9
	CC_SYNTHESIZE(bool, m_lockColorAsChild, LockColorAsChild); // 0x1ea
	CC_SYNTHESIZE_READONLY(int, m_savedMainColorMode, SavedMainColorMode); // 0x1ec
	CC_SYNTHESIZE_READONLY(int, m_savedSecondaryColorMode, SavedSecondaryColorMode); // 0x1f0
	bool m_mainColorHSVEnabled; // 0x1f4 (saveActiveColors: main GJSpriteColor's getEnableHSV)
	bool m_secondaryColorHSVEnabled; // 0x1f5
	float m_tempOffsetX; // 0x1f8
	float m_tempOffsetY; // 0x1fc
	bool unk_0x200; // 0x200 (addToTempOffset/setTempOffset leave the x offset alone when set)
	bool m_isFlipX; // 0x201
	bool m_isFlipY; // 0x202
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_rectOffset, RectOffset); // 0x204 (getBoxOffset: zero means no box offset)
	bool unk_0x20c; // 0x20c (ctor 1; getBoxOffset recomputes unk_0x210 while set)
	cocos2d::CCPoint unk_0x210; // 0x210 (getBoxOffset's cached offset)
	OBB2D* m_orientedBox; // 0x218
	CC_SYNTHESIZE_READONLY(bool, m_isOriented, IsOriented); // 0x21c
	cocos2d::CCSprite* m_glowSprite; // 0x220
	bool unk_0x224; // 0x224 (activateObject/deactivateObject (un)register the object as a state object)
	cocos2d::CCAction* m_myAction; // 0x228
	bool unk_0x22c; // 0x22c (activateObject runs m_myAction when set)
	bool unk_0x22d; // 0x22d (m_myAction runs on the child tagged 1 instead of the object)
	bool m_poweredOn; // 0x22e
	float unk_0x230; // 0x230 (object width used by getObjectRect)
	float unk_0x234; // 0x234 (object height used by getObjectRect)
	bool unk_0x238; // 0x238 (getParentMode returns 4 when set)
	bool m_isActive; // 0x239
	bool unk_0x23a; // 0x23a (set by destroyObject, cleared by resetObject; setOpacity uses 0 then)
	cocos2d::CCParticleSystemQuad* m_particleSystem; // 0x23c
	std::string m_particleString; // 0x240
	bool m_particleAdded; // 0x244
	bool unk_0x245; // 0x245 (particle follows the object color)
	cocos2d::CCPoint unk_0x248; // 0x248 (particle offset)
	cocos2d::CCRect unk_0x250; // 0x250 (cached getObjectTextureRect)
	bool unk_0x260; // 0x260 (unk_0x250 dirty)
	CC_SYNTHESIZE(float, m_fadeInPosOffset, FadeInPosOffset); // 0x264
	cocos2d::CCRect unk_0x268; // 0x268 (cached getObjectRect2)
	CC_SYNTHESIZE(bool, m_objectRectDirty, ObjectRectDirty); // 0x278 (unk_0x268 dirty)
	CC_SYNTHESIZE(bool, m_orientedRectDirty, OrientedRectDirty); // 0x279
	bool m_hasBeenActivated; // 0x27a (activatedByPlayer: player 1)
	bool m_hasBeenActivatedP2; // 0x27b (activatedByPlayer: any other player)
	bool unk_0x27c; // 0x27c (the color sprite does not follow position/scale/rotation when set)
	bool unk_0x27e; // 0x27e (shouldBlendColor treats the mode as 0 when set)
	CC_SYNTHESIZE_READONLY(bool, m_mainColorBlack, MainColorBlack); // 0x27f
	CC_SYNTHESIZE_READONLY(bool, m_secondaryColorBlack, SecondaryColorBlack); // 0x280
	CC_SYNTHESIZE_READONLY(bool, m_mainBlend, MainBlend); // 0x281
	CC_SYNTHESIZE_READONLY(bool, m_secondaryBlend, SecondaryBlend); // 0x282
	CC_SYNTHESIZE(bool, m_hasCustomChildren, HasCustomChildren); // 0x283
	CC_SYNTHESIZE_READONLY(bool, m_isAnimated, IsAnimated); // 0x284
	CC_SYNTHESIZE_READONLY(cocos2d::CCSprite*, m_colorSprite, ColorSprite); // 0x288
	CC_SYNTHESIZE(bool, m_ignoreScreenCheck, IgnoreScreenCheck); // 0x28c
	CC_SYNTHESIZE_READONLY(float, m_radius, Radius); // 0x290
	CC_SYNTHESIZE_READONLY(bool, m_isRotated, IsRotated); // 0x294
	CC_SYNTHESIZE(float, m_scaleModX, ScaleModX); // 0x298
	CC_SYNTHESIZE(float, m_scaleModY, ScaleModY); // 0x29c
	CC_SYNTHESIZE(int, m_ID, M_ID); // 0x2a0
	CC_SYNTHESIZE(GameObjectType, m_type, Type); // 0x2a4
	int m_sectionIdx; // 0x2a8
	CC_SYNTHESIZE(bool, m_touchTriggered, TouchTriggered); // 0x2ac
	CC_SYNTHESIZE(bool, m_spawnedByTrigger, SpawnedByTrigger); // 0x2ad
	// getStartPos and getRealPosition (plus the temp offset) both read this
	CC_SYNTHESIZE_READONLY(cocos2d::CCPoint, m_startPos, StartPos); // 0x2b0
	CC_SYNTHESIZE_READONLY(std::string, m_frame, Frame); // 0x2b8
	CC_SYNTHESIZE(bool, m_useAudioScale, UseAudioScale); // 0x2bc
	bool m_isSleeping; // 0x2bd (set by destroyObject; activateObject does nothing while set)
	CC_SYNTHESIZE(float, m_startRotation, StartRotation); // 0x2c0
	CC_SYNTHESIZE(float, m_startScaleX, StartScaleX); // 0x2c4
	CC_SYNTHESIZE(float, m_startScaleY, StartScaleY); // 0x2c8
	CC_SYNTHESIZE(bool, m_startFlipX, StartFlipX); // 0x2cc
	CC_SYNTHESIZE(bool, m_startFlipY, StartFlipY); // 0x2cd
	CC_SYNTHESIZE(bool, m_shouldHide, ShouldHide); // 0x2ce
	CC_SYNTHESIZE_READONLY(float, m_spawnXPos, SpawnXPos); // 0x2d0
	CC_SYNTHESIZE_READONLY(bool, m_isInvisible, IsInvisible); // 0x2d4
	CC_SYNTHESIZE(float, m_enterAngle, EnterAngle); // 0x2d8
	CC_SYNTHESIZE(int, m_enterEffect, EnterEffect); // 0x2dc
	CC_SYNTHESIZE(int, m_customColorIdx, CustomColorIdx); // 0x2e0 (ctor 1)
	CC_SYNTHESIZE(float, m_customScale, CustomScale); // 0x2e4 (ctor 1.0)
	CC_SYNTHESIZE(int, m_objectKey, ObjectKey); // 0x2e8
	CC_SYNTHESIZE(bool, m_dontTransform, DontTransform); // 0x2ec
	CC_SYNTHESIZE(bool, m_dontFade, DontFade); // 0x2ed
	CC_SYNTHESIZE(bool, m_dontApplyEffect, DontApplyEffect); // 0x2ee
	CC_SYNTHESIZE(bool, m_dontApplyFade, DontApplyFade); // 0x2ef
	CC_SYNTHESIZE(bool, m_dontFadeTinted, DontFadeTinted); // 0x2f0
	CC_SYNTHESIZE(bool, m_isTintObject, IsTintObject); // 0x2f1
	CC_SYNTHESIZE_READONLY(bool, m_isDetailColorObject, IsDetailColorObject); // 0x2f2
	CC_SYNTHESIZE(bool, m_customDontFade, CustomDontFade); // 0x2f3
	CC_SYNTHESIZE(bool, m_stateVar, StateVar); // 0x2f4
	CC_SYNTHESIZE(int, m_objectZ, ObjectZ); // 0x2f8
	CC_SYNTHESIZE(bool, m_addToBatch2, AddToBatch2); // 0x2fc
	CC_SYNTHESIZE(bool, m_colorOnTop, ColorOnTop); // 0x2fd
	CC_SYNTHESIZE_READONLY(bool, m_customAudioScale, CustomAudioScale); // 0x2fe
	CC_SYNTHESIZE_READONLY(float, m_minAudioScale, MinAudioScale); // 0x300
	CC_SYNTHESIZE_READONLY(float, m_maxAudioScale, MaxAudioScale); // 0x304
	CC_SYNTHESIZE(int, m_uniqueID, UniqueID); // 0x308
	CC_SYNTHESIZE(int, m_objectID, ObjectID); // 0x30c
	CC_SYNTHESIZE_READONLY(bool, m_invisibleMode, InvisibleMode); // 0x310
	CC_SYNTHESIZE_READONLY(bool, m_glowUseBGColor, GlowUseBGColor); // 0x311
	CC_SYNTHESIZE_READONLY(bool, m_useSpecialLight, UseSpecialLight); // 0x312
	CC_SYNTHESIZE(float, m_glowOpacityMod, GlowOpacityMod); // 0x314
	CC_SYNTHESIZE_READONLY(bool, m_upSlope, UpSlope); // 0x318
	CC_SYNTHESIZE_READONLY(int, m_slopeType, SlopeType); // 0x31c (0-7, set by determineSlopeDirection)
	CC_SYNTHESIZE_READONLY(float, m_slopeAngle, SlopeAngle); // 0x320
	CC_SYNTHESIZE_READONLY(bool, m_damaging, Damaging); // 0x324
	CC_SYNTHESIZE_READONLY(GJSpriteColor*, m_spriteColor01, SpriteColor01); // 0x328 (main color)
	CC_SYNTHESIZE_READONLY(GJSpriteColor*, m_spriteColor02, SpriteColor02); // 0x32c (secondary color)
	CC_SYNTHESIZE_READONLY(bool, m_addedToBlend, AddedToBlend); // 0x330
	CC_SYNTHESIZE(int, m_zLayer, ZLayer); // 0x334 (ctor 5)
	CC_SYNTHESIZE(int, m_customZLayer, CustomZLayer); // 0x338
	CC_SYNTHESIZE(int, m_customObjectZ, CustomObjectZ); // 0x33c
	CC_SYNTHESIZE(std::string, m_textBlockString, TextBlockString); // 0x340
	CC_SYNTHESIZE(bool, m_editorSelected, EditorSelected); // 0x344
	CC_SYNTHESIZE(bool, m_wasSelected, WasSelected); // 0x345
	CC_SYNTHESIZE(bool, m_isSelected, IsSelected); // 0x346
	CC_SYNTHESIZE(int, m_editorSelectIdx, EditorSelectIdx); // 0x348
	CC_SYNTHESIZE(cocos2d::CCPoint, m_storedPosition, StoredPosition); // 0x34c
	CC_SYNTHESIZE(bool, m_needsReorder, NeedsReorder); // 0x354
	CC_SYNTHESIZE(bool, m_needsUpdateColor, NeedsUpdateColor); // 0x355
	CC_SYNTHESIZE(float, m_editorCustomScale, EditorCustomScale); // 0x358 (ctor 1.0)
	CC_SYNTHESIZE(bool, m_isGroupParent, IsGroupParent); // 0x35c
	int* m_groups; // 0x360 (createGroupContainer: new int[10])
	CC_SYNTHESIZE_READONLY(int, m_groupCount, GroupCount); // 0x364
	CC_SYNTHESIZE(int, m_editorLayerID, EditorLayerID); // 0x368
	CC_SYNTHESIZE(int, m_editorLayerID2, EditorLayerID2); // 0x36c
	CC_SYNTHESIZE_READONLY(int, m_groupDisabledCount, GroupDisabledCount); // 0x370
	CC_SYNTHESIZE(bool, m_groupUpdated, GroupUpdated); // 0x374
	CC_SYNTHESIZE(bool, m_useCustomContentSize, UseCustomContentSize); // 0x375
	CC_SYNTHESIZE(bool, m_useCustomEditorHitbox, UseCustomEditorHitbox); // 0x376
	CC_SYNTHESIZE(cocos2d::CCSize, m_customHitBox, CustomHitBox); // 0x378
	cocos2d::CCPoint m_lastPosition; // 0x380
	bool m_didUpdateLastPosition; // 0x388
	bool m_updateLastPos; // 0x389
	CC_SYNTHESIZE(GameObjectClass, m_objectClass, ObjectClass); // 0x38c
	CC_SYNTHESIZE(bool, m_hasSyncedAnimation, HasSyncedAnimation); // 0x390
	CC_SYNTHESIZE_READONLY(bool, m_isTriggerSaved, IsTriggerSaved); // 0x391
	int unk_0x394; // 0x394 (updateSyncedAnimation: current frame)
	ColorActionSprite* m_mainColorSprite; // 0x398 (setupColorSprite: GJEffectManager::getColorSprite)
	ColorActionSprite* m_secondaryColorSprite; // 0x39c
	CC_SYNTHESIZE(GJEffectManager*, m_colorManager, ColorManager); // 0x3a0
};

#endif
