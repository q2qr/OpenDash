#include "GameObject.h"
#include "ObjectToolbox.h"
#include "ObjectManager.h"
#include "GameManager.h"
#include "PlayLayer.h"
#include "PlayerObject.h"
#include "RingObject.h"
USING_NS_CC;

// m_ID counter (.bss)
static int s_objectCount = 0;

// replaces every occurrence of find with rep (1.3 inlines this loop into addGlow; 1.71 has it as a local helper)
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

// 1.3 @0x14e818
GameObject::~GameObject() {
	if (m_glowSprite) m_glowSprite->release();
}

// 1.3 @0x14f380
bool GameObject::init(const char* spriteName) {
	const char* frame = spriteName;
	if (std::string(spriteName) == "pit_01_001.png") {
		int idx = (int)roundf(CCRANDOM_0_1() * 2.0f) + 1;
		frame = CCString::createWithFormat("pit_%02d_001.png", idx)->getCString();
	}
	// the binary looks up the original name and only initializes the sprite when ObjectManager has no definition for it
	if (!ObjectManager::instance()->getDefinition(spriteName)) {
		if (!CCSprite::initWithSpriteFrameName(frame)) return false;
	}
	m_objectZ = 1;
	m_enterEffect = 0;
	m_frame = spriteName;
	m_shouldSpawn = false;
	unk_0x1d4 = m_obRect.size.width;
	unk_0x1d8 = m_obRect.size.height;
	// the binary also builds an unused std::string(spriteName) here
	m_scaleModX = 1.0f;
	m_scaleModY = 1.0f;
	m_ID = s_objectCount++;
	m_startScaleX = 1.01f;
	m_startScaleY = 1.01f;
	m_startRotation = 0.0f;
	m_tintColor = ccc3(244, 255, 255);
	m_tintDuration = 0.5f;
	setScaleX(1.01f);
	setScaleY(1.01f);
	m_isActive = false;
	return true;
}

// 1.3 @0x14f590
GameObject* GameObject::create(const char* frame) {
	GameObject* pRet = new GameObject();
	if (pRet && pRet->init(frame)) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return nullptr;
}

// 1.3 @0x14fcb0
GameObject* GameObject::createObject(const char* frame) {
	if (std::string(frame) == "ring_01_001.png" || std::string(frame) == "gravring_01_001.png") {
		return RingObject::create(frame);
	}
	return GameObject::create(frame);
}

// 1.3 @0x14fe20
GameObject* GameObject::objectFromString(std::string objString) {
	CCDictionary* dict = ObjectToolbox::stringSetupToDict(objString);
	if (!dict) return nullptr;

	const char* keyStr = dict->valueForKey("1")->getCString();
	int key = atoi(keyStr);
	const char* frame = ObjectToolbox::sharedState()->keyToFrame(keyStr);
	if (!key) return nullptr;

	float x = (float)dict->valueForKey("2")->intValue();
	float y = (float)dict->valueForKey("3")->intValue() + 90.0f;
	bool flipX = dict->valueForKey("4")->boolValue();
	bool flipY = dict->valueForKey("5")->boolValue();
	int rotation = dict->valueForKey("6")->intValue();

	GameObject* obj = GameObject::createObject(frame);
	obj->setObjectKey(key);
	if (obj->getObjectKey() == 9) obj->setObjectZ(2);
	obj->addGlow();
	obj->customSetup();
	obj->setFlipX(flipX);
	obj->setFlipY(flipY);
	obj->setRotation((float)rotation);
	obj->setStartRotation((float)rotation);
	obj->setStartPos(CCPoint(x, y));

	if (std::string(frame) == "edit_eTintBGBtn_001.png" || std::string(frame) == "edit_eTintGBtn_001.png") {
		int r = dict->valueForKey("7")->intValue();
		int g = dict->valueForKey("8")->intValue();
		int b = dict->valueForKey("9")->intValue();
		float duration = dict->valueForKey("10")->floatValue();
		obj->setTintColor(ccc3(r, g, b));
		obj->setTintDuration(duration);
	}
	return obj;
}

