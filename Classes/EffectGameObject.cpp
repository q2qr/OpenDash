#include "EffectGameObject.h"
#include "GameManager.h"
#include "PlayLayer.h"
#include "GJEffectManager.h"
#include "GameToolbox.h"
USING_NS_CC;

// @0x32cda0 (the constructor is inlined here)
EffectGameObject* EffectGameObject::create(const char* frame) {
	EffectGameObject* obj = new EffectGameObject();
	if (obj->init(frame)) {
		obj->autorelease();
		return obj;
	}
	delete obj;
	return nullptr;
}

// inlined into create @0x32cda0; the hsv default is the .bss ccHSVValue built at 0x332e60 (0, 1, 1, false, false)
EffectGameObject::EffectGameObject() {
	m_effectDuration = 0.0f;
	m_targetOpacity = 1.0f;
	m_targetID = 0;
	m_tintGround = false;
	m_copyPlayerColor1 = false;
	m_copyPlayerColor2 = false;
	m_customColorBlend = false;
	m_moveCommandEasing = 0;
	m_hsvValue.h = 0.0f;
	m_hsvValue.s = 1.0f;
	m_hsvValue.v = 1.0f;
	m_hsvValue.absoluteSaturation = false;
	m_hsvValue.absoluteBrightness = false;
	m_moveLockX = false;
	m_moveLockY = false;
	m_fadeInTime = 0.0f;
	m_holdTime = 0.0f;
	m_fadeOutTime = 0.0f;
	m_pulseMode = 0;
	m_pulseTargetType = 0;
	m_copyColorIdx = 0;
	m_copyOpacity = false;
	m_groupMainOnly = false;
	m_groupSecondaryOnly = false;
	m_enableGroup = false;
	m_spawnDelay = 0.0f;
	m_effectSpawnPos = 0.0f;
	m_effectOrder = 0;
	m_nextObject = nullptr;
	m_fromOpacity = 0.0f;
	m_toOpacity = 0.0f;
	m_startTime = 0.0f;
	m_wasProcessed = false;
}

// @0x32a8a0
EffectGameObject::~EffectGameObject() {
}

// @0x32cd30
bool EffectGameObject::init(const char* frame) {
	if (!GameObject::init(frame))
		return false;
	m_objectClass = kGameObjectClassEffect;
	m_tintColor = ccc3(255, 255, 255);
	m_effectDuration = 0.5f;
	return true;
}

// @0x32a660
void EffectGameObject::customSetup() {
	GameObject::customSetup();
	if (m_objectKey == 915)
		m_customColorBlend = true;
}

// @0x32ab00
void EffectGameObject::triggerObject() {
	switch (m_objectKey) {
	case 22: PLAY_LAYER->setActiveEnterEffect((EnterEffect)1); break;
	case 23: PLAY_LAYER->setActiveEnterEffect((EnterEffect)5); break;
	case 24: PLAY_LAYER->setActiveEnterEffect((EnterEffect)4); break;
	case 25: PLAY_LAYER->setActiveEnterEffect((EnterEffect)6); break;
	case 26: PLAY_LAYER->setActiveEnterEffect((EnterEffect)7); break;
	case 27: PLAY_LAYER->setActiveEnterEffect((EnterEffect)2); break;
	case 28: PLAY_LAYER->setActiveEnterEffect((EnterEffect)3); break;
	case 55: PLAY_LAYER->setActiveEnterEffect((EnterEffect)10); break;
	case 56: PLAY_LAYER->setActiveEnterEffect((EnterEffect)9); break;
	case 57: PLAY_LAYER->setActiveEnterEffect((EnterEffect)8); break;
	case 58: PLAY_LAYER->setActiveEnterEffect((EnterEffect)11); break;
	case 59: PLAY_LAYER->setActiveEnterEffect((EnterEffect)12); break;
	case 32: PLAY_LAYER->toggleGhostEffect(1); break;
	case 33: PLAY_LAYER->toggleGhostEffect(0); break;
	case 29:
		PLAY_LAYER->updateColor(m_tintColor, m_effectDuration, 1000, false, 1.0f, m_hsvValue, m_copyColorIdx, m_copyOpacity);
		if (!m_tintGround)
			break;
		// fall through
	case 30:
		PLAY_LAYER->updateColor(m_tintColor, m_effectDuration, 1001, false, 1.0f, m_hsvValue, m_copyColorIdx, m_copyOpacity);
		break;
	case 105:
		PLAY_LAYER->updateColor(m_tintColor, m_effectDuration, 1004, false, m_targetOpacity, m_hsvValue, m_copyColorIdx, m_copyOpacity);
		break;
	case 744:
		PLAY_LAYER->updateColor(m_tintColor, m_effectDuration, 1003, m_customColorBlend, m_targetOpacity, m_hsvValue, m_copyColorIdx, m_copyOpacity);
		break;
	case 915:
		PLAY_LAYER->updateColor(m_tintColor, m_effectDuration, 1002, m_customColorBlend, m_targetOpacity, m_hsvValue, m_copyColorIdx, m_copyOpacity);
		break;
	case 899:
		PLAY_LAYER->updateColor(m_tintColor, m_effectDuration, m_customColorIdx, m_customColorBlend, m_targetOpacity, m_hsvValue, m_copyColorIdx, m_copyOpacity);
		break;
	case 900:
		PLAY_LAYER->updateColor(m_tintColor, m_effectDuration, 1009, false, 1.0f, m_hsvValue, m_copyColorIdx, m_copyOpacity);
		break;
	case 901:
		PLAY_LAYER->getColorManager()->createMoveCommand(m_moveCommandPos, m_targetID, m_effectDuration, m_moveCommandEasing, m_moveLockX, m_moveLockY);
		break;
	case 1006:
		PLAY_LAYER->getColorManager()->runPulseEffect(m_targetID, m_pulseTargetType == 1, m_fadeInTime, m_holdTime, m_fadeOutTime,
			(PulseEffectType)(m_pulseMode != 0 ? 1 : 2), m_tintColor, m_hsvValue, m_copyColorIdx, m_groupMainOnly, m_groupSecondaryOnly);
		break;
	case 1007:
		PLAY_LAYER->getColorManager()->runOpacityActionOnGroup(m_targetID, m_effectDuration, m_targetOpacity);
		break;
	case 1049:
		PLAY_LAYER->toggleGroup(m_targetID, m_enableGroup);
		break;
	case 1268:
		PLAY_LAYER->spawnGroup(m_targetID, m_spawnDelay);
		break;
	default:
		GameObject::triggerObject();
		break;
	}
}

