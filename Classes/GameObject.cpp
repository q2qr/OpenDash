#include "GameObject.h"
#include "GameManager.h"
#include "PlayLayer.h"
#include "LevelEditorLayer.h"
#include "GJBaseGameLayer.h"
#include "GJEffectManager.h"
#include "GJSpriteColor.h"
#include "ColorActionSprite.h"
#include "ObjectToolbox.h"
#include "GameToolbox.h"
#include "LevelTools.h"
#include "LevelSettingsObject.h"
#include "EffectGameObject.h"
#include "StartPosObject.h"
#include "RingObject.h"
#include "TeleportPortalObject.h"
#include "AnimatedGameObject.h"
#include "CCCircleWave.h"
USING_NS_CC;

// m_ID counter (.bss)
static int s_objectCount = 0;

// customSetup: last pit_b frame index (.data, initial 1)
static int s_lastPitB = 1;

// file-local helper @0x26b0a0 (no symbol): replaces every occurrence of find with rep
static std::string replaceString(const char* str, const char* find, const char* rep) {
	std::string s = str;
	std::string f = find;
	std::string r = rep;
	size_t pos = 0;
	while ((pos = s.find(f, pos)) != std::string::npos) {
		s.replace(pos, f.length(), r);
		pos += r.length();
	}
	return s;
}

// @0x25b2b0 (everything not listed is zeroed)
GameObject::GameObject() {
	unk_0x1c8 = 0.0f;
	unk_0x1cc = 0.0f;
	unk_0x1d0 = 0.0f;
	unk_0x1d4 = 0.0f;
	unk_0x1d8 = false;
	unk_0x1dc = 1.0f;
	unk_0x1e0 = false;
	unk_0x1e1 = false;
	unk_0x1e4 = 0.0f;
	m_editorEnabled = false;
	m_groupDisabled = false;
	m_lockColorAsChild = false;
	m_savedMainColorMode = 0;
	m_savedSecondaryColorMode = 0;
	m_mainColorHSVEnabled = false;
	m_secondaryColorHSVEnabled = false;
	m_tempOffsetX = 0.0f;
	m_tempOffsetY = 0.0f;
	unk_0x200 = false;
	m_isFlipX = false;
	m_isFlipY = false;
	unk_0x20c = true;
	m_orientedBox = nullptr;
	m_isOriented = false;
	m_glowSprite = nullptr;
	unk_0x224 = false;
	m_myAction = nullptr;
	unk_0x22c = false;
	unk_0x22d = false;
	m_poweredOn = false;
	unk_0x230 = 0.0f;
	unk_0x234 = 0.0f;
	unk_0x238 = false;
	m_isActive = false;
	unk_0x23a = false;
	m_particleSystem = nullptr;
	m_particleAdded = false;
	unk_0x245 = false;
	unk_0x260 = false;
	m_fadeInPosOffset = 0.0f;
	m_objectRectDirty = false;
	m_orientedRectDirty = false;
	m_hasBeenActivated = false;
	m_hasBeenActivatedP2 = false;
	unk_0x27c = false;
	unk_0x27e = false;
	m_mainColorBlack = false;
	m_secondaryColorBlack = false;
	m_mainBlend = false;
	m_secondaryBlend = false;
	m_hasCustomChildren = false;
	m_isAnimated = false;
	m_colorSprite = nullptr;
	m_ignoreScreenCheck = false;
	m_radius = 0.0f;
	m_isRotated = false;
	m_scaleModX = 0.0f;
	m_scaleModY = 0.0f;
	m_ID = 0;
	m_type = None;
	m_sectionIdx = 0;
	m_touchTriggered = false;
	m_spawnedByTrigger = false;
	m_useAudioScale = false;
	m_isSleeping = false;
	m_startRotation = 0.0f;
	m_startScaleX = 0.0f;
	m_startScaleY = 0.0f;
	m_startFlipX = false;
	m_startFlipY = false;
	m_shouldHide = false;
	m_spawnXPos = 0.0f;
	m_isInvisible = false;
	m_enterAngle = 0.0f;
	m_enterEffect = 0;
	m_customColorIdx = 1;
	m_customScale = 1.0f;
	m_objectKey = 0;
	m_dontTransform = false;
	m_dontFade = false;
	m_dontApplyEffect = false;
	m_dontApplyFade = false;
	m_dontFadeTinted = false;
	m_isTintObject = false;
	m_isDetailColorObject = false;
	m_customDontFade = false;
	m_stateVar = false;
	m_objectZ = 0;
	m_addToBatch2 = false;
	m_colorOnTop = false;
	m_customAudioScale = false;
	m_minAudioScale = 0.0f;
	m_maxAudioScale = 0.0f;
	m_uniqueID = 0;
	m_objectID = 0;
	m_invisibleMode = false;
	m_glowUseBGColor = false;
	m_useSpecialLight = false;
	m_glowOpacityMod = 0.0f;
	m_upSlope = false;
	m_slopeType = 0;
	m_slopeAngle = 0.0f;
	m_damaging = false;
	m_spriteColor01 = nullptr;
	m_spriteColor02 = nullptr;
	m_addedToBlend = false;
	m_zLayer = 5;
	m_customZLayer = 0;
	m_customObjectZ = 0;
	m_editorSelected = false;
	m_wasSelected = false;
	m_isSelected = false;
	m_editorSelectIdx = 0;
	m_needsReorder = false;
	m_needsUpdateColor = false;
	m_editorCustomScale = 1.0f;
	m_isGroupParent = false;
	m_groups = nullptr;
	m_groupCount = 0;
	m_editorLayerID = 0;
	m_editorLayerID2 = 0;
	m_groupDisabledCount = 0;
	m_groupUpdated = false;
	m_useCustomContentSize = false;
	m_useCustomEditorHitbox = false;
	m_didUpdateLastPosition = false;
	m_updateLastPos = false;
	m_objectClass = kGameObjectClassDefault;
	m_hasSyncedAnimation = false;
	m_isTriggerSaved = false;
	unk_0x394 = 0;
	m_mainColorSprite = nullptr;
	m_secondaryColorSprite = nullptr;
	m_colorManager = nullptr;
}

// @0x26b1f0
GameObject::~GameObject() {
	CC_SAFE_RELEASE(m_glowSprite);
	CC_SAFE_RELEASE(m_colorSprite);
	CC_SAFE_RELEASE(m_orientedBox);
	CC_SAFE_RELEASE(m_spriteColor01);
	CC_SAFE_RELEASE(m_spriteColor02);
	if (m_groups) delete[] m_groups;
}

// @0x277f40
GameObject* GameObject::createWithFrame(const char* frame) {
	GameObject* obj = new GameObject();
	if (obj->init(frame)) {
		obj->autorelease();
		return obj;
	}
	delete obj;
	return nullptr;
}

// @0x26b3e0
GameObject* GameObject::createWithTexture(CCTexture2D* texture) {
	GameObject* obj = new GameObject();
	if (obj->initWithTexture(texture)) {
		obj->autorelease();
		return obj;
	}
	delete obj;
	return nullptr;
}

// @0x277fe0
GameObject* GameObject::createWithKey(int key) {
	const char* frame = ObjectToolbox::sharedState()->intKeyToFrame(key);
	if (!key || !*frame)
		return nullptr;

	GameObject* obj;
	switch (key) {
	case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 32: case 33:
	case 55: case 56: case 57: case 58: case 59: case 105: case 744: case 899: case 900: case 901: case 915:
	case 1006: case 1007: case 1049: case 1268:
		obj = EffectGameObject::create(frame);
		break;
	case 31:
		obj = StartPosObject::create();
		break;
	case 36: case 84: case 141: case 1022:
		obj = RingObject::create(frame);
		break;
	case 747: case 749:
		obj = TeleportPortalObject::create(frame);
		break;
	case 914:
		obj = GameObject::createWithTexture(CCTextureCache::sharedTextureCache()->addImage(
			GameManager::sharedState()->getFontTexture(GameManager::sharedState()->getLoadedFontIdx()), false));
		break;
	case 918: case 919: case 1327: case 1328:
		obj = AnimatedGameObject::create(key);
		break;
	default:
		obj = GameObject::createWithFrame(frame);
		break;
	}
	if (obj)
		obj->setObjectKey(key);
	return obj;
}

// @0x277ec0
bool GameObject::init(const char* frame) {
	if (!CCSpritePlus::initWithSpriteFrameName(frame))
		return false;
	m_frame = frame;
	commonSetup();
	return true;
}

// @0x277e70
bool GameObject::initWithTexture(CCTexture2D* texture) {
	if (!CCSpritePlus::initWithTexture(texture))
		return false;
	commonSetup();
	return true;
}

// @0x277d10
void GameObject::commonSetup() {
	m_editorEnabled = GameManager::sharedState()->getEditMode();
	if (!m_editorEnabled && GameManager::sharedState()->getPlayLayer())
		m_colorManager = GameManager::sharedState()->getPlayLayer()->getColorManager();
	createSpriteColor(1);
	m_spriteColor01->setDefaultColorMode(1004);
	m_glowOpacityMod = 1.0f;
	unk_0x230 = m_obRect.size.width;
	unk_0x234 = m_obRect.size.height;
	m_ID = s_objectCount++;
	m_objectZ = 2;
	m_enterEffect = 0;
	m_scaleModX = 1.0f;
	m_scaleModY = 1.0f;
	m_startScaleX = 1.0f;
	m_startScaleY = 1.0f;
	m_startRotation = 0.0f;
	setScaleX(1.0f);
	setScaleY(1.0f);
	m_isActive = false;
	unk_0x260 = true;
	m_objectRectDirty = true;
}

// @0x28f6d0
GameObject* GameObject::objectFromString(std::string objString) {
	std::map<std::string, std::string> map = GameToolbox::stringSetupToMap(objString, ",");

	// pre-2.0 color triggers become the generic color trigger (899) / the tint trigger (915)
	int key = atoi(map["1"].c_str());
	int oldKey = -1;
	switch (key) {
	case 221: case 717: case 718: case 743:
		oldKey = key;
		key = 899;
		break;
	case 104:
		oldKey = 104;
		key = 915;
		break;
	case 1008:
		key = 1292;
		break;
	}

	GameObject* obj = createWithKey(key);
	if (!obj)
		return nullptr;

	double x = strtod(map["2"].c_str(), nullptr);
	double y = strtod(map["3"].c_str(), nullptr);
	int flipX = atoi(map["4"].c_str());
	int flipY = atoi(map["5"].c_str());
	int rotation = atoi(map["6"].c_str());
	int editorLayer = atoi(map["20"].c_str());
	int editorLayer2 = atoi(map["61"].c_str());

	obj->setObjectKey(key);
	if (obj->getObjectKey() == 9)
		obj->setObjectZ(2);
	obj->setCustomZLayer(atoi(map["24"].c_str()));
	obj->setCustomObjectZ(atoi(map["25"].c_str()));
	obj->addToGroup(atoi(map["26"].c_str()));
	obj->addToGroup(atoi(map["33"].c_str()));
	obj->loadGroupsFromString(map["57"].c_str());
	obj->setIsGroupParent(atoi(map["34"].c_str()) != 0);
	float customScale = (float)strtod(map["32"].c_str(), nullptr);
	if (customScale != 0.0f)
		obj->updateCustomScale(customScale);
	obj->setCustomDontFade(atoi(map["64"].c_str()) != 0);

	switch (key) {
	case 13: case 47: case 111: case 200: case 201: case 202: case 203: case 660:
		obj->setEditorSelected(atoi(map["13"].c_str()) != 0);
		break;
	case 31:
		static_cast<StartPosObject*>(obj)->setSettings(
			LevelSettingsObject::objectFromDict(GameToolbox::stringSetupToDict(objString, ",")));
		break;
	case 142:
		obj->setUniqueID(atoi(map["12"].c_str()));
		break;
	case 914:
		obj->updateTextObject(LevelTools::base64DecodeString(map["31"]), false);
		break;
	}

	obj->customSetup();
	obj->customObjectSetup(&map);
	obj->addGlow();
	obj->addColorSprite();
	obj->setupCustomSprites();
	obj->setFlipX(flipX != 0);
	obj->setFlipY(flipY != 0);
	obj->setStartFlipX(flipX != 0);
	obj->setStartFlipY(flipY != 0);
	obj->setEditorLayerID(editorLayer);
	obj->setEditorLayerID2(editorLayer2);
	float rot = 0.0f;
	if (obj->canRotateFree() || rotation % 90 == 0)
		rot = (float)rotation;
	obj->setRotation(rot);
	obj->setStartRotation(rot);
	obj->setStartPos(CCPoint((float)x, (float)y + 90.0f));
	obj->getObjectTextureRect();

	switch (oldKey) {
	case 104: static_cast<EffectGameObject*>(obj)->setCustomColorBlend(true); break;
	case 221: obj->setCustomColorIdx(1); break;
	case 717: obj->setCustomColorIdx(2); break;
	case 718: obj->setCustomColorIdx(3); break;
	case 743: obj->setCustomColorIdx(4); break;
	}

	if (atoi(map["41"].c_str())) {
		ccHSVValue hsv = GameToolbox::hsvFromString(map["43"].c_str(), "a");
		if (hsv.h != ccHSVValueDefault.h || hsv.s != ccHSVValueDefault.s || hsv.v != ccHSVValueDefault.v
			|| hsv.absoluteSaturation != ccHSVValueDefault.absoluteSaturation
			|| hsv.absoluteBrightness != ccHSVValueDefault.absoluteBrightness) {
			obj->getSpriteColor01()->setEnableHSV(true);
			obj->getSpriteColor01()->setHSVValue(hsv);
		}
	}
	if (atoi(map["42"].c_str()) && obj->getSpriteColor02()) {
		ccHSVValue hsv = GameToolbox::hsvFromString(map["44"].c_str(), "a");
		if (hsv.h != ccHSVValueDefault.h || hsv.s != ccHSVValueDefault.s || hsv.v != ccHSVValueDefault.v
			|| hsv.absoluteSaturation != ccHSVValueDefault.absoluteSaturation
			|| hsv.absoluteBrightness != ccHSVValueDefault.absoluteBrightness) {
			obj->getSpriteColor02()->setEnableHSV(true);
			obj->getSpriteColor02()->setHSVValue(hsv);
		}
	}

	// key 19 is the pre-2.0 color mode; 21/22 are the 2.0 color channels
	int legacyMode = atoi(map["19"].c_str());
	if (legacyMode) {
		int mode = 0;
		switch (legacyMode) {
		case 1: mode = 1005; break;
		case 2: mode = 1006; break;
		case 3: mode = 1; break;
		case 4: mode = 2; break;
		case 5: mode = 1007; break;
		case 6: mode = 3; break;
		case 7: mode = 4; break;
		case 8: mode = 1003; break;
		}
		if (mode) {
			GJSpriteColor* color = obj->getSpriteColor02() ? obj->getSpriteColor02() : obj->getSpriteColor01();
			color->setCustomColorMode(mode);
		}
	} else {
		int mainMode = atoi(map["21"].c_str());
		if (mainMode)
			obj->getSpriteColor01()->setCustomColorMode(mainMode);
		int secondaryMode = atoi(map["22"].c_str());
		if (secondaryMode && obj->getSpriteColor02())
			obj->getSpriteColor02()->setCustomColorMode(secondaryMode);
	}
	obj->saveActiveColors();
	return obj;
}

// 2.011 writes save strings with fmt::MemoryWriter (int: decimal, float: default "%g" spec);
// the project has no fmt, so these helpers produce the same text
static void saveInt(std::string& str, const char* key, int value) {
	str += ",";
	str += key;
	str += ",";
	str += CCString::createWithFormat("%i", value)->getCString();
}

static void saveFloat(std::string& str, const char* key, float value) {
	str += ",";
	str += key;
	str += ",";
	str += CCString::createWithFormat("%g", (double)value)->getCString();
}

static bool isDefaultHSV(ccHSVValue const& hsv) {
	return hsv.h == ccHSVValueDefault.h && hsv.s == ccHSVValueDefault.s && hsv.v == ccHSVValueDefault.v
		&& hsv.absoluteSaturation == ccHSVValueDefault.absoluteSaturation
		&& hsv.absoluteBrightness == ccHSVValueDefault.absoluteBrightness;
}

// @0x292800
std::string GameObject::getSaveString() {
	std::string str = "1,";
	str += CCString::createWithFormat("%i", m_objectKey)->getCString();

	float x = getPosition().x;
	float y = getPosition().y - 90.0f;
	if (x == (int)x) saveInt(str, "2", (int)x);
	else saveFloat(str, "2", x);
	if (y == (int)y) saveInt(str, "3", (int)y);
	else saveFloat(str, "3", y);

	if (isFlipX()) saveInt(str, "4", 1);
	if (isFlipY()) saveInt(str, "5", 1);
	if (m_editorLayerID) saveInt(str, "20", m_editorLayerID);
	if (m_editorLayerID2) saveInt(str, "61", m_editorLayerID2);
	if (m_groupCount > 0) {
		str += ",57,";
		str += getGroupString();
	}
	if (m_customDontFade) saveInt(str, "64", 1);
	if (m_objectID) saveInt(str, "53", m_objectID);
	if (m_customObjectZ) saveInt(str, "25", m_customObjectZ);
	if (getRotation() != 0.0f) saveInt(str, "6", (int)getRotation());
	if (m_spriteColor01->getCustomColorMode()) saveInt(str, "21", m_spriteColor01->getCustomColorMode());
	if (m_spriteColor02 && m_spriteColor02->getCustomColorMode())
		saveInt(str, "22", m_spriteColor02->getCustomColorMode());
	if (m_customZLayer) saveInt(str, "24", m_customZLayer);
	if (m_customScale != 1.0f) saveFloat(str, "32", m_customScale);
	if (m_isGroupParent) saveInt(str, "34", m_isGroupParent);
	if (!isDefaultHSV(m_spriteColor01->getHSVValue())) {
		saveInt(str, "41", 1);
		str += ",43,";
		str += GameToolbox::stringFromHSV(m_spriteColor01->getHSVValue(), "a");
	}
	if (m_spriteColor02 && !isDefaultHSV(m_spriteColor02->getHSVValue())) {
		saveInt(str, "42", 1);
		str += ",44,";
		str += GameToolbox::stringFromHSV(m_spriteColor02->getHSVValue(), "a");
	}

	switch (m_objectKey) {
	case 13: case 47: case 111: case 200: case 201: case 202: case 203: case 660:
		saveInt(str, "13", m_editorSelected);
		break;
	case 142:
		saveInt(str, "12", m_uniqueID);
		break;
	case 914:
		str += ",31,";
		str += LevelTools::base64EncodeString(m_textBlockString);
		break;
	}
	return str;
}

// @0x2591b0
void GameObject::customObjectSetup(std::map<std::string, std::string>* dict) {
}

// @0x26c6d0
void GameObject::customScaleMod(const char* frame) {
	std::string s = frame;
	if (s.find("spike") != std::string::npos) {
		m_scaleModX = 0.2f;
		m_scaleModY = 0.4f;
	} else if (s.find("pit") != std::string::npos) {
		m_scaleModY = 0.4f;
		m_scaleModX = 0.3f;
	} else if (std::string(frame) == "bump_01_001.png") {
		m_scaleModX = 0.2f;
		m_scaleModY = 0.6f;
	} else if (std::string(frame) == "ring_01_001.png") {
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
	}
}

