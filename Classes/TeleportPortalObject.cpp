#include "TeleportPortalObject.h"
#include "GameManager.h"
USING_NS_CC;

// inlined into create @0x32d3b0
TeleportPortalObject::TeleportPortalObject() {
	m_targetPortal = nullptr;
	m_lockX = false;
	m_portalTargetY = 0.0f;
	m_smoothEase = false;
}

// @0x32a850
TeleportPortalObject::~TeleportPortalObject() {
}

// @0x32d3b0
TeleportPortalObject* TeleportPortalObject::create(char const* frame) {
	TeleportPortalObject* obj = new TeleportPortalObject();
	if (obj->init(frame)) {
		obj->autorelease();
		return obj;
	}
	delete obj;
	return nullptr;
}

// @0x32d380
bool TeleportPortalObject::init(char const* frame) {
	return GameObject::init(frame);
}

// @0x32d4f0 (offset between this portal and the point 10 units to its left, in node's space)
float TeleportPortalObject::getTeleportXOff(CCNode* node) {
	if (!node)
		node = getParent();
	if (!node)
		return -10.0f;
	CCPoint left = node->convertToNodeSpace(convertToWorldSpace(CCPoint(-10.0f, 0.0f)));
	// the binary uses a file-static zero CCPoint (.bss, built at 0x332e60)
	CCPoint center = node->convertToNodeSpace(convertToWorldSpace(CCPointZero));
	return -fabsf(left.x - center.x);
}

// @0x32d640
void TeleportPortalObject::setPosition(CCPoint const& position) {
	CCPoint pos = position;
	if (m_lockX)
		pos.x = getPosition().x;
	GameObject::setPosition(pos);
	if (m_targetPortal) {
		float y = m_targetPortal->getPosition().y;
		m_targetPortal->setPositionOverride(CCPoint(getTeleportXOff(nullptr) + pos.x, y));
	}
}

// @0x32d4c0
void TeleportPortalObject::setPositionOverride(CCPoint position) {
	GameObject::setPosition(position);
}

// @0x32d720
void TeleportPortalObject::setStartPos(CCPoint position) {
	CCPoint pos = position;
	if (m_lockX)
		pos.x = getStartPos().x;
	GameObject::setStartPos(pos);
	if (m_targetPortal) {
		float y = m_targetPortal->getPosition().y;
		m_targetPortal->setStartPosOverride(CCPoint(getTeleportXOff(nullptr) + pos.x, y));
	}
}

// @0x32d470
void TeleportPortalObject::setStartPosOverride(CCPoint position) {
	GameObject::setStartPos(position);
}

// @0x32b7c0
void TeleportPortalObject::setRotation(float rotation) {
	if (GameManager::sharedState()->getEditMode() && m_objectKey == 749)
		return;
	GameObject::setRotation(rotation);
	if (m_targetPortal)
		m_targetPortal->setRotation2(rotation);
}

// @0x32a770
void TeleportPortalObject::setRotation2(float rotation) {
	GameObject::setRotation(rotation);
}

// @0x32b740
void TeleportPortalObject::addToGroup(int group) {
	if (GameManager::sharedState()->getEditMode() && m_objectKey == 749)
		return;
	GameObject::addToGroup(group);
	if (m_targetPortal)
		m_targetPortal->addToGroup2(group);
}

// @0x32a7a0
void TeleportPortalObject::addToGroup2(int group) {
	GameObject::addToGroup(group);
}

// @0x32b6c0
void TeleportPortalObject::removeFromGroup(int group) {
	if (GameManager::sharedState()->getEditMode() && m_objectKey == 749)
		return;
	GameObject::removeFromGroup(group);
	if (m_targetPortal)
		m_targetPortal->removeFromGroup2(group);
}

// @0x32a7d0
void TeleportPortalObject::removeFromGroup2(int group) {
	GameObject::removeFromGroup(group);
}

// @0x332a60
std::string TeleportPortalObject::getSaveString() {
	std::string str = GameObject::getSaveString();
	if (m_targetPortal) {
		str += ",54,";
		str += CCString::createWithFormat("%g", (double)(m_targetPortal->getStartPos().y - getStartPos().y))->getCString();
	}
	if (m_smoothEase)
		str += ",55,1";
	return str;
}

// @0x32da90
void TeleportPortalObject::customObjectSetup(std::map<std::string, std::string>* dict) {
	std::map<std::string, std::string> map = *dict;
	if (m_objectKey != 747)
		return;
	m_portalTargetY = strtod(map["54"].c_str(), nullptr);
	m_smoothEase = atoi(map["55"].c_str()) != 0;
}
