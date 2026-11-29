#include "GameObject.h"
#include "ObjectToolbox.h"
#include "GameManager.h"
#include "PlayLayer.h"
#include "PlayerObject.h"
#include "CCCircleWave.h"
#include "RingObject.h"
#include "StartPosObject.h"
#include "LevelSettingsObject.h"
USING_NS_CC;

// m_ID counter (.bss)
static int s_objectCount = 0;
// last pit_b frame picked by customSetup for key 135 (.data, starts at 1)
static int s_lastPitB = 1;

// file-local helper @0x1c7500 (no symbol): replaces every occurrence of find with rep
static const char* replaceString(const char* str, const char* find, const char* rep) {
	std::string s = str;
	std::string f = find;
	std::string r = rep;
	size_t pos = 0;
	while ((pos = s.find(f, pos)) != std::string::npos) {
		s.replace(pos, f.length(), r);
		pos += r.length();
	}
	return CCString::create(std::string(s.c_str()))->getCString();
}

// inlined into create @0x202490
GameObject::GameObject() {
	m_orientedBox = nullptr;
	m_isOriented = false;
	m_glowSprite = nullptr;
	unk_0x1d0 = false;
	unk_0x1d1 = false;
	m_myAction = nullptr;
	unk_0x1d8 = false;
	m_poweredOn = false;
	unk_0x1dc = 0.0f;
	unk_0x1e0 = 0.0f;
	m_isActive = false;
	m_hasGlow = false;
	unk_0x1e6 = false;
	m_particleSystem = nullptr;
	m_particleAdded = false;
	unk_0x20c = false;
	m_objectRectDirty = false;
	m_orientedBoxDirty = false;
	m_hasBeenActivated = false;
	m_hasBeenActivatedP2 = false;
	m_hasColor = false;
	m_colorSprite = nullptr;
	m_ignoreScreenCheck = false;
	m_radius = 0.0f;
	m_isRotated = false;
	m_scaleModX = 0.0f;
	m_scaleModY = 0.0f;
	m_ID = 0;
	m_type = None;
	m_sectionIdx = 0;
	m_shouldSpawn = false;
	m_touchTriggered = false;
	m_blendAdditive = false;
	m_usePlayerColor = false;
	m_usePlayerColor2 = false;
	m_isDisabled = false;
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
	m_tintDuration = 0.0f;
	m_tintGround = false;
	m_objectKey = 0;
	m_dontTransform = false;
	m_dontFade = false;
	m_dontFadeTinted = false;
	m_isTintObject = false;
	m_stateVar = false;
	m_objectZ = 0;
	m_objectParent = nullptr;
	m_customAudioScale = false;
	m_minAudioScale = 0.0f;
	m_maxAudioScale = 0.0f;
	m_uniqueID = 0;
	m_invisibleMode = false;
	m_glowUseBGColor = false;
	m_useBGColor = false;
	m_useSpecialLight = false;
	m_glowUseReverseColor = false;
	m_isColorObject = false;
	m_opacityMod = 0.0f;
	m_glowOpacityMod = 0.0f;
	m_dontShow = false;
	m_upSlope = false;
	m_slopeType = 0;
	m_slopeAngle = 0.0f;
	m_damaging = false;
	m_editorSelected = false;
	m_copyPlayerColor1 = false;
	m_copyPlayerColor2 = false;
	m_tintObjectsUseBlend = false;
	m_wasSelected = false;
	m_isSelected = false;
	m_editorSelectIdx = 0;
}

// @0x200c00
GameObject::~GameObject() {
	if (m_glowSprite) m_glowSprite->release();
	if (m_colorSprite) m_colorSprite->release();
	if (m_orientedBox) m_orientedBox->release();
}

// @0x2022c0
bool GameObject::init(const char* spriteName) {
	if (!CCSpritePlus::initWithSpriteFrameName(spriteName)) return false;
	m_opacityMod = 1.0f;
	m_glowOpacityMod = 1.0f;
	m_objectZ = 2;
	m_enterEffect = 0;
	m_frame = spriteName;
	m_shouldSpawn = false;
	unk_0x1dc = m_obRect.size.width;
	unk_0x1e0 = m_obRect.size.height;
	// the binary also builds an unused std::string(spriteName) here
	m_scaleModX = 1.0f;
	m_ID = s_objectCount++;
	m_scaleModY = 1.0f;
	m_startScaleX = 1.0f;
	m_startScaleY = 1.0f;
	m_startRotation = 0.0f;
	m_tintColor = ccc3(255, 255, 255);
	m_tintDuration = 0.5f;
	setScaleX(1.0f);
	setScaleY(1.0f);
	m_isActive = false;
	unk_0x20c = true;
	m_objectRectDirty = true;
	m_tintObjectsUseBlend = true;
	return true;
}

