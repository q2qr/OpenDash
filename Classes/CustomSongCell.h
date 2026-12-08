#ifndef __CUSTOM_SONG_CELL_H__
#define __CUSTOM_SONG_CELL_H__

#include "cocos2d.h"
#include "TableViewCell.h"

class SongInfoObject;

// 1.93: GJSongBrowser list cell (a CustomSongWidget plus a delete button)
class CustomSongCell : public TableViewCell {
public:
	CustomSongCell(const char* identifier, float width, float height);
	virtual ~CustomSongCell();

	virtual bool init();
	virtual void draw();

	void loadFromObject(SongInfoObject* song);
	void onDelete(cocos2d::CCObject* sender);
	void updateBGColor(int index);

	SongInfoObject* m_songObject; // 0x15c (not retained)
};

#endif
