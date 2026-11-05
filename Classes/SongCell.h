#ifndef __SONG_CELL_H__
#define __SONG_CELL_H__

#include "cocos2d.h"
#include "CCTableViewCell.h"

class SongObject;

class SongCell : public CCTableViewCell {
public:
	SongCell(const char* identifier, float width, float height);

	virtual bool init();
	virtual void draw();

	void loadFromObject(SongObject* song);
	void onClick(cocos2d::CCObject* sender);
	void updateBGColor(int index);

	SongObject* m_songObject; // 0x150
};

#endif /* __SONG_CELL_H__ */