// @0x202490
GameObject* GameObject::create(const char* frame) {
	GameObject* pRet = new GameObject();
	if (pRet && pRet->init(frame)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x207190
GameObject* GameObject::createObject(const char* frame) {
	if (std::string(frame) == "ring_01_001.png" || std::string(frame) == "gravring_01_001.png") {
		return RingObject::create(frame);
	}
	if (std::string(frame) == "edit_eStartPosBtn_001.png") {
		return StartPosObject::create();
	}
	return GameObject::create(frame);
}

// @0x207610
GameObject* GameObject::objectFromString(std::string objString) {
	CCDictionary* dict = ObjectToolbox::stringSetupToDict(objString);
	if (!dict) return nullptr;

	int key = atoi(dict->valueForKey("1")->getCString());
	const char* frame = ObjectToolbox::sharedState()->intKeyToFrame(key);
	if (!key || !*frame) return nullptr;

	float x = dict->valueForKey("2")->floatValue();
	float y = dict->valueForKey("3")->floatValue();
	bool flipX = dict->valueForKey("4")->boolValue();
	bool flipY = dict->valueForKey("5")->boolValue();
	int rotation = dict->valueForKey("6")->intValue();

	GameObject* obj;
	if (key == 84 || key == 36 || key == 141) {
		obj = RingObject::create(frame);
	} else if (key == 31) {
		obj = StartPosObject::create();
	} else {
		obj = GameObject::create(frame);
	}

	obj->setObjectKey(key);
	if (obj->getObjectKey() == 9) obj->setObjectZ(2);

	switch (key) {
	case 29:
	case 30:
	case 104:
	case 105:
	case 221:
		obj->setTintColor(ccc3(dict->valueForKey("7")->intValue(), dict->valueForKey("8")->intValue(), dict->valueForKey("9")->intValue()));
		obj->setTintDuration(dict->valueForKey("10")->floatValue());
		obj->setTouchTriggered(dict->valueForKey("11")->boolValue());
		obj->setTintGround(dict->valueForKey("14")->boolValue());
		obj->setCopyPlayerColor1(dict->valueForKey("15")->boolValue());
		obj->setCopyPlayerColor2(dict->valueForKey("16")->boolValue());
		obj->setTintObjectsUseBlend(dict->valueForKey("17")->boolValue());
		break;
	case 13:
	case 47:
	case 111:
	case 200:
	case 201:
	case 202:
	case 203:
		obj->setEditorSelected(dict->valueForKey("13")->boolValue());
		break;
	case 142:
		obj->setUniqueID(dict->valueForKey("12")->intValue());
		break;
	case 31:
		// TODO(LevelSettingsObject::objectFromDict): new in 1.8, needed here
		static_cast<StartPosObject*>(obj)->setSettings(LevelSettingsObject::objectFromDict(dict));
		break;
	}

	obj->customSetup();
	obj->addGlow();
	obj->addColorSprite();
	obj->setFlipX(flipX);
	obj->setFlipY(flipY);
	obj->setStartFlipX(flipX);
	obj->setStartFlipY(flipY);
	if (!obj->canRotateFree() && rotation % 90 != 0)
		rotation = 0;
	obj->setRotation((float)rotation);
	obj->setStartRotation((float)rotation);
	obj->setStartPos(CCPoint(x, y + 90.0f));
	obj->getObjectTextureRect();
	return obj;
}

// @0x201050
std::string GameObject::getSaveString() {
	int key = atoi(ObjectToolbox::sharedState()->frameToKey(m_frame.c_str()));
	float x = getPosition().x;
	float y = getPosition().y - 90.0f;

	CCString* xStr = (x == (int)x) ? CCString::createWithFormat("%i", (int)x) : CCString::createWithFormat("%0.1f", x);
	CCString* yStr = (y == (int)y) ? CCString::createWithFormat("%i", (int)y) : CCString::createWithFormat("%0.1f", y);

	CCArray* arr = CCArray::create(
		CCString::create("1"), CCString::createWithFormat("%i", key),
		CCString::create("2"), xStr,
		CCString::create("3"), yStr,
		NULL);

	if (isFlipX()) {
		arr->addObject(CCString::create("4"));
		arr->addObject(CCString::createWithFormat("%i", 1));
	}
	if (isFlipY()) {
		arr->addObject(CCString::create("5"));
		arr->addObject(CCString::createWithFormat("%i", 1));
	}
	if (getRotation() != 0.0f) {
		arr->addObject(CCString::create("6"));
		arr->addObject(CCString::createWithFormat("%i", (int)getRotation()));
	}

	switch (key) {
	case 29:
	case 30:
	case 104:
	case 105:
	case 221:
		arr->addObject(CCString::create("7"));
		arr->addObject(CCString::createWithFormat("%i", m_tintColor.r));
		arr->addObject(CCString::create("8"));
		arr->addObject(CCString::createWithFormat("%i", m_tintColor.g));
		arr->addObject(CCString::create("9"));
		arr->addObject(CCString::createWithFormat("%i", m_tintColor.b));
		arr->addObject(CCString::create("10"));
		arr->addObject(CCString::createWithFormat("%0.1f", m_tintDuration));
		if (m_touchTriggered) {
			arr->addObject(CCString::create("11"));
			arr->addObject(CCString::createWithFormat("%i", m_touchTriggered));
		}
		if (m_tintGround) {
			arr->addObject(CCString::create("14"));
			arr->addObject(CCString::createWithFormat("%i", m_tintGround));
		}
		if (m_copyPlayerColor1) {
			arr->addObject(CCString::create("15"));
			arr->addObject(CCString::createWithFormat("%i", m_copyPlayerColor1));
		}
		if (m_copyPlayerColor2) {
			arr->addObject(CCString::create("16"));
			arr->addObject(CCString::createWithFormat("%i", m_copyPlayerColor2));
		}
		if (m_tintObjectsUseBlend) {
			arr->addObject(CCString::create("17"));
			arr->addObject(CCString::createWithFormat("%i", m_tintObjectsUseBlend));
		}
		break;
	case 13:
	case 47:
	case 111:
	case 200:
	case 201:
	case 202:
	case 203:
		arr->addObject(CCString::create("13"));
		arr->addObject(CCString::createWithFormat("%i", m_editorSelected));
		break;
	case 142:
		arr->addObject(CCString::create("12"));
		arr->addObject(CCString::createWithFormat("%i", m_uniqueID));
		break;
	}

	std::string ret = "";
	for (unsigned int i = 0; i < arr->count(); i++) {
		ret += static_cast<CCString*>(arr->objectAtIndex(i))->getCString();
		if (i + 1 < arr->count()) ret += ",";
	}
	return ret;
}

// @0x202ba0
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

// @0x203b10
void GameObject::customSetup() {
	CCParticleSystemQuad* particle = nullptr;

	switch (m_objectKey) {
	default:
		if (m_frame.find("edit_e") != std::string::npos) {
			m_type = Decoration;
			m_shouldSpawn = true;
			unk_0x1d0 = true;
			m_isInvisible = true;
			unk_0x1dc = 30.0f;
			unk_0x1e0 = 60.0f;
		} else {
			m_type = None;
		}
		break;
	case 18: case 19: case 20: case 21:
	case 113: case 114: case 115:
	case 129: case 130: case 131:
	case 237: case 238: case 239: case 240: case 241:
	case 450: case 451: case 452:
		m_blendAdditive = true;
		m_usePlayerColor = true;
		m_type = Decoration;
		m_objectZ = 0;
		break;
	case 48: case 49: case 225: case 226:
		m_blendAdditive = true;
		m_usePlayerColor2 = true;
		m_type = Decoration;
		m_objectZ = 0;
		break;
	case 5: case 73: case 80: case 120: case 164: case 191: case 193: case 198: case 199: case 245: case 246:
	case 324: case 325: case 358: case 393: case 427: case 432: case 442: case 443: case 444:
	case 476: case 477: case 478: case 479: case 480: case 481: case 482:
	case 485: case 486: case 487: case 488: case 489: case 490: case 491: case 502:
		m_type = Decoration;
		m_objectZ = -2;
		break;
	case 207: case 208: case 209: case 210: case 212: case 213:
		m_type = None;
		unk_0x1dc = 30.0f;
		unk_0x1e0 = 30.0f;
		m_dontFadeTinted = true;
		m_dontFade = true;
		break;
	case 200: case 201: case 202: case 203:
		unk_0x1d0 = true;
		m_type = unk21;
		m_objectZ = -1;
		if (!GameManager::sharedState()->getEditMode()) {
			const char* file;
			if (m_objectKey == 200) file = "boost_01_effect.plist";
			else if (m_objectKey == 201) file = "boost_02_effect.plist";
			else if (m_objectKey == 202) file = "boost_03_effect.plist";
			else file = "boost_04_effect.plist";
			createAndAddParticle(m_type, file, -2, kCCPositionTypeGrouped);
		}
		m_glowOpacityMod = 0.8f;
		break;
	case 365: case 368: case 421: case 422: case 446: case 447:
		m_type = Hazard;
		m_scaleModY = 0.4f;
		m_scaleModX = 0.3f;
		m_objectZ = 1;
		break;
	case 183: case 184: case 185: case 186: case 187: case 188:
		m_type = Hazard;
		m_glowUseBGColor = true;
		if (!GameManager::sharedState()->getEditMode()) {
			unk_0x1d8 = true;
			setMyAction(createRotateAction(m_objectKey == 186 ? 300.0f : 360.0f));
		}
		if (m_objectKey == 184) m_radius = unk_0x1dc * 0.34f;
		else if (m_objectKey == 186) m_radius = unk_0x1dc * 0.38f;
		else if (m_objectKey == 183 || m_objectKey == 187) m_radius = unk_0x1dc * 0.36f;
		else m_radius = unk_0x1dc * 0.3f;
		m_objectZ = 1;
		break;
	case 157: case 158: case 159:
	case 227: case 228: case 229: case 230: case 231: case 232: case 233: case 234: case 235:
	case 242:
	case 279: case 280: case 281: case 282: case 283: case 284: case 285:
	case 409: case 410: case 411: case 412: case 413: case 419: case 420: case 448: case 449:
		m_blendAdditive = true;
		m_useBGColor = true;
		m_type = Decoration;
		m_objectZ = 0;
		break;
	case 144: case 145: case 205: case 459:
		m_type = Hazard;
		m_scaleModX = 0.2f;
		m_scaleModY = 0.4f;
		m_invisibleMode = true;
		break;
	case 143:
		m_type = unk22;
		break;
	case 142:
		m_type = SecretCoin;
		m_objectZ = 9;
		if (!GameManager::sharedState()->getEditMode()) {
			setupCoinAnimation();
			if (!PLAY_LAYER->hasUniqueCoin(this)) {
				createAndAddParticle(m_type, "coinEffect.plist", 0, kCCPositionTypeGrouped);
				unk_0x1f4 = CCPoint(0.0f, -19.0f);
			}
		}
		break;
	case 141:
		m_type = unk13;
		unk_0x1d1 = true;
		m_useAudioScale = true;
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "ringEffect.plist", 3, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(1.0f, 0.0f, 1.0f, 1.0f));
				particle->setEndColor(ccc4f(1.0f, 0.0f, 1.0f, 1.0f));
			}
		}
		break;
	case 140:
		m_type = GravityPad;
		m_scaleModX = 1.0f;
		m_scaleModY = 1.0f;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "bumpEffect.plist", 0, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(1.0f, 0.0f, 1.0f, 1.0f));
				particle->setEndColor(ccc4f(1.0f, 0.0f, 1.0f, 1.0f));
			}
		}
		break;
	case 137: case 138: case 139: case 180: case 181: case 182:
		m_blendAdditive = true;
		m_usePlayerColor2 = true;
		m_type = Decoration;
		m_objectZ = 0;
		if (!GameManager::sharedState()->getEditMode()) {
			unk_0x1d8 = true;
			setMyAction(createRotateAction(CCRANDOM_0_1() * 90.0f + 90.0f));
		}
		break;
	case 146: case 147: case 204: case 206:
		m_type = None;
		m_invisibleMode = true;
		break;
	case 106: case 107: case 134: case 190:
		m_usePlayerColor2 = true;
		m_type = Decoration;
		m_blendAdditive = true;
		break;
	case 247: case 248: case 249: case 250: case 252: case 253: case 254: case 255: case 256: case 257: case 258:
	case 260: case 261: case 263: case 264: case 265: case 267: case 268: case 269: case 270: case 271: case 272:
	case 274: case 275:
	case 423: case 424: case 425: case 426: case 428: case 429: case 430: case 431:
		m_type = None;
		unk_0x1dc = 30.0f;
		unk_0x1e0 = 30.0f;
		break;
	case 111:
		m_type = unk20;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "portalEffect02.plist", 3, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(1.0f, 0.78431374f, 0.0f, 1.0f));
				particle->setEndColor(ccc4f(1.0f, 0.39215687f, 0.0f, 1.0f));
			}
		}
		break;
	case 211:
		m_type = Decoration;
		m_objectZ = -2;
		m_dontFadeTinted = true;
		m_dontFade = true;
		m_dontShow = true;
		break;
	case 101:
		m_type = unk19;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			createAndAddParticle(m_type, "portalEffect09.plist", 3, kCCPositionTypeGrouped);
			unk_0x1f4 = CCPoint(2.0f, 0.0f);
		}
		break;
	case 99:
		m_type = unk18;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			createAndAddParticle(m_type, "portalEffect08.plist", 3, kCCPositionTypeGrouped);
			unk_0x1f4 = CCPoint(2.0f, 0.0f);
		}
		break;
	case 123: case 124: case 125: case 126: case 127: case 128:
		m_blendAdditive = true;
		m_usePlayerColor = true;
		m_type = Decoration;
		m_objectZ = 1;
		break;
	case 8: case 39: case 103: case 177: case 178: case 179: case 216: case 217: case 218:
	case 392: case 458:
		m_type = Hazard;
		m_scaleModX = 0.2f;
		m_scaleModY = 0.4f;
		if ((unsigned int)(m_objectKey - 177) <= 2) m_glowUseBGColor = true;
		break;
	case 67:
		m_type = unk11;
		m_scaleModX = 1.0f;
		m_scaleModY = 1.0f;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "bumpEffect.plist", 0, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(0.0f, 1.0f, 1.0f, 1.0f));
				particle->setEndColor(ccc4f(0.0f, 1.0f, 1.0f, 1.0f));
			}
		}
		break;
	case 50: case 51: case 52: case 53: case 54: case 60: case 148: case 149: case 405:
		m_usePlayerColor2 = true;
		m_type = unk8;
		m_useAudioScale = true;
		m_blendAdditive = true;
		break;
	case 90: case 91: case 92: case 93: case 94: case 95: case 96:
		m_type = None;
		m_dontFade = true;
		break;
	case 88: case 89: case 98: case 397: case 398: case 399:
		m_type = Hazard;
		if (!GameManager::sharedState()->getEditMode()) {
			unk_0x1d8 = true;
			setMyAction(createRotateAction((m_objectKey == 397 || m_objectKey == 88) ? 300.0f : 360.0f));
		}
		if (m_objectKey == 88) m_radius = unk_0x1dc * 0.38f;
		else if (m_objectKey == 89) m_radius = unk_0x1dc * 0.36f;
		else if (m_objectKey == 397) m_radius = unk_0x1dc * 0.34f;
		else if (m_objectKey == 398) m_radius = unk_0x1dc * 0.32f;
		else m_radius = unk_0x1dc * 0.3f;
		m_glowUseBGColor = true;
		m_useSpecialLight = true;
		m_objectZ = 1;
		break;
	case 85: case 86: case 87: case 97: case 154: case 155: case 156: case 222: case 223: case 224:
	case 394: case 395: case 396: {
		m_blendAdditive = true;
		m_usePlayerColor = true;
		m_type = Decoration;
		m_objectZ = 0;
		float mult = ((unsigned int)(m_objectKey - 154) <= 2) ? 1.5f : 1.0f;
		if (!GameManager::sharedState()->getEditMode()) {
			unk_0x1d8 = true;
			setMyAction(createRotateAction((CCRANDOM_0_1() * 90.0f + 90.0f) * mult));
		}
		break;
	}
	case 84:
		m_type = unk14;
		unk_0x1d1 = true;
		m_useAudioScale = true;
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "ringEffect.plist", 3, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(0.0f, 1.0f, 1.0f, 1.0f));
				particle->setEndColor(ccc4f(0.0f, 1.0f, 1.0f, 1.0f));
			}
		}
		break;
	case 47:
		m_type = unk17;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "portalEffect02.plist", 3, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(1.0f, 0.39215687f, 0.0f, 1.0f));
				particle->setEndColor(ccc4f(1.0f, 0.39215687f, 0.0f, 1.0f));
			}
		}
		break;
	case 494: case 496: case 497:
		m_usePlayerColor = true;
		m_type = Decoration;
		m_blendAdditive = true;
		m_useAudioScale = true;
		m_customAudioScale = true;
		m_minAudioScale = 0.8f;
		m_maxAudioScale = 1.2f;
		break;
	case 132: case 133: case 136: case 150: case 236: case 460: case 495:
		m_usePlayerColor2 = true;
		m_type = Decoration;
		m_blendAdditive = true;
		m_useAudioScale = true;
		m_customAudioScale = true;
		m_minAudioScale = 0.8f;
		m_maxAudioScale = 1.2f;
		break;
	case 46:
		m_type = unk16;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode())
			createAndAddParticle(m_type, "portalEffect01.plist", 3, kCCPositionTypeGrouped);
		break;
	case 45:
		m_type = unk15;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "portalEffect02.plist", 3, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(1.0f, 0.5882353f, 0.0f, 1.0f));
				particle->setEndColor(ccc4f(1.0f, 0.5882353f, 0.0f, 1.0f));
			}
		}
		break;
	case 44: case 472: case 473: case 474:
		m_type = Decoration;
		m_objectZ = 3;
		break;
	case 41: case 110: case 151: case 152: case 153:
		m_usePlayerColor = true;
		m_type = Decoration;
		m_blendAdditive = true;
		break;
	case 38: case 296: case 297: case 373: case 374: case 437: case 438: case 439:
		m_type = Decoration;
		break;
	case 498: case 499: case 500: case 501:
		m_isColorObject = true;
		// fallthrough
	case 453: case 454: case 455: case 456: case 457:
		m_type = Decoration;
		m_objectZ = 0;
		break;
	case 461: case 462: case 463: case 464: case 465: case 466: case 503: case 504: case 505:
		m_isColorObject = true;
		m_type = Decoration;
		m_objectZ = 0;
		break;
	case 467: case 468: case 469: case 470: case 471: case 475:
		m_type = None;
		m_objectZ = 3;
		break;
	case 406: case 407: case 408:
		m_blendAdditive = true;
		m_useBGColor = true;
		m_type = Decoration;
		m_objectZ = 1;
		break;
	case 375: case 376: case 377: case 378: {
		m_blendAdditive = true;
		m_type = Decoration;
		m_objectZ = 0;
		float mult;
		if (m_objectKey == 377) {
			mult = 1.0f;
			m_usePlayerColor = true;
		} else if (m_objectKey == 378) {
			mult = 0.8f;
			m_usePlayerColor2 = true;
		} else if (m_objectKey == 376) {
			mult = 1.2f;
			m_usePlayerColor2 = true;
		} else {
			mult = 1.4f;
			m_usePlayerColor = true;
		}
		if (!GameManager::sharedState()->getEditMode()) {
			unk_0x1d8 = true;
			int dir = CCRANDOM_0_1() > 0.5f ? 1 : -1;
			setMyAction(createRotateAction((CCRANDOM_0_1() * 90.0f + 90.0f) * mult * dir));
		}
		break;
	}
	case 364: case 367:
		m_type = unk26;
		m_objectZ = 1;
		unk_0x1dc = 60.0f;
		unk_0x1e0 = 30.0f;
		m_damaging = true;
		break;
	case 363: case 366:
		m_type = unk26;
		m_objectZ = 1;
		unk_0x1dc = 30.0f;
		unk_0x1e0 = 30.0f;
		m_damaging = true;
		break;
	case 331: case 333:
		m_type = unk26;
		m_dontFade = true;
		m_dontFadeTinted = true;
		break;
	case 309: case 311:
		m_type = unk26;
		m_dontFade = true;
		break;
	case 289: case 291: case 294: case 295: case 299: case 301: case 305: case 307: case 315: case 317:
	case 321: case 323: case 326: case 327: case 337: case 339: case 343: case 345: case 349: case 351:
	case 353: case 355: case 371: case 372: case 435: case 436: case 440: case 441: case 483: case 484:
	case 492: case 493:
		m_type = unk26;
		break;
	case 287:
		m_type = unk25;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "portalEffect09.plist", 3, kCCPositionTypeGrouped);
			unk_0x1f4 = CCPoint(-2.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(0.0f, 0.78431374f, 1.0f, 1.0f));
				particle->setEndColor(ccc4f(0.0f, 0.39215687f, 1.0f, 1.0f));
			}
		}
		break;
	case 286:
		m_type = unk24;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "portalEffect09.plist", 3, kCCPositionTypeGrouped);
			unk_0x1f4 = CCPoint(-2.0f, 0.0f);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4f(1.0f, 0.78431374f, 0.0f, 1.0f));
				particle->setEndColor(ccc4f(1.0f, 0.39215687f, 0.0f, 1.0f));
			}
		}
		break;
	case 37:
		m_usePlayerColor = true;
		m_type = unk8;
		m_useAudioScale = true;
		break;
	case 36:
		m_type = unk12;
		unk_0x1d1 = true;
		m_useAudioScale = true;
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
		if (!GameManager::sharedState()->getEditMode())
			createAndAddParticle(m_type, "ringEffect.plist", 3, kCCPositionTypeGrouped);
		break;
	case 35:
		m_type = YellowPad;
		m_scaleModX = 1.0f;
		m_scaleModY = 1.0f;
		if (!GameManager::sharedState()->getEditMode())
			createAndAddParticle(m_type, "bumpEffect.plist", 0, kCCPositionTypeGrouped);
		break;
	case 251: case 259: case 266: case 273:
		m_type = Decoration;
		m_dontShow = true;
		m_objectZ = -2;
		break;
	case 15: case 16: case 17:
		m_type = Decoration;
		m_objectZ = -1;
		break;
	case 13:
		m_type = ShipPortal;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode())
			createAndAddParticle(m_type, "portalEffect04.plist", 3, kCCPositionTypeGrouped);
		break;
	case 12:
		m_type = CubePortal;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode())
			createAndAddParticle(m_type, "portalEffect03.plist", 3, kCCPositionTypeGrouped);
		break;
	case 11:
		m_type = InvertGravityPortal;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode())
			createAndAddParticle(m_type, "portalEffect02.plist", 3, kCCPositionTypeGrouped);
		break;
	case 10:
		m_type = NormalGravityPortal;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode())
			createAndAddParticle(m_type, "portalEffect01.plist", 3, kCCPositionTypeGrouped);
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
	}

	bool tint = (m_type == None || m_type == Hazard);
	if (m_type == Decoration || m_type == unk8) m_isDisabled = true;
	if ((m_type <= 14 && ((1 << m_type) & 0x7002)) || m_objectKey == 8) {
		unk_0x1dc = 30.0f;
		unk_0x1e0 = 30.0f;
	}
	if (tint || m_type == unk22) m_isTintObject = true;
	if (m_touchTriggered) {
		m_type = unk21;
		m_isDisabled = false;
	}
}

