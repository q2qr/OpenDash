#ifndef __GAME_CELL_H__
#define __GAME_CELL_H__

#include "cocos2d.h"
#include "CCTableViewCell.h"
#include <string>

class GameCell : public CCTableViewCell {
public:
	GameCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	void loadFromString(std::string game);
	void onTouch(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void updateBGColor(int index);

	int m_unk150; // 0x150 TODO: only zeroed in init, use unknown
	std::string m_url; // 0x154
};

#endif /* __GAME_CELL_H__ */
