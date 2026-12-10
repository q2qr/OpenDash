#include "RingObject.h"
#include "CCCircleWave.h"
#include "GameManager.h"
#include "PlayLayer.h"
USING_NS_CC;

// @0x32c130
RingObject* RingObject::create(const char* frame)
{
	RingObject* pRet = new RingObject();
	if (pRet->init(frame)) {
		pRet->autorelease();
		return pRet;
	}
	delete pRet;
	return nullptr;
}

// @0x32c100
bool RingObject::init(const char* frame)
{
	if (!GameObject::init(frame))
		return false;
	return true;
}

// @0x32a5e0
void RingObject::setScale(float scale)
{
	if (!m_editorEnabled)
		scale = MIN(scale + 0.3f, 1.2f);
	GameObject::setScale(scale);
}

// @0x32a6f0
void RingObject::setRScale(float scale)
{
	if (!m_editorEnabled)
		scale = MIN(scale + 0.3f, 1.2f);
	GameObject::setRScale(scale);
}

// @0x32a740
void RingObject::setPosition(CCPoint const &position)
{
	GameObject::setPosition(position);
}

// @0x32a630
void RingObject::setVisible(bool visible)
{
	GameObject::setVisible(visible);
}

// @0x32a6b0
void RingObject::resetObject()
{
	GameObject::resetObject();
	m_hasBeenActivated = false;
	powerOffObject();
}

// @0x32a5a0
void RingObject::triggerActivated()
{
	m_hasBeenActivated = true;
	powerOffObject();
}

// @0x32c320
void RingObject::powerOnObject()
{
	m_stateVar = true;
	if (m_poweredOn)
		return;

	m_poweredOn = true;
	if (!GameManager::sharedState()->getPerformanceMode() && !GameManager::sharedState()->getEditMode())
		spawnCircle();
}

// @0x32a5c0
void RingObject::powerOffObject()
{
	if (m_poweredOn)
		m_poweredOn = false;
}

// @0x32c1e0
void RingObject::spawnCircle()
{
	if (!GameManager::sharedState()->getPlayLayer())
		return;
	CCCircleWave* wave = CCCircleWave::create(5.0f, 55.0f, 0.25f, false);
	wave->setPosition(getPosition());
	GameManager::sharedState()->getPlayLayer()->getGameLayer()->addChild(wave, 0);
	wave->setCircleMode(CircleMode::Outline);
	wave->followObject(this, false);
	wave->setDelegate(GameManager::sharedState()->getPlayLayer());
	GameManager::sharedState()->getPlayLayer()->addCircle(wave);
}

// @0x32c1d0 (empty in the binary)
void RingObject::updateColors(ccColor3B color)
{
}
