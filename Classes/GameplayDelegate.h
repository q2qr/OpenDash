#ifndef __GAMEPLAYDELEGATE_H__
#define __GAMEPLAYDELEGATE_H__

class PlayerObject;

// new in 1.93; empty default at 0x1d3410. PlayLayer implements it, PlayerObject holds one (PlayerObject::setGameDelegate)
class GameplayDelegate {
public:
	virtual void flipGravity(PlayerObject* player, bool flipped, bool instant) {}
};

#endif // __GAMEPLAYDELEGATE_H__
