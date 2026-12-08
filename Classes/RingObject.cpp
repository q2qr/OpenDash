#include "RingObject.h"
#include "CCCircleWave.h"
#include "GameManager.h"
#include "PlayLayer.h"
USING_NS_CC;

// @0x2163b0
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

// @0x216360
bool RingObject::init(const char* frame)
{
	if (!GameObject::init(frame))
		return false;

	// the binary fetches the win size here and never uses it
	CCDirector::sharedDirector()->getWinSize();
	return true;
}

// @0x216040
void RingObject::setScale(float scale)
{
	GameObject::setScale(MIN(scale + 0.3f, 1.2f));
}

// @0x28ae70
void RingObject::setRScale(float scale)
{
	GameObject::setRScale(MIN(scale + 0.3f, 1.2f));
}

// @0x216220
void RingObject::setPosition(CCPoint const &position)
{
	GameObject::setPosition(position);
}

// @0x2161f0
void RingObject::setVisible(bool visible)
{
	GameObject::setVisible(visible);
}

// @0x216080
void RingObject::resetObject()
{
	GameObject::resetObject();
	m_hasBeenActivated = false;
	powerOffObject();
}

// @0x215fb0
void RingObject::triggerActivated()
{
	m_hasBeenActivated = true;
	powerOffObject();
}

// @0x262830
void RingObject::powerOnObject()
{
	m_stateVar = true;
	if (m_poweredOn)
		return;

	m_poweredOn = true;
	if (!GameManager::sharedState()->getPerformanceMode() && !GameManager::sharedState()->getEditMode())
		spawnCircle();
}

// @0x215fd0
void RingObject::powerOffObject()
{
	if (m_poweredOn)
		m_poweredOn = false;
}

// @0x2160d0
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

// @0x216720 (empty in the binary)
void RingObject::updateColors(ccColor3B color)
{
}