// 1.3 @0x14f62c
std::string GameObject::getSaveString() {
	CCArray* arr = CCArray::create(
		CCString::create("1"), CCString::create(ObjectToolbox::sharedState()->frameToKey(m_frame.c_str())),
		CCString::create("2"), CCString::createWithFormat("%i", (int)getPosition().x),
		CCString::create("3"), CCString::createWithFormat("%i", (int)(getPosition().y - 90.0f)),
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

	if (m_frame == "edit_eTintBGBtn_001.png" || m_frame == "edit_eTintGBtn_001.png") {
		arr->addObject(CCString::create("7"));
		arr->addObject(CCString::createWithFormat("%i", m_tintColor.r));
		arr->addObject(CCString::create("8"));
		arr->addObject(CCString::createWithFormat("%i", m_tintColor.g));
		arr->addObject(CCString::create("9"));
		arr->addObject(CCString::createWithFormat("%i", m_tintColor.b));
		arr->addObject(CCString::create("10"));
		arr->addObject(CCString::createWithFormat("%0.1f", m_tintDuration));
	}

	std::string ret = "";
	for (unsigned int i = 0; i < arr->count(); i++) {
		ret += static_cast<CCString*>(arr->objectAtIndex(i))->getCString();
		if (i + 1 < arr->count()) ret += ",";
	}
	return ret;
}

// 1.3 @0x14f0a4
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

// 1.3 @0x14ea74
void GameObject::customSetup() {
	CCParticleSystemQuad* particle = nullptr;

	switch (m_objectKey) {
	default:
		if (m_frame.find("edit_e") != std::string::npos) {
			m_type = Decoration;
			m_shouldSpawn = true;
			unk_0x1c8 = true;
			m_isInvisible = true;
		} else {
			m_type = None;
		}
		break;
	case 84:
		m_type = GravityRing;
		unk_0x1c9 = true;
		m_useAudioScale = true;
		m_scaleModX = 1.2f;
		m_scaleModY = 1.2f;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "ringEffect.plist", 3, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(0, 255, 255)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(0, 255, 255)));
			}
		}
		break;
	case 67:
		m_type = GravityPad;
		m_scaleModX = 1.0f;
		m_scaleModY = 1.0f;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "bumpEffect.plist", 0, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(0, 255, 255)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(0, 255, 255)));
			}
		}
		break;
	case 50: case 51: case 52: case 53: case 54: case 60:
		m_usePlayerColor2 = true;
		m_type = unk8;
		m_useAudioScale = true;
		m_blendAdditive = true;
		break;
	case 48: case 49:
		m_blendAdditive = true;
		m_usePlayerColor2 = true;
		m_type = Decoration;
		m_objectZ = 0;
		break;
	case 47:
		m_type = unk15;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "portalEffect02.plist", 3, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 100, 0)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 100, 0)));
			}
		}
		break;
	case 46:
		m_type = unk14;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode())
			createAndAddParticle(m_type, "portalEffect01.plist", 3, kCCPositionTypeGrouped);
		break;
	case 45:
		m_type = unk13;
		m_objectZ = 10;
		if (!GameManager::sharedState()->getEditMode()) {
			particle = createAndAddParticle(m_type, "portalEffect02.plist", 3, kCCPositionTypeGrouped);
			if (particle) {
				particle->setPositionType(kCCPositionTypeGrouped);
				particle->setStartColor(ccc4FFromccc3B(ccc3(255, 150, 0)));
				particle->setEndColor(ccc4FFromccc3B(ccc3(255, 150, 0)));
			}
		}
		break;
	case 44:
		m_type = Decoration;
		m_objectZ = 2;
		m_isDisabled = true;
		break;
	case 41:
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
		m_type = YellowRing;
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
	case 18: case 19: case 20: case 21:
		m_blendAdditive = true;
		m_usePlayerColor = true;
		m_type = Decoration;
		m_objectZ = 0;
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
	case 9: case 61:
		m_type = Hazard;
		m_scaleModY = 0.4f;
		m_scaleModX = 0.3f;
		break;
	case 8: case 39:
		m_type = Hazard;
		m_scaleModX = 0.2f;
		m_scaleModY = 0.4f;
		break;
	case 5: case 73: case 80:
		m_type = Decoration;
		m_objectZ = -2;
		break;
	}

	if (m_type == Decoration || m_type == unk8) m_isDisabled = true;
	// type 1 is never assigned in 1.3's customSetup, but the binary still checks for it
	if (m_type == 1 || m_objectKey == 8 || m_type == YellowRing || m_type == GravityRing) {
		unk_0x1d4 = 30.0f;
		unk_0x1d8 = 30.0f;
	}
}