// @0x203970
void GameObject::setupCoinAnimation() {
	unk_0x1d8 = true;
	bool unique = PLAY_LAYER->hasUniqueCoin(this);
	const char* name = unique ? "secretCoin_b" : "secretCoin";

	CCArray* frames = CCArray::create();
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_01_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_02_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_03_001.png", name)->getCString()));
	frames->addObject(CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(CCString::createWithFormat("%s_04_001.png", name)->getCString()));
	setMyAction(CCRepeatForever::create(CCAnimate::create(CCAnimation::createWithSpriteFrames(frames, 0.115f))));

	if (unique) m_particleAdded = false;
}

// @0x202870
void GameObject::addGlow() {
	if (GameManager::sharedState()->getEditMode()) return;
	if (GameManager::sharedState()->getPerformanceMode() && !m_invisibleMode) return; // 1.8: invisible objects keep their glow

	switch (m_objectKey) { // 1.8: jump table over keys 0..493 (193 glowing objects)
	case 1: case 2: case 3: case 4: case 6: case 7: case 8: case 35: case 39: case 40: case 44: case 62: case 63: case 64:
	case 65: case 66: case 68: case 69: case 70: case 71: case 72: case 74: case 75: case 76: case 77: case 78: case 81: case 82:
	case 83: case 90: case 91: case 92: case 93: case 95: case 96: case 103: case 116: case 117: case 118: case 119: case 121: case 122:
	case 143: case 144: case 145: case 146: case 147: case 160: case 161: case 162: case 163: case 165: case 166: case 167: case 168: case 169:
	case 170: case 171: case 172: case 173: case 174: case 175: case 176: case 177: case 178: case 179: case 183: case 184: case 185: case 186:
	case 187: case 188: case 192: case 194: case 195: case 196: case 197: case 200: case 201: case 202: case 203: case 204: case 205: case 206:
	case 207: case 208: case 209: case 210: case 212: case 213: case 215: case 216: case 217: case 218: case 219: case 220: case 247: case 248:
	case 249: case 250: case 252: case 253: case 254: case 255: case 256: case 257: case 258: case 260: case 261: case 263: case 264: case 265:
	case 267: case 268: case 269: case 270: case 271: case 272: case 274: case 275: case 289: case 291: case 294: case 295: case 296: case 297:
	case 299: case 301: case 305: case 307: case 309: case 311: case 315: case 317: case 321: case 323: case 326: case 327: case 328: case 329:
	case 331: case 333: case 337: case 339: case 343: case 345: case 349: case 351: case 353: case 355: case 369: case 370: case 371: case 372:
	case 373: case 374: case 392: case 397: case 398: case 399: case 423: case 424: case 425: case 426: case 428: case 429: case 430: case 431:
	case 433: case 434: case 435: case 436: case 437: case 438: case 440: case 441: case 442: case 443: case 458: case 459: case 467: case 468:
	case 469: case 470: case 471: case 472: case 473: case 474: case 475: case 483: case 484: case 492: case 493:
		m_hasGlow = true;
		m_glowSprite = CCSprite::createWithSpriteFrameName(replaceString(m_frame.c_str(), "_001.png", "_glow_001.png"));
		m_glowSprite->retain();
		m_glowSprite->setPosition(getPosition());
		m_glowSprite->setOpacity(255);
		break;
	default:
		break;
	}
}