// @0x273150 (2.011: jump table over keys 5..1329, then a few key/type tables after the switch)
void GameObject::customSetup() {
	CCParticleSystemQuad* particle = nullptr;

	switch (m_objectKey) {
	default:
		m_type = None;
		break;
	case 1208:
		m_type = None;
		m_objectZ = 3;
		// fallthrough (2.011 runs into case 1157)
	case 1157:
		unk_0x230 = 15.0f;
		unk_0x234 = 15.0f;
		break;
	case 918: case 1327: case 1328:
		m_type = Hazard;
		m_lockColorAsChild = true;
		unk_0x27c = true;
		// fallthrough (2.011 runs into case 919)
	case 919:
		m_type = Hazard;
		setDefaultMainColorMode(1010);
		break;
	case 925: case 926: {
		m_type = Decoration;
		setDefaultMainColorMode(1011);
		m_zLayer = 1;
		m_useCustomContentSize = true;
		float x;
		if (m_objectKey == 925) {
			unk_0x230 = 70.0f;
			unk_0x234 = 70.0f;
			m_rectOffset = CCPoint(-35.0f, 35.0f);
			x = -unk_0x230;
		} else {
			unk_0x230 = 32.5f;
			unk_0x234 = 32.5f;
			x = -130.0f; // TODO: 2.011 uses the constant -130 here (key 925 uses -width); source expression unclear
		}
		m_rectOffset = CCPoint(x * 0.5f, unk_0x234 * 0.5f);
		break;
	}
	case 364: case 367:
		m_type = Slope;
		m_objectZ = 1;
		unk_0x230 = 60.0f;
		unk_0x234 = 30.0f;
		m_damaging = true;
		break;
	case 309: case 311:
		m_type = Slope;
		m_dontFade = true;
		unk_0x1e0 = true;
		break;
	case 296: case 297: case 373: case 374:
		m_type = Decoration;
		m_isTintObject = true;
		break;
	case 289: case 291: case 294: case 295: case 299: case 301: case 305: case 307: case 315: case 317:
	case 321: case 323: case 326: case 327: case 337: case 339: case 343: case 345: case 349: case 351:
	case 353: case 355: case 371: case 372: case 483: case 484: case 492: case 493: case 651: case 652:
	case 709: case 710: case 711: case 712: case 726: case 727: case 728: case 729: case 886: case 887:
		m_type = Slope;
		break;
	case 287:
		m_type = unkKey287;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(unkKey287, "portalEffect09.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f) + CCPoint(-2.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(0, 200, 255)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(0, 100, 255)));
			}
		}
		break;
	case 331: case 333:
		m_type = Slope;
		m_dontFade = true;
		m_dontFadeTinted = true;
		break;
	case 363: case 366:
		m_type = Slope;
		m_objectZ = 1;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		m_damaging = true;
		break;
	case 324: case 325: case 358:
		m_type = Decoration;
		m_objectZ = -7;
		m_isTintObject = true;
		break;
	case 1120: case 1122: case 1123: case 1124: case 1125: case 1126: case 1127: case 1132: case 1133:
	case 1134: case 1135: case 1136: case 1137:
		m_type = Decoration;
		m_objectZ = 4;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		m_useCustomContentSize = true;
		setDefaultMainColorMode(1011);
		break;
	case 1108:
		m_type = Decoration;
		m_objectZ = -8;
		setDefaultMainColorMode(1007);
		m_bDontDraw = true;
		break;
	case 1099: case 1100: case 1101: case 1102: case 1103: case 1104: case 1105: case 1106: case 1107:
	case 1109: case 1110: case 1111: case 1112: case 1113: case 1114: case 1115: case 1116: case 1117:
	case 1118:
		m_type = Decoration;
		m_objectZ = -8;
		setDefaultMainColorMode(1007);
		break;
	case 1058: case 1059: case 1060: case 1061:
		setDefaultMainColorMode(1007);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		if (!m_editorEnabled) {
			unk_0x22c = true;
			setMyAction(createRotateAction(CCRANDOM_0_1() * 90.0f + 270.0f, 0));
		}
		break;
	case 1055: case 1056: case 1057:
		setDefaultMainColorMode(1007);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		m_useAudioScale = true;
		m_minAudioScale = 0.8f;
		m_maxAudioScale = 1.2f;
		m_customAudioScale = true;
		if (!m_editorEnabled) {
			unk_0x22c = true;
			setMyAction(createRotateAction(CCRANDOM_0_1() * 90.0f + 270.0f, 0));
		}
		break;
	case 920: case 921: case 923: case 924:
		m_type = Decoration;
		setDefaultMainColorMode(1011);
		m_hasSyncedAnimation = true;
		unk_0x1dc = CCRANDOM_0_1() * 0.4f + 0.8f;
		if (CCRANDOM_0_1() > 0.7f) {
			unk_0x1d8 = true;
			unk_0x1cc = -1.0f;
		} else {
			unk_0x1c8 = CCRANDOM_0_1() * 0.5f;
		}
		break;
	case 1050: case 1051: case 1052:
		setDefaultMainColorMode(1007);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		m_hasSyncedAnimation = true;
		break;
	case 1228:
		setDefaultMainColorMode(1007);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 1205: case 1206: case 1207: case 1223: case 1224: case 1225:
		m_type = Decoration;
		m_objectZ = 3;
		break;
	case 1203: case 1204: case 1209: case 1210: case 1221: case 1222: case 1226:
		m_type = None;
		m_objectZ = 3;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		break;
	case 1191: case 1192: case 1193: case 1194: case 1195: case 1196: case 1197: case 1198: case 1199:
	case 1200: case 1201:
		m_type = Decoration;
		m_objectZ = 10;
		setDefaultMainColorMode(1004);
		break;
	case 1158: case 1261: case 1263: case 1265:
		m_type = Decoration;
		break;
	case 1138: case 1139: case 1241: case 1242: case 1243: case 1244: case 1245: case 1246:
		m_type = Decoration;
		m_objectZ = 4;
		unk_0x230 = 15.0f;
		unk_0x234 = 15.0f;
		m_useCustomContentSize = true;
		setDefaultMainColorMode(1011);
		break;
	case 1053: case 1054:
		setDefaultMainColorMode(1);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		m_hasSyncedAnimation = true;
		break;
	case 1022:
		m_type = unkKey1022;
		m_useAudioScale = true;
		unk_0x224 = !m_editorEnabled;
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
		m_objectZ = 12;
		m_zLayer = 3;
		setDefaultMainColorMode(0);
		if (!m_editorEnabled) {
			particle = createAndAddParticle(m_type, "ringEffect.plist", 4, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(0, 255, 0)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(0, 255, 0)));
			}
			unk_0x22c = true;
			setMyAction(createRotateAction(270.0f, 0));
		}
		break;
	case 740: case 741: case 742:
		m_type = Hazard;
		m_objectZ = 1;
		m_invisibleMode = true;
		if (!m_editorEnabled) {
			unk_0x22c = true;
			setMyAction(createRotateAction(m_objectKey == 740 ? 300.0f : 360.0f, 0));
		}
		if (m_objectKey == 740) m_radius = 32.3f;
		else if (m_objectKey == 741) m_radius = unk_0x230 * 0.36f;
		else m_radius = unk_0x230 * 0.3f;
		break;
	case 472: case 473: case 474:
		m_type = Decoration;
		m_objectZ = 3;
		m_isTintObject = true;
		m_dontFade = true;
		break;
	case 467: case 468: case 469: case 470: case 471: case 475: case 661: case 662: case 663: case 664:
	case 1202: case 1220:
		m_type = None;
		m_objectZ = 3;
		break;
	case 667: case 720: case 989: case 991:
		m_type = Hazard;
		m_scaleModY = 0.4f;
		m_scaleModX = 0.3f;
		m_objectZ = 1;
		break;
	case 665: case 666:
		m_type = Slope;
		m_objectZ = 3;
		break;
	case 660:
		m_type = unkKey660;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(unkKey660, "portalEffect02.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(0, 200, 255)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(0, 100, 255)));
			}
		}
		break;
	case 641: case 642: case 643: case 644: case 645: case 646: case 647: case 648: case 649: case 650:
	case 739: case 1075: case 1076: case 1077: case 1298:
		m_type = Decoration;
		m_objectZ = -7;
		m_isTintObject = true;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		break;
	case 1329:
		m_type = unkKey1329;
		m_objectZ = 9;
		m_addToBatch2 = true;
		if (!GameManager::sharedState()->getEditMode()
			&& !PLAY_LAYER->getLevel()->getCoinsVerified()
			&& PLAY_LAYER->getLevel()->getLevelType() != GJLevelType::LocalLevel)
			setObjectColor(ccc3(255, 175, 75));
		unk_0x1e1 = true;
		setDefaultMainColorMode(0);
		break;
	case 1276:
		m_type = Decoration;
		m_objectZ = 9;
		m_colorOnTop = true;
		setDefaultMainColorMode(1);
		break;
	case 1275:
		m_type = unkKey1275;
		m_objectZ = 9;
		m_colorOnTop = true;
		m_lockColorAsChild = true;
		unk_0x27c = true;
		unk_0x245 = true;
		setDefaultMainColorMode(1);
		unk_0x230 = 25.0f;
		unk_0x234 = 20.0f;
		if (!m_editorEnabled) {
			createAndAddParticle(m_type, "keyEffect.plist", 0, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(0.0f, -5.0f);
			unk_0x22c = true;
			CCActionInterval* down = CCEaseInOut::create(CCMoveBy::create(0.6f, CCPoint(0.0f, -3.0f)), 1.5f);
			CCActionInterval* up = CCEaseInOut::create(CCMoveBy::create(0.6f, CCPoint(0.0f, 3.0f)), 1.5f);
			setMyAction(CCRepeatForever::create(CCSequence::create(down, up, nullptr)));
			unk_0x22d = true;
		}
		break;
	case 1268:
		m_type = unkTrigger;
		unk_0x230 = 30.0f;
		m_isInvisible = !m_editorEnabled;
		unk_0x234 = 30.0f;
		m_touchTriggered = true;
		break;
	case 1019: case 1020: case 1021: {
		setDefaultMainColorMode(1005);
		float size = unk_0x234 + unk_0x234;
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		m_useCustomContentSize = true;
		unk_0x230 = size;
		unk_0x234 = size;
		if (!m_editorEnabled) {
			unk_0x22c = true;
			static bool s_toggle = false;
			s_toggle = !s_toggle; // TODO: 2.011 flips this static here but never reads it
			setMyAction(createRotateAction(CCRANDOM_0_1() * 135.0f + 45.0f, 0));
		}
		break;
	}
	case 1001: case 1002: case 1003: case 1004: case 1005:
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		setDefaultMainColorMode(1005);
		break;
	case 936: case 937: case 938:
		setDefaultMainColorMode(1011);
		m_type = Decoration;
		m_objectZ = -5;
		m_zLayer = 3;
		break;
	case 927: case 928: case 929: case 930: case 931: case 932: case 933: case 934: case 935: case 1014:
	case 1015: case 1016: case 1017: case 1018: case 1229: case 1230: case 1231: case 1232: case 1233:
	case 1234: case 1235: case 1236: case 1237: case 1238: case 1239: case 1240:
		m_type = Decoration;
		m_objectZ = -7;
		setDefaultMainColorMode(1011);
		break;
	case 409: case 410: case 411: case 412: case 413:
		setDefaultMainColorMode(1007);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 406: case 407: case 408: case 414: case 906:
		setDefaultMainColorMode(1007);
		m_type = Decoration;
		m_objectZ = 1;
		m_zLayer = 3;
		break;
	case 375: case 376: case 377: case 378: {
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		float mult;
		if (m_objectKey == 377) {
			setDefaultMainColorMode(1005);
			mult = 1.0f;
		} else if (m_objectKey == 378) {
			setDefaultMainColorMode(1006);
			mult = 0.8f;
		} else if (m_objectKey == 376) {
			setDefaultMainColorMode(1006);
			mult = 1.2f;
		} else {
			setDefaultMainColorMode(1005);
			mult = 1.4f;
		}
		if (!m_editorEnabled) {
			unk_0x22c = true;
			int dir = CCRANDOM_0_1() > 0.5f ? 1 : -1;
			setMyAction(createRotateAction((CCRANDOM_0_1() * 90.0f + 90.0f) * mult * dir, 0));
		}
		break;
	}
	case 365: case 368: case 421: case 422: case 446: case 447: case 768:
		m_type = Hazard;
		m_scaleModY = 0.4f;
		m_scaleModX = 0.3f;
		m_objectZ = 1;
		break;
	case 693: case 694:
		m_type = Decoration;
		setDefaultMainColorMode(1);
		m_objectZ = -7;
		m_dontFade = true;
		m_dontFadeTinted = true;
		break;
	case 687: case 688:
		m_type = Decoration;
		m_dontFade = true;
		m_objectZ = 10;
		m_zLayer = 3;
		setColor(ccBLACK);
		unk_0x1e1 = true;
		break;
	case 673: case 674:
		m_type = Slope;
		m_invisibleMode = true;
		break;
	case 668: case 669: case 670: case 671: case 672: case 738:
		m_type = Decoration;
		m_objectZ = -7;
		m_zLayer = 1;
		break;
	case 719: case 721: case 990: case 992:
		setDefaultMainColorMode(1);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 695: case 696: case 697: case 698: case 699: case 700: case 701: case 702:
		m_type = Decoration;
		setDefaultMainColorMode(1);
		m_objectZ = -7;
		break;
	case 725:
		m_type = Decoration;
		setDefaultMainColorMode(1);
		m_objectZ = -6;
		break;
	case 522: case 523:
		m_type = Slope;
		unk_0x234 = 30.0f;
		unk_0x230 = m_objectKey == 522 ? 60.0f : 30.0f;
		break;
	case 503: case 504: case 505: case 1009: case 1010: case 1011: case 1012: case 1013: case 1269: case 1270:
	case 1271: case 1272: case 1273: case 1274: case 1291: case 1292: case 1293:
		setDefaultMainColorMode(1);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 1;
		break;
	case 498: case 499: case 500: case 501:
		setDefaultMainColorMode(1);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 494: case 496: case 497:
		setDefaultMainColorMode(1005);
		m_type = Decoration;
		m_useAudioScale = true;
		m_customAudioScale = true;
		m_minAudioScale = 0.8f;
		m_maxAudioScale = 1.2f;
		m_objectZ = 10;
		m_zLayer = 3;
		break;
	case 461: case 462: case 463: case 464: case 465: case 466:
		setDefaultMainColorMode(1);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 453: case 454: case 455: case 456: case 457:
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 286:
		m_type = unkKey286;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(unkKey286, "portalEffect09.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f) + CCPoint(-2.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 200, 0)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 100, 0)));
			}
		}
		break;
	case 277: case 278:
		setDefaultMainColorMode(1);
		m_type = Decoration;
		m_objectZ = -7;
		break;
	case 84:
		m_type = unkKey84;
		m_useAudioScale = true;
		unk_0x224 = !m_editorEnabled;
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
		m_objectZ = 12;
		m_zLayer = 3;
		setDefaultMainColorMode(0);
		if (!m_editorEnabled) {
			particle = createAndAddParticle(m_type, "ringEffect.plist", 4, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(0, 255, 255)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(0, 255, 255)));
			}
		}
		break;
	case 72: case 119: case 160: case 161: case 162: case 163: case 165: case 166: case 167: case 168: case 169:
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		break;
	case 67:
		m_type = unkKey67;
		m_objectZ = 12;
		m_zLayer = 3;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(unkKey67, "bumpEffect.plist", 0, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(0, 255, 255)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(0, 255, 255)));
			}
		}
		break;
	case 50: case 51: case 52: case 53: case 54: case 60: case 148: case 149: case 405:
		setDefaultMainColorMode(1006);
		m_type = Decoration;
		m_useAudioScale = true;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 140:
		m_type = GravityPad;
		m_objectZ = 12;
		m_zLayer = 3;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(GravityPad, "bumpEffect.plist", 0, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 0, 255)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 0, 255)));
			}
		}
		break;
	case 137: case 138: case 139: case 180: case 181: case 182:
		setDefaultMainColorMode(1006);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		if (!m_editorEnabled) {
			unk_0x22c = true;
			setMyAction(createRotateAction(CCRANDOM_0_1() * 90.0f + 90.0f, 0));
		}
		break;
	case 132: case 133: case 136: case 150: case 236: case 460: case 495:
		setDefaultMainColorMode(1006);
		m_type = Decoration;
		m_useAudioScale = true;
		m_customAudioScale = true;
		m_minAudioScale = 0.8f;
		m_maxAudioScale = 1.2f;
		m_objectZ = 10;
		m_zLayer = 3;
		break;
	case 129: case 130: case 131:
		setDefaultMainColorMode(1005);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 123: case 124: case 125: case 126: case 127: case 128:
		setDefaultMainColorMode(1005);
		m_type = Decoration;
		m_objectZ = 1;
		m_zLayer = 3;
		break;
	case 113: case 114: case 115: case 450: case 451: case 452:
		setDefaultMainColorMode(1005);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 111:
		m_type = unkKey111;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(unkKey111, "portalEffect02.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 200, 0)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 100, 0)));
			}
		}
		break;
	case 106: case 107: case 134: case 190:
		setDefaultMainColorMode(1006);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 101:
		m_type = unkKey101;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			createAndAddParticle(unkKey101, "portalEffect09.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f) + CCPoint(2.0f, 0.0f);
		}
		break;
	case 99:
		m_type = unkKey99;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			createAndAddParticle(unkKey99, "portalEffect08.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f) + CCPoint(2.0f, 0.0f);
		}
		break;
	case 96:
		m_type = None;
		m_dontFade = true;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		break;
	case 94:
		m_type = None;
		m_dontFade = true;
		unk_0x1e0 = true;
		setColor(ccBLACK);
		unk_0x1e1 = true;
		break;
	case 93:
		m_type = None;
		m_dontFade = true;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		unk_0x1e0 = true;
		break;
	case 90: case 91: case 92: case 95:
		m_type = None;
		m_dontFade = true;
		unk_0x1e0 = true;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		break;
	case 88: case 89: case 98: case 397: case 398: case 399: case 675: case 676: case 677: {
		m_type = Hazard;
		m_radius = unk_0x230 * 0.3f;
		float rotation = 360.0f;
		if (m_objectKey == 88) { m_radius = 32.3f; rotation = 300.0f; }
		else if (m_objectKey == 89) m_radius = unk_0x230 * 0.36f;
		else if (m_objectKey == 397) { m_radius = 28.9f; rotation = 300.0f; }
		else if (m_objectKey == 398 || m_objectKey == 677) m_radius = unk_0x230 * 0.32f;
		else if (m_objectKey == 675) { m_radius = 32.0f; rotation = 240.000015f; } // 0x43700001
		else if (m_objectKey == 676) { m_radius = unk_0x230 * 0.34f; rotation = 300.0f; }
		if (!m_editorEnabled) {
			unk_0x22c = true;
			setMyAction(createRotateAction(rotation, 0));
		}
		m_glowUseBGColor = true;
		m_useSpecialLight = true;
		m_objectZ = 1;
		break;
	}
	case 85: case 86: case 87: case 97: case 154: case 155: case 156: case 222: case 223: case 224: case 394:
	case 395: case 396: case 997: case 998: case 999: case 1000: {
		setDefaultMainColorMode(1005);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		float mult = ((unsigned int)(m_objectKey - 154) <= 2) ? 1.5f : 1.0f;
		if (!m_editorEnabled) {
			unk_0x22c = true;
			setMyAction(createRotateAction((CCRANDOM_0_1() * 90.0f + 90.0f) * mult, 0));
		}
		break;
	}
	case 191: case 198: case 199: case 393:
		m_type = Decoration;
		m_objectZ = -4;
		m_isTintObject = true;
		break;
	case 183: case 184: case 185: case 186: case 187: case 188: case 678: case 679: case 680:
		m_type = Hazard;
		m_objectZ = 1;
		if ((unsigned int)(m_objectKey - 678) > 2) m_glowUseBGColor = true;
		else m_objectZ = 0;
		if (!m_editorEnabled) {
			unk_0x22c = true;
			setMyAction(createRotateAction(m_objectKey == 186 ? 300.0f : 360.0f, 0));
		}
		if (m_objectKey == 186) m_radius = 32.3f;
		else if (m_objectKey == 678) m_radius = 30.4f;
		else if (m_objectKey == 679 || m_objectKey == 187 || m_objectKey == 183) m_radius = unk_0x230 * 0.36f;
		else if (m_objectKey == 184) m_radius = unk_0x230 * 0.34f;
		else m_radius = unk_0x230 * 0.3f;
		break;
	case 157: case 158: case 159: case 227: case 228: case 229: case 230: case 231: case 232: case 233:
	case 234: case 235: case 242: case 279: case 280: case 281: case 282: case 283: case 284: case 285:
	case 419: case 420: case 448: case 449: case 767:
		setDefaultMainColorMode(1007);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 146: case 147: case 204: case 206:
		m_type = None;
		m_invisibleMode = true;
		break;
	case 144: case 145: case 205: case 459:
		m_type = Hazard;
		m_scaleModX = 0.2f;
		m_scaleModY = 0.4f;
		m_invisibleMode = true;
		break;
	case 143:
		m_type = unkKey143;
		break;
	case 142:
		m_type = SecretCoin;
		m_objectZ = 9;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			setupCoinAnimation();
			if (!PLAY_LAYER->hasUniqueCoin(this)) {
				createAndAddParticle(m_type, "coinEffect.plist", 0, kCCPositionTypeGrouped);
				unk_0x248 = CCPoint(0.0f, -19.0f);
			}
		}
		setDefaultMainColorMode(0);
		break;
	case 141:
		m_type = unkKey141;
		m_useAudioScale = true;
		unk_0x224 = !m_editorEnabled;
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
		m_objectZ = 12;
		m_zLayer = 3;
		setDefaultMainColorMode(0);
		if (!m_editorEnabled) {
			particle = createAndAddParticle(m_type, "ringEffect.plist", 4, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 0, 255)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 0, 255)));
			}
		}
		break;
	case 225: case 226:
		setDefaultMainColorMode(1006);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 15: case 16: case 17:
		m_type = Decoration;
		unk_0x27e = true;
		m_objectZ = -6;
		break;
	case 13:
		m_type = ShipPortal;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			createAndAddParticle(ShipPortal, "portalEffect04.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
		}
		break;
	case 12:
		m_type = CubePortal;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			createAndAddParticle(CubePortal, "portalEffect03.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
		}
		break;
	case 11:
		m_type = InvertGravityPortal;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			createAndAddParticle(InvertGravityPortal, "portalEffect02.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
		}
		break;
	case 10:
		m_type = NormalGravityPortal;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			createAndAddParticle(NormalGravityPortal, "portalEffect01.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
		}
		break;
	case 9: case 61: case 135: case 243: case 244:
		m_type = Hazard;
		m_scaleModY = 0.4f;
		m_scaleModX = 0.3f;
		if (m_objectKey == 9) {
			int idx = (int)roundf(CCRANDOM_0_1() * 2.0f) + 1;
			setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("pit_%02d_001.png", idx)->getCString()));
		} else if (m_objectKey == 135) {
			int r = (int)roundf(CCRANDOM_0_1() * 3.0f);
			int idx = r + 1;
			if (idx == s_lastPitB) idx = r + 2;
			if (idx >= 5) idx = 1;
			setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("pit_b_%02d_001.png", idx)->getCString()));
			s_lastPitB = idx;
		}
		break;
	case 8: case 39: case 103: case 177: case 178: case 179: case 216: case 217: case 218: case 392: case 458:
		m_type = Hazard;
		m_scaleModX = 0.2f;
		m_scaleModY = 0.4f;
		if ((unsigned int)(m_objectKey - 177) <= 2) m_glowUseBGColor = true;
		break;
	case 5: case 73: case 80: case 120: case 164: case 193: case 245: case 246: case 476: case 477: case 478:
	case 479: case 480: case 481: case 482: case 485: case 486: case 487: case 488: case 489: case 490:
	case 491: case 502: case 653: case 654: case 655: case 656: case 657: case 658: case 659: case 681:
	case 682: case 683: case 684: case 685: case 686: case 689: case 690: case 691: case 692: case 703:
	case 704: case 705: case 706: case 707: case 708: case 713: case 714: case 715: case 716: case 722:
	case 723: case 724: case 730: case 731: case 732: case 733: case 734: case 735: case 736: case 737:
	case 1140: case 1141: case 1142: case 1143: case 1144: case 1145: case 1146: case 1147: case 1148:
	case 1149: case 1150: case 1151: case 1152: case 1153:
		m_type = Decoration;
		m_objectZ = -7;
		m_isTintObject = true;
		break;
	case 914:
		setDefaultMainColorMode(1);
		m_type = Decoration;
		m_objectZ = 1;
		break;
	case 907: case 908: case 909: case 910: case 916: case 917: case 939: case 940: case 941: case 942:
		setDefaultMainColorMode(1);
		m_type = Decoration;
		m_objectZ = -5;
		m_zLayer = 3;
		break;
	case 850: case 853: case 854: case 855: case 856: case 857: case 859: case 861: case 862: case 863:
		m_type = Decoration;
		m_objectZ = -7;
		break;
	case 807: case 808: case 809: case 810: case 811: case 812: case 813: case 814: case 815: case 816:
	case 817: case 818: case 819: case 820: case 821: case 822: case 823: case 824: case 825: case 826:
	case 827: case 828: case 829: case 830: case 831: case 832: case 833: case 841: case 842: case 843:
	case 844: case 845: case 846: case 847: case 848: case 867: case 868: case 869: case 870: case 871:
	case 872: case 873: case 874: case 877: case 878: case 880: case 881: case 882: case 883: case 884:
	case 885: case 888: case 889: case 890: case 891: case 893: case 894: case 895: case 896: case 1062:
	case 1078: case 1079: case 1080: case 1081: case 1082: case 1083: case 1084: case 1085: case 1086:
	case 1087: case 1088: case 1089: case 1090: case 1091: case 1092: case 1093: case 1094: case 1095:
	case 1096: case 1097: case 1098: case 1159: case 1160: case 1161: case 1247: case 1248: case 1249:
	case 1250: case 1251: case 1252: case 1253: case 1254: case 1255: case 1256: case 1257: case 1258:
	case 1259: case 1266: case 1267: case 1277: case 1278: case 1279: case 1280: case 1281: case 1282:
	case 1283: case 1284: case 1285: case 1286: case 1287: case 1288: case 1289: case 1290:
		m_type = Decoration;
		m_objectZ = -7;
		break;
	case 752: case 753: case 754: case 755: case 756: case 757: case 758: case 759: case 762: case 763:
	case 764: case 765: case 766: case 769: case 770: case 771: case 772: case 773: case 774: case 775:
	case 903: case 904: case 905: case 911: case 952: case 953: case 954: case 955: case 956: case 957:
	case 958: case 959: case 960: case 961: case 964: case 965: case 966: case 967: case 968: case 969:
	case 970: case 971: case 972: case 973: case 974: case 975: case 976: case 977: case 1033: case 1034:
	case 1035: case 1036: case 1037: case 1038: case 1039: case 1040: case 1041: case 1042: case 1043:
	case 1044: case 1045: case 1046: case 1047: case 1048: case 1162: case 1163: case 1164: case 1165:
	case 1166: case 1167: case 1168: case 1169: case 1170: case 1171: case 1172: case 1173: case 1174:
	case 1175: case 1176: case 1177: case 1178: case 1179: case 1180: case 1181: case 1182: case 1183:
	case 1184: case 1185: case 1186: case 1187: case 1188: case 1189: case 1190: case 1294: case 1295:
	case 1296: case 1297: case 1299: case 1300: case 1301: case 1302: case 1303: case 1304: case 1305:
	case 1306: case 1307: case 1308: case 1309: case 1310: case 1311: case 1312: case 1313: case 1314:
	case 1315: case 1316: case 1317: case 1318: case 1319: case 1320: case 1322: case 1325: case 1326:
		m_type = Decoration;
		m_objectZ = -7;
		m_isTintObject = true;
		break;
	case 749:
		m_type = Decoration;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(Decoration, "portalEffect02.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 200, 0)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 100, 0)));
			}
		}
		break;
	case 747:
		m_type = unkKey747;
		m_objectZ = 10;
		m_addToBatch2 = true;
		m_rectOffset = CCPoint(12.0f, 0.0f);
		unk_0x230 = 25.0f;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(m_type, "portalEffect02.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(150, 150, 150)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(50, 50, 75)));
			}
		}
		break;
	case 745:
		m_type = unkKey745;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(unkKey745, "portalEffect02.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(150, 150, 150)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(50, 50, 75)));
			}
		}
		break;
	case 44:
		m_type = Decoration;
		m_objectZ = 3;
		break;
	case 48: case 49:
		setDefaultMainColorMode(1006);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 47:
		m_type = unkKey47;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(unkKey47, "portalEffect02.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 100, 0)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 100, 0)));
			}
		}
		break;
	case 46:
		m_type = unkKey46;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			createAndAddParticle(unkKey46, "portalEffect01.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
		}
		break;
	case 45:
		m_type = unkKey45;
		m_objectZ = 10;
		m_addToBatch2 = true;
		if (!m_editorEnabled) {
			particle = createAndAddParticle(unkKey45, "portalEffect02.plist", 4, kCCPositionTypeGrouped);
			unk_0x248 = CCPoint(-5.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 150, 0)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 150, 0)));
			}
		}
		break;
	case 36:
		m_type = unkKey36;
		m_useAudioScale = true;
		unk_0x224 = !m_editorEnabled;
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
		m_objectZ = 12;
		m_zLayer = 3;
		setDefaultMainColorMode(0);
		if (!m_editorEnabled)
			createAndAddParticle(m_type, "ringEffect.plist", 4, kCCPositionTypeGrouped);
		break;
	case 38:
		m_type = Decoration;
		break;
	case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
	case 56: case 57: case 58: case 59: case 105: case 744: case 899: case 900: case 901: case 915: case 1006:
	case 1007: case 1049:
		m_type = unkTrigger;
		unk_0x230 = 30.0f;
		m_isInvisible = !m_editorEnabled;
		unk_0x234 = 30.0f;
		break;
	case 18: case 19: case 20: case 21: case 237: case 238: case 239: case 240: case 241:
		setDefaultMainColorMode(1005);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 35:
		m_type = YellowPad;
		m_objectZ = 12;
		m_zLayer = 3;
		if (!m_editorEnabled)
			createAndAddParticle(YellowPad, "bumpEffect.plist", 0, kCCPositionTypeGrouped);
		break;
	case 41: case 110: case 151: case 152: case 153:
		setDefaultMainColorMode(1005);
		m_type = Decoration;
		m_objectZ = 9;
		m_zLayer = 3;
		break;
	case 37:
		setDefaultMainColorMode(1005);
		m_type = Decoration;
		m_useAudioScale = true;
		m_objectZ = 10;
		m_zLayer = 3;
		break;
	case 251: case 259: case 266: case 273:
		m_type = Decoration;
		m_objectZ = -7;
		setDefaultMainColorMode(1);
		break;
	case 247: case 248: case 249: case 250: case 252: case 253: case 254: case 255: case 256: case 257:
	case 258: case 260: case 261: case 263: case 264: case 265: case 267: case 268: case 269: case 270:
	case 271: case 272: case 274: case 275:
		m_type = None;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		break;
	case 207: case 208: case 209: case 210: case 212: case 213:
		m_type = None;
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		m_dontFadeTinted = true;
		m_dontFade = true;
		break;
	case 200: case 201: case 202: case 203:
		m_type = unkTrigger;
		m_objectZ = -6;
		m_addToBatch2 = true;
		m_touchTriggered = true;
		if (!m_editorEnabled) {
			const char* file;
			if (m_objectKey == 200) file = "boost_01_effect.plist";
			else if (m_objectKey == 201) file = "boost_02_effect.plist";
			else if (m_objectKey == 202) file = "boost_03_effect.plist";
			else file = "boost_04_effect.plist";
			createAndAddParticle(unkTrigger, file, -2, kCCPositionTypeGrouped);
		}
		setDefaultMainColorMode(0);
		m_glowOpacityMod = 0.8f;
		break;
	case 211:
		m_type = Decoration;
		m_objectZ = -7;
		m_dontFadeTinted = true;
		m_dontFade = true;
		setDefaultMainColorMode(1);
		break;
	}

	switch (m_objectKey) {
	case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
	case 34: case 44: case 55: case 56: case 57: case 58: case 59: case 105: case 142: case 221: case 717:
	case 718: case 743: case 744: case 899: case 900: case 901: case 915: case 1006: case 1007: case 1049:
	case 1268:
		m_addToBatch2 = true;
		break;
	}

	switch (m_objectKey) {
	case 10: case 11: case 12: case 13: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29:
	case 30: case 31: case 32: case 33: case 34: case 35: case 36: case 38: case 45: case 46: case 47: case 55:
	case 56: case 57: case 58: case 59: case 67: case 84: case 99: case 101: case 105: case 111: case 140:
	case 141: case 142: case 221: case 286: case 287: case 660: case 717: case 718: case 743: case 744:
	case 745: case 747: case 749: case 899: case 900: case 901: case 915: case 1006: case 1007: case 1268:
		setDefaultMainColorMode(0);
		break;
	case 1049:
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		setDefaultMainColorMode(0);
		m_useCustomContentSize = true;
		break;
	case 841: case 842: case 843: case 844: case 845: case 846: case 847: case 848: case 850: case 853:
	case 854: case 855: case 856: case 857: case 859: case 861: case 862: case 863: case 867: case 868:
	case 869: case 870: case 871: case 872: case 873: case 874: case 877: case 878: case 880: case 881:
	case 882: case 883: case 884: case 885: case 888: case 889: case 890: case 891: case 893: case 894:
	case 895: case 896: case 1062: case 1159: case 1160: case 1161: case 1247: case 1248: case 1249: case 1250:
	case 1251: case 1252: case 1253: case 1254: case 1255: case 1256: case 1257: case 1258: case 1259:
	case 1266: case 1267: case 1277: case 1278: case 1279: case 1280: case 1281: case 1282: case 1283:
	case 1284: case 1285: case 1286: case 1287: case 1288: case 1289: case 1290:
		m_colorOnTop = true;
		m_objectZ = -7;
		break;
	case 69: case 70: case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 80: case 81:
	case 82: case 263: case 264: case 265: case 266: case 267: case 268: case 469: case 471:
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		break;
	}

	if (m_editorEnabled) {
		switch (m_objectKey) {
		case 899: case 901: case 1006: case 1007: case 1049: case 1268:
			unk_0x238 = true;
			break;
		}
	}

	if ((m_type <= 29 && ((1 << m_type) & 0x20003802)) || m_objectKey == 8) {
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
	}
	switch (m_objectKey) {
	case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
	case 34: case 55: case 56: case 57: case 58: case 59: case 105: case 200: case 201: case 202: case 203:
	case 744: case 899: case 900: case 901: case 915: case 1006: case 1007: case 1049: case 1268:
		unk_0x200 = true;
		break;
	}
	if (m_type == Hazard || m_type == None || m_type == unkKey143 || m_type == Slope)
		m_isTintObject = true;
	if (m_zLayer == 5 && m_objectZ < 0)
		m_zLayer = 1;
	m_isTriggerSaved = isTrigger();
}