// @0x32b690
float EffectGameObject::spawnXPosition() {
	if (m_spawnedByTrigger)
		return m_effectSpawnPos;
	return getPosition().x;
}

// @0x32cf90
int EffectGameObject::getTargetColorIndex() {
	switch (m_objectKey) {
	case 29: return 1000;
	case 30: return 1001;
	case 105: return 1004;
	case 744: return 1003;
	case 900: return 1009;
	case 915: return 1002;
	default: return m_customColorIdx;
	}
}

// @0x32cff0 (key 1049 = toggle trigger: the child tagged 998 shows on (0,255,127) / off (255,63,63))
void EffectGameObject::updateSpecialColor() {
	if (m_objectKey != 1049)
		return;
	CCSprite* child = (CCSprite*)getChildByTag(998);
	if (!child)
		return;
	if (m_enableGroup)
		child->setColor(ccc3(0, 255, 127));
	else
		child->setColor(ccc3(255, 63, 63));
}

// the binary appends with an inlined fmt::MemoryWriter (",", key, ",", value); doubles use fmt's default format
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

// @0x3307d0
std::string EffectGameObject::getSaveString() {
	std::string str = GameObject::getSaveString();
	if (m_touchTriggered)
		saveInt(str, "11", 1);
	if (m_spawnedByTrigger)
		saveInt(str, "62", 1);
	saveInt(str, "36", 1);

	switch (m_objectKey) {
	case 29:
	case 30:
	case 105:
	case 221:
	case 717:
	case 718:
	case 743:
	case 744:
	case 899:
	case 900:
	case 915:
		// color triggers
		saveInt(str, "7", m_tintColor.r);
		saveInt(str, "8", m_tintColor.g);
		saveInt(str, "9", m_tintColor.b);
		saveFloat(str, "10", m_effectDuration);
		saveFloat(str, "35", m_targetOpacity);
		if (m_tintGround)
			saveInt(str, "14", 1);
		if (m_copyPlayerColor1)
			saveInt(str, "15", 1);
		if (m_copyPlayerColor2)
			saveInt(str, "16", 1);
		if (m_customColorBlend)
			saveInt(str, "17", 1);
		if (m_copyOpacity)
			saveInt(str, "60", 1);
		if (m_customColorIdx > 1)
			saveInt(str, "23", m_customColorIdx);
		if (m_copyColorIdx) {
			saveInt(str, "50", m_copyColorIdx);
			if (!isDefaultHSV(m_hsvValue)) {
				str += ",49,";
				str += GameToolbox::stringFromHSV(m_hsvValue, "a");
			}
		}
		break;
	case 901:
		// move
		saveInt(str, "51", m_targetID);
		saveInt(str, "28", (int)m_moveCommandPos.x);
		saveInt(str, "29", (int)m_moveCommandPos.y);
		saveFloat(str, "10", m_effectDuration);
		saveInt(str, "30", m_moveCommandEasing);
		if (m_moveLockX)
			saveInt(str, "58", 1);
		if (m_moveLockY)
			saveInt(str, "59", 1);
		break;
	case 1006:
		// pulse
		saveInt(str, "51", m_targetID);
		if (m_fadeInTime != 0.0f)
			saveFloat(str, "45", m_fadeInTime);
		if (m_holdTime != 0.0f)
			saveFloat(str, "46", m_holdTime);
		if (m_fadeOutTime != 0.0f)
			saveFloat(str, "47", m_fadeOutTime);
		if (m_pulseMode)
			saveInt(str, "48", m_pulseMode);
		if (m_pulseTargetType)
			saveInt(str, "52", m_pulseTargetType);
		if (m_groupMainOnly)
			saveInt(str, "65", m_groupMainOnly);
		else if (m_groupSecondaryOnly)
			saveInt(str, "66", m_groupSecondaryOnly);
		if (m_pulseMode == 0) {
			saveInt(str, "7", m_tintColor.r);
			saveInt(str, "8", m_tintColor.g);
			saveInt(str, "9", m_tintColor.b);
		} else if (m_pulseMode == 1) {
			if (!isDefaultHSV(m_hsvValue)) {
				str += ",49,";
				str += GameToolbox::stringFromHSV(m_hsvValue, "a");
			}
			if (m_copyColorIdx)
				saveInt(str, "50", m_copyColorIdx);
		}
		break;
	case 1007:
		// alpha
		saveInt(str, "51", m_targetID);
		saveFloat(str, "10", m_effectDuration);
		saveFloat(str, "35", m_targetOpacity);
		break;
	case 1049:
		// toggle
		saveInt(str, "51", m_targetID);
		if (m_enableGroup)
			saveInt(str, "56", m_enableGroup);
		break;
	case 1268:
		// spawn
		saveInt(str, "51", m_targetID);
		if (m_spawnDelay > 0.0f)
			saveFloat(str, "63", m_spawnDelay);
		break;
	}
	return str;
}