// @0x2029d0
void GameObject::addColorSprite() {
	const char* frame = nullptr;
	switch (m_objectKey) { // 1.8: jump table over keys 207..493 (101 coloured objects)
	case 207: case 208: case 209: case 210: case 211: case 212: case 213: case 215: case 216: case 217: case 218: case 219:
	case 220: case 247: case 248: case 249: case 250: case 251: case 252: case 253: case 254: case 255: case 256: case 257:
	case 258: case 259: case 260: case 261: case 263: case 264: case 265: case 266: case 267: case 268: case 269: case 270:
	case 271: case 272: case 273: case 274: case 275: case 331: case 333: case 337: case 339: case 343: case 345: case 349:
	case 351: case 353: case 355: case 397: case 398: case 399: case 409: case 410: case 411: case 412: case 413: case 423:
	case 424: case 425: case 426: case 428: case 429: case 430: case 431: case 432: case 433: case 434: case 435: case 436:
	case 437: case 438: case 440: case 441: case 442: case 443: case 453: case 454: case 455: case 456: case 457: case 458:
	case 477: case 478: case 479: case 480: case 481: case 482: case 483: case 484: case 485: case 486: case 487: case 488:
	case 489: case 490: case 491: case 492: case 493:
		m_hasColor = true;
		frame = replaceString(m_frame.c_str(), "_001.png", "_color_001.png");
		break;
	default:
		break;
	}

	if (m_hasColor) {
		m_colorSprite = CCSprite::createWithSpriteFrameName(frame);
		m_colorSprite->retain();
		m_colorSprite->setPosition(getPosition());
		if (GameManager::sharedState()->getEditMode()) m_colorSprite->setOpacity(100);
	}
}

