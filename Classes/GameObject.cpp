#include "GameObject.h"
#include "ObjectToolbox.h"
#include "GameManager.h"
#include "PlayLayer.h"
#include "PlayerObject.h"
#include "CCCircleWave.h"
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

// inlined into create @0x1c8bd0
GameObject::GameObject() {
	m_glowSprite = nullptr;
	unk_0x1c8 = false;
	unk_0x1c9 = false;
	m_myAction = nullptr;
	unk_0x1d0 = false;
	m_poweredOn = false;
	unk_0x1d4 = 0.0f;
	unk_0x1d8 = 0.0f;
	m_isActive = false;
	m_hasGlow = false;
	unk_0x1de = false;
	m_particleSystem = nullptr;
	m_particleAdded = false;
	unk_0x204 = false;
	unk_0x218 = false;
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
	m_hasBeenActivated = false;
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
	m_opacityMod = 0.0f;
	m_glowOpacityMod = 0.0f;
	m_dontShow = false;
	m_editorSelected = false;
	m_copyPlayerColor1 = false;
	m_copyPlayerColor2 = false;
	m_tintObjectsUseBlend = false;
}

// @0x1c7730
GameObject::~GameObject() {
	if (m_glowSprite) m_glowSprite->release();
	if (m_colorSprite) m_colorSprite->release();
}

// @0x1c8a00
bool GameObject::init(const char* spriteName) {
	if (!CCSpritePlus::initWithSpriteFrameName(spriteName)) return false;
	m_opacityMod = 1.0f;
	m_glowOpacityMod = 1.0f;
	m_objectZ = 2;
	m_enterEffect = 0;
	m_frame = spriteName;
	m_shouldSpawn = false;
	unk_0x1d4 = m_obRect.size.width;
	unk_0x1d8 = m_obRect.size.height;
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
	unk_0x204 = true;
	unk_0x218 = true;
	m_tintObjectsUseBlend = true;
	return true;
}

