#include "PlayerCheckpoint.h"
USING_NS_CC;

// inlined into PlayerCheckpoint::create (0x226730)
PlayerCheckpoint::PlayerCheckpoint()
{
	m_playerYVel = 0;
	m_flipGravity = false;
	m_flyMode = false;
	m_rollMode = false;
	m_birdMode = false;
	m_dartMode = false;
	m_robotMode = false;
	m_canJump = false;
	m_ghostType = 0;
	m_isScaled = false;
	m_timeMod = 0;
}

// 0x1cb570
PlayerCheckpoint::~PlayerCheckpoint()
{
}

// 0x1e0ec0
PlayerCheckpoint* PlayerCheckpoint::create()
{
	PlayerCheckpoint* ret = new PlayerCheckpoint();
	if (ret->init()) {
		ret->autorelease();
		return ret;
	}
	delete ret;
	return nullptr;
}

// 0x1cb4e0
bool PlayerCheckpoint::init()
{
	return CCNode::init();
}