// @0x202970
void GameObject::removeGlow() {
	if (!m_glowSprite) return;
	m_glowSprite->release();
	m_glowSprite->removeMeAndCleanup();
	m_glowSprite = nullptr;
}

// @0x203940
void GameObject::disableObject() {
	m_type = Decoration;
	m_isDisabled = true;
	m_particleAdded = false;
	m_opacityMod = 0.2f;
}

// @0x206450
const char* GameObject::getBallFrame(int idx) {
	if (idx > 2) idx = 3;
	else if (idx < 0) idx = 0;
	return CCString::createWithFormat("rod_ball_%02d_001.png", idx)->getCString();
}

// @0x1fffd0
void GameObject::triggerActivated() {
	m_hasBeenActivated = true;
	m_hasBeenActivatedP2 = true;
}

// @0x1ffff0
void GameObject::powerOnObject() {
	m_stateVar = true;
	if (!m_poweredOn)
		m_poweredOn = true;
}

// @0x200010
void GameObject::powerOffObject() {
	if (m_poweredOn)
		m_poweredOn = false;
}

// @0x203270
void GameObject::updateState() {
	if (!m_stateVar) powerOffObject();
}

// @0x200830
void GameObject::activateObject() {
	m_shouldHide = false;
	if (m_isActive || m_isSleeping) return;

	m_isActive = true;
	if (m_isInvisible) return;

	setVisible(true);
	if (unk_0x1d1)
		PLAY_LAYER->registerStateObject(this);

	if (m_isColorObject) {
		if (PLAY_LAYER->getTintObjectsUseBlend())
			PLAY_LAYER->getBatchNodeAdd()->addChild(this, m_objectZ);
		else
			PLAY_LAYER->getBatchNode()->addChild(this, m_objectZ);
	} else if (!m_dontShow && m_objectParent) {
		m_objectParent->addChild(this, m_objectZ);
	}

	if (m_hasGlow)
		PLAY_LAYER->getBatchNodeAdd()->addChild(m_glowSprite);

	if (m_hasColor) {
		if (PLAY_LAYER->getTintObjectsUseBlend())
			PLAY_LAYER->getBatchNodeAdd()->addChild(m_colorSprite, 2);
		else
			PLAY_LAYER->getBatchNode()->addChild(m_colorSprite, m_objectZ - 1);
	}

	if (unk_0x1d8 && !getActionByTag(11) && m_myAction)
		runAction(m_myAction);
}