// @0x1c8bd0
GameObject* GameObject::create(const char* frame) {
	GameObject* pRet = new GameObject();
	if (pRet && pRet->init(frame)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// @0x1c8f20
GameObject* GameObject::createObject(const char* frame) {
	if (std::string(frame) == "ring_01_001.png" || std::string(frame) == "gravring_01_001.png") {
		// TODO(RingObject::create): needed here -- binary returns RingObject::create(frame); RingObject is not in the repo yet
		return GameObject::create(frame);
	}
	return GameObject::create(frame);
}

// @0x1cc440
GameObject* GameObject::objectFromString(std::string objString) {
	CCDictionary* dict = ObjectToolbox::stringSetupToDict(objString);
	if (!dict) return nullptr;

	const char* keyStr = dict->valueForKey("1")->getCString();
	int key = atoi(keyStr);
	const char* frame = ObjectToolbox::sharedState()->keyToFrame(keyStr);
	if (!key) return nullptr;

	float x = dict->valueForKey("2")->floatValue();
	float y = dict->valueForKey("3")->floatValue();
	bool flipX = dict->valueForKey("4")->boolValue();
	bool flipY = dict->valueForKey("5")->boolValue();
	int rotation = dict->valueForKey("6")->intValue();

	GameObject* obj;
	if (key == 84 || key == 36 || key == 141) {
		// TODO(RingObject::create): needed here -- binary uses RingObject::create(frame) for these keys; RingObject is not in the repo yet
		obj = GameObject::create(frame);
	} else {
		obj = GameObject::create(frame);
	}

	obj->setObjectKey(key);
	if (obj->getObjectKey() == 9) obj->setObjectZ(2);
	obj->addGlow();
	obj->addColorSprite();
	obj->setFlipX(flipX);
	obj->setFlipY(flipY);
	obj->setRotation((float)rotation);
	obj->setStartRotation((float)rotation);
	obj->setStartPos(CCPoint(x, y + 90.0f));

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
	}

	obj->customSetup();
	obj->getObjectTextureRect();
	return obj;
}

// @0x1c7880
std::string GameObject::getSaveString() {
	// TODO(ObjectToolbox::frameToKey): needed here -- binary: int key = atoi(ObjectToolbox::sharedState()->frameToKey(m_frame.c_str()));
	int key = 0;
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

// @0x1c94c0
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

// @0x1ca3f0
void GameObject::customSetup() {
	CCParticleSystemQuad* particle = nullptr;

	switch (m_objectKey) {
	default:
		if (m_frame.find("edit_e") != std::string::npos) {
			m_type = Decoration;
			m_shouldSpawn = true;
			unk_0x1c8 = true;
			m_isInvisible = true;
			unk_0x1d4 = 30.0f;
			unk_0x1d8 = 60.0f;
		} else {
			m_type = None;
		}
		break;
	case 18: case 19: case 20: case 21:
	case 113: case 114: case 115:
	case 129: case 130: case 131:
	case 237: case 238: case 239: case 240: case 241:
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
		m_type = Decoration;
		m_objectZ = -2;
		break;
	case 207: case 208: case 209: case 210: case 212: case 213:
		m_type = None;
		unk_0x1d4 = 30.0f;
		unk_0x1d8 = 30.0f;
		m_dontFadeTinted = true;
		m_dontFade = true;
		break;
	case 200: case 201: case 202: case 203:
		unk_0x1c8 = true;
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
	case 183: case 184: case 185: case 186: case 187: case 188:
		m_type = Hazard;
		m_glowUseBGColor = true;
		if (!GameManager::sharedState()->getEditMode()) {
			unk_0x1d0 = true;
			setMyAction(createRotateAction(m_objectKey == 186 ? 300.0f : 360.0f));
		}
		if (m_objectKey == 184) m_radius = unk_0x1d4 * 0.34f;
		else if (m_objectKey == 186) m_radius = unk_0x1d4 * 0.38f;
		else if (m_objectKey == 183 || m_objectKey == 187) m_radius = unk_0x1d4 * 0.36f;
		else m_radius = unk_0x1d4 * 0.3f;
		m_objectZ = 1;
		break;
	case 157: case 158: case 159:
	case 227: case 228: case 229: case 230: case 231: case 232: case 233: case 234: case 235:
	case 242:
	case 279: case 280: case 281: case 282: case 283: case 284: case 285:
		m_blendAdditive = true;
		m_useBGColor = true;
		m_type = Decoration;
		m_objectZ = 0;
		break;
	case 144: case 145: case 205:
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
				unk_0x1ec = CCPoint(0.0f, -19.0f);
			}
		}
		break;
	case 141:
		m_type = unk13;
		unk_0x1c9 = true;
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
			unk_0x1d0 = true;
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
		m_type = None;
		unk_0x1d4 = 30.0f;
		unk_0x1d8 = 30.0f;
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
			unk_0x1ec = CCPoint(2.0f, 0.0f);
		}
		break;
	case 99:
		m_type = unk18;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			createAndAddParticle(m_type, "portalEffect08.plist", 3, kCCPositionTypeGrouped);
			unk_0x1ec = CCPoint(2.0f, 0.0f);
		}
		break;
	case 123: case 124: case 125: case 126: case 127: case 128:
		m_blendAdditive = true;
		m_usePlayerColor = true;
		m_type = Decoration;
		m_objectZ = 1;
		break;
	case 8: case 39: case 103: case 177: case 178: case 179: case 216: case 217: case 218:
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
	case 50: case 51: case 52: case 53: case 54: case 60: case 148: case 149:
		m_usePlayerColor2 = true;
		m_type = unk8;
		m_useAudioScale = true;
		m_blendAdditive = true;
		break;
	case 90: case 91: case 92: case 93: case 94: case 95: case 96:
		m_type = None;
		m_dontFade = true;
		break;
	case 88: case 89: case 98:
		m_type = Hazard;
		if (!GameManager::sharedState()->getEditMode()) {
			unk_0x1d0 = true;
			setMyAction(createRotateAction(m_objectKey == 88 ? 300.0f : 360.0f));
		}
		if (m_objectKey == 88) m_radius = unk_0x1d4 * 0.38f;
		else if (m_objectKey == 89) m_radius = unk_0x1d4 * 0.36f;
		else m_radius = unk_0x1d4 * 0.3f;
		m_glowUseBGColor = true;
		m_useSpecialLight = true;
		m_objectZ = 1;
		break;
	case 85: case 86: case 87: case 97: case 154: case 155: case 156: case 222: case 223: case 224: {
		m_blendAdditive = true;
		m_usePlayerColor = true;
		m_type = Decoration;
		m_objectZ = 0;
		float mult = ((unsigned int)(m_objectKey - 154) <= 2) ? 1.5f : 1.0f;
		if (!GameManager::sharedState()->getEditMode()) {
			unk_0x1d0 = true;
			setMyAction(createRotateAction((CCRANDOM_0_1() * 90.0f + 90.0f) * mult));
		}
		break;
	}
	case 84:
		m_type = unk14;
		unk_0x1c9 = true;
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
	case 132: case 133: case 136: case 150: case 236:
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
	case 44:
		m_type = Decoration;
		m_objectZ = 3;
		break;
	case 41: case 110: case 151: case 152: case 153:
		m_usePlayerColor = true;
		m_type = Decoration;
		m_blendAdditive = true;
		break;
	case 38:
		m_type = Decoration;
		break;
	case 37:
		m_usePlayerColor = true;
		m_type = unk8;
		m_useAudioScale = true;
		break;
	case 36:
		m_type = unk12;
		unk_0x1c9 = true;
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
		unk_0x1d4 = 30.0f;
		unk_0x1d8 = 30.0f;
	}
	if (tint || m_type == unk22) m_isTintObject = true;
	if (m_touchTriggered) {
		m_type = unk21;
		m_isDisabled = false;
	}
}