// @0x32e070
void EffectGameObject::customObjectSetup(std::map<std::string, std::string>* dict) {
	std::map<std::string, std::string> map = *dict;
	setTouchTriggered(atoi(map["11"].c_str()) != 0);
	setSpawnedByTrigger(atoi(map["62"].c_str()) != 0);

	switch (m_objectKey) {
	case 29:
	case 30:
	case 105:
	case 744:
	case 899:
	case 900:
	case 915: {
		// color triggers
		int r = atoi(map["7"].c_str());
		int g = atoi(map["8"].c_str());
		int b = atoi(map["9"].c_str());
		float duration = strtod(map["10"].c_str(), nullptr);
		setTintColor(ccc3(r, g, b));
		setEffectDuration(duration);
		setTintGround(atoi(map["14"].c_str()) != 0);
		setCopyPlayerColor1(atoi(map["15"].c_str()) != 0);
		setCopyPlayerColor2(atoi(map["16"].c_str()) != 0);
		setCustomColorBlend(atoi(map["17"].c_str()) != 0);
		setCopyOpacity(atoi(map["60"].c_str()) != 0);
		int target = atoi(map["23"].c_str());
		if (target > 1)
			setCustomColorIdx(target);
		if (atoi(map["36"].c_str()) > 0)
			m_targetOpacity = strtod(map["35"].c_str(), nullptr);
		else
			m_targetOpacity = 1.0f;
		m_hsvValue = GameToolbox::hsvFromString(map["49"], "a");
		m_copyColorIdx = atoi(map["50"].c_str());
		break;
	}
	case 1006:
		// pulse
		m_targetID = atoi(map["51"].c_str());
		m_fadeInTime = strtod(map["45"].c_str(), nullptr);
		m_holdTime = strtod(map["46"].c_str(), nullptr);
		m_fadeOutTime = strtod(map["47"].c_str(), nullptr);
		m_pulseMode = atoi(map["48"].c_str());
		m_groupMainOnly = atoi(map["65"].c_str()) != 0;
		m_groupSecondaryOnly = atoi(map["66"].c_str()) != 0;
		m_pulseTargetType = atoi(map["52"].c_str());
		if (m_pulseMode == 0) {
			int r = atoi(map["7"].c_str());
			int g = atoi(map["8"].c_str());
			int b = atoi(map["9"].c_str());
			setTintColor(ccc3(r, g, b));
		} else {
			m_hsvValue = GameToolbox::hsvFromString(map["49"], "a");
			m_copyColorIdx = atoi(map["50"].c_str());
		}
		// falls through: the binary runs the 1007 block after the pulse fields
	case 1007:
		// alpha
		m_targetID = atoi(map["51"].c_str());
		m_effectDuration = strtod(map["10"].c_str(), nullptr);
		m_targetOpacity = strtod(map["35"].c_str(), nullptr);
		break;
	case 901: {
		// move
		int target = atoi(map["51"].c_str());
		int x = atoi(map["28"].c_str());
		int y = atoi(map["29"].c_str());
		float duration = strtod(map["10"].c_str(), nullptr);
		int easing = atoi(map["30"].c_str());
		int lockX = atoi(map["58"].c_str());
		int lockY = atoi(map["59"].c_str());
		m_targetID = target;
		m_moveCommandPos = CCPoint((float)x, (float)y);
		m_moveCommandEasing = easing;
		m_moveLockX = lockX != 0;
		m_effectDuration = duration;
		m_moveLockY = lockY != 0;
		break;
	}
	case 1049:
		// toggle
		m_targetID = atoi(map["51"].c_str());
		m_enableGroup = atoi(map["56"].c_str()) != 0;
		break;
	case 1268:
		// spawn
		m_targetID = atoi(map["51"].c_str());
		m_spawnDelay = strtod(map["63"].c_str(), nullptr);
		break;
	}
}