// @0x200700
void GameObject::deactivateObject() {
	if (!m_shouldHide) {
		m_shouldHide = true;
		return;
	}
	if (!m_isActive) return;

	m_isActive = false;
	setVisible(false);
	if (unk_0x1d1) {
		PLAY_LAYER->unregisterStateObject(this);
	}

	removeFromParentAndCleanup(false);
	if (m_hasGlow) m_glowSprite->removeFromParentAndCleanup(false);
	if (m_hasColor) m_colorSprite->removeFromParentAndCleanup(false);

	if (unk_0x1d8 && m_myAction)
		stopActionByTag(11);
}

// @0x205f60
void GameObject::reorderColorSprite() {
	if (m_hasColor && m_isActive) {
		m_colorSprite->removeFromParentAndCleanup(false);
		if (PLAY_LAYER->getTintObjectsUseBlend())
			PLAY_LAYER->getBatchNodeAdd()->addChild(m_colorSprite, 2);
		else
			PLAY_LAYER->getBatchNode()->addChild(m_colorSprite, m_objectZ - 1);
	}
	if (m_isColorObject && m_isActive) {
		removeFromParentAndCleanup(false);
		if (PLAY_LAYER->getTintObjectsUseBlend())
			PLAY_LAYER->getBatchNodeAdd()->addChild(this, 2);
		else
			PLAY_LAYER->getBatchNode()->addChild(this, m_objectZ);
	}
}

// @0x200260
void GameObject::setFlipX(bool flipX) {
	CCSpritePlus::setFlipX(flipX);
	if (m_glowSprite) m_glowSprite->setFlipX(flipX);
	if (m_hasColor) m_colorSprite->setFlipX(flipX);
}

// @0x2001e0
void GameObject::setFlipY(bool flipY) {
	CCSpritePlus::setFlipY(flipY);
	if (m_glowSprite) m_glowSprite->setFlipY(flipY);
	if (m_hasColor) m_colorSprite->setFlipY(flipY);
}

// @0x200580
void GameObject::setScale(float scale) {
	m_orientedBoxDirty = true;
	CCSpritePlus::setScale(scale);
	if (m_glowSprite) m_glowSprite->setScale(scale);
	if (m_hasColor) m_colorSprite->setScale(scale);
}

// @0x200680
void GameObject::setScaleX(float scaleX) {
	CCSpritePlus::setScaleX(scaleX);
	if (m_glowSprite) m_glowSprite->setScaleX(scaleX);
	if (m_hasColor) m_colorSprite->setScaleX(scaleX);
}

// @0x200600
void GameObject::setScaleY(float scaleY) {
	CCSpritePlus::setScaleY(scaleY);
	if (m_glowSprite) m_glowSprite->setScaleY(scaleY);
	if (m_hasColor) m_colorSprite->setScaleY(scaleY);
}

// @0x2002e0
void GameObject::setRotation(float rotation) {
	m_objectRectDirty = true;
	m_orientedBoxDirty = true;
	CCSpritePlus::setRotation(rotation);
	if (m_glowSprite) m_glowSprite->setRotation(rotation);
	if (m_hasColor) m_colorSprite->setRotation(rotation);
	m_isRotated = (fabsf(rotation) == 90.0f || fabsf(rotation) == 270.0f);
}

// @0x200ab0
void GameObject::setPosition(CCPoint const& position) {
	CCSpritePlus::setPosition(position);
	if (m_particleSystem) {
		m_particleSystem->setPosition(PLAY_LAYER->getGameLayer()->convertToNodeSpace(
			convertToWorldSpace(CCPoint(m_obRect.size.width * 0.5f, m_obRect.size.height * 0.5f) + unk_0x1f4)));
	}
	if (m_glowSprite) m_glowSprite->setPosition(position);
	if (m_hasColor) m_colorSprite->setPosition(position);
}

// @0x202050
void GameObject::setVisible(bool visible) {
	if (m_particleAdded && isVisible() != visible) {
		if (visible) {
			if (!m_particleSystem) {
				m_particleSystem = PLAY_LAYER->claimParticle(m_particleString.c_str());
				setPosition(getPosition());
				if (m_particleSystem) {
					m_particleSystem->setScaleY(isFlipY() ? -1.0f : 1.0f);
					m_particleSystem->setScaleX(isFlipX() ? -1.0f : 1.0f);
					m_particleSystem->setRotation(getRotation());
				}
			}
			if (m_particleSystem) {
				m_particleSystem->setVisible(visible);
				m_particleSystem->resetSystem();
			}
		} else {
			PLAY_LAYER->unclaimParticle(m_particleString.c_str(), m_particleSystem);
			m_particleSystem = nullptr;
		}
	}
	CCSprite::setVisible(visible);
	if (m_glowSprite) m_glowSprite->setVisible(visible);
	if (m_hasColor) m_colorSprite->setVisible(visible);
}