// @0x1ca250
void GameObject::setupCoinAnimation() {
	unk_0x1d0 = true;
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

// @0x1c9190
void GameObject::addGlow() {
	if (GameManager::sharedState()->getEditMode()) return;
	if (GameManager::sharedState()->getPerformanceMode()) return;

	switch (m_objectKey) {
	case 1: case 2: case 3: case 4: case 6: case 7: case 8:
	case 35: case 39: case 40: case 44:
	case 62: case 63: case 64: case 65: case 66:
	case 68: case 69: case 70: case 71: case 72:
	case 74: case 75: case 76: case 77: case 78:
	case 81: case 82: case 83:
	case 90: case 91: case 92: case 93: case 95: case 96:
	case 103:
	case 116: case 117: case 118: case 119: case 121: case 122:
	case 143: case 144: case 145: case 146: case 147:
	case 160: case 161: case 162: case 163:
	case 165: case 166: case 167: case 168: case 169: case 170: case 171: case 172: case 173: case 174:
	case 175: case 176: case 177: case 178: case 179:
	case 183: case 184: case 185: case 186: case 187: case 188:
	case 192: case 194: case 195: case 196: case 197:
	case 200: case 201: case 202: case 203: case 204: case 205: case 206: case 207: case 208: case 209: case 210:
	case 212: case 213:
	case 215: case 216: case 217: case 218: case 219: case 220:
	case 247: case 248: case 249: case 250:
	case 252: case 253: case 254: case 255: case 256: case 257: case 258:
	case 260: case 261:
	case 263: case 264: case 265:
	case 267: case 268: case 269: case 270: case 271: case 272:
	case 274: case 275:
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

// @0x1c92f0
void GameObject::addColorSprite() {
	const char* frame = nullptr;
	switch (m_objectKey) {
	case 207: case 208: case 209: case 210: case 211: case 212: case 213:
	case 215: case 216: case 217: case 218: case 219: case 220:
	case 247: case 248: case 249: case 250: case 251: case 252: case 253: case 254: case 255: case 256:
	case 257: case 258: case 259: case 260: case 261:
	case 263: case 264: case 265: case 266: case 267: case 268: case 269: case 270: case 271: case 272:
	case 273: case 274: case 275:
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

// @0x1c9290
void GameObject::removeGlow() {
	if (!m_glowSprite) return;
	m_glowSprite->release();
	m_glowSprite->removeMeAndCleanup();
	m_glowSprite = nullptr;
}

// @0x1ca220
void GameObject::disableObject() {
	m_type = Decoration;
	m_isDisabled = true;
	m_particleAdded = false;
	m_opacityMod = 0.2f;
}

// @0x1cd130
const char* GameObject::getBallFrame(int idx) {
	if (idx > 2) idx = 3;
	else if (idx < 0) idx = 0;
	return CCString::createWithFormat("rod_ball_%02d_001.png", idx)->getCString();
}

// @0x1c6930
void GameObject::triggerActivated() {
	m_hasBeenActivated = true;
}

// @0x1c6940
void GameObject::powerOnObject() {
	m_stateVar = true;
	if (!m_poweredOn)
		m_poweredOn = true;
}

// @0x1c6960
void GameObject::powerOffObject() {
	if (m_poweredOn)
		m_poweredOn = false;
}

// @0x1c9b60
void GameObject::updateState() {
	if (!m_stateVar) powerOffObject();
}

// @0x1c7190
void GameObject::activateObject() {
	m_shouldHide = false;
	if (m_isActive || m_isSleeping) return;

	m_isActive = true;
	if (m_isInvisible) return;

	setVisible(true);
	if (unk_0x1c9)
		PLAY_LAYER->registerStateObject(this);

	if (!m_dontShow && m_objectParent)
		m_objectParent->addChild(this, m_objectZ);

	if (m_hasGlow)
		PLAY_LAYER->getBatchNodeAdd()->addChild(m_glowSprite);

	if (m_hasColor) {
		if (PLAY_LAYER->getTintObjectsUseBlend())
			PLAY_LAYER->getBatchNodeAdd()->addChild(m_colorSprite, 2);
		else
			PLAY_LAYER->getBatchNode()->addChild(m_colorSprite, m_objectZ - 1);
	}

	if (unk_0x1d0 && !getActionByTag(11) && m_myAction)
		runAction(m_myAction);
}

// @0x1c7060
void GameObject::deactivateObject() {
	if (!m_shouldHide) {
		m_shouldHide = true;
		return;
	}
	if (!m_isActive) return;

	m_isActive = false;
	setVisible(false);
	if (unk_0x1c9) {
		PLAY_LAYER->unregisterStateObject(this);
	}

	removeFromParentAndCleanup(false);
	if (m_hasGlow) m_glowSprite->removeFromParentAndCleanup(false);
	if (m_hasColor) m_colorSprite->removeFromParentAndCleanup(false);

	if (unk_0x1d0 && m_myAction)
		stopActionByTag(11);
}

// @0x1cc330
void GameObject::reorderColorSprite() {
	if (!m_hasColor || !m_isActive) return;

	m_colorSprite->removeFromParentAndCleanup(false);
	if (PLAY_LAYER->getTintObjectsUseBlend())
		PLAY_LAYER->getBatchNodeAdd()->addChild(m_colorSprite, 2);
	else
		PLAY_LAYER->getBatchNode()->addChild(m_colorSprite, m_objectZ - 1);
}

// @0x1c6ba0
void GameObject::setFlipX(bool flipX) {
	CCSpritePlus::setFlipX(flipX);
	if (m_glowSprite) m_glowSprite->setFlipX(flipX);
	if (m_hasColor) m_colorSprite->setFlipX(flipX);
}

// @0x1c6b20
void GameObject::setFlipY(bool flipY) {
	CCSpritePlus::setFlipY(flipY);
	if (m_glowSprite) m_glowSprite->setFlipY(flipY);
	if (m_hasColor) m_colorSprite->setFlipY(flipY);
}

// @0x1c6ee0
void GameObject::setScale(float scale) {
	CCSpritePlus::setScale(scale);
	if (m_glowSprite) m_glowSprite->setScale(scale);
	if (m_hasColor) m_colorSprite->setScale(scale);
}

// @0x1c6fe0
void GameObject::setScaleX(float scaleX) {
	CCSpritePlus::setScaleX(scaleX);
	if (m_glowSprite) m_glowSprite->setScaleX(scaleX);
	if (m_hasColor) m_colorSprite->setScaleX(scaleX);
}

// @0x1c6f60
void GameObject::setScaleY(float scaleY) {
	CCSpritePlus::setScaleY(scaleY);
	if (m_glowSprite) m_glowSprite->setScaleY(scaleY);
	if (m_hasColor) m_colorSprite->setScaleY(scaleY);
}

// @0x1c6c20
void GameObject::setRotation(float rotation) {
	unk_0x218 = true;
	CCSpritePlus::setRotation(rotation);
	if (m_glowSprite) m_glowSprite->setRotation(rotation);
	if (m_hasColor) m_colorSprite->setRotation(rotation);
	m_isRotated = (fabsf(rotation) == 90.0f || fabsf(rotation) == 270.0f);
}

// @0x1c73a0
void GameObject::setPosition(CCPoint const& position) {
	unk_0x218 = true;
	CCSpritePlus::setPosition(position);
	if (m_particleSystem) {
		m_particleSystem->setPosition(PLAY_LAYER->getGameLayer()->convertToNodeSpace(
			convertToWorldSpace(CCPoint(m_obRect.size.width * 0.5f, m_obRect.size.height * 0.5f) + unk_0x1ec)));
	}
	if (m_glowSprite) m_glowSprite->setPosition(position);
	if (m_hasColor) m_colorSprite->setPosition(position);
}

// @0x1c8790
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

// @0x1c9920
void GameObject::setOpacity(GLubyte opacity) {
	GLubyte newOpacity = 0;
	bool low = true;
	if (!unk_0x1de) {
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

// @0x1c98c0
void GameObject::setGlowOpacity(GLubyte opacity) {
	if (m_glowSprite) m_glowSprite->setOpacity((GLubyte)(int)(opacity * m_glowOpacityMod));
}

// @0x1cd180
void GameObject::setGlowColor(ccColor3B color) {
	if (m_glowSprite) m_glowSprite->setColor(color);
}

// @0x1cd1b0
void GameObject::setObjectColor(ccColor3B color) {
	setColor(color);
	setGlowColor(color);
}

// @0x1cd210
void GameObject::setChildColor(ccColor3B color) {
	if (m_hasColor) m_colorSprite->setColor(color);
}

// @0x1cd240
void GameObject::selectObject(ccColor3B color) {
	setColor(color);
	if (m_hasColor) m_colorSprite->setColor(color);
}

// @0x1cd290
void GameObject::deselectObject() {
	setColor(ccWHITE);
	if (m_hasColor) m_colorSprite->setColor(ccWHITE);
}

// @0x1c9860
CCRepeatForever* GameObject::createRotateAction(float angle) {
	int dir = (CCRANDOM_0_1() > 0.5f) ? 1 : -1;
	return CCRepeatForever::create(CCRotateBy::create(1.0f, dir * angle));
}

// @0x1c93f0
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

// @0x1c9a50
CCParticleSystemQuad* GameObject::createAndAddParticle(int objType, char const* file, int zOrder, tCCPositionType positionType) {
	CCParticleSystemQuad* particle = PLAY_LAYER->createParticle(objType, file, zOrder, positionType);
	m_particleString = PLAY_LAYER->getParticleKey(objType, file, zOrder, positionType);
	m_particleAdded = true;
	return particle;
}

// @0x1c9b90
void GameObject::destroyObject() {
	m_isSleeping = true;
	unk_0x1de = true;
	setOpacity(0);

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

// @0x1cb990
void GameObject::playShineEffect() {
	if (m_hasBeenActivated) return;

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

// @0x1cbe00
void GameObject::triggerObject() {
	if (!unk_0x1c8) return;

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
		PLAY_LAYER->getPlayer()->toggleGhostEffect(GhostType::Enabled);
		break;
	case 33:
		PLAY_LAYER->getPlayer()->toggleGhostEffect(GhostType::Disabled);
		break;
	case 42:
		PLAY_LAYER->toggleAudioRain(true);
		break;
	case 43:
		PLAY_LAYER->toggleAudioRain(false);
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
		PLAY_LAYER->getPlayer()->updateTimeMod(0.7f);
		playShineEffect();
		PLAY_LAYER->addToSpeedObjects(this);
		break;
	case 201:
		PLAY_LAYER->getPlayer()->updateTimeMod(0.9f);
		playShineEffect();
		PLAY_LAYER->addToSpeedObjects(this);
		break;
	case 202:
		PLAY_LAYER->getPlayer()->updateTimeMod(1.1f);
		playShineEffect();
		PLAY_LAYER->addToSpeedObjects(this);
		break;
	case 203:
		PLAY_LAYER->getPlayer()->updateTimeMod(1.3f);
		playShineEffect();
		PLAY_LAYER->addToSpeedObjects(this);
		break;
	case 221:
		PLAY_LAYER->updateTintObjectsUseBlend(m_tintObjectsUseBlend);
		PLAY_LAYER->tintColorObjects(m_tintColor, m_tintDuration);
		break;
	}
}

// @0x1c68a0
void GameObject::resetObject() {
	m_hasBeenActivated = false;
	m_isSleeping = false;
	unk_0x1de = false;
}

// @0x1c68c0
void GameObject::update(float dt) {
}

// @0x1c68d0
CCRect GameObject::getObjectRect() {
	return getObjectRect2(m_scaleModX, m_scaleModY);
}

// @0x1c6980
CCRect GameObject::getObjectRect(float scaleModX, float scaleModY) {
	float width = unk_0x1d4 * scaleModX;
	float height = unk_0x1d8 * scaleModY;
	if (m_isRotated) {
		float tmp = width;
		width = height;
		height = tmp;
	}
	CCPoint pos = getRealPosition();
	return CCRect(pos.x - width * 0.5f, pos.y - height * 0.5f, width, height);
}

// @0x1c6e30
CCRect GameObject::getObjectRect2(float scaleModX, float scaleModY) {
	if (unk_0x218) {
		unk_0x218 = false;
		unk_0x208 = getObjectRect(scaleModX, scaleModY);
	}
	return unk_0x208;
}

// @0x1c6cf0
CCRect GameObject::getObjectTextureRect() {
	if (unk_0x204) {
		unk_0x204 = false;
		CCSize size = getContentSize();
		float width = size.width;
		float height = size.height;
		if (m_isRotated) {
			width = size.height;
			height = size.width;
		}
		CCPoint pos = getRealPosition();
		unk_0x1f4 = CCRect(pos.x - width * 0.5f, pos.y - height * 0.5f, width, height);
	}
	return unk_0x1f4;
}

// @0x1c6a70
CCPoint GameObject::getRealPosition() {
	return m_startPos;
}

// @0x1c6ac0
void GameObject::setStartPos(CCPoint position) {
	m_startPos = position;
	setPosition(position);
}

// @0x1c6910
void GameObject::calculateSpawnXPos() {
	m_spawnXPos = m_startPos.x;
}