// 1.3 @0x14f1e4
void GameObject::addGlow() {
	if (GameManager::sharedState()->getEditMode()) return;

	switch (m_objectKey) {
	case 1: case 2: case 3: case 4: case 6: case 7: case 8:
	case 35: case 39: case 40: case 44:
	case 62: case 63: case 64: case 65: case 66:
	case 68: case 69: case 70: case 71: case 72:
	case 74: case 75: case 76: case 77: case 78: case 79:
	case 81: case 82:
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

// 1.3 @0x14e754
void GameObject::removeGlow() {
	if (!m_glowSprite) return;
	m_glowSprite->release();
	m_glowSprite->removeMeAndCleanup();
	m_glowSprite = nullptr;
}

// 1.3 @0x14e070
const char* GameObject::getBallFrame(int idx) {
	if (idx > 2) idx = 3;
	else if (idx < 0) idx = 0;
	return CCString::createWithFormat("rod_ball_%02d_001.png", idx)->getCString();
}

// 1.3 @0x14df10
void GameObject::triggerActivated() {
	m_hasBeenActivated = true;
}

// 1.3 @0x14df1c
void GameObject::powerOnObject() {
	m_stateVar = true;
	if (!m_poweredOn)
		m_poweredOn = true;
}

// 1.3 @0x14df34
void GameObject::powerOffObject() {
	if (m_poweredOn)
		m_poweredOn = false;
}

// 1.3 @0x14df48
void GameObject::updateState() {
	if (!m_stateVar) powerOffObject();
}

// 1.3 @0x14e4b8
void GameObject::activateObject() {
	m_shouldHide = false;
	if (m_isActive) return;

	m_isActive = true;
	if (m_isInvisible) return;

	setVisible(true);
	if (unk_0x1c9)
		PLAY_LAYER->registerStateObject(this);

	if (m_objectParent)
		m_objectParent->addChild(this, m_objectZ);

	if (m_hasGlow)
		PLAY_LAYER->getBatchNodeAdd()->addChild(m_glowSprite);
}

// 1.3 @0x14e454
void GameObject::deactivateObject() {
	if (!m_shouldHide) {
		m_shouldHide = true;
		return;
	}
	if (!m_isActive) return;

	m_isActive = false;
	setVisible(false);
	PLAY_LAYER->unregisterStateObject(this);

	removeFromParentAndCleanup(false);
	if (m_hasGlow) m_glowSprite->removeFromParentAndCleanup(false);
}

// 1.3 @0x14e2d8
void GameObject::setFlipX(bool flipX) {
	CCSprite::setFlipX(flipX);
	if (m_glowSprite) m_glowSprite->setFlipX(flipX);
}

// 1.3 @0x14e2bc
void GameObject::setFlipY(bool flipY) {
	CCSprite::setFlipY(flipY);
	if (m_glowSprite) m_glowSprite->setFlipY(flipY);
}

// 1.3 @0x14e258
void GameObject::setScale(float scale) {
	CCSprite::setScale(scale);
	if (m_glowSprite) m_glowSprite->setScale(scale);
}

// 1.3 @0x14e29c
void GameObject::setScaleX(float scaleX) {
	CCSprite::setScaleX(scaleX);
	if (m_glowSprite) m_glowSprite->setScaleX(scaleX);
}

// 1.3 @0x14e27c
void GameObject::setScaleY(float scaleY) {
	CCSprite::setScaleY(scaleY);
	if (m_glowSprite) m_glowSprite->setScaleY(scaleY);
}

// 1.3 @0x14e2f4
void GameObject::setRotation(float rotation) {
	CCSprite::setRotation(rotation);
	if (m_glowSprite) m_glowSprite->setRotation(rotation);
	m_isRotated = (fabsf(rotation) == 90.0f || fabsf(rotation) == 270.0f);
}

// 1.3 @0x14e348
void GameObject::setPosition(CCPoint const& position) {
	CCSprite::setPosition(position);
	if (m_particleSystem) {
		m_particleSystem->setPosition(PLAY_LAYER->getGameLayer()->convertToNodeSpace(
			convertToWorldSpace(CCPoint(m_obRect.size.width * 0.5f, m_obRect.size.height * 0.5f) + unk_0x1ec)));
	}
	if (m_glowSprite) m_glowSprite->setPosition(position);
}

// 1.3 @0x14e090
void GameObject::setVisible(bool visible) {
	m_shouldHide = true;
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
}

// 1.3 @0x14e1d8
void GameObject::setOpacity(GLubyte opacity) {
	CCSprite::setOpacity(opacity);
	// the binary converts the opacity to float and back here
	if (m_glowSprite) m_glowSprite->setOpacity((GLubyte)(float)opacity);

	if (m_particleSystem) {
		if (opacity <= 50) {
			if (m_particleSystem->isActive()) m_particleSystem->stopSystem();
		} else if (isVisible()) {
			m_particleSystem->resumeSystem();
		}
	}
}

// 1.3 @0x14df64
void GameObject::setObjectColor(ccColor3B color) {
	setColor(color);
	if (m_glowSprite) m_glowSprite->setColor(color);
}

// 1.3 @0x14e9cc
CCParticleSystemQuad* GameObject::createAndAddParticle(int objType, char const* file, int zOrder, tCCPositionType positionType) {
	CCParticleSystemQuad* particle = PLAY_LAYER->createParticle(objType, file, zOrder, positionType);
	m_particleString = PLAY_LAYER->getParticleKey(objType, file, zOrder, positionType);
	m_particleAdded = true;
	return particle;
}

// 1.3 @0x14e558
void GameObject::triggerObject() {
	if (!unk_0x1c8) return;

	switch (m_objectKey) {
	case 29:
		PLAY_LAYER->tintBackground(m_tintColor, m_tintDuration);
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
	}
}

// 1.3 @0x14ded0
void GameObject::resetObject() {
	m_hasBeenActivated = false;
}

// 1.3 @0x14dedc
void GameObject::update(float dt) {
}

// 1.3 @0x14dee0
CCRect GameObject::getObjectRect() {
	return getObjectRect(m_scaleModX, m_scaleModY);
}

// 1.3 @0x14dfa4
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

// 1.3 @0x14df90
CCPoint GameObject::getRealPosition() {
	return m_startPos;
}

// 1.3 @0x14e738
void GameObject::setStartPos(CCPoint position) {
	m_startPos = position;
	setPosition(position);
}

// 1.3 @0x14df00
void GameObject::calculateSpawnXPos() {
	m_spawnXPos = m_startPos.x;
}