// @0x203000
void GameObject::setOpacity(GLubyte opacity) {
	GLubyte newOpacity = 0;
	bool low = true;
	if (!unk_0x1e6) {
		newOpacity = (GLubyte)(int)(opacity * m_opacityMod);
		low = newOpacity <= 50;
	}
	CCSprite::setOpacity(newOpacity);
	setGlowOpacity(newOpacity);
	if (m_hasColor) m_colorSprite->setOpacity(newOpacity);

	if (m_particleSystem) {
		if (low) {
			if (m_particleSystem->isActive()) m_particleSystem->stopSystem();
		} else if (isVisible() && !m_particleSystem->isActive()) {
			m_particleSystem->resumeSystem();
		}
	}
}

// @0x202fa0
void GameObject::setGlowOpacity(GLubyte opacity) {
	if (m_glowSprite) m_glowSprite->setOpacity((GLubyte)(int)(opacity * m_glowOpacityMod));
}

// @0x2064a0
void GameObject::setGlowColor(ccColor3B color) {
	if (m_glowSprite) m_glowSprite->setColor(color);
}

// @0x2064d0
void GameObject::setObjectColor(ccColor3B color) {
	setColor(color);
	setGlowColor(color);
}

// @0x206530
void GameObject::setChildColor(ccColor3B color) {
	if (m_hasColor) m_colorSprite->setColor(color);
	else if (m_isColorObject) setColor(color);
}

// @0x206570
void GameObject::selectObject(ccColor3B color) {
	m_isSelected = true;
	setColor(color);
	if (m_hasColor) m_colorSprite->setColor(color);
}

// @0x2065d0
void GameObject::deselectObject() {
	m_isSelected = false;
	setColor(ccWHITE);
	if (m_hasColor) m_colorSprite->setColor(ccWHITE);
}

// @0x202f40
CCRepeatForever* GameObject::createRotateAction(float angle) {
	int dir = (CCRANDOM_0_1() > 0.5f) ? 1 : -1;
	return CCRepeatForever::create(CCRotateBy::create(1.0f, dir * angle));
}

// @0x202ad0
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

// @0x203130
CCParticleSystemQuad* GameObject::createAndAddParticle(int objType, char const* file, int zOrder, tCCPositionType positionType) {
	if (!PLAY_LAYER)
		return nullptr;
	CCParticleSystemQuad* particle = PLAY_LAYER->createParticle(objType, file, zOrder, positionType);
	m_particleString = PLAY_LAYER->getParticleKey(objType, file, zOrder, positionType);
	m_particleAdded = true;
	return particle;
}

// @0x2032a0
void GameObject::destroyObject() {
	m_isSleeping = true;
	unk_0x1e6 = true;
	setOpacity(0);

	if (!PLAY_LAYER) return;
	if (m_objectKey == 143) {
		PLAY_LAYER->spawnParticle("glassDestroy01.plist", 0, kCCPositionTypeGrouped, getPosition());
		return;
	}
	if (m_type != SecretCoin) return;

	bool unique = PLAY_LAYER->hasUniqueCoin(this);
	PLAY_LAYER->spawnParticle("coinPickupEffect.plist", 0, kCCPositionTypeGrouped, getPosition());

	CCCircleWave* wave1 = CCCircleWave::create(25.0f, 5.0f, 0.3f, false, false);
	wave1->setColor(ccc3(255, 200, 0));
	wave1->setPosition(getPosition());
	PLAY_LAYER->getGameLayer()->addChild(wave1, 0);

	CCCircleWave* wave2 = CCCircleWave::create(5.0f, 60.0f, 0.3f, false);
	wave2->setColor(ccYELLOW);
	wave2->setPosition(getPosition());
	PLAY_LAYER->getGameLayer()->addChild(wave2, 0);
	wave2->setCircleMode(CircleMode::Outline);
	wave2->setLineWidth(4);

	CCSprite* coin = CCSprite::createWithSpriteFrameName("secretCoin_01_001.png");
	PLAY_LAYER->getBatchNode()->addChild(coin, m_objectZ);
	coin->setPosition(getPosition());

	const char* name = unique ? "secretCoin_b" : "secretCoin";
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

// @0x205640
void GameObject::playShineEffect() {
	if (hasBeenActivated()) return;

	bool speedPortal = (unsigned int)(m_objectKey - 200) <= 3;
	const char* frame = speedPortal
		? replaceString(m_frame.c_str(), "_001.png", "_shine_001.png")
		: replaceString(m_frame.c_str(), "_front_001.png", "_shine_001.png");

	ccColor3B color = ccc3(255, 255, 255);
	switch (m_objectKey) {
	case 10: case 11: case 12: case 13: case 45: case 46: case 47: case 99: case 101: case 111: case 201:
		color.r = 0;
		color.g = 150;
		break;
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
	}

	CCSpritePlus* shine = createWithSpriteFrameName(frame);
	PLAY_LAYER->getGameLayer()->addChild(shine, m_objectParent->getZOrder() + 1);
	shine->setPosition(getRealPosition());
	shine->setRotation(getRotation());
	shine->setFlipX(isFlipX());
	shine->setFlipY(isFlipY());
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

	if (!speedPortal) return;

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
	PLAY_LAYER->getGameLayer()->addChild(wave, m_objectParent->getZOrder() - 1);
	wave->setCircleMode(CircleMode::Outline);
	wave->setLineWidth(6);
	wave->followObject(this, true);
	wave->setDelegate(PLAY_LAYER);
	PLAY_LAYER->addCircle(wave);
}

// @0x205ab0
void GameObject::triggerObject() {
	if (!unk_0x1d0) return;

	switch (m_objectKey) {
	case 29:
		PLAY_LAYER->tintBackground(m_tintColor, m_tintDuration);
		if (m_tintGround)
			PLAY_LAYER->tintGround(m_tintColor, m_tintDuration);
		break;
	case 30:
		PLAY_LAYER->tintGround(m_tintColor, m_tintDuration);
		break;
	case 32:
		PLAY_LAYER->toggleGhostEffect(1);
		break;
	case 33:
		PLAY_LAYER->toggleGhostEffect(0);
		break;
	case 55:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)10);
		break;
	case 56:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)9);
		break;
	case 57:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)8);
		break;
	case 58:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)11);
		break;
	case 59:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)12);
		break;
	case 22:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)1);
		break;
	case 23:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)5);
		break;
	case 24:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)4);
		break;
	case 25:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)6);
		break;
	case 26:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)7);
		break;
	case 27:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)2);
		break;
	case 28:
		PLAY_LAYER->setActiveEnterEffect((EnterEffect)3);
		break;
	case 104:
		PLAY_LAYER->tintLine(m_tintColor, m_tintDuration);
		break;
	case 105:
		PLAY_LAYER->tintObjects(m_tintColor, m_tintDuration);
		break;
	case 200:
		PLAY_LAYER->updateTimeMod(0.7f);
		playShineEffect();
		PLAY_LAYER->addToSpeedObjects(this);
		break;
	case 201:
		PLAY_LAYER->updateTimeMod(0.9f);
		playShineEffect();
		PLAY_LAYER->addToSpeedObjects(this);
		break;
	case 202:
		PLAY_LAYER->updateTimeMod(1.1f);
		playShineEffect();
		PLAY_LAYER->addToSpeedObjects(this);
		break;
	case 203:
		PLAY_LAYER->updateTimeMod(1.3f);
		playShineEffect();
		PLAY_LAYER->addToSpeedObjects(this);
		break;
	case 221:
		PLAY_LAYER->updateTintObjectsUseBlend(m_tintObjectsUseBlend);
		PLAY_LAYER->tintColorObjects(m_tintColor, m_tintDuration);
		break;
	}
}