// @0x278c90 (fmt::MemoryWriter: frame << "_0" << idx << "_001.png")
std::string GameObject::perspectiveFrame(const char* frame, int idx) {
	std::string name = frame ? frame : "";
	name += "_0";
	name += CCString::createWithFormat("%i", idx)->getCString();
	name += "_001.png";
	return name;
}

// @0x279040
std::string GameObject::perspectiveColorFrame(const char* frame, int idx) {
	return getColorFrame(perspectiveFrame(frame, idx));
}

// @0x279100 (2.011: jump table over keys 69..1326; most cases end in the m_isDetailColorObject tail, the
// perspective block cases run the perspective tail first)
void GameObject::setupCustomSprites() {
	switch (m_objectKey) {
	default:
		break;
	case 69: case 70: case 71: case 72: case 74:
		addCustomChild("square_c_05_001.png", CCPointZero, -1);
		break;
	case 75: {
		addCustomChild("square_c_05_001.png", CCPointZero, -1);
		addCustomChild("blockOutline_05_001.png", CCPointZero, 1)->setScaleX(-1.0f);
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame("blockOutline_05_001.png"), CCPointZero)->setScaleX(-1.0f);
		break;
	}
	case 76: case 263:
		if (m_objectKey == 76)
			addCustomChild("square_d_05_001.png", CCPointZero, -1);
		addCustomChild("lightsquare_04_02_001.png", CCPointZero, 1)->setScaleY(-1.0f);
		addCustomChild("lightsquare_04_02_001.png", CCPointZero, 1)->setRotation(90.0f);
		addCustomChild("lightsquare_04_02_001.png", CCPointZero, 1)->setRotation(-90.0f);
		if (m_glowSprite) {
			addInternalGlowChild(getGlowFrame("lightsquare_04_02_001.png"), CCPointZero)->setScaleY(-1.0f);
			addInternalGlowChild(getGlowFrame("lightsquare_04_02_001.png"), CCPointZero)->setRotation(90.0f);
			addInternalGlowChild(getGlowFrame("lightsquare_04_02_001.png"), CCPointZero)->setRotation(-90.0f);
		}
		break;
	case 77: case 264:
		if (m_objectKey == 77)
			addCustomChild("square_d_05_001.png", CCPointZero, -1);
		break;
	case 78: case 265:
		if (m_objectKey == 78)
			addCustomChild("square_d_05_001.png", CCPointZero, -1);
		addCustomChild("lightsquare_04_02_001.png", CCPointZero, 1)->setRotation(-90.0f);
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame("lightsquare_04_02_001.png"), CCPointZero)->setRotation(-90.0f);
		break;
	case 81: case 267:
		if (m_objectKey == 81)
			addCustomChild("square_d_05_001.png", CCPointZero, -1);
		addCustomChild("lightsquare_04_02_001.png", CCPointZero, 1)->setRotation(90.0f);
		addCustomChild("lightsquare_04_02_001.png", CCPointZero, 1)->setRotation(-90.0f);
		if (m_glowSprite) {
			addInternalGlowChild(getGlowFrame("lightsquare_04_02_001.png"), CCPointZero)->setRotation(90.0f);
			addInternalGlowChild(getGlowFrame("lightsquare_04_02_001.png"), CCPointZero)->setRotation(-90.0f);
		}
		break;
	case 82: case 268:
		if (m_objectKey == 82)
			addCustomChild("square_d_05_001.png", CCPointZero, -1);
		addCustomChild("lightsquare_04_02_001.png", CCPointZero, 1)->setRotation(90.0f);
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame("lightsquare_04_02_001.png"), CCPointZero)->setRotation(90.0f);
		break;
	case 85: case 154: case 180: case 183: case 186: case 222: case 394: case 397: case 675: case 678: case 740:
	case 997: case 998: case 999: case 1000: {
		const char* frame = ObjectToolbox::sharedState()->intKeyToFrame(m_objectKey);
		int key = m_objectKey;
		if (!frame)
			break;
		for (int i = 0; i < 3; i++) {
			CCPoint offset;
			if (i == 1) offset = CCPoint(-0.18f, 0.18f);
			else if (i == 2) offset = CCPoint(0.0f, 0.18f);
			else offset = CCPoint(-0.18f, 0.0f);
			CCSprite* sprite = addCustomChild(frame, CCPointZero, 1);
			bool flipX = i <= 1;
			sprite->setFlipX(flipX);
			bool flipY = (unsigned int)(i - 1) <= 1;
			sprite->setFlipY(flipY);
			sprite->setPosition(sprite->getPosition() + offset);
			if (m_glowSprite) {
				CCSprite* glow = CCSprite::createWithSpriteFrameName(getGlowFrame(frame).c_str());
				glow->setFlipX(flipX);
				glow->setFlipY(flipY);
				m_glowSprite->addChild(glow);
				glow->setPosition(m_glowSprite->convertToNodeSpace(CCPointZero) + offset);
			}
			if (key != 397 && m_colorSprite) {
				CCSprite* color = CCSprite::createWithSpriteFrameName(getColorFrame(frame).c_str());
				color->setFlipX(flipX);
				color->setFlipY(flipY);
				m_colorSprite->addChild(color);
				color->setPosition(m_colorSprite->convertToNodeSpace(CCPointZero) + offset);
			}
		}
		break;
	}
	case 88: {
		CCSprite* sprite = addCustomChild("sawblade_01_001.png", CCPointZero, -1);
		sprite->setRotation(180.0f);
		sprite->setPosition(sprite->getPosition() + CCPoint(-0.07f, 0.0f));
		break;
	}
	case 90: case 91: case 92: case 93: case 95:
		addCustomChild("lightsquare_01_05_color_001.png", CCPointZero, -1)->setColor(ccBLACK);
		break;
	case 96: {
		CCSprite* outline = addCustomChild("blockOutline_05_001.png", CCPointZero, 1);
		outline->setScaleX(-1.0f);
		outline->setTag(997);
		addCustomChild("lightsquare_01_05_color_001.png", CCPointZero, -1)->setColor(ccBLACK);
		unk_0x1e0 = true;
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame("blockOutline_05_001.png"), CCPointZero)->setScaleX(-1.0f);
		break;
	}
	case 119:
		addCustomChild("square_f_05_001.png", CCPointZero, -1);
		break;
	case 137: {
		CCSprite* sprite = addCustomChild("d_wheel_01_001.png", CCPointZero, -1);
		sprite->setFlipX(true);
		sprite->setPosition(sprite->getPosition() + CCPoint(-0.2f, 0.0f));
		break;
	}
	case 160: case 161:
		addCustomChild("square_g_05_001.png", CCPointZero, -1);
		break;
	case 162:
		addCustomChild("square_g_03_001.png", CCPointZero, -1);
		break;
	case 163:
		addCustomChild("square_g_04_001.png", CCPointZero, -1);
		break;
	case 165:
		addCustomChild("square_g_06_001.png", CCPointZero, -1);
		break;
	case 166:
		addCustomChild("blockOutline_05_001.png", CCPointZero, 1)->setScaleX(-1.0f);
		addCustomChild("square_g_07_001.png", CCPointZero, -1);
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame("blockOutline_05_001.png"), CCPointZero)->setScaleX(-1.0f);
		break;
	case 167:
		addCustomChild("blockOutline_06_001.png", CCPointZero, 1)->setScaleX(-1.0f);
		addCustomChild("square_g_08_001.png", CCPointZero, -1);
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame("blockOutline_06_001.png"), CCPointZero)->setScaleX(-1.0f);
		break;
	case 168:
		addCustomChild("square_g_09_001.png", CCPointZero, -1);
		break;
	case 169:
		addCustomChild("square_g_10_001.png", CCPointZero, -1);
		break;
	case 289: addCustomChild("triangle_a_02_001.png", CCPointZero, -1); break;
	case 291: addCustomChild("triangle_a_04_001.png", CCPointZero, -1); break;
	case 299: addCustomChild("triangle_c_02_001.png", CCPointZero, -1); break;
	case 301: addCustomChild("triangle_c_04_001.png", CCPointZero, -1); break;
	case 305: addCustomChild("triangle_d_02_001.png", CCPointZero, -1); break;
	case 307: addCustomChild("triangle_d_04_001.png", CCPointZero, -1); break;
	case 309: addCustomChild("lighttriangle_01_02_color_001.png", CCPointZero, -1)->setColor(ccBLACK); break;
	case 311: addCustomChild("lighttriangle_01_04_color_001.png", CCPointZero, -1)->setColor(ccBLACK); break;
	case 315: addCustomChild("triangle_f_02_001.png", CCPointZero, -1); break;
	case 317: addCustomChild("triangle_f_04_001.png", CCPointZero, -1); break;
	case 321: addCustomChild("triangle_g_02_001.png", CCPointZero, -1); break;
	case 323: addCustomChild("triangle_g_04_001.png", CCPointZero, -1); break;
	case 331: addCustomColorChild("lighttriangle_01_02_color_001.png"); break;
	case 333: addCustomColorChild("lighttriangle_01_04_color_001.png"); break;
	case 337: addCustomColorChild("lighttriangle_02_02_color_001.png"); break;
	case 339: addCustomColorChild("lighttriangle_02_04_color_001.png"); break;
	case 343: addCustomColorChild("lighttriangle_03_02_color_001.png"); break;
	case 345: addCustomColorChild("lighttriangle_03_04_color_001.png"); break;
	case 349: addCustomColorChild("lighttriangle_04_02_color_001.png"); break;
	case 351: addCustomColorChild("lighttriangle_04_04_color_001.png"); break;
	case 353: addCustomColorChild("lighttriangle_05_02_color_001.png"); break;
	case 355: addCustomColorChild("lighttriangle_05_04_color_001.png"); break;
	case 409: case 410: case 411: case 412: case 413:
		addCustomColorChild("d_link_b_01_color_001.png");
		break;
	case 471:
		addCustomChild("blockOutline_05_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame("blockOutline_05_001.png"), CCPointZero)->setScaleX(-1.0f);
		break;
	case 483:
		addCustomChild("block001_slope_01_001.png", CCPointZero, -1);
		addCustomColorChild(getColorFrame("block001_slope_01_001.png"));
		break;
	case 484:
		addCustomChild("block001_slope_02_001.png", CCPointZero, -1);
		addCustomColorChild(getColorFrame("block001_slope_02_001.png"));
		break;
	case 492:
		addCustomChild("block002_slope_01_001.png", CCPointZero, -1);
		addCustomColorChild(getColorFrame("block002_slope_01_001.png"));
		break;
	case 493:
		addCustomChild("block002_slope_02_001.png", CCPointZero, -1);
		addCustomColorChild(getColorFrame("block002_slope_02_001.png"));
		break;
	case 506: case 507: case 508: case 509: case 510: case 511: case 512: case 513: case 514:
		setDefaultMainColorMode(1003);
		goto perspective;
	case 515: case 524: case 533: case 542: case 551: case 560: case 569: case 578: case 587: case 596:
	case 605: case 614: case 623: case 632: case 943: case 980: case 1024: case 1063: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		addCustomChild(perspectiveFrame(base, 2), CCPoint(-7.5f, 0.0f), -1);
		addCustomChild(perspectiveFrame(base, 1), CCPoint(7.5f, 0.0f), -1);
		if (m_colorSprite) {
			addInternalCustomColorChild(perspectiveColorFrame(base, 2), CCPoint(-7.5f, 0.0f));
			addInternalCustomColorChild(perspectiveColorFrame(base, 1), CCPoint(7.5f, 0.0f));
		}
		goto perspective;
	}
	case 516: case 525: case 534: case 543: case 552: case 561: case 570: case 579: case 588: case 597:
	case 606: case 615: case 624: case 633: case 944: case 981: case 1025: case 1064: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		addCustomChild(m_objectKey == 1064 ? std::string("persp_block009_01b_001.png") : perspectiveFrame(base, 1), CCPoint(-7.5f, 0.0f), -1);
		addCustomChild(m_objectKey == 1064 ? std::string("persp_block009_01_001.png") : perspectiveFrame(base, 1), CCPoint(7.5f, 0.0f), -1);
		if (m_colorSprite) {
			addInternalCustomColorChild(perspectiveColorFrame(base, 1), CCPoint(-7.5f, 0.0f));
			addInternalCustomColorChild(perspectiveColorFrame(base, 1), CCPoint(7.5f, 0.0f));
		}
		goto perspective;
	}
	case 517: case 526: case 535: case 544: case 553: case 562: case 571: case 580: case 589: case 598:
	case 607: case 616: case 625: case 634: case 945: case 982: case 1026: case 1065: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		std::string frame = perspectiveFrame(base, 1);
		addCustomChild(frame, CCPointZero, -1);
		if (m_colorSprite)
			addInternalCustomColorChild(perspectiveColorFrame(base, 1), CCPointZero);
		goto perspective;
	}
	case 518: case 527: case 536: case 545: case 554: case 563: case 572: case 581: case 590: case 599:
	case 608: case 617: case 626: case 635: case 946: case 983: case 1027: case 1066: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		addCustomChild(perspectiveFrame(base, 3), CCPointZero, -1);
		CCSprite* sprite = addCustomChild(perspectiveFrame(base, 3), CCPointZero, -1);
		sprite->setFlipX(true);
		sprite->setRotation(90.0f);
		if (m_colorSprite) {
			addInternalCustomColorChild(perspectiveColorFrame(base, 3), CCPointZero);
			CCSprite* color = addInternalCustomColorChild(perspectiveColorFrame(base, 3), CCPointZero);
			color->setFlipX(true);
			color->setRotation(90.0f);
		}
		goto perspective;
	}
	case 519: case 528: case 537: case 546: case 555: case 564: case 573: case 582: case 591: case 600:
	case 609: case 618: case 627: case 636: case 947: case 984: case 1028: case 1067: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		addCustomChild(perspectiveFrame(base, 2), CCPoint(2.5f, 0.0f), -1);
		CCSprite* sprite = addCustomChild(perspectiveFrame(base, 2), CCPoint(0.0f, 2.5f), -1);
		sprite->setFlipX(true);
		sprite->setRotation(90.0f);
		if (m_colorSprite) {
			addInternalCustomColorChild(perspectiveColorFrame(base, 2), CCPoint(2.5f, 0.0f));
			CCSprite* color = addInternalCustomColorChild(perspectiveColorFrame(base, 2), CCPoint(0.0f, 2.5f));
			color->setFlipX(true);
			color->setRotation(90.0f);
		}
		goto perspective;
	}
	case 520: case 529: case 538: case 547: case 556: case 565: case 574: case 583: case 592: case 601:
	case 610: case 619: case 628: case 637: case 948: case 985: case 1029: case 1068: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		addCustomChild(perspectiveFrame(base, 3), CCPointZero, -1);
		if (m_colorSprite)
			addInternalCustomColorChild(perspectiveColorFrame(base, 3), CCPointZero);
		goto perspective;
	}
	case 521: case 530: case 539: case 548: case 557: case 566: case 575: case 584: case 593: case 602:
	case 611: case 620: case 629: case 638: case 949: case 986: case 1030: case 1069: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		addCustomChild(perspectiveFrame(base, 2), CCPointZero, -1);
		if (m_colorSprite)
			addInternalCustomColorChild(perspectiveColorFrame(base, 2), CCPointZero);
		goto perspective;
	}
	case 522: case 531: case 540: case 549: case 558: case 567: case 576: case 585: case 594: case 603:
	case 612: case 621: case 630: case 639: case 950: case 987: case 1031: case 1070: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		for (int i = 0; i < 4; i++) {
			std::string frame;
			if (m_objectKey == 1070 && (i == 3 || i == 1))
				frame = "persp_block009_05b_001.png";
			else
				frame = perspectiveFrame(base, 5);
			float x = i * 15.0f - 22.5f;
			addCustomChild(frame, CCPoint(x, x * 0.5f), -1)->setScale(1.01f);
			if (m_colorSprite)
				addInternalCustomColorChild(perspectiveColorFrame(base, 5), CCPoint(x, x * 0.5f))->setScale(1.01f);
		}
		goto perspective;
	}
	case 523: case 532: case 541: case 550: case 559: case 568: case 577: case 586: case 595: case 604:
	case 613: case 622: case 631: case 640: case 951: case 988: case 1032: case 1071: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		for (int i = 0; i < 3; i++) {
			std::string frame;
			if (i == 1 && m_objectKey == 1071)
				frame = "persp_block009_04b_001.png";
			else
				frame = perspectiveFrame(base, 4);
			float v = i * 10.0f - 10.0f;
			addCustomChild(frame, CCPoint(v, v), -1)->setScale(1.01f);
			if (m_colorSprite)
				addInternalCustomColorChild(perspectiveColorFrame(base, 4), CCPoint(v, v))->setScale(1.01f);
		}
		goto perspective;
	}
	case 641: {
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block003_part02_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_02_001.png");
		break;
	}
	case 642: {
		CCSprite* sprite = addCustomChild("block003_part02_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_03_001.png");
		break;
	}
	case 643:
		addCustomColorChild("block003_color_04_001.png");
		break;
	case 644:
		addCustomColorChild("block003_color_05_001.png");
		break;
	case 645:
		setDontDraw(true);
		addCustomChild("block003_part03_001.png", CCPointZero, -1)->setRotation(-90.0f);
		addCustomChild("block003_part03_001.png", CCPointZero, -1)->setRotation(90.0f);
		addCustomColorChild("block003_color_06_001.png");
		break;
	case 646:
		addCustomChild("block003_part03_001.png", CCPointZero, -1)->setRotation(90.0f);
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		addCustomColorChild("block003_color_05_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block003_color_02_001.png", CCPointZero)->setRotation(90.0f);
		break;
	case 647: {
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block003_part02_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_01_001.png");
		break;
	}
	case 648: {
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block003_part02_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_01_001.png");
		break;
	}
	case 649: {
		addCustomChild("block003_part01_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block003_part02_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_01_001.png");
		break;
	}
	case 650: {
		unk_0x1e4 = 0.4f;
		CCSprite* sprite = addCustomChild("block003_color_05_001.png", CCPointZero, -1);
		sprite->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		sprite->setColor(ccBLACK);
		unk_0x27e = true;
		break;
	}
	case 651:
		addCustomChild("block003_slope_01_001.png", CCPointZero, -1);
		addCustomColorChild(getColorFrame("block003_slope_01_001.png"));
		break;
	case 652:
		addCustomChild("block003_slope_02_001.png", CCPointZero, -1);
		addCustomColorChild(getColorFrame("block003_slope_02_001.png"));
		break;
	case 709: addCustomChild("block004_slope_01_001.png", CCPointZero, -1); break;
	case 710: addCustomChild("block004_slope_02_001.png", CCPointZero, -1); break;
	case 711: addCustomChild("block004_slope_01b_001.png", CCPointZero, -1); break;
	case 712: addCustomChild("block004_slope_02b_001.png", CCPointZero, -1); break;
	case 726: addCustomChild("block004_slope_01c_001.png", CCPointZero, -1); break;
	case 727: addCustomChild("block004_slope_02c_001.png", CCPointZero, -1); break;
	case 728: addCustomChild("block004_slope_01d_001.png", CCPointZero, -1); break;
	case 729: addCustomChild("block004_slope_02d_001.png", CCPointZero, -1); break;
	case 739: {
		CCSprite* sprite = addCustomChild("block003_part01_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_03_001.png");
		break;
	}
	case 757: case 957:
		addInternalCustomColorChild("block005_07_color_001.png", CCPointZero)->setScaleX(-1.0f);
		break;
	case 758: case 958:
		addCustomColorChild("block005_04_color_001.png");
		addInternalCustomColorChild("block005_04_color_001.png", CCPointZero)->setScaleX(-1.0f);
		break;
	case 807: case 808: case 1082:
		if (m_objectKey != 1082) {
			CCSprite* bg = addCustomChild("block007_bgcolor_002_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 807 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_color_001_001.png");
		break;
	case 809: case 810: case 1083:
		if (m_objectKey != 1083) {
			CCSprite* bg = addCustomChild("block007_bgcolor_003_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 809 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_color_002_001.png");
		addInternalCustomColorChild("block007_color_002_001.png", CCPoint(0.0f, 23.0f))->setRotation(-90.0f);
		break;
	case 811: case 812: case 1084:
		if (m_objectKey != 1084) {
			CCSprite* bg = addCustomChild("block007_bgcolor_004_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 811 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_color_008_001.png");
		addInternalCustomColorChild("block007_color_008_001.png", CCPointZero)->setRotation(180.0f);
		break;
	case 813: case 814: case 1085:
		if (m_objectKey != 1085) {
			CCSprite* bg = addCustomChild("block007_bgcolor_005_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 813 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_color_003_001.png");
		addInternalCustomColorChild("block007_color_002_001.png", CCPointZero);
		addInternalCustomColorChild("block007_color_002_001.png", CCPointZero)->setScaleX(-1.0f);
		break;
	case 815: case 816: case 1086:
		if (m_objectKey != 1086) {
			CCSprite* bg = addCustomChild("block007_bgcolor_006_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 815 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_color_003_001.png");
		addInternalCustomColorChild("block007_color_003_001.png", CCPointZero)->setRotation(90.0f);
		addInternalCustomColorChild("block007_color_003_001.png", CCPointZero)->setRotation(180.0f);
		addInternalCustomColorChild("block007_color_003_001.png", CCPointZero)->setRotation(270.0f);
		break;
	case 817: case 818: case 1087:
		if (m_objectKey != 1087) {
			CCSprite* bg = addCustomChild("block007_bgcolor_001_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 817 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_06_color_001.png");
		addInternalCustomColorChild("block007_06_color_001.png", CCPointZero)->setRotation(90.0f);
		addInternalCustomColorChild("block007_06_color_001.png", CCPointZero)->setRotation(180.0f);
		addInternalCustomColorChild("block007_06_color_001.png", CCPointZero)->setRotation(270.0f);
		break;
	case 819: case 820: case 1088:
		if (m_objectKey != 1088) {
			CCSprite* bg = addCustomChild("block007_bgcolor_007_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 819 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_07_color_001.png");
		break;
	case 821: case 822: case 1089:
		if (m_objectKey != 1089) {
			CCSprite* bg = addCustomChild("block007_bgcolor_008_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 821 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			CCSprite* bg2 = addCustomChild("block007_bgcolor_008_001.png", CCPointZero, -1);
			bg2->setScaleX(-1.0f);
			bg2->setColor(ccBLACK);
			bg2->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_08_color_001.png");
		break;
	case 823: case 824: {
		CCSprite* bg = addCustomChild("block007_bgcolor_001_001.png", CCPointZero, -1);
		bg->setColor(ccBLACK);
		setColor(ccBLACK);
		float opacity = m_objectKey == 823 ? 0.5f : 0.7f;
		unk_0x1e4 = opacity;
		bg->setOpacity((GLubyte)(opacity * 255.0f));
		unk_0x1e1 = true;
		unk_0x1e0 = true;
		break;
	}
	case 825:
		addCustomColorChild("block007_bgcolor_001_001.png");
		setColor(ccBLACK);
		unk_0x1e1 = true;
		break;
	case 826: case 827: case 1091:
		if (m_objectKey != 1091) {
			CCSprite* bg = addCustomChild("block007_bgcolor_009_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 826 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_slope_01_color_001.png");
		break;
	case 828: case 829: case 1092:
		if (m_objectKey != 1092) {
			unk_0x1e4 = m_objectKey == 828 ? 0.5f : 0.7f;
			CCSprite* bg = addCustomChild("block007_bgcolor_010_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			CCSprite* bg2 = addCustomChild("block007_bgcolor_011_001.png", CCPointZero, -1);
			bg2->setColor(ccBLACK);
			bg2->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			setColor(ccBLACK);
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_slope_02_color_001.png");
		break;
	case 830: case 831: case 1093:
		if (m_objectKey != 1093) {
			CCSprite* bg = addCustomChild("block007_bgcolor_001_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 830 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_slope_square_01_color_001.png");
		break;
	case 832: case 833: case 1094:
		if (m_objectKey != 1094) {
			CCSprite* bg = addCustomChild("block007_bgcolor_001_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			float opacity = m_objectKey == 832 ? 0.5f : 0.7f;
			unk_0x1e4 = opacity;
			bg->setOpacity((GLubyte)(opacity * 255.0f));
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_slope_square_02_color_001.png");
		break;
	case 841: case 846: case 847: case 848:
		setDefaultSecondaryColorMode(1011);
		break;
	case 842:
		addCustomChild("block007b_05_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block007b_03_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		addCustomColorChild("block007b_02_color_001.png");
		setDefaultSecondaryColorMode(1011);
		break;
	case 843:
		addCustomChild("block007b_03_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		setDefaultSecondaryColorMode(1011);
		break;
	case 844:
		addCustomChild("block007b_03_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		addCustomColorChild("block007b_04_color_001.png");
		setDefaultSecondaryColorMode(1011);
		break;
	case 845:
		addCustomChild("block007b_05_001.png", CCPointZero, -1)->setRotation(90.0f);
		addCustomChild("block007b_05_001.png", CCPointZero, -1)->setRotation(180.0f);
		addCustomChild("block007b_05_001.png", CCPointZero, -1)->setRotation(270.0f);
		setDefaultSecondaryColorMode(1011);
		break;
	case 856:
		addInternalCustomColorChild("block008_06_color_b_001.png", CCPointZero);
		break;
	case 861: {
		addCustomColorChild("block008_05_color_001.png");
		CCSprite* sprite = addInternalCustomColorChild("block008_06_color_b_001.png", CCPointZero);
		sprite->setScaleX(-1.0f);
		sprite->setRotation(-90.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 862:
		addCustomColorChild("block008_03_color_001.png");
		addInternalCustomColorChild("block008_06_color_b_001.png", CCPointZero);
		setDefaultSecondaryColorMode(1012);
		break;
	case 863: {
		addCustomColorChild("block008_05_color_001.png");
		addInternalCustomColorChild("block008_06_color_b_001.png", CCPointZero);
		CCSprite* sprite = addInternalCustomColorChild("block008_06_color_b_001.png", CCPointZero);
		sprite->setScaleX(-1.0f);
		sprite->setRotation(-90.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 867: case 868: case 869: case 870: case 871: case 872: case 873: case 874: case 877: case 878:
	case 880: case 881: case 882: case 883: case 884: case 885: case 888: case 889: case 891: case 893:
	case 894: case 1062: case 1159: case 1160: case 1161: case 1266: case 1267:
		setDefaultSecondaryColorMode(1012);
		break;
	case 886:
		addCustomChild("block009b_slope_01_001.png", CCPointZero, -1);
		addCustomColorChild(getColorFrame("block009b_slope_01_001.png"));
		break;
	case 887:
		addCustomChild("block009b_slope_02_001.png", CCPointZero, -1);
		addCustomColorChild(getColorFrame("block009b_slope_02_001.png"));
		break;
	case 890:
		addCustomColorChild("block009c_color_01_001.png");
		addInternalCustomColorChild("block009c_color_01_001.png", CCPointZero)->setRotation(-90.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	case 895:
		addCustomColorChild("block009c_slope_01_color_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block009c_slope_01_color_001.png", CCPointZero)->setRotation(-45.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	case 896:
		addCustomColorChild("block009c_slope_02_color_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block009c_slope_02_color_001.png", CCPointZero)->setRotation(-30.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	case 902: {
		setDontDraw(true);
		const char* base = ObjectToolbox::perspectiveBlockFrame(m_objectKey);
		for (int i = 0; i < 4; i++) {
			float x = i * 15.0f - 22.5f;
			float y = 0.5f * x;
			addCustomChild(perspectiveFrame(base, 6), CCPoint(x, y), -1)->setScale(1.01f);
			if (m_colorSprite)
				addInternalCustomColorChild(perspectiveColorFrame(base, 6), CCPoint(x, y))->setScale(1.01f);
		}
		goto perspective;
	}
	case 920:
		addCustomColorChild("Fire_03_2_looped_001.png")->setDontDraw(true);
		addInternalCustomColorChild("Fire_03_2_looped_001.png", CCPointZero)->setScale(2.0f);
		break;
	case 921:
		addCustomColorChild("Fire_04_2_looped_004.png")->setDontDraw(true);
		addInternalCustomColorChild("Fire_04_2_looped_004.png", CCPointZero)->setScale(2.0f);
		break;
	case 923:
		addCustomColorChild("Fire_01_2_looped_001.png")->setDontDraw(true);
		addInternalCustomColorChild("Fire_01_2_looped_001.png", CCPointZero)->setScale(2.0f);
		break;
	case 924:
		addCustomColorChild("Fire_02_2_looped_001.png")->setDontDraw(true);
		addInternalCustomColorChild("Fire_02_2_looped_001.png", CCPointZero)->setScale(2.0f);
		break;
	case 925:
		m_bDontDraw = true;
		m_dontApplyFade = true;
		m_dontApplyEffect = true;
		for (int i = 15; i < 105; i += 30)
			addCustomChild("d_rainbow_01_001.png", CCPointZero, -1)->setRotation((float)i);
		break;
	case 926:
		m_bDontDraw = true;
		m_dontApplyFade = true;
		m_dontApplyEffect = true;
		for (int i = 15; i < 105; i += 30)
			addCustomChild("d_rainbow_02_001.png", CCPointZero, -1)->setRotation((float)i);
		break;
	case 928: case 1239: {
		CCSprite* sprite = addCustomChild(m_objectKey != 1239 ? "block010_piece_04_001.png" : "block010_piece_03_001.png", CCPointZero, 1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 931: case 935: case 1229: case 1230: case 1231: case 1238: {
		int key = m_objectKey;
		addCustomChild((key == 1238 || key == 1231 || key == 931) ? "block010_piece_06_001.png" : "block010_piece_05_001.png", CCPointZero, 1);
		addCustomChild((key != 935 && key != 1231) ? "block010_piece_03_001.png" : "block010_piece_04_001.png", CCPointZero, 1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild((key == 931 || key == 1229) ? "block010_piece_04_001.png" : "block010_piece_03_001.png", CCPointZero, 1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 932: case 1240:
		addCustomChild(m_objectKey == 1240 ? "block010_piece_04_001.png" : "block010_piece_03_001.png", CCPointZero, 1);
		break;
	case 939: {
		CCSprite* shine = CCSprite::createWithSpriteFrameName("d_flower01_01_shine_001.png");
		m_colorSprite->addChild(shine, 10);
		shine->setPosition(CCPoint(m_colorSprite->getContentSize().width * 0.5f, m_colorSprite->getContentSize().height * 0.5f));
		break;
	}
	case 1019: case 1020: case 1021: {
		const char* frame = ObjectToolbox::sharedState()->intKeyToFrame(m_objectKey);
		for (int i = 45; i < 360; i += 45)
			addCustomChild(frame, CCPointZero, -1)->setRotation((float)i);
		break;
	}
	case 1049:
		if (!m_editorEnabled) break;
		addCustomChild("edit_eToggleBtn2_001.png", CCPointZero, -1)->setTag(998);
		unk_0x1e0 = true;
		m_hasCustomChildren = false;
		break;
	case 1050: case 1051: case 1052: {
		CCSprite* wave = addCustomChild(m_objectKey == 1050 ? "d_animWave_01_001.png" : m_objectKey == 1051 ? "d_animWave_02_001.png" : "d_animWave_03_001.png", CCPointZero, -1);
		wave->setTag(1);
		if (CCDirector::sharedDirector()->getContentScaleFactor() < 4.0f)
			wave->setPosition(wave->getPosition() + CCPoint(0.0f, CCDirector::sharedDirector()->getContentScaleFactor() >= 4.0f ? -0.08f : -0.22f));
		else
			setDontDraw(true);
		break;
	}
	case 1055: case 1056: case 1057:
		for (int i = 0; i < 3; i++) {
			int key = m_objectKey;
			const char* frame = (key == 1057 || (i == 1 && key == 1056)) ? "d_pickupCircle_01_001.png" : "d_pickupCircle_02_001.png";
			CCPoint offset;
			if (i == 1) offset = CCPoint(-0.18f, 0.18f);
			else if (i == 2) offset = CCPoint(0.0f, 0.18f);
			else offset = CCPoint(-0.18f, 0.0f);
			CCSprite* sprite = addCustomChild(frame, CCPointZero, -1);
			bool flipX = i <= 1;
			sprite->setFlipX(flipX);
			bool flipY = (unsigned int)(i - 1) <= 1;
			sprite->setFlipY(flipY);
			sprite->setPosition(sprite->getPosition() + offset);
			if (m_glowSprite) {
				CCSprite* glow = CCSprite::createWithSpriteFrameName(getGlowFrame(frame).c_str());
				glow->setFlipX(flipX);
				glow->setFlipY(flipY);
				m_glowSprite->addChild(glow);
				glow->setPosition(m_glowSprite->convertToNodeSpace(CCPointZero) + offset);
			}
		}
		break;
	case 1075: {
		addCustomChild("block003_part01_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block003_part01_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_02_001.png");
		break;
	}
	case 1076: {
		addCustomChild("block003_part01_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block003_part01_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block003_part01_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_01_001.png");
		break;
	}
	case 1077: {
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block003_part02_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block003_part01_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_01_001.png");
		break;
	}
	case 1078: case 1095:
		if (m_objectKey == 1078) {
			CCSprite* bg = addCustomChild("block007_bgcolor_012_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			unk_0x1e4 = 0.5f;
			bg->setOpacity(127);
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_color_005_001.png");
		addInternalCustomColorChild("block007_color_005_001.png", CCPointZero)->setRotation(90.0f);
		addInternalCustomColorChild("block007_color_005_001.png", CCPointZero)->setRotation(180.0f);
		addInternalCustomColorChild("block007_color_005_001.png", CCPointZero)->setRotation(270.0f);
		break;
	case 1079: case 1080: case 1081: case 1096: case 1097: case 1098: {
		if (m_objectKey <= 1081) {
			CCSprite* bg = addCustomChild("block007_bgcolor_013_001.png", CCPointZero, -1);
			bg->setColor(ccBLACK);
			setColor(ccBLACK);
			unk_0x1e4 = 0.5f;
			bg->setOpacity(127);
			unk_0x1e1 = true;
			unk_0x1e0 = true;
		}
		addCustomColorChild("block007_color_006_001.png");
		addInternalCustomColorChild("block007_color_006_001.png", CCPointZero)->setScaleY(-1.0f);
		int key = m_objectKey;
		if (key != 1096 && key != 1079) {
			addInternalCustomColorChild("block007_color_005_001.png", CCPoint(-7.5f, 0.0f));
			key = m_objectKey;
		}
		if (key == 1098 || key == 1081)
			addInternalCustomColorChild("block007_color_005_001.png", CCPoint(7.5f, 0.0f))->setScaleX(-1.0f);
		break;
	}
	case 1108:
		addCustomChild("block007_bgcolor_010_001.png", CCPointZero, -1);
		addCustomChild("block007_bgcolor_011_001.png", CCPointZero, -1);
		break;
	case 1123:
		addCustomChild("block008_topcolor_15_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		break;
	case 1126:
		addCustomChild("block008_topcolor_24b_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block008_topcolor_15_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		break;
	case 1127: {
		addCustomChild("block008_topcolor_24b_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block008_topcolor_24b_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block008_topcolor_24b_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 1132:
		setDontDraw(true);
		addCustomChild("block008_topcolor_22_001.png", CCPointZero, -1)->setRotation(45.0f);
		break;
	case 1133:
		setDontDraw(true);
		addCustomChild("block008_topcolor_23_001.png", CCPointZero, -1)->setRotation(45.0f);
		break;
	case 1134:
		setDontDraw(true);
		addCustomChild("block008_topcolor_25_001.png", CCPointZero, -1)->setRotation(45.0f);
		break;
	case 1135:
		setDontDraw(true);
		addCustomChild("block008_topcolor_26_001.png", CCPointZero, -1)->setRotation(45.0f);
		break;
	case 1136:
		setDontDraw(true);
		addCustomChild("block008_topcolor_27_001.png", CCPointZero, -1)->setRotation(45.0f);
		break;
	case 1137:
		setDontDraw(true);
		addCustomChild("block008_topcolor_28_001.png", CCPointZero, -1)->setRotation(45.0f);
		break;
	case 1157:
		addCustomChild("smallOutline_04_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame("smallOutline_04_001.png"), CCPointZero)->setScaleX(-1.0f);
		break;
	case 1162:
		addCustomColorChild("block006_color_01_001.png");
		break;
	case 1163:
		addCustomColorChild("block006_color_02_001.png");
		break;
	case 1164:
		addCustomColorChild("block006_color_03_001.png");
		break;
	case 1165:
		addCustomColorChild("block006_color_01_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block006_color_01_001.png", CCPointZero)->setRotation(-90.0f);
		addInternalCustomColorChild("block006_color_01_001.png", CCPointZero)->setRotation(90.0f);
		break;
	case 1166:
		addCustomColorChild("block006_color_05_001.png");
		break;
	case 1167:
		addCustomColorChild("block006_color_01_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block006_color_01_001.png", CCPointZero)->setRotation(-90.0f);
		break;
	case 1168:
		addCustomColorChild("block006_color_04_001.png");
		break;
	case 1169:
		addCustomColorChild("block006_color_04_001.png");
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleX(-1.0f);
		break;
	case 1170:
		addCustomColorChild("block006_color_06_001.png");
		break;
	case 1171:
		addCustomColorChild("block006_color_04_001.png");
		addInternalCustomColorChild("block006_color_01_001.png", CCPointZero)->setRotation(90.0f);
		break;
	case 1172: {
		addCustomColorChild("block006_color_04_001.png");
		CCSprite* sprite = addInternalCustomColorChild("block006_color_02_001.png", CCPointZero);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 1173:
		addCustomColorChild("block006_color_02_001.png");
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setRotation(180.0f);
		break;
	case 1174:
		addCustomColorChild("block006_color_02_001.png");
		addInternalCustomColorChild("block006_color_01_001.png", CCPointZero)->setScaleY(-1.0f);
		break;
	case 1175:
		addCustomColorChild("block006_color_03_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block006_color_03_001.png", CCPointZero)->setScaleY(-1.0f);
		break;
	case 1176:
		addCustomColorChild("block006_color_03_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block006_color_03_001.png", CCPointZero)->setRotation(-90.0f);
		break;
	case 1177: {
		addCustomColorChild("block006_color_04_001.png");
		CCSprite* sprite = addInternalCustomColorChild("block006_color_04_001.png", CCPointZero);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 1178: {
		addCustomColorChild("block006_color_04_001.png");
		CCSprite* sprite = addInternalCustomColorChild("block006_color_04_001.png", CCPointZero);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleY(-1.0f);
		break;
	}
	case 1179: {
		addCustomColorChild("block006_color_04_001.png");
		CCSprite* sprite = addInternalCustomColorChild("block006_color_04_001.png", CCPointZero);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleY(-1.0f);
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleX(-1.0f);
		break;
	}
	case 1180:
		addCustomColorChild("block006_color_04_001.png");
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleY(-1.0f);
		break;
	case 1181:
		addCustomColorChild("block006_color_01_001.png");
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleY(-1.0f);
		break;
	case 1182: {
		addCustomColorChild("block006_color_01_001.png");
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleY(-1.0f);
		CCSprite* sprite = addInternalCustomColorChild("block006_color_04_001.png", CCPointZero);
		sprite->setScaleY(-1.0f);
		sprite->setScaleX(-1.0f);
		break;
	}
	case 1183: {
		addCustomColorChild("block006_color_04_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block006_color_01_001.png", CCPointZero)->setRotation(-90.0f);
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleX(-1.0f);
		CCSprite* sprite = addInternalCustomColorChild("block006_color_04_001.png", CCPointZero);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 1184: {
		addCustomColorChild("block006_color_04_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block006_color_01_001.png", CCPointZero)->setRotation(-90.0f);
		CCSprite* sprite = addInternalCustomColorChild("block006_color_04_001.png", CCPointZero);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 1185:
		addCustomColorChild("block006_color_04_001.png");
		addInternalCustomColorChild("block006_color_01_001.png", CCPointZero)->setScaleY(-1.0f);
		addInternalCustomColorChild("block006_color_04_001.png", CCPointZero)->setScaleX(-1.0f);
		break;
	case 1187:
		addCustomColorChild("block006_slope_01_color_001.png");
		break;
	case 1188:
		addCustomColorChild("block006_slope_02_color_001.png");
		break;
	case 1189:
		addCustomColorChild("block006_slope_square_01_color_001.png");
		break;
	case 1190:
		addCustomColorChild("block006_slope_square_02_color_001.png");
		break;
	case 1197:
		addCustomChild("block006_color_01_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		break;
	case 1203: case 1221: {
		CCSprite* sprite = addCustomChild(m_frame, CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setRotation(-90.0f);
		if (m_glowSprite) {
			CCSprite* glow = addInternalGlowChild(getGlowFrame(m_frame), CCPointZero);
			glow->setScaleX(-1.0f);
			glow->setRotation(-90.0f);
		}
		break;
	}
	case 1204: case 1222: {
		const char* frame = m_objectKey == 1222 ? "blockOutlineThickb_02_001.png" : "blockOutlineThick_02_001.png";
		CCSprite* sprite = addCustomChild(frame, CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setRotation(-90.0f);
		addCustomChild(frame, CCPointZero, -1)->setRotation(90.0f);
		if (m_glowSprite) {
			CCSprite* glow = addInternalGlowChild(getGlowFrame(frame), CCPointZero);
			glow->setScaleX(-1.0f);
			glow->setRotation(-90.0f);
			addInternalGlowChild(getGlowFrame(frame), CCPointZero)->setRotation(90.0f);
		}
		break;
	}
	case 1208:
		addCustomChild("blockOutlineThick_07_001.png", CCPointZero, -1)->setRotation(90.0f);
		addCustomChild("blockOutlineThick_07_001.png", CCPointZero, -1)->setRotation(180.0f);
		addCustomChild("blockOutlineThick_07_001.png", CCPointZero, -1)->setRotation(270.0f);
		if (m_glowSprite) {
			addInternalGlowChild(getGlowFrame("blockOutlineThick_07_001.png"), CCPointZero)->setRotation(90.0f);
			addInternalGlowChild(getGlowFrame("blockOutlineThick_07_001.png"), CCPointZero)->setRotation(180.0f);
			addInternalGlowChild(getGlowFrame("blockOutlineThick_07_001.png"), CCPointZero)->setRotation(270.0f);
		}
		break;
	case 1209: case 1226:
		addCustomChild(m_frame, CCPointZero, -1)->setScaleY(-1.0f);
		if (m_glowSprite)
			addInternalGlowChild(getGlowFrame(m_frame), CCPointZero)->setScaleY(-1.0f);
		break;
	case 1210: case 1227:
		addCustomChild(m_frame, CCPointZero, -1)->setRotation(90.0f);
		addCustomChild(m_frame, CCPointZero, -1)->setRotation(180.0f);
		addCustomChild(m_frame, CCPointZero, -1)->setRotation(270.0f);
		if (m_glowSprite) {
			addInternalGlowChild(getGlowFrame(m_frame), CCPointZero)->setRotation(90.0f);
			addInternalGlowChild(getGlowFrame(m_frame), CCPointZero)->setRotation(180.0f);
			addInternalGlowChild(getGlowFrame(m_frame), CCPointZero)->setRotation(270.0f);
		}
		break;
	case 1232: case 1233: case 1234: case 1235: case 1236: case 1237: {
		int key = m_objectKey;
		addCustomChild(key != 1236 ? "block010_piece_03_001.png" : "block010_piece_04_001.png", CCPointZero, 1);
		addCustomChild((unsigned int)(key - 1235) > 2 ? "block010_piece_03_001.png" : "block010_piece_04_001.png", CCPointZero, 1)->setScaleX(-1.0f);
		addCustomChild((unsigned int)(key - 1232) < 2 ? "block010_piece_03_001.png" : "block010_piece_04_001.png", CCPointZero, 1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild((key == 1237 || key == 1232) ? "block010_piece_03_001.png" : "block010_piece_04_001.png", CCPointZero, 1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 1246: {
		addCustomChild("block008_topcolor_11_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block008_topcolor_11_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block008_topcolor_11_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		break;
	}
	case 1247: case 1277: case 1278:
		if (m_objectKey != 1278) {
			addCustomChild("block009c_line_01_001.png", CCPointZero, 1)->setTag(997);
			addCustomColorChild("block009c_color_02_001.png");
			setDefaultSecondaryColorMode(1012);
		}
		if (m_objectKey != 1277) {
			CCSprite* line = addCustomChild("block009c_line_01_001.png", CCPointZero, 1);
			line->setTag(997);
			line->setScaleY(-1.0f);
			CCSprite* bg = addCustomChild("block009c_color_02_001.png", CCPointZero, 1);
			bg->setColor(ccBLACK);
			unk_0x1e4 = 0.3f;
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			bg->setScaleY(-1.0f);
			unk_0x1e0 = true;
		}
		break;
	case 1248: case 1279: {
		addCustomChild("block009c_line_03_001.png", CCPointZero, 1)->setTag(997);
		CCSprite* line = addCustomChild("block009c_line_03_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleX(-1.0f);
		line->setRotation(-90.0f);
		if (m_objectKey == 1248) {
			line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
			line->setTag(997);
			line->setScaleX(-1.0f);
			line->setScaleY(-1.0f);
			CCSprite* bg = addCustomChild("block009c_color_04_001.png", CCPointZero, 1);
			bg->setColor(ccBLACK);
			unk_0x1e4 = 0.3f;
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			bg->setScaleY(-1.0f);
			bg->setScaleX(-1.0f);
			unk_0x1e0 = true;
		}
		addCustomColorChild("block009c_color_03_001.png");
		CCSprite* color = addInternalCustomColorChild("block009c_color_03_001.png", CCPointZero);
		setDefaultSecondaryColorMode(1012);
		color->setScaleY(-1.0f);
		color->setRotation(90.0f);
		break;
	}
	case 1249: case 1280: {
		unk_0x1e4 = 0.3f;
		CCSprite* line = addCustomChild("block009c_line_03_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleX(-1.0f);
		line->setScaleY(-1.0f);
		line = addCustomChild("block009c_line_03_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleX(-1.0f);
		line->setRotation(90.0f);
		CCSprite* bg = addCustomChild("block009c_color_03_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		bg->setScaleX(-1.0f);
		bg->setRotation(90.0f);
		bg = addCustomChild("block009c_color_03_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		bg->setScaleX(-1.0f);
		bg->setScaleY(-1.0f);
		unk_0x1e0 = true;
		if (m_objectKey != 1280) {
			addCustomChild("block009c_line_02_001.png", CCPointZero, 1)->setTag(997);
			addCustomColorChild("block009c_color_04_001.png");
			setDefaultSecondaryColorMode(1012);
		}
		break;
	}
	case 1250: case 1281: {
		unk_0x1e4 = 0.3f;
		CCSprite* line = addCustomChild("block009c_line_03_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleX(-1.0f);
		line = addCustomChild("block009c_line_03_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setRotation(90.0f);
		CCSprite* bg = addCustomChild("block009c_color_03_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		bg->setRotation(90.0f);
		unk_0x1e0 = true;
		CCSprite* color = addCustomColorChild("block009c_color_05_001.png");
		if (m_objectKey == 1281) {
			color->setDontDraw(true);
		} else {
			line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
			line->setTag(997);
			line->setScaleY(-1.0f);
		}
		addInternalCustomColorChild("block009c_color_03_001.png", CCPointZero)->setScaleX(-1.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1251: {
		addCustomColorChild("block009c_color_01_001.png");
		CCSprite* color = addInternalCustomColorChild("block009c_color_03_001.png", CCPointZero);
		color->setScaleY(-1.0f);
		color->setRotation(90.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1252:
		addCustomColorChild("block009c_color_05_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block009c_color_03_001.png", CCPointZero)->setRotation(-90.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	case 1253: case 1282: {
		unk_0x1e4 = 0.3f;
		addCustomChild("block009c_line_02_001.png", CCPointZero, 1)->setTag(997);
		CCSprite* line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleX(-1.0f);
		CCSprite* bg = addCustomChild("block009c_color_05_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		bg->setScaleX(-1.0f);
		bg->setScaleY(-1.0f);
		unk_0x1e0 = true;
		if (m_objectKey == 1253) {
			line = addCustomChild("block009c_line_01_001.png", CCPointZero, 1);
			line->setTag(997);
			line->setScaleY(-1.0f);
			bg = addCustomChild("block009c_color_02_001.png", CCPointZero, 1);
			bg->setColor(ccBLACK);
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			bg->setScaleY(-1.0f);
		}
		addCustomColorChild("block009c_color_04_001.png");
		CCSprite* color = addInternalCustomColorChild("block009c_color_05_001.png", CCPointZero);
		color->setScaleX(-1.0f);
		color->setRotation(-90.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1254: case 1283: {
		unk_0x1e4 = 0.3f;
		CCSprite* line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleY(-1.0f);
		line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleX(-1.0f);
		line->setScaleY(-1.0f);
		CCSprite* bg = addCustomChild("block009c_color_04_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		bg->setScaleX(-1.0f);
		bg->setScaleY(-1.0f);
		bg = addCustomChild("block009c_color_05_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		bg->setScaleY(-1.0f);
		bg->setRotation(-90.0f);
		unk_0x1e0 = true;
		addCustomColorChild("block009c_color_05_001.png");
		if (m_objectKey == 1254) {
			addCustomChild("block009c_line_01_001.png", CCPointZero, 1)->setTag(997);
			addInternalCustomColorChild("block009c_color_02_001.png", CCPointZero);
		}
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1255: case 1284: case 1285: case 1286: {
		unk_0x1e4 = 0.3f;
		if (m_objectKey != 1285) {
			addCustomChild("block009c_line_02_001.png", CCPointZero, 1)->setTag(997);
			CCSprite* line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
			line->setTag(997);
			line->setScaleX(-1.0f);
			line->setScaleY(-1.0f);
			CCSprite* bg = addCustomChild("block009c_color_04_001.png", CCPointZero, 1);
			bg->setColor(ccBLACK);
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			bg->setScaleX(-1.0f);
			bg->setScaleY(-1.0f);
		}
		if (m_objectKey != 1284) {
			CCSprite* line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
			line->setTag(997);
			line->setScaleX(-1.0f);
			if (m_objectKey != 1286) {
				line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
				line->setTag(997);
				line->setScaleY(-1.0f);
				CCSprite* bg = addCustomChild("block009c_color_05_001.png", CCPointZero, 1);
				bg->setColor(ccBLACK);
				bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
				bg->setScaleX(-1.0f);
				bg->setRotation(90.0f);
			}
			CCSprite* bg = addCustomChild("block009c_color_05_001.png", CCPointZero, 1);
			bg->setColor(ccBLACK);
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			bg->setScaleX(-1.0f);
			bg->setScaleY(-1.0f);
		}
		unk_0x1e0 = true;
		if (m_objectKey == 1285)
			addCustomColorChild("block009c_color_05_001.png");
		else
			addCustomColorChild("block009c_color_04_001.png");
		if (m_objectKey == 1255)
			addInternalCustomColorChild("block009c_color_05_001.png", CCPointZero);
		if (m_objectKey != 1284) {
			CCSprite* color = addInternalCustomColorChild("block009c_color_05_001.png", CCPointZero);
			color->setScaleX(-1.0f);
			color->setRotation(-90.0f);
		}
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1256: {
		CCSprite* bg = addCustomChild("block009c_color_08_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		unk_0x1e4 = 0.3f;
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		unk_0x1e0 = true;
		addCustomColorChild("block009c_color_06_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block009c_color_06_001.png", CCPointZero)->setRotation(-45.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1257: {
		CCSprite* bg = addCustomChild("block009c_color_09_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		unk_0x1e4 = 0.3f;
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		unk_0x1e0 = true;
		addCustomColorChild("block009c_color_07_001.png")->setDontDraw(true);
		addInternalCustomColorChild("block009c_color_07_001.png", CCPointZero)->setRotation(-30.0f);
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1258: {
		CCSprite* bg = addCustomChild("block009c_color_06_001.png", CCPointZero, 1);
		bg->setRotation(-45.0f);
		bg->setColor(ccBLACK);
		unk_0x1e4 = 0.3f;
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		unk_0x1e0 = true;
		addCustomColorChild("block009c_color_08_001.png");
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1259: {
		CCSprite* bg = addCustomChild("block009c_color_07_001.png", CCPointZero, 1);
		bg->setRotation(-30.0f);
		bg->setColor(ccBLACK);
		unk_0x1e4 = 0.3f;
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		unk_0x1e0 = true;
		addCustomColorChild("block009c_color_09_001.png");
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1275: {
		m_bDontDraw = true;
		CCSprite* sprite = addCustomChild(m_frame, CCPointZero, -1);
		sprite->setTag(1);
		addCustomColorChild(getColorFrame(m_frame));
		setDefaultSecondaryColorMode(1011);
		sprite->addChild(m_colorSprite, 1);
		m_colorSprite->setPosition(sprite->convertToNodeSpace(CCPointZero));
		break;
	}
	case 1287: case 1288: {
		unk_0x1e4 = 0.3f;
		unk_0x1e0 = true;
		addCustomChild("block009c_line_01_001.png", CCPointZero, 1)->setTag(997);
		CCSprite* line = addCustomChild("block009c_line_02_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleX(-1.0f);
		line->setScaleY(-1.0f);
		addCustomColorChild("block009c_color_02_001.png");
		setDefaultSecondaryColorMode(1012);
		if (m_objectKey == 1287) {
			CCSprite* bg = addCustomChild("block009c_color_04_001.png", CCPointZero, 1);
			bg->setColor(ccBLACK);
			unk_0x1e4 = 0.3f;
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			bg->setScaleY(-1.0f);
			bg->setScaleX(-1.0f);
		} else {
			CCSprite* bg = addCustomChild("block009c_color_05_001.png", CCPointZero, 1);
			bg->setColor(ccBLACK);
			unk_0x1e4 = 0.3f;
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			bg->setRotation(270.0f);
			addInternalCustomColorChild("block009c_color_05_001.png", CCPointZero)->setScaleX(-1.0f);
		}
		break;
	}
	case 1289: case 1290: {
		unk_0x1e4 = 0.3f;
		unk_0x1e0 = true;
		CCSprite* line = addCustomChild("block009c_line_01_001.png", CCPointZero, 1);
		line->setTag(997);
		line->setScaleY(-1.0f);
		addCustomChild("block009c_line_02_001.png", CCPointZero, 1)->setTag(997);
		CCSprite* bg = addCustomChild("block009c_color_02_001.png", CCPointZero, 1);
		bg->setColor(ccBLACK);
		bg->setScaleY(-1.0f);
		unk_0x1e4 = 0.3f;
		bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
		if (m_objectKey == 1289) {
			addCustomColorChild("block009c_color_04_001.png");
		} else {
			addCustomColorChild("block009c_color_05_001.png")->setDontDraw(true);
			addInternalCustomColorChild("block009c_color_05_001.png", CCPointZero)->setRotation(90.0f);
			bg = addCustomChild("block009c_color_05_001.png", CCPointZero, 1);
			bg->setColor(ccBLACK);
			unk_0x1e4 = 0.3f;
			bg->setOpacity((GLubyte)(255.0f * unk_0x1e4));
			bg->setScaleX(-1.0f);
			bg->setRotation(-180.0f);
		}
		setDefaultSecondaryColorMode(1012);
		break;
	}
	case 1294: case 1296:
		addCustomColorChild("block005_07_color_001.png");
		break;
	case 1295: case 1297:
		addCustomColorChild("block005_04_color_001.png");
		break;
	case 1298: {
		addCustomChild("block003_part01_001.png", CCPointZero, -1)->setScaleX(-1.0f);
		addCustomChild("block003_part01_001.png", CCPointZero, -1)->setScaleY(-1.0f);
		CCSprite* sprite = addCustomChild("block003_part02_001.png", CCPointZero, -1);
		sprite->setScaleX(-1.0f);
		sprite->setScaleY(-1.0f);
		addCustomColorChild("block003_color_01_001.png");
		break;
	}
	case 1299: addCustomColorChild("block005_02_color_001.png"); break;
	case 1300: addCustomColorChild("block005_03_color_001.png"); break;
	case 1301: addCustomColorChild("block005_04_color_001.png"); break;
	case 1302: addCustomColorChild("block005_10_color_001.png"); break;
	case 1303: addCustomColorChild("block005_11_color_001.png"); break;
	case 1304:
		addCustomColorChild("block005_06_color_001.png");
		unk_0x230 = 30.0f;
		unk_0x234 = 30.0f;
		m_useCustomContentSize = true;
		break;
	case 1305: addCustomColorChild("block005_slope_01_color_001.png"); break;
	case 1306: addCustomColorChild("block005_slope_02_color_001.png"); break;
	case 1307: addCustomColorChild("block005_slope_square_01_color_001.png"); break;
	case 1308: addCustomColorChild("block005_slope_square_02_color_001.png"); break;
	case 1322: addCustomColorChild("block006_color_02_001.png"); break;
	case 1325: addCustomColorChild("block006_slope_square_01_color_001.png"); break;
	case 1326: addCustomColorChild("block006_slope_square_02_color_001.png"); break;
	}
	m_isDetailColorObject = !getRelativeSpriteColor(1);
	return;
perspective:
	m_isTintObject = false;
	m_type = Decoration;
	m_objectZ = m_hasCustomChildren ? -7 : -6;
	m_zLayer = getMainColorMode() == 1003 ? 3 : 1;
	if ((m_objectKey >= 578 && m_objectKey <= 622) || m_objectKey == 902) {
		setDefaultMainColorMode(3);
		m_objectZ = -6;
	}
	m_isDetailColorObject = !getRelativeSpriteColor(1);
}

// @0x26d150
void GameObject::setupCoinAnimation() {
	unk_0x22c = true;
	bool unique = PLAY_LAYER->hasUniqueCoin(this);
	const char* name;
	if (m_type == unkKey1329)
		name = unique ? "secretCoin_2_b" : "secretCoin_2";
	else
		name = unique ? "secretCoin_b" : "secretCoin";

	CCArray* frames = CCArray::create();
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_01_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_02_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_03_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_04_001.png", name)->getCString()));
	setMyAction(CCRepeatForever::create(CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, 0.115f))));

	if (unique) m_particleAdded = false;
}

// @0x26d310
void GameObject::setupCoinArt() {
	if (m_editorEnabled)
		return;
	setupCoinAnimation();
	if (PLAY_LAYER->hasUniqueCoin(this))
		return;
	CCParticleSystemQuad* particle = createAndAddParticle(m_type, "coinEffect.plist", 0, kCCPositionTypeGrouped);
	if (particle && m_objectKey == 1329) {
		ccColor4F start = { 1.0f, 1.0f, 1.0f, particle->getStartColor().a };
		particle->setStartColor(start);
		ccColor4F end = { 0.5f, 0.5f, 0.5f, particle->getEndColor().a };
		particle->setEndColor(end);
	}
	unk_0x248 = CCPoint(0.0f, -19.0f);
}

// @0x26b850
void GameObject::createGlow(std::string frame) {
	if (m_glowSprite) {
		m_glowSprite->release();
		m_glowSprite->removeMeAndCleanup();
	}
	m_glowSprite = CCSprite::createWithSpriteFrameName(frame.c_str());
	m_glowSprite->retain();
	m_glowSprite->setPosition(getPosition());
	m_glowSprite->setOpacity(255);
}

// @0x26c110
std::string GameObject::getGlowFrame(std::string frame) {
	return std::string(replaceString(frame.c_str(), "_001.png", "_glow_001.png").c_str());
}

// @0x26b910
void GameObject::addGlow() {
	if (m_editorEnabled)
		return;
	if (GameManager::sharedState()->getPerformanceMode() && !m_invisibleMode)
		return;
	switch (m_objectKey) {
	case 1: case 2: case 3: case 4: case 6: case 7: case 8: case 35: case 39: case 40: case 44: case 62:
	case 65: case 66: case 68: case 69: case 70: case 71: case 72: case 74: case 75: case 76: case 77: case 78:
	case 81: case 82: case 83: case 90: case 91: case 92: case 95: case 96: case 103: case 116: case 117:
	case 118: case 119: case 121: case 122: case 143: case 144: case 145: case 146: case 147: case 160:
	case 161: case 162: case 163: case 165: case 166: case 167: case 168: case 169: case 170: case 171:
	case 172: case 173: case 174: case 175: case 176: case 177: case 178: case 179: case 183: case 184:
	case 185: case 186: case 187: case 188: case 192: case 194: case 195: case 196: case 197: case 200:
	case 201: case 202: case 203: case 204: case 205: case 206: case 207: case 208: case 209: case 210:
	case 212: case 213: case 215: case 216: case 217: case 218: case 219: case 220: case 247: case 248:
	case 249: case 250: case 252: case 253: case 254: case 255: case 256: case 257: case 258: case 260:
	case 261: case 263: case 264: case 265: case 267: case 268: case 269: case 270: case 271: case 272:
	case 274: case 275: case 289: case 291: case 294: case 295: case 296: case 297: case 299: case 301:
	case 305: case 307: case 309: case 311: case 315: case 317: case 321: case 323: case 326: case 327:
	case 328: case 329: case 331: case 333: case 337: case 339: case 343: case 345: case 349: case 351:
	case 353: case 355: case 369: case 370: case 371: case 372: case 373: case 374: case 392: case 397:
	case 398: case 399: case 458: case 459: case 467: case 468: case 469: case 470: case 471: case 472:
	case 473: case 474: case 475: case 483: case 484: case 492: case 493: case 651: case 652: case 661:
	case 662: case 663: case 664: case 665: case 666: case 673: case 674: case 675: case 676: case 677:
	case 678: case 679: case 680: case 709: case 710: case 711: case 712: case 726: case 727: case 728:
	case 729: case 740: case 741: case 742: case 1154: case 1155: case 1156: case 1157: case 1158:
	case 1202: case 1203: case 1204: case 1205: case 1206: case 1207: case 1208: case 1209: case 1210:
	case 1220: case 1221: case 1222: case 1223: case 1224: case 1225: case 1226: case 1260: case 1261:
	case 1262: case 1263: case 1264: case 1265:
		createGlow(getGlowFrame(m_frame));
		break;
	default:
		break;
	}
}

// @0x277340
void GameObject::addColorSprite() {
	int secondaryMode = 0;
	switch (m_objectKey) {
	case 207: case 208: case 209: case 210: case 212: case 213: case 215: case 216: case 217: case 218: case 219:
	case 220: case 247: case 248: case 249: case 250: case 252: case 253: case 254: case 255: case 256: case 257:
	case 258: case 260: case 261: case 269: case 270: case 271: case 272: case 274: case 275: case 397: case 398:
	case 399: case 453: case 454: case 455: case 456: case 457: case 458: case 477: case 478: case 479: case 480:
	case 481: case 482: case 485: case 486: case 487: case 488: case 489: case 490: case 491: case 678: case 679:
	case 680: case 703: case 704: case 705: case 706: case 707: case 708: case 752: case 753: case 754: case 756:
	case 757: case 759: case 762: case 763: case 764: case 765: case 769: case 770: case 771: case 772: case 773:
	case 774: case 841: case 843: case 845: case 846: case 847: case 848: case 867: case 868: case 869: case 870:
	case 871: case 872: case 873: case 874: case 877: case 878: case 880: case 881: case 882: case 883: case 884:
	case 885: case 888: case 889: case 891: case 893: case 894: case 903: case 904: case 939: case 952: case 953:
	case 954: case 956: case 957: case 959: case 960: case 961: case 964: case 965: case 967: case 968: case 969:
	case 970: case 971: case 972: case 974: case 975: case 1033: case 1034: case 1035: case 1036: case 1037:
	case 1038: case 1039: case 1040: case 1062: case 1159: case 1160: case 1161: case 1266: case 1267:
		break;
	case 850: case 853: case 854: case 855: case 856: case 857: case 859: case 1276:
		secondaryMode = 1012;
		break;
	case 1001: case 1002: case 1003: case 1004: case 1005:
		secondaryMode = 1006;
		break;
	case 1053: case 1054:
		secondaryMode = 1010;
		break;
	case 263: case 264: case 265: case 267: case 268:
		m_colorSprite = CCSprite::createWithSpriteFrameName("lightsquare_04_05_color_001.png");
		m_colorSprite->retain();
		m_colorSprite->setPosition(getPosition());
		createSpriteColor(2);
		return;
	case 980: case 981: case 982: case 983: case 984: case 985: case 986: case 987: case 988:
		// the color sprite is an invisible copy of the object's own frame
		m_colorSprite = CCSprite::createWithSpriteFrameName(m_frame.c_str());
		m_colorSprite->retain();
		m_colorSprite->setPosition(getPosition());
		createSpriteColor(2);
		m_colorSprite->setDontDraw(true);
		return;
	default:
		return;
	}
	m_colorSprite = CCSprite::createWithSpriteFrameName(getColorFrame(m_frame).c_str());
	m_colorSprite->retain();
	m_colorSprite->setPosition(getPosition());
	createSpriteColor(2);
	if (secondaryMode)
		setDefaultSecondaryColorMode(secondaryMode);
}

// @0x26c020
void GameObject::removeColorSprite() {
	if (!m_colorSprite) return;
	m_colorSprite->release();
	m_colorSprite = nullptr;
}

// @0x26c070
std::string GameObject::getColorFrame(std::string frame) {
	return std::string(replaceString(frame.c_str(), "_001.png", "_color_001.png").c_str());
}

// @0x26bfc0
void GameObject::removeGlow() {
	if (!m_glowSprite) return;
	m_glowSprite->release();
	m_glowSprite->removeMeAndCleanup();
	m_glowSprite = nullptr;
}

// @0x26c3b0
CCSprite* GameObject::addCustomChild(std::string frame, CCPoint offset, int zOrder) {
	m_hasCustomChildren = true;
	CCSprite* sprite = CCSprite::createWithSpriteFrameName(frame.c_str());
	sprite->setPosition(convertToNodeSpace(CCPointZero) + offset);
	addChild(sprite, zOrder);
	return sprite;
}

// @0x277110
CCSprite* GameObject::addCustomColorChild(std::string frame) {
	if (m_colorSprite) {
		m_colorSprite->removeFromParent();
		m_colorSprite->release();
		m_colorSprite = nullptr;
	}
	createSpriteColor(2);
	m_colorSprite = CCSprite::createWithSpriteFrameName(frame.c_str());
	m_colorSprite->retain();
	m_colorSprite->setPosition(getPosition());
	return m_colorSprite;
}

// @0x2771d0
CCSprite* GameObject::addCustomBlackChild(std::string frame, float opacity, bool colorChild) {
	CCSprite* sprite;
	if (colorChild)
		sprite = addCustomColorChild(frame);
	else
		sprite = addCustomChild(frame, CCPointZero, -2);
	sprite->setColor(ccc3(0, 0, 0));
	unk_0x1e4 = opacity;
	sprite->setOpacity((GLubyte)(opacity * 255.0f));
	unk_0x1e0 = true;
	return sprite;
}

// @0x26c540
CCSprite* GameObject::addInternalChild(CCSprite* parent, std::string frame, CCPoint offset) {
	m_hasCustomChildren = true;
	CCSprite* sprite = CCSprite::createWithSpriteFrameName(frame.c_str());
	sprite->setPosition(parent->convertToNodeSpace(CCPointZero) + offset);
	parent->addChild(sprite, -1);
	return sprite;
}

// @0x26c470
CCSprite* GameObject::addInternalCustomColorChild(std::string frame, CCPoint offset) {
	if (!m_colorSprite)
		return nullptr;
	return addInternalChild(m_colorSprite, frame, offset);
}

// @0x26c600
CCSprite* GameObject::addInternalGlowChild(std::string frame, CCPoint offset) {
	if (!m_glowSprite)
		return nullptr;
	return addInternalChild(m_glowSprite, frame, offset);
}

// @0x270600
const char* GameObject::getBallFrame(int idx) {
	if (idx > 2) idx = 3;
	else if (idx < 0) idx = 0;
	return CCString::createWithFormat("rod_ball_%02d_001.png", idx)->getCString();
}

// @0x26b480
void GameObject::updateTextObject(std::string text, bool defaultFont) {
	if (text.empty() || text == " ")
		text = "A";
	m_textBlockString = text;
	ccColor3B color = ccc3(255, 255, 255);
	if (getChildrenCount())
		color = ((CCSprite*)getChildren()->objectAtIndex(0))->getColor();
	bool recolor = m_isSelected && !(color.r == 255 && color.g == 255 && color.b == 255);
	removeAllChildrenWithCleanup(true);
	CCArray* sprites = CCArray::create();
	const char* font = defaultFont ? "bigFont.fnt"
		: GameManager::sharedState()->getFontFile(GameManager::sharedState()->getLoadedFontIdx());
	CCLabelBMFont* label = CCLabelBMFont::createBatched(text.c_str(), font, sprites);
	setContentSize(label->getContentSize());
	label->setPosition(convertToNodeSpace(CCPointZero));
	for (unsigned int i = 0; i < sprites->count(); i++) {
		CCSprite* sprite = (CCSprite*)sprites->objectAtIndex(i);
		if (recolor)
			sprite->setColor(color);
		addChild(sprite);
	}
	m_hasCustomChildren = true;
	m_objectRectDirty = true;
	m_orientedRectDirty = true;
	unk_0x260 = true;
	setDirty(true);
	setDontDraw(true);
}

// @0x26cc10
void GameObject::updateCustomScale(float scale) {
	m_customScale = CCString::createWithFormat("%.02f", scale)->floatValue();
	setRScale(1.0f);
	unk_0x260 = true;
	m_objectRectDirty = true;
}

// @0x26d480 (time: the caller's running animation time; each key steps its own frame sequence)
void GameObject::updateSyncedAnimation(float time) {
	float t = time + unk_0x1c8;
	switch (m_objectKey) {
	case 1050: case 1051: case 1052: {
		int frame = (int)floorf(t / 0.05f) % 10 + 1;
		if (frame == unk_0x394) return;
		CCSprite* child = (CCSprite*)getChildByTag(1);
		if (child) {
			bool flip = true;
			if (m_objectKey == 1050) {
				switch (frame) {
				case 4: frame = 3; break;
				case 5: frame = 2; break;
				case 9: frame = 8; break;
				case 10: frame = 7; break;
				default: flip = false; break;
				}
				switch (frame) {
				case 1: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_01_001.png")); break;
				case 2: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_01_002.png")); break;
				case 3: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_01_003.png")); break;
				case 6: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_01_006.png")); break;
				case 7: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_01_007.png")); break;
				case 8: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_01_008.png")); break;
				}
			} else if (m_objectKey == 1051 || m_objectKey == 1052) {
				switch (frame) {
				case 7: frame = 5; break;
				case 8: frame = 4; break;
				case 9: frame = 3; break;
				case 10: frame = 2; break;
				default: flip = false; break;
				}
				if (m_objectKey == 1051) {
					switch (frame) {
					case 1: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_02_001.png")); break;
					case 2: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_02_002.png")); break;
					case 3: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_02_003.png")); break;
					case 4: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_02_004.png")); break;
					case 5: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_02_005.png")); break;
					case 6: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_02_006.png")); break;
					}
				} else {
					switch (frame) {
					case 1: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_03_001.png")); break;
					case 2: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_03_002.png")); break;
					case 3: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_03_003.png")); break;
					case 4: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_03_004.png")); break;
					case 5: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_03_005.png")); break;
					case 6: child->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animWave_03_006.png")); break;
					}
				}
			}
			child->setFlipX(flip);
		}
		unk_0x394 = frame;
		break;
	}
	case 1053: {
		int frame = (int)floorf(t / 0.045f) % 6 + 1;
		if (frame == unk_0x394) return;
		unk_0x394 = frame;
		switch (frame) {
		case 1: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_001.png")); break;
		case 2: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_002.png")); break;
		case 3: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_003.png")); break;
		case 4: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_004.png")); break;
		case 5: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_005.png")); break;
		case 6: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_006.png")); break;
		}
		if (m_colorSprite) {
			switch (frame) {
			case 1: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_color_001.png")); break;
			case 2: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_color_002.png")); break;
			case 3: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_color_003.png")); break;
			case 4: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_color_004.png")); break;
			case 5: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_color_005.png")); break;
			case 6: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_01_color_006.png")); break;
			}
		}
		break;
	}
	case 1054: {
		int frame = (int)floorf(t / 0.06f) % 7 + 1;
		if (frame == unk_0x394) return;
		unk_0x394 = frame;
		switch (frame) {
		case 1: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_001.png")); break;
		case 2: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_002.png")); break;
		case 3: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_003.png")); break;
		case 4: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_004.png")); break;
		case 5: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_005.png")); break;
		case 6: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_006.png")); break;
		case 7: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_007.png")); break;
		}
		if (m_colorSprite) {
			switch (frame) {
			case 1: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_color_001.png")); break;
			case 2: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_color_002.png")); break;
			case 3: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_color_003.png")); break;
			case 4: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_color_004.png")); break;
			case 5: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_color_005.png")); break;
			case 6: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_color_006.png")); break;
			case 7: m_colorSprite->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("d_animLoading_02_color_007.png")); break;
			}
		}
		break;
	}
	case 920: {
		int frame = (int)floorf(t / 0.08f) % 9 + 1;
		if (frame == unk_0x394) return;
		unk_0x394 = frame;
		switch (frame) {
		case 1: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_001.png")); break;
		case 2: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_002.png")); break;
		case 3: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_003.png")); break;
		case 4: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_004.png")); break;
		case 5: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_005.png")); break;
		case 6: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_006.png")); break;
		case 7: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_007.png")); break;
		case 8: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_008.png")); break;
		case 9: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_looped_009.png")); break;
		}
		if (m_colorSprite) {
			switch (frame) {
			case 1: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_001.png")); break;
			case 2: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_002.png")); break;
			case 3: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_003.png")); break;
			case 4: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_004.png")); break;
			case 5: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_005.png")); break;
			case 6: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_006.png")); break;
			case 7: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_007.png")); break;
			case 8: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_008.png")); break;
			case 9: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_03_2_looped_009.png")); break;
			}
		}
		break;
	}
	case 923: {
		int frame = (int)floorf(t / 0.08f) % 9 + 1;
		if (frame == unk_0x394) return;
		unk_0x394 = frame;
		switch (frame) {
		case 1: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_001.png")); break;
		case 2: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_002.png")); break;
		case 3: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_003.png")); break;
		case 4: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_004.png")); break;
		case 5: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_005.png")); break;
		case 6: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_006.png")); break;
		case 7: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_007.png")); break;
		case 8: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_008.png")); break;
		case 9: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_looped_009.png")); break;
		}
		if (m_colorSprite) {
			switch (frame) {
			case 1: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_001.png")); break;
			case 2: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_002.png")); break;
			case 3: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_003.png")); break;
			case 4: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_004.png")); break;
			case 5: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_005.png")); break;
			case 6: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_006.png")); break;
			case 7: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_007.png")); break;
			case 8: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_008.png")); break;
			case 9: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_01_2_looped_009.png")); break;
			}
		}
		break;
	}
	case 924: {
		int frame = (int)floorf(t / 0.08f) % 9 + 1;
		if (frame == unk_0x394) return;
		unk_0x394 = frame;
		switch (frame) {
		case 1: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_001.png")); break;
		case 2: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_002.png")); break;
		case 3: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_003.png")); break;
		case 4: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_004.png")); break;
		case 5: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_005.png")); break;
		case 6: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_006.png")); break;
		case 7: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_007.png")); break;
		case 8: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_008.png")); break;
		case 9: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_looped_009.png")); break;
		}
		if (m_colorSprite) {
			switch (frame) {
			case 1: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_001.png")); break;
			case 2: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_002.png")); break;
			case 3: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_003.png")); break;
			case 4: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_004.png")); break;
			case 5: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_005.png")); break;
			case 6: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_006.png")); break;
			case 7: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_007.png")); break;
			case 8: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_008.png")); break;
			case 9: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_02_2_looped_009.png")); break;
			}
		}
		break;
	}
	case 921: {
		// unk_0x1cc: pause length after the last frame (-1: jump to the last frame first), unk_0x1d0: when it started,
		// unk_0x1d4: total pause time so far, unk_0x1dc: speed
		t += unk_0x1d4;
		if (unk_0x1cc > 0.0f) {
			if (t - (unk_0x1d0 + unk_0x1cc) < 0.0f) return;
			unk_0x1d4 -= unk_0x1cc;
			t -= unk_0x1cc;
			unk_0x1cc = 0.0f;
		}
		int frame = (int)floorf(t / (0.08f / unk_0x1dc)) % 11 + 1;
		if (frame == unk_0x394) return;
		if (unk_0x1cc == -1.0f) frame = 11;
		unk_0x394 = frame;
		switch (frame) {
		case 1: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_001.png")); break;
		case 2: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_002.png")); break;
		case 3: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_003.png")); break;
		case 4: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_004.png")); break;
		case 5: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_005.png")); break;
		case 6: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_006.png")); break;
		case 7: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_007.png")); break;
		case 8: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_008.png")); break;
		case 9: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_009.png")); break;
		case 10: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_010.png")); break;
		case 11: setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_looped_011.png")); break;
		}
		if (m_colorSprite) {
			switch (frame) {
			case 1: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_001.png")); break;
			case 2: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_002.png")); break;
			case 3: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_003.png")); break;
			case 4: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_004.png")); break;
			case 5: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_005.png")); break;
			case 6: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_006.png")); break;
			case 7: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_007.png")); break;
			case 8: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_008.png")); break;
			case 9: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_009.png")); break;
			case 10: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_010.png")); break;
			case 11: ((CCSprite*)m_colorSprite->getChildren()->objectAtIndex(0))->setDisplayFrame(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("Fire_04_2_looped_011.png")); break;
			}
		}
		if (unk_0x394 == 11) {
			unk_0x1d0 = t;
			unk_0x1cc = CCRANDOM_0_1() * 0.5f + 0.2f;
		}
		break;
	}
	}
}

// @0x26d120
void GameObject::updateState() {
	if (!m_stateVar) powerOffObject();
}

// @0x26a490
void GameObject::triggerActivated() {
	m_hasBeenActivated = true;
	m_hasBeenActivatedP2 = true;
}

// @0x26a4b0
void GameObject::powerOnObject() {
	m_stateVar = true;
	if (!m_poweredOn)
		m_poweredOn = true;
}

// @0x26a4d0
void GameObject::powerOffObject() {
	if (m_poweredOn)
		m_poweredOn = false;
}

// @0x272ed0
void GameObject::activateObject() {
	m_shouldHide = false;
	if (m_isActive || m_isSleeping)
		return;
	m_isActive = true;
	if (m_isInvisible)
		return;
	setVisible(true);
	if (unk_0x224)
		PLAY_LAYER->registerStateObject(this);
	addMainSpriteToParent(false);
	int parentMode = getParentMode();
	if (m_glowSprite) {
		if (parentMode == 0)
			parentMode = 5;
		parentForZLayer(getObjectZLayer(), true, parentMode)->addChild(m_glowSprite, -1000);
	}
	addColorSpriteToParent(false);
	if (unk_0x22c && m_myAction) {
		if (unk_0x22d) {
			CCNode* child = getChildByTag(1);
			if (child && !child->getActionByTag(11))
				child->runAction(m_myAction);
		} else if (!getActionByTag(11)) {
			runAction(m_myAction);
		}
	}
}

// @0x26aed0
void GameObject::deactivateObject(bool forceHide) {
	if (forceHide) {
		m_shouldHide = true;
	} else if (!m_shouldHide) {
		m_shouldHide = true;
		return;
	}
	if (!m_isActive)
		return;
	m_isActive = false;
	setVisible(false);
	if (unk_0x224)
		PLAY_LAYER->unregisterStateObject(this);
	removeFromParentAndCleanup(false);
	m_addedToBlend = false;
	if (m_glowSprite)
		m_glowSprite->removeFromParentAndCleanup(false);
	if (m_colorSprite && !m_lockColorAsChild)
		m_colorSprite->removeFromParentAndCleanup(false);
	if (unk_0x22c && m_myAction) {
		if (unk_0x22d) {
			CCNode* child = getChildByTag(1);
			if (child)
				child->stopActionByTag(11);
		} else {
			stopActionByTag(11);
		}
	}
}

// @0x26e950
int GameObject::getParentMode() {
	if (unk_0x238)
		return 4;
	if (m_addToBatch2)
		return 1;
	switch (m_objectKey) {
	case 914:
		return 2;
	case 920: case 921: case 923: case 924:
		return 3;
	default:
		return 0;
	}
}

// @0x26e9a0
CCNode* GameObject::parentForZLayer(int zLayer, bool blend, int parentMode) {
	GJBaseGameLayer* layer;
	if (m_editorEnabled)
		layer = GameManager::sharedState()->getEditorLayer();
	else
		layer = GameManager::sharedState()->getPlayLayer();
	return layer->parentForZLayer(zLayer, blend, parentMode);
}

// @0x272d20
void GameObject::addMainSpriteToParent(bool reorder) {
	m_mainBlend = shouldBlendColor(m_spriteColor01, true);
	bool secondaryBlend = false;
	if (m_colorSprite) {
		if (m_spriteColor02->getColorMode() == 1012)
			secondaryBlend = m_mainBlend;
		else
			secondaryBlend = shouldBlendColor(m_spriteColor02, false);
	}
	m_secondaryBlend = secondaryBlend;
	int zLayer = getObjectZLayer();
	if (m_mainBlend && m_colorSprite && !m_secondaryBlend && !m_colorOnTop)
		zLayer++;
	CCNode* parent = parentForZLayer(zLayer, m_mainBlend, getParentMode());
	if (parent != getParent()) {
		removeFromParentAndCleanup(false);
		parent->addChild(this, getObjectZOrder());
	} else if (reorder) {
		parent->reorderChild(this, getObjectZOrder());
	}
	m_addedToBlend = m_mainBlend ? true : m_secondaryBlend;
}

// @0x26ed50
void GameObject::addColorSpriteToParent(bool reorder) {
	if (!m_colorSprite || m_lockColorAsChild)
		return;
	if (m_mainBlend == m_secondaryBlend) {
		// same blending as the object: the color sprite becomes a child of it
		if (m_colorSprite->getParent() == this)
			return;
		unk_0x27c = true;
		m_colorSprite->removeFromParentAndCleanup(false);
		addChild(m_colorSprite, m_colorOnTop ? 1 : -1);
		m_colorSprite->setScale(1.0f);
		m_colorSprite->setRotation(0.0f);
		CCSize size = getContentSize();
		m_colorSprite->setPosition(CCPoint(size.width * 0.5f, size.height * 0.5f));
		return;
	}
	unk_0x27c = false;
	int zLayer = getObjectZLayer();
	if (m_secondaryBlend)
		zLayer += m_colorOnTop;
	m_colorSprite->setScaleX(getScaleX());
	m_colorSprite->setScaleY(getScaleY());
	m_colorSprite->setRotation(getRotation());
	CCNode* parent = parentForZLayer(zLayer, m_secondaryBlend, getParentMode());
	if (parent != m_colorSprite->getParent()) {
		m_colorSprite->removeFromParentAndCleanup(false);
		parent->addChild(m_colorSprite, getObjectZOrder());
	} else if (reorder) {
		parent->reorderChild(m_colorSprite, getObjectZOrder());
	}
}

// @0x26ea30 (empty in 2.011)
void GameObject::reorderColorSprite() {
}

// @0x26ed10
int GameObject::getObjectZLayer() {
	if (m_customZLayer)
		return m_customZLayer;
	return m_zLayer;
}

// @0x26ed30
int GameObject::getObjectZOrder() {
	if (m_customObjectZ)
		return m_customObjectZ;
	return m_objectZ;
}

// @0x26a850
void GameObject::setFlipX(bool flipX) {
	if (m_isFlipX == flipX) return;
	m_isFlipX = flipX;
	setScaleX(-getScaleX());
}

// @0x26a8c0
void GameObject::setFlipY(bool flipY) {
	if (m_isFlipY == flipY) return;
	m_isFlipY = flipY;
	setScaleY(-getScaleY());
}

// @0x26a330
bool GameObject::isFlipX() {
	return m_isFlipX;
}

// @0x26a340
bool GameObject::isFlipY() {
	return m_isFlipY;
}

// @0x26a350
void GameObject::setRScale(float scale) {
	setRScaleX(scale);
	setRScaleY(scale);
}

// @0x26a390
float GameObject::getRScaleX() {
	return getScaleX() * (m_isFlipX ? -1.0f : 1.0f);
}

// @0x26a400
float GameObject::getRScaleY() {
	return getScaleY() * (m_isFlipY ? -1.0f : 1.0f);
}

// @0x26ab70
void GameObject::setRScaleX(float scaleX) {
	setScaleX((isFlipX() ? -1.0f : 1.0f) * scaleX * m_customScale);
}

// @0x26aa70
void GameObject::setRScaleY(float scaleY) {
	setScaleY((isFlipY() ? -1.0f : 1.0f) * scaleY * m_customScale);
}

// @0x26a930
void GameObject::setScale(float scale) {
	m_orientedRectDirty = true;
	CCSpritePlus::setScale(scale);
	if (m_glowSprite) m_glowSprite->setScale(scale);
	if (m_colorSprite && !unk_0x27c) m_colorSprite->setScale(scale);
	if (m_particleSystem && !m_useAudioScale) m_particleSystem->setScale(scale);
}

// @0x26aad0
void GameObject::setScaleX(float scaleX) {
	m_orientedRectDirty = true;
	CCSpritePlus::setScaleX(scaleX);
	if (m_glowSprite) m_glowSprite->setScaleX(scaleX);
	if (m_colorSprite && !unk_0x27c) m_colorSprite->setScaleX(scaleX);
	if (m_particleSystem && !m_useAudioScale) m_particleSystem->setScaleX(scaleX);
}

// @0x26a9d0
void GameObject::setScaleY(float scaleY) {
	m_orientedRectDirty = true;
	CCSpritePlus::setScaleY(scaleY);
	if (m_glowSprite) m_glowSprite->setScaleY(scaleY);
	if (m_colorSprite && !unk_0x27c) m_colorSprite->setScaleY(scaleY);
	if (m_particleSystem && !m_useAudioScale) m_particleSystem->setScaleY(scaleY);
}

// @0x26a750
void GameObject::setRotation(float rotation) {
	m_objectRectDirty = true;
	m_orientedRectDirty = true;
	CCSpritePlus::setRotation(rotation);
	if (m_glowSprite) m_glowSprite->setRotation(rotation);
	if (m_colorSprite && !unk_0x27c) m_colorSprite->setRotation(rotation);
	if (m_particleSystem) m_particleSystem->setRotation(rotation);
	m_isRotated = fabsf(rotation) == 90.0f || fabsf(rotation) == 270.0f;
}

// @0x26abd0
void GameObject::setPosition(CCPoint const& position) {
	CCSpritePlus::setPosition(position);
	if (m_particleSystem) {
		if (unk_0x248.x == 0.0f && unk_0x248.y == 0.0f) {
			m_particleSystem->setPosition(position);
		} else {
			CCPoint offset = convertToWorldSpace(unk_0x248);
			CCPoint zero = convertToWorldSpace(CCPointZero);
			m_particleSystem->setPosition(CCPoint(position.x + offset.x - zero.x, position.y + offset.y - zero.y));
		}
	}
	if (m_glowSprite) m_glowSprite->setPosition(position);
	if (m_colorSprite && !unk_0x27c) m_colorSprite->setPosition(position);
}

// @0x270750
void GameObject::setVisible(bool visible) {
	if (m_particleAdded && isVisible() != visible) {
		if (visible) {
			if (!m_particleSystem) {
				m_particleSystem = PLAY_LAYER->claimParticle(m_particleString);
				if (m_particleSystem) {
					setPosition(getPosition());
					if (m_useAudioScale) {
						m_particleSystem->setScale(1.0f);
					} else {
						m_particleSystem->setScaleX(getScaleX());
						m_particleSystem->setScaleY(getScaleY());
					}
					m_particleSystem->setRotation(getRotation());
					if (unk_0x245)
						updateParticleColor(getColor());
				}
			}
			if (m_particleSystem) {
				m_particleSystem->setVisible(visible);
				m_particleSystem->resetSystem();
			}
		} else if (m_particleSystem) {
			PLAY_LAYER->unclaimParticle(m_particleString.c_str(), m_particleSystem);
			m_particleSystem = nullptr;
		}
	}
	CCSprite::setVisible(visible);
	if (m_glowSprite) m_glowSprite->setVisible(visible);
	if (m_colorSprite) m_colorSprite->setVisible(visible);
}

// @0x26cd10
void GameObject::setOpacity(GLubyte opacity) {
	float value = unk_0x23a ? 0.0f : (float)opacity;
	// the binary reads GJSpriteColor::m_customOpacityMod (+0xf0) directly
	float mainOpacity = value * m_spriteColor01->getCustomOpacityMod();
	if (m_mainColorBlack && m_mainBlend)
		mainOpacity = 0.0f;
	if ((float)_realOpacity != mainOpacity) {
		GLubyte main = (GLubyte)mainOpacity;
		CCSprite::setOpacity(main);
		GLubyte glow;
		if (m_glowUseBGColor)
			glow = (GLubyte)value;
		else
			glow = m_mainColorBlack ? 0 : main;
		setGlowOpacity(glow);
		if (m_hasCustomChildren) {
			float childOpacity = unk_0x1e4 > 0.0f ? unk_0x1e4 * mainOpacity : mainOpacity;
			CCArray* children = getChildren();
			if (children) {
				for (unsigned int i = 0; i < children->count(); i++) {
					CCSprite* child = (CCSprite*)children->objectAtIndex(i);
					child->setOpacity(child->getTag() == 997 ? main : (GLubyte)childOpacity);
				}
			}
		}
	}
	if (m_colorSprite) {
		float secondaryOpacity = value * m_spriteColor02->getCustomOpacityMod();
		GLubyte secondary = (m_secondaryColorBlack && m_secondaryBlend) ? 0 : (GLubyte)secondaryOpacity;
		m_colorSprite->setOpacity(secondary);
		m_colorSprite->setChildOpacity(secondary);
	}
	if (m_particleSystem) {
		if (mainOpacity <= 50.0f) {
			if (m_particleSystem->isActive())
				m_particleSystem->stopSystem();
		} else if (isVisible() && !m_particleSystem->isActive()) {
			m_particleSystem->resumeSystem();
		}
	}
}

// @0x26cc90
void GameObject::setGlowOpacity(GLubyte opacity) {
	if (!m_glowSprite) return;
	GLubyte value = (GLubyte)(opacity * m_glowOpacityMod);
	m_glowSprite->setOpacity(value);
	m_glowSprite->setChildOpacity(value);
}

// @0x2709e0
void GameObject::setGlowColor(ccColor3B const& color) {
	if (!m_glowSprite) return;
	m_glowSprite->setColor(color);
	m_glowSprite->setChildColor(color);
}

// @0x270a30
void GameObject::setObjectColor(ccColor3B const& color) {
	if (_displayedColor.r == color.r && _displayedColor.g == color.g && _displayedColor.b == color.b)
		return;
	m_mainColorBlack = color.r == 0 && color.g == 0 && color.b == 0;
	if (!unk_0x1e1)
		setColor(color);
	if (!m_glowUseBGColor)
		setGlowColor(color);
	if (unk_0x245)
		updateParticleColor(color);
	if (m_hasCustomChildren) {
		CCArray* children = getChildren();
		if (children) {
			for (unsigned int i = 0; i < children->count(); i++) {
				CCSprite* child = (CCSprite*)children->objectAtIndex(i);
				if (!unk_0x1e0 || child->getTag() == 997)
					child->setColor(color);
			}
		}
	}
}

// @0x26a570
void GameObject::setChildColor(ccColor3B const& color) {
	if (!m_colorSprite) return;
	m_secondaryColorBlack = color.r == 0 && color.g == 0 && color.b == 0;
	m_colorSprite->setColor(color);
	m_colorSprite->setChildColor(color);
}

// @0x270650
void GameObject::updateParticleColor(ccColor3B const& color) {
	if (!m_particleSystem) return;
	m_particleSystem->setStartColor(ccc4f(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, 1.0f));
	m_particleSystem->setEndColor(ccc4f(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, 0.0f));
}

// @0x270bd0
void GameObject::selectObject(ccColor3B color) {
	if (!m_isSelected) {
		const ccColor3B& current = getColor();
		if (abs(current.r - color.r) < 20.0f && abs(current.g - color.g) < 20.0f && abs(current.b - color.b) < 20.0f
			&& color.r == 0 && color.g == 255 && color.b == 0)
			color = ccc3(150, 255, 0);
	}
	m_isSelected = true;
	setObjectColor(color);
	if (m_colorSprite) {
		ccColor3B dark = ccc3((GLubyte)(color.r * 0.8f), (GLubyte)(color.g * 0.8f), (GLubyte)(color.b * 0.8f));
		m_colorSprite->setColor(dark);
		m_colorSprite->setChildColor(dark);
	}
	if (unk_0x238) {
		// the tag-999 child is the CCLabelBMFont LevelEditorLayer::addSpecial adds (vtable 0x210)
		CCLabelBMFont* label = (CCLabelBMFont*)getChildByTag(999);
		if (label)
			label->setColor(color);
	}
}

// @0x272c10
void GameObject::deselectObject() {
	m_isSelected = false;
	updateObjectEditorColor();
}

// @0x272ab0
void GameObject::updateObjectEditorColor() {
	int mode = m_spriteColor01->getColorMode();
	if (mode == m_spriteColor01->getDefaultColorMode())
		mode = 0;
	else
		mode = m_spriteColor01->getColorMode();
	setObjectColor(editorColorForMode(mode));
	if (m_colorSprite) {
		int secondaryMode = m_spriteColor02->getColorMode();
		if (secondaryMode == m_spriteColor02->getDefaultColorMode())
			secondaryMode = 0;
		else
			secondaryMode = m_spriteColor02->getColorMode();
		ccColor3B color = editorColorForMode(secondaryMode);
		m_colorSprite->setColor(color);
		m_colorSprite->setChildColor(color);
	}
	if (unk_0x238) {
		// the tag-999 child is the CCLabelBMFont LevelEditorLayer::addSpecial adds (vtable 0x210)
		CCLabelBMFont* label = (CCLabelBMFont*)getChildByTag(999);
		if (label)
			label->setColor(ccWHITE);
	}
}

// @0x270f40
ccColor3B GameObject::editorColorForMode(int mode) {
	switch (mode) {
	case 1: return ccc3(255, 150, 255);
	case 2: return ccc3(255, 255, 150);
	case 3: return ccc3(150, 255, 255);
	case 4: return ccc3(150, 255, 150);
	case 1003: return ccc3(255, 255, 0);
	case 1005: return ccc3(175, 150, 255);
	case 1006: return ccc3(255, 150, 150);
	case 1007: return ccc3(75, 175, 255);
	default:
		if (m_invisibleMode)
			return ccc3(255, 127, 0);
		if ((unsigned int)(mode - 5) <= 993)
			return editorColorForCustomMode(mode);
		return ccc3(255, 255, 255);
	}
}

// @0x270e20
ccColor3B GameObject::editorColorForCustomMode(int mode) {
	if (mode >= 5)
		mode -= 5;
	switch (mode % 12) {
	case 0: return ccc3(210, 255, 167);
	case 1: return ccc3(167, 255, 167);
	case 2: return ccc3(165, 255, 209);
	case 3: return ccc3(167, 255, 255);
	case 4: return ccc3(166, 209, 255);
	case 5: return ccc3(167, 167, 255);
	case 6: return ccc3(209, 166, 255);
	case 7: return ccc3(255, 167, 255);
	case 8: return ccc3(255, 166, 209);
	case 9: return ccc3(255, 167, 167);
	case 10: return ccc3(255, 209, 166);
	case 11: return ccc3(255, 255, 167);
	default: return ccc3(255, 255, 255);
	}
}

// @0x26cae0
bool GameObject::ignoreFade() {
	return m_dontApplyEffect || m_customDontFade;
}

// @0x2713b0
bool GameObject::waitingForActivation() {
	if (m_touchTriggered || m_spawnedByTrigger)
		return !hasBeenActivated();
	return false;
}

// @0x26ca70
CCRepeatForever* GameObject::createRotateAction(float angle, int direction) {
	if (direction == 0)
		direction = (CCRANDOM_0_1() > 0.5f) ? 1 : -1;
	return CCRepeatForever::create(CCRotateBy::create(1.0f, direction * angle));
}

// @0x26c2e0
void GameObject::setMyAction(CCAction* action) {
	if (m_myAction == action) return;
	if (m_myAction) {
		stopActionByTag(11);
		PLAY_LAYER->getBigActionContainer()->removeObject(m_myAction, true);
	}
	m_myAction = action;
	action->setTag(11);
	PLAY_LAYER->getBigActionContainer()->addObject(action);
}

// @0x26cfe0
CCParticleSystemQuad* GameObject::createAndAddParticle(int objType, char const* file, int zOrder, tCCPositionType positionType) {
	if (!PLAY_LAYER)
		return nullptr;
	CCParticleSystemQuad* particle = PLAY_LAYER->createParticle(objType, file, zOrder, positionType);
	m_particleString = PLAY_LAYER->getParticleKey(objType, file, zOrder, positionType);
	m_particleAdded = true;
	return particle;
}

// @0x26eff0
void GameObject::destroyObject() {
	m_isSleeping = true;
	unk_0x23a = true;
	setOpacity(0);
	if (!PLAY_LAYER)
		return;

	if (m_objectKey == 143) {
		PLAY_LAYER->spawnParticle("glassDestroy01.plist", 0, kCCPositionTypeGrouped, getPosition());
		return;
	}

	if (m_objectKey == 1275) {
		// key pickup
		CCParticleSystemQuad* particle = PLAY_LAYER->spawnParticle("glassDestroy01.plist", 0, kCCPositionTypeGrouped, getPosition());
		if (particle) {
			const ccColor3B& c = getColor();
			float r = c.r / 255.0f;
			float g = c.g / 255.0f;
			float b = c.b / 255.0f;
			ccColor4F start = { r, g, b, 1.0f };
			particle->setStartColor(start);
			ccColor4F end = { r, g, b, 0.0f };
			particle->setEndColor(end);
		}
		CCSprite* key = CCSprite::createWithSpriteFrameName("d_key01_001.png");
		PLAY_LAYER->getBatchNode()->addChild(key, getObjectZOrder());
		key->setPosition(getPosition());
		key->setColor(getColor());
		if (m_colorSprite) {
			CCSprite* keyColor = CCSprite::createWithSpriteFrameName("d_key01_color_001.png");
			key->addChild(keyColor, 1);
			keyColor->setPosition(CCPoint(key->getContentSize().width * 0.5f, key->getContentSize().height * 0.5f));
			keyColor->setColor(m_colorSprite->getColor());
		}
		CCPoint pos = getPosition();
		CCPoint target = CCPoint(CCRANDOM_MINUS1_1() * 20.0f + getPosition().x, pos.y - 30.0f);
		ccBezierConfig config;
		config.controlPoint_1 = CCPoint(pos.x, pos.y + 65.0f);
		config.controlPoint_2 = CCPoint(target.x, pos.y + 115.0f);
		config.endPosition = CCPoint(target.x, target.y - 10.0f);
		key->runAction(CCSequence::create(
			CCBezierTo::create(0.6f, config),
			CCCallFunc::create(key, callfunc_selector(CCNode::removeMeAndCleanup)),
			NULL));
		key->runAction(CCSequence::create(CCDelayTime::create(0.45f), CCFadeOut::create(0.15f), NULL));
		key->runAction(CCRotateBy::create(0.6f, -(CCRANDOM_0_1() * 40.0f)));
		CCCircleWave* wave = CCCircleWave::create(12.0f, 2.0f, 0.3f, false, false);
		wave->setColor(getColor());
		wave->setPosition(getPosition());
		PLAY_LAYER->getGameLayer()->addChild(wave, 0);
		return;
	}

	bool userCoin = m_type == unkKey1329;
	if (!userCoin && m_type != SecretCoin)
		return;

	bool unique = PLAY_LAYER->hasUniqueCoin(this);
	CCParticleSystemQuad* particle = PLAY_LAYER->spawnParticle("coinPickupEffect.plist", 0, kCCPositionTypeGrouped, getPosition());
	CCCircleWave* wave1;
	if (userCoin) {
		if (particle) {
			ccColor4F start = { 1.0f, 1.0f, 1.0f, particle->getStartColor().a };
			particle->setStartColor(start);
			ccColor4F end = { 0.5f, 0.5f, 0.5f, particle->getEndColor().a };
			particle->setEndColor(end);
		}
		wave1 = CCCircleWave::create(25.0f, 5.0f, 0.3f, false, false);
		wave1->setColor(ccc3(200, 200, 200));
	} else {
		wave1 = CCCircleWave::create(25.0f, 5.0f, 0.3f, false, false);
		wave1->setColor(ccc3(255, 200, 0));
	}
	wave1->setPosition(getPosition());
	PLAY_LAYER->getGameLayer()->addChild(wave1, 0);

	CCCircleWave* wave2 = CCCircleWave::create(5.0f, 60.0f, 0.3f, false);
	wave2->setColor(userCoin ? ccc3(255, 255, 255) : ccc3(255, 255, 0));
	wave2->setPosition(getPosition());
	PLAY_LAYER->getGameLayer()->addChild(wave2, 0);
	wave2->setCircleMode(CircleMode::Outline);
	wave2->setLineWidth(4);

	CCSprite* coin = CCSprite::createWithSpriteFrameName(userCoin ? "secretCoin_2_01_001.png" : "secretCoin_01_001.png");
	coin->setScale(getScaleX());
	PLAY_LAYER->getBatchNodePlayer()->addChild(coin, getObjectZOrder());
	coin->setPosition(getPosition());
	if (userCoin)
		coin->setColor(getColor());

	const char* name;
	if (m_type == unkKey1329)
		name = unique ? "secretCoin_2_b" : "secretCoin_2";
	else
		name = unique ? "secretCoin_b" : "secretCoin";
	CCArray* frames = CCArray::create();
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_01_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_02_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_03_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_04_001.png", name)->getCString()));
	coin->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, 0.05f))));

	CCPoint pos = getPosition();
	CCPoint target = CCPoint(CCRANDOM_MINUS1_1() * 50.0f + getPosition().x, pos.y - 60.0f);
	ccBezierConfig config;
	config.controlPoint_1 = CCPoint(pos.x, pos.y + 90.0f);
	config.controlPoint_2 = CCPoint(target.x, pos.y + 180.0f);
	config.endPosition = CCPoint(target.x, target.y - 20.0f);
	coin->runAction(CCSequence::create(
		CCBezierTo::create(0.75f, config),
		CCCallFunc::create(coin, callfunc_selector(CCNode::removeMeAndCleanup)),
		NULL));
	coin->runAction(CCSequence::create(CCDelayTime::create(0.5f), CCFadeOut::create(0.3f), NULL));
}

// @0x26e270
void GameObject::playShineEffect() {
	if (m_hasBeenActivated || m_hasBeenActivatedP2)
		return;
	if (!getOpacity())
		return;

	bool speedPortal = (unsigned int)(m_objectKey - 200) <= 3;
	std::string frame = speedPortal
		? replaceString(m_frame.c_str(), "_001.png", "_shine_001.png")
		: replaceString(m_frame.c_str(), "_front_001.png", "_shine_001.png");

	ccColor3B color = ccc3(255, 255, 255);
	switch (m_objectKey) {
	case 200:
		color.b = 0;
		break;
	case 202:
		color.r = 0;
		color.b = 150;
		break;
	case 203:
		color.g = 0;
		break;
	default:
		color.r = 0;
		color.g = 150;
		break;
	}

	CCSpritePlus* shine = CCSpritePlus::createWithSpriteFrameName(frame.c_str());
	if (getParent())
		PLAY_LAYER->getGameLayer()->addChild(shine, getParent()->getZOrder() + 1);
	shine->setPosition(getRealPosition());
	shine->setRotation(getRotation());
	shine->setFlipX(CCSprite::isFlipX());
	shine->setFlipY(CCSprite::isFlipY());
	shine->setScaleX(getScaleX());
	shine->setScaleY(getScaleY());
	shine->setOpacity(0);
	shine->followSprite(this);
	ccBlendFunc blend = { GL_SRC_ALPHA, GL_ONE };
	shine->setBlendFunc(blend);
	shine->runAction(CCSequence::create(
		CCFadeIn::create(0.05f),
		CCFadeOut::create(0.3f),
		CCCallFunc::create(shine, callfunc_selector(CCSpritePlus::stopFollow)),
		CCCallFunc::create(shine, callfunc_selector(CCNode::removeMeAndCleanup)),
		NULL));

	if (!speedPortal)
		return;

	float radius = 70.0f;
	switch (m_objectKey) {
	case 200: radius = 60.0f; break;
	case 201: radius = 65.0f; break;
	case 202: radius = 70.0f; break;
	case 203: radius = 80.0f; break;
	}
	CCCircleWave* wave = CCCircleWave::create(5.0f, radius, 0.3f, false);
	wave->setColor(color);
	wave->setPosition(getPosition());
	if (getParent())
		PLAY_LAYER->getGameLayer()->addChild(wave, getParent()->getZOrder() - 1);
	wave->setCircleMode(CircleMode::Outline);
	wave->setLineWidth(6);
	wave->followObject(this, true);
	wave->setDelegate(PLAY_LAYER);
	PLAY_LAYER->addCircle(wave);
}

// @0x26e830
void GameObject::triggerObject() {
	float timeMod;
	switch (m_objectKey) {
	case 200: timeMod = 0.7f; break;
	case 201: timeMod = 0.9f; break;
	case 202: timeMod = 1.1f; break;
	case 203: timeMod = 1.3f; break;
	default: return;
	}
	PLAY_LAYER->updateTimeMod(timeMod, false);
	playShineEffect();
	PLAY_LAYER->addToSpeedObjects(this);
}

// @0x2700b0
void GameObject::resetObject() {
	m_hasBeenActivated = false;
	m_hasBeenActivatedP2 = false;
	m_isSleeping = false;
	unk_0x23a = false;
	resetGroupDisabled();
	setRotation(getStartRotation());
	setFlipX(getStartFlipX());
	setFlipY(getStartFlipY());
	unk_0x1d4 = 0.0f;
	unk_0x1cc = unk_0x1d8 ? -1.0f : 0.0f;
	if (m_tempOffsetX != 0.0f || m_tempOffsetY != 0.0f) {
		m_tempOffsetX = 0.0f;
		m_tempOffsetY = 0.0f;
		unk_0x260 = true;
		m_objectRectDirty = true;
	}
	m_lastPosition = getRealPosition();
	if (unk_0x22c && unk_0x22d) {
		CCNode* child = getChildByTag(1);
		if (child) {
			const CCSize& size = child->getContentSize();
			child->setPosition(CCPoint(size.width * 0.5f, child->getContentSize().height * 0.5f));
		}
	}
}

// @0x26a2f0
void GameObject::update(float dt) {
}

// @0x26a300
CCRect GameObject::getObjectRect() {
	return getObjectRect2(m_scaleModX, m_scaleModY);
}

// @0x271850
CCRect GameObject::getObjectRect(float scaleModX, float scaleModY) {
	float width = unk_0x230 * m_customScale * scaleModX;
	float height = unk_0x234 * m_customScale * scaleModY;
	CCPoint offset = getBoxOffset();
	if (m_isRotated) {
		float tmp = width;
		width = height;
		height = tmp;
	}
	CCPoint pos = getRealPosition() + offset;
	return CCRect(pos.x - width * 0.5f, pos.y - height * 0.5f, width, height);
}

// @0x271a00
CCRect GameObject::getObjectRect2(float scaleModX, float scaleModY) {
	if (m_objectRectDirty) {
		m_objectRectDirty = false;
		if (m_isOriented)
			unk_0x268 = getOuterObjectRect();
		else
			unk_0x268 = getObjectRect(scaleModX, scaleModY);
	}
	return unk_0x268;
}

// @0x26ad30
CCRect GameObject::getObjectTextureRect() {
	if (unk_0x260) {
		unk_0x260 = false;
		if (m_useCustomContentSize) {
			m_objectRectDirty = true;
			unk_0x250 = getObjectRect();
		} else {
			CCSize size = getContentSize();
			if (m_customScale != 1.0f) {
				size.width *= m_customScale;
				size.height *= m_customScale;
			}
			if (m_isRotated) {
				float tmp = size.width;
				size.width = size.height;
				size.height = tmp;
			}
			CCPoint pos = getRealPosition();
			unk_0x250 = CCRect(pos.x - size.width * 0.5f, pos.y - size.height * 0.5f, size.width, size.height);
			if (size.width > 30.0f)
				m_fadeInPosOffset = size.width * 0.5f - 15.0f;
		}
	}
	return unk_0x250;
}

// @0x26a610
CCPoint GameObject::getRealPosition() {
	return CCPoint(m_startPos.x + m_tempOffsetX, m_startPos.y + m_tempOffsetY);
}

// @0x26cb00
void GameObject::addToTempOffset(float x, float y) {
	if (!unk_0x200)
		m_tempOffsetX += x;
	m_tempOffsetY += y;
}

// @0x26cb40
void GameObject::setTempOffset(float x, float y) {
	if (!unk_0x200)
		m_tempOffsetX = x;
	m_tempOffsetY = y;
}

// @0x26cb70
void GameObject::quickUpdatePosition() {
	CCPoint pos = CCPoint(m_startPos.x + m_tempOffsetX, m_startPos.y + m_tempOffsetY);
	CCSprite::setPosition(pos);
	if (m_colorSprite && !unk_0x27c)
		m_colorSprite->setPosition(pos);
}

// @0x26c1b0
void GameObject::updateStartPos() {
	CCPoint pos = getPosition() - CCPoint(m_tempOffsetX, m_tempOffsetY);
	if (!pos.equals(m_startPos)) {
		m_objectRectDirty = true;
		m_orientedRectDirty = true;
		unk_0x260 = true;
		m_startPos = pos;
	}
}

// @0x26a6b0
void GameObject::setStartPos(CCPoint position) {
	if (!m_startPos.equals(position)) {
		m_objectRectDirty = true;
		m_orientedRectDirty = true;
		unk_0x260 = true;
	}
	m_startPos = position;
	m_lastPosition = position;
	setPosition(position);
}

// @0x26c270
void GameObject::updateStartValues() {
	updateStartPos();
	m_startFlipX = isFlipX();
	m_startFlipY = isFlipY();
	m_startRotation = getRotation();
}

// @0x26a470
void GameObject::calculateSpawnXPos() {
	m_spawnXPos = m_startPos.x;
}

// @0x2591c0
float GameObject::spawnXPosition() {
	return getPosition().x;
}

// @0x272780
float GameObject::getObjectRadius() {
	if (m_customScale != 1.0f)
		return m_customScale * m_radius;
	return m_radius;
}

// @0x2713f0
CCPoint GameObject::getBoxOffset() {
	if (m_rectOffset.equals(CCPointZero))
		return CCPointZero;
	if (GameManager::sharedState()->getEditMode() || unk_0x20c) {
		CCPoint offset = convertToWorldSpace(m_rectOffset);
		CCPoint zero = convertToWorldSpace(CCPointZero);
		if (m_pParent) {
			offset = m_pParent->convertToNodeSpace(offset);
			zero = m_pParent->convertToNodeSpace(zero);
		}
		unk_0x20c = false;
		unk_0x210 = offset - zero;
	}
	return unk_0x210;
}

// @0x271310
void GameObject::activatedByPlayer(GameObject* player) {
	if (player->getM_ID() == 1)
		m_hasBeenActivated = true;
	else
		m_hasBeenActivatedP2 = true;
}

// @0x271390
bool GameObject::hasBeenActivated() {
	return m_hasBeenActivated || m_hasBeenActivatedP2;
}

// @0x271350
bool GameObject::hasBeenActivatedByPlayer(GameObject* player) {
	if (player->getM_ID() == 1)
		return m_hasBeenActivated;
	return m_hasBeenActivatedP2;
}

// @0x271800
OBB2D* GameObject::getOrientedBox() {
	if (!m_orientedBox || m_orientedRectDirty)
		calculateOrientedBox();
	return m_orientedBox;
}

// @0x2717b0
void GameObject::calculateOrientedBox() {
	m_isOriented = true;
	updateOrientedBox();
	getObjectRect();
}

// @0x271550
void GameObject::updateOrientedBox() {
	if (m_orientedBox) {
		if (!m_orientedRectDirty)
			return;
		CCPoint center = getRealPosition() + getBoxOffset();
		m_orientedBox->calculateWithCenter(center, unk_0x230 * m_scaleModX * m_customScale,
			unk_0x234 * m_scaleModY * m_customScale, -getRotation() * 0.0174533f);
		m_orientedRectDirty = false;
	} else {
		CCPoint center = getRealPosition() + getBoxOffset();
		m_orientedBox = OBB2D::create(center, unk_0x230 * m_scaleModX * m_customScale,
			unk_0x234 * m_scaleModY * m_customScale, -getRotation() * 0.0174533f);
		m_orientedBox->retain();
	}
}

// @0x2719a0
CCRect GameObject::getOuterObjectRect() {
	if (m_orientedRectDirty)
		updateOrientedBox();
	return m_orientedBox->getBoundingRect();
}

// @0x26ece0 (types 0, 21 and 25 can't)
bool GameObject::canRotateFree() {
	if ((unsigned int)m_type <= 25 && ((1 << m_type) & 0x2200001))
		return false;
	return true;
}

// @0x26ea40
void GameObject::determineSlopeDirection() {
	bool flipX = isFlipX();
	bool flipY = isFlipY();
	float rotation = getRotation();
	bool r180 = fabsf(rotation) == 180.0f;
	bool r90 = rotation == 90.0f || rotation == -270.0f;
	bool r270 = rotation == 270.0f || rotation == -90.0f;
	m_upSlope = false;
	if (!flipX) {
		if (!flipY) {
			if (rotation == 0) {
				m_upSlope = true;
				m_slopeType = 0;
			} else if (r180) {
				m_upSlope = true;
				m_slopeType = 3;
			} else if (r90) {
				m_slopeType = 4;
			} else if (r270) {
				m_slopeType = 5;
			}
		} else {
			if (rotation == 0) {
				m_slopeType = 1;
			} else if (r180) {
				m_slopeType = 2;
			} else if (r270) {
				m_upSlope = true;
				m_slopeType = 6;
			} else if (r90) {
				m_upSlope = true;
				m_slopeType = 7;
			}
		}
	} else {
		if (!flipY) {
			if (r180) {
				m_slopeType = 1;
			} else if (rotation == 0) {
				m_slopeType = 2;
			} else if (r90) {
				m_upSlope = true;
				m_slopeType = 6;
			} else if (r270) {
				m_upSlope = true;
				m_slopeType = 7;
			}
		} else {
			if (r180) {
				m_upSlope = true;
				m_slopeType = 0;
			} else if (rotation == 0) {
				m_upSlope = true;
				m_slopeType = 3;
			} else if (r270) {
				m_slopeType = 4;
			} else if (r90) {
				m_slopeType = 5;
			}
		}
	}
	CCRect rect = getObjectRect();
	m_slopeAngle = (float)atan(rect.size.height / rect.size.width);
}

// @0x271ab0
bool GameObject::isFacingDown() {
	int rotation = (int)getRotation();
	bool flipY = isFlipY();
	bool down;
	if (rotation % 90 == 0)
		down = abs(rotation) == 180;
	else if ((unsigned int)(rotation - 91) <= 178)
		down = true;
	else
		down = (unsigned int)(rotation + 269) <= 178;
	if (flipY)
		down = !down;
	return down;
}

// @0x2710c0
bool GameObject::slopeFloorTop() {
	return m_slopeType == 3 || m_slopeType == 1 || m_slopeType == 5 || m_slopeType == 6;
}

// @0x2710a0
bool GameObject::slopeWallLeft() {
	return (unsigned int)(m_slopeType - 2) <= 2 || m_slopeType == 6;
}

// @0x2712b0
float GameObject::slopeYPos(GameObject* object) {
	return slopeYPos(object->getObjectRect());
}

// @0x271230
float GameObject::slopeYPos(CCRect rect) {
	bool floorTop = slopeFloorTop();
	if (m_upSlope) {
		if (floorTop)
			return slopeYPos(rect.getMaxX());
		return slopeYPos(rect.getMinX());
	}
	if (floorTop)
		return slopeYPos(rect.getMinX());
	return slopeYPos(rect.getMaxX());
}

// @0x2710f0
float GameObject::slopeYPos(float x) {
	CCRect rect = getObjectRect();
	float minX = rect.getMinX();
	float maxX = rect.getMaxX();
	float minY = rect.getMinY();
	float maxY = rect.getMaxY();
	float slope = rect.size.height / rect.size.width;
	float y;
	if (minX >= x) {
		y = slope * (minX - x);
		y = m_upSlope ? minY - y : y + maxY;
	} else {
		y = slope * (x - maxX);
		y = m_upSlope ? y + maxY : minY - y;
	}
	if (m_damaging) {
		if (slopeFloorTop())
			y = y - 4.0f;
		else
			y = y + 4.0f;
	}
	return y;
}

// ---- groups ----

// @0x26feb0
void GameObject::createGroupContainer(int size) {
	if (m_groups)
		return;
	m_groups = new int[size];
	for (int i = 0; i < size; i++)
		m_groups[i] = 0;
}

// @0x26ff20
void GameObject::addToGroup(int group) {
	if (group <= 0 || m_groupCount > 9)
		return;
	createGroupContainer(10);
	for (int i = 0; i < m_groupCount; i++) {
		if (m_groups[i] == group)
			return;
	}
	m_groups[m_groupCount++] = group;
}

// @0x26a4f0
void GameObject::removeFromGroup(int group) {
	bool found = false;
	for (int i = 0; i < m_groupCount; i++) {
		if (found) {
			m_groups[i - 1] = m_groups[i];
		} else if (m_groups[i] == group) {
			m_groups[i] = 0;
			found = true;
		}
	}
	if (found)
		m_groupCount--;
}

// @0x26ffb0
int GameObject::getGroupID(int idx) {
	if (idx > 9 || !m_groups)
		return 0;
	return m_groups[idx];
}

// @0x26ffd0
void GameObject::copyGroups(GameObject* object) {
	for (int i = 0; i < object->getGroupCount(); i++)
		addToGroup(object->getGroupID(i));
}

// @0x270040
bool GameObject::getGroupDisabled() {
	return m_groupDisabled;
}

// @0x270050
void GameObject::groupWasEnabled() {
	m_groupDisabledCount++;
	m_groupDisabled = m_groupDisabledCount < 0;
}

// @0x270070
void GameObject::groupWasDisabled() {
	m_groupDisabledCount--;
	m_groupDisabled = m_groupDisabledCount < 0;
}

// @0x270090
void GameObject::resetGroupDisabled() {
	m_groupDisabledCount = 0;
	m_groupDisabled = false;
}

// @0x270550
float GameObject::groupOpacityMod() {
	float mod = 1.0f;
	for (int i = 0; i < m_groupCount; i++) {
		mod *= m_colorManager->opacityModForGroup(m_groups[i]);
		if (mod <= 0.0f)
			return 0.0f;
	}
	return mod;
}

// @0x2789e0 (fmt::MemoryWriter: the positive groups joined with '.')
std::string GameObject::getGroupString() {
	std::string str;
	bool first = true;
	for (int i = 0; i < 10; i++) {
		int group = m_groups[i];
		if (group > 0) {
			if (!first)
				str += ".";
			str += CCString::createWithFormat("%i", group)->getCString();
			first = false;
		}
	}
	return str;
}

// @0x270280
void GameObject::loadGroupsFromString(std::string str) {
	if (str.empty())
		return;
	std::string s = str;
	CCArray* groups = CCArray::create();
	size_t start = 0;
	size_t end = s.find(".", 0);
	while (true) {
		std::string part = s.substr(start, end - start);
		if (!part.empty() || start != s.size())
			groups->addObject(CCString::create(std::string(part.c_str())));
		if (end == std::string::npos)
			break;
		start = end + 1;
		end = s.find(".", start);
	}
	if (!m_groups && !m_editorEnabled)
		createGroupContainer(groups->count());
	for (unsigned int i = 0; i < groups->count(); i++)
		addToGroup(groups->stringAtIndex(i)->intValue());
}

// ---- colors ----

// @0x277080
void GameObject::createSpriteColor(int idx) {
	if (idx == 2) {
		if (!m_spriteColor02) {
			m_spriteColor02 = GJSpriteColor::create();
			m_spriteColor02->retain();
			m_spriteColor02->setDefaultColorMode(1);
		}
	} else if (!m_spriteColor01) {
		m_spriteColor01 = GJSpriteColor::create();
		m_spriteColor01->retain();
	}
}

// @0x271b50
GJSpriteColor* GameObject::getMainColor() {
	return m_spriteColor01;
}

// @0x271b60
GJSpriteColor* GameObject::getSecondaryColor() {
	return m_spriteColor02;
}

// @0x271cb0
GJSpriteColor* GameObject::getRelativeSpriteColor(int idx) {
	bool colorObject = isColorObject();
	if (idx == 2)
		return colorObject ? m_spriteColor01 : m_spriteColor02;
	return colorObject ? nullptr : m_spriteColor01;
}

// @0x2729b0
int GameObject::getMainColorMode() {
	GJSpriteColor* color = getMainColor();
	return color ? color->getColorMode() : 0;
}

// @0x272970
int GameObject::getSecondaryColorMode() {
	GJSpriteColor* color = getSecondaryColor();
	return color ? color->getColorMode() : 0;
}

// @0x2785a0
void GameObject::setMainColorMode(int mode) {
	GJSpriteColor* color = getMainColor();
	if (color) color->setCustomColorMode(mode);
}

// @0x278560
void GameObject::setSecondaryColorMode(int mode) {
	GJSpriteColor* color = getSecondaryColor();
	if (color) color->setCustomColorMode(mode);
}

// @0x273110
void GameObject::setDefaultMainColorMode(int mode) {
	GJSpriteColor* color = getMainColor();
	if (color) color->setDefaultColorMode(mode);
}

// @0x2730d0
void GameObject::setDefaultSecondaryColorMode(int mode) {
	GJSpriteColor* color = getSecondaryColor();
	if (color) color->setDefaultColorMode(mode);
}

// @0x278290
void GameObject::resetMainColorMode() {
	GJSpriteColor* color = getMainColor();
	if (color) color->resetCustomColorMode();
}

// @0x278260
void GameObject::resetSecondaryColorMode() {
	GJSpriteColor* color = getSecondaryColor();
	if (color) color->resetCustomColorMode();
}

// @0x271b70
bool GameObject::canChangeMainColor() {
	return m_spriteColor01->getDefaultColorMode() != 0;
}

// @0x271ba0
bool GameObject::canChangeSecondaryColor() {
	return m_spriteColor02 && m_spriteColor02->getDefaultColorMode() != 0;
}

// @0x271bd0
bool GameObject::canChangeCustomColor() {
	return canChangeMainColor() || canChangeSecondaryColor();
}

// @0x271c20
bool GameObject::hasSecondaryColor() {
	return m_colorSprite != nullptr;
}

// @0x271c30
bool GameObject::isColorObject() {
	if (hasSecondaryColor())
		return false;
	if (m_spriteColor01->getDefaultColorMode() == 1004)
		return false;
	return m_spriteColor01->getDefaultColorMode() != 0;
}

// @0x272c40
bool GameObject::shouldBlendColor(GJSpriteColor* color, bool mainColor) {
	int mode = color->getColorMode();
	if (unk_0x27e)
		mode = 0;
	if (m_editorEnabled)
		return GameManager::sharedState()->getEditorLayer()->shouldBlend(mode);
	if (mode == 1012)
		return shouldBlendColor(m_spriteColor01, true);
	if (mode > 1007)
		return GameManager::sharedState()->getPlayLayer()->shouldBlend(mode);
	if (mode >= 1005)
		return true;
	if (mode == 0)
		return false;
	return GameManager::sharedState()->getPlayLayer()->shouldBlend(mode);
}

// @0x2729f0
void GameObject::saveActiveColors() {
	m_savedMainColorMode = getMainColorMode();
	m_savedSecondaryColorMode = getSecondaryColorMode();
	m_mainColorHSVEnabled = m_spriteColor01->getEnableHSV();
	m_secondaryColorHSVEnabled = m_spriteColor02 && m_spriteColor02->getEnableHSV();
	if (!GameManager::sharedState()->getEditMode()) {
		setupColorSprite(m_savedMainColorMode, true);
		setupColorSprite(m_savedSecondaryColorMode, false);
	}
}

// @0x2724a0
void GameObject::setupColorSprite(int mode, bool mainColor) {
	if (mainColor)
		m_mainColorSprite = m_colorManager->getColorSprite(mode);
	else
		m_secondaryColorSprite = m_colorManager->getColorSprite(mode);
}

// @0x2721a0
ccColor3B const& GameObject::colorForMode(int mode, bool mainColor) {
	if (mode <= 0)
		unk_0x1c2 = ccc3(255, 255, 255);
	else
		unk_0x1c2 = getActiveColorForMode(mode, mainColor);
	if (m_groupCount > 0) {
		if (mainColor)
			unk_0x1c2 = groupColor(unk_0x1c2, !m_isDetailColorObject);
		else if (m_savedSecondaryColorMode != 1012)
			unk_0x1c2 = groupColor(unk_0x1c2, false);
	}
	if (mainColor) {
		if (m_mainColorHSVEnabled)
			unk_0x1c2 = m_colorManager->colorForEffect(unk_0x1c2, m_spriteColor01->getHSVValue());
	} else {
		if (m_secondaryColorHSVEnabled)
			unk_0x1c2 = m_colorManager->colorForEffect(unk_0x1c2, m_spriteColor02->getHSVValue());
	}
	return unk_0x1c2;
}

// @0x271ff0
ccColor3B const& GameObject::getActiveColorForMode(int mode, bool mainColor) {
	static const ccColor3B black = ccc3(0, 0, 0);
	static const ccColor3B white = ccc3(255, 255, 255);
	if (mode == 1010)
		return black;
	if (mode == 0 || mode == 1011)
		return white;
	if (mode == 1012) {
		ccHSVValue hsv;
		hsv.h = 0.0f;
		hsv.s = 0.65f;
		hsv.v = 0.15f;
		hsv.absoluteSaturation = false;
		hsv.absoluteBrightness = true;
		// the binary reads ColorActionSprite+0x1b8 directly
		ccColor3B color = mainColor ? m_mainColorSprite->getActiveColor() : getColor();
		unk_0x1c2 = m_colorManager->colorForEffect(color, hsv);
		return unk_0x1c2;
	}
	// the binary returns the address of ColorActionSprite+0x1b8
	return mainColor ? m_mainColorSprite->getActiveColor() : m_secondaryColorSprite->getActiveColor();
}

// @0x271f30
ccColor3B const& GameObject::groupColor(ccColor3B const& color, bool mainColor) {
	unk_0x1c2 = color;
	for (int i = 0; i < m_groupCount; i++)
		unk_0x1c2 = m_colorManager->colorForGroupID(m_groups[i], unk_0x1c2, mainColor);
	return unk_0x1c2;
}

// @0x271e80
float GameObject::opacityModForMode(int mode, bool mainColor) {
	float mod = 1.0f;
	if (mode > 0) {
		ColorActionSprite* sprite = mainColor ? m_mainColorSprite : m_secondaryColorSprite;
		GLubyte opacity = sprite->getOpacity();
		if (opacity <= 249)
			mod = opacity * 0.004f;
		if (m_groupCount > 0)
			mod *= groupOpacityMod();
	}
	return mod;
}

// @0x272400
void GameObject::updateMainColor() {
	if (m_savedMainColorMode || m_groupCount) {
		updateMainColor(colorForMode(m_savedMainColorMode, true));
		m_spriteColor01->setCustomOpacityMod(opacityModForMode(m_savedMainColorMode, true));
	}
}

// @0x271e40
void GameObject::updateMainColor(ccColor3B const& color) {
	setObjectColor(color);
}

// @0x272350
void GameObject::updateSecondaryColor() {
	if (hasSecondaryColor() && (m_savedSecondaryColorMode || m_groupCount)) {
		updateSecondaryColor(colorForMode(m_savedSecondaryColorMode, false));
		m_spriteColor02->setCustomOpacityMod(opacityModForMode(m_savedSecondaryColorMode, false));
	}
}

// @0x271e60
void GameObject::updateSecondaryColor(ccColor3B const& color) {
	setChildColor(color);
}

// @0x2782e0
void GameObject::duplicateColorMode(GameObject* object) {
	GJSpriteColor* main = object->getSpriteColor01();
	GJSpriteColor* secondary = object->getSpriteColor02();
	m_spriteColor01->setCustomColorMode(main->getColorMode());
	m_spriteColor01->setHSVValue(main->getHSVValue());
	if (secondary && m_spriteColor02) {
		m_spriteColor02->setCustomColorMode(secondary->getColorMode());
		m_spriteColor02->setHSVValue(secondary->getHSVValue());
	}
}

// @0x271d30
void GameObject::duplicateAttributes(GameObject* object) {
	setCustomObjectZ(object->getCustomObjectZ());
	setCustomZLayer(object->getCustomZLayer());
	setEditorLayerID(object->getEditorLayerID());
	setEditorLayerID2(object->getEditorLayerID2());
	setCustomDontFade(object->getCustomDontFade());
	m_groupCount = 0;
	resetGroupDisabled();
	for (int i = 0; i < object->getGroupCount(); i++)
		addToGroup(object->getGroupID(i));
}

// @0x278420
void GameObject::duplicateValues(GameObject* object) {
	setRotation(object->getRotation());
	setFlipX(object->isFlipX());
	setFlipY(object->isFlipY());
	duplicateColorMode(object);
	setCustomObjectZ(object->getCustomObjectZ());
	setCustomZLayer(object->getCustomZLayer());
	setCustomDontFade(object->getCustomDontFade());
	for (int i = 0; i < object->getGroupCount(); i++)
		addToGroup(object->getGroupID(i));
	updateCustomScale(object->getCustomScale());
}

// ---- key classification ----

// @0x2725e0
bool GameObject::isTrigger() {
	switch (m_objectKey) {
	case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
	case 55: case 56: case 57: case 58: case 59:
	case 105: case 744: case 899: case 900: case 901: case 915: case 1006: case 1007: case 1049: case 1268:
		return true;
	default:
		return false;
	}
}

// @0x272650
bool GameObject::isSpawnableTrigger() {
	switch (m_objectKey) {
	case 29: case 30: case 105: case 744: case 899: case 900: case 901: case 915: case 1006: case 1007: case 1049: case 1268:
		return true;
	default:
		return false;
	}
}

// @0x2726c0
bool GameObject::isColorTrigger() {
	switch (m_objectKey) {
	case 29: case 30: case 105: case 744: case 899: case 900: case 915:
		return true;
	default:
		return false;
	}
}

// @0x272710
int GameObject::getColorIndex() {
	switch (m_objectKey) {
	case 29: return 1000;
	case 30: return 1001;
	case 105: return 1004;
	case 744: return 1003;
	case 899: return m_customColorIdx;
	case 900: return 1009;
	case 915: return 1002;
	default: return 0;
	}
}

// @0x2727e0
bool GameObject::isSpecialObject() {
	switch (m_objectKey) {
	case 914: case 918: case 919: case 920: case 921: case 923: case 924: case 1327: case 1328:
		return true;
	default:
		return false;
	}
}

// @0x2705e0
bool GameObject::shouldNotSave() {
	return m_objectKey == 749;
}

// @0x272830
bool GameObject::dontCountTowardsLimit() {
	return m_objectKey == 31;
}

// ---- reference accessors ----

// @0x272510
CCPoint& GameObject::getLastPosition() {
	return m_lastPosition;
}

// @0x272520
void GameObject::setLastPosition(CCPoint const& position) {
	m_lastPosition = position;
}

// @0x272550
int& GameObject::getSectionIdx() {
	return m_sectionIdx;
}

// @0x272560
void GameObject::setSectionIdx(int const& idx) {
	m_sectionIdx = idx;
}

// @0x272580
bool& GameObject::getDidUpdateLastPosition() {
	return m_didUpdateLastPosition;
}

// @0x272590
void GameObject::setDidUpdateLastPosition(bool const& value) {
	m_didUpdateLastPosition = value;
}

// @0x2725b0
bool& GameObject::getUpdateLastPos() {
	return m_updateLastPos;
}

// @0x2725c0
void GameObject::setUpdateLastPos(bool const& value) {
	m_updateLastPos = value;
}