// @0x1ffed0
void GameObject::resetObject() {
	m_hasBeenActivated = false;
	m_hasBeenActivatedP2 = false;
	m_isSleeping = false;
	unk_0x1e6 = false;
	setRotation(getStartRotation());
	setFlipX(getStartFlipX());
	setFlipY(getStartFlipY());
}

// @0x1fff60
void GameObject::update(float dt) {
}

// @0x1fff70
CCRect GameObject::getObjectRect() {
	return getObjectRect2(m_scaleModX, m_scaleModY);
}

// @0x200030
CCRect GameObject::getObjectRect(float scaleModX, float scaleModY) {
	float width = unk_0x1dc * scaleModX;
	float height = unk_0x1e0 * scaleModY;
	if (m_isRotated) {
		float tmp = width;
		width = height;
		height = tmp;
	}
	CCPoint pos = getRealPosition();
	return CCRect(pos.x - width * 0.5f, pos.y - height * 0.5f, width, height);
}

// @0x206c00
CCRect GameObject::getObjectRect2(float scaleModX, float scaleModY) {
	if (m_objectRectDirty) {
		m_objectRectDirty = false;
		if (m_isOriented)
			unk_0x210 = getOuterObjectRect();
		else
			unk_0x210 = getObjectRect(scaleModX, scaleModY);
	}
	return unk_0x210;
}

// @0x2003c0
CCRect GameObject::getObjectTextureRect() {
	if (unk_0x20c) {
		unk_0x20c = false;
		CCSize size = getContentSize();
		float width = size.width;
		float height = size.height;
		if (m_isRotated) {
			width = size.height;
			height = size.width;
		}
		CCPoint pos = getRealPosition();
		unk_0x1fc = CCRect(pos.x - width * 0.5f, pos.y - height * 0.5f, width, height);
	}
	return unk_0x1fc;
}

// @0x200120
CCPoint GameObject::getRealPosition() {
	return m_startPos;
}

// @0x200500
void GameObject::setStartPos(CCPoint position) {
	if (!m_startPos.equals(position)) {
		m_objectRectDirty = true;
		m_orientedBoxDirty = true;
		unk_0x20c = true;
	}
	m_startPos = position;
	setPosition(position);
}

// @0x200170
void GameObject::updateStartValues() {
	m_startPos = getPosition();
	m_startFlipX = isFlipX();
	m_startFlipY = isFlipY();
	m_startRotation = getRotation();
}

// @0x2068a0
void GameObject::activatedByPlayer(GameObject* player) {
	if (player->getM_ID() == 1)
		m_hasBeenActivated = true;
	else
		m_hasBeenActivatedP2 = true;
}

// @0x206920
bool GameObject::hasBeenActivated() {
	return m_hasBeenActivated || m_hasBeenActivatedP2;
}

// @0x2068e0
bool GameObject::hasBeenActivatedByPlayer(GameObject* player) {
	if (player->getM_ID() == 1)
		return m_hasBeenActivated;
	return m_hasBeenActivatedP2;
}

// @0x206b50
OBB2D* GameObject::getOrientedBox() {
	if (!m_orientedBox)
		calculateOrientedBox();
	return m_orientedBox;
}

// @0x206af0
void GameObject::calculateOrientedBox() {
	m_isOriented = true;
	updateOrientedBox();
	getObjectRect();
}

// @0x206940
void GameObject::updateOrientedBox() {
	if (m_orientedBox) {
		if (!m_orientedBoxDirty) return;
		float rotation = getRotation();
		float width = unk_0x1dc * m_scaleModX;
		float height = unk_0x1e0 * m_scaleModY;
		m_orientedBox->calculateWithCenter(getRealPosition(), width, height, -rotation * 0.017453292f);
		m_orientedBoxDirty = false;
	} else {
		float rotation = getRotation();
		float width = unk_0x1dc * m_scaleModX;
		float height = unk_0x1e0 * m_scaleModY;
		m_orientedBox = OBB2D::create(getRealPosition(), width, height, -rotation * 0.017453292f);
		m_orientedBox->retain();
	}
}

// @0x206bb0
CCRect GameObject::getOuterObjectRect() {
	return m_orientedBox->getBoundingRect();
}

// @0x2063c0
bool GameObject::canRotateFree() {
	// types 0, 22, 26 can't
	if ((unsigned int)m_type <= 26 && ((1 << m_type) & 0x4400001))
		return false;
	return true;
}

// @0x206120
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

// @0x2063f0
bool GameObject::isColorObject(const char* frame) {
	int key = atoi(ObjectToolbox::sharedState()->frameToKey(frame));
	switch (key) {
	case 461: case 462: case 463: case 464: case 465: case 466:
	case 498: case 499: case 503: case 504: case 505:
		return true;
	}
	return false;
}

// @0x206ce0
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

// @0x206660
bool GameObject::slopeFloorTop() {
	return m_slopeType == 3 || m_slopeType == 1 || m_slopeType == 5 || m_slopeType == 6;
}

// @0x206640
bool GameObject::slopeWallLeft() {
	return (unsigned int)(m_slopeType - 2) <= 2 || m_slopeType == 6;
}

// @0x206850
float GameObject::slopeYPos(GameObject* object) {
	return slopeYPos(object->getObjectRect());
}

// @0x2067d0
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

// @0x206690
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

// @0x1fffb0
void GameObject::calculateSpawnXPos() {
	m_spawnXPos = m_startPos.x;
}
