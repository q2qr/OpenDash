#ifndef _SONG_INFO_LAYER_H_
#define _SONG_INFO_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class SongObject;

class SongInfoLayer : public FLAlertLayer {
public:
	SongInfoLayer();
	virtual ~SongInfoLayer();
	static SongInfoLayer* create(SongObject* songObject);
	bool init(SongObject* songObject);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onDownload(cocos2d::CCObject* sender);
	void onNG(cocos2d::CCObject* sender);
	void onYT(cocos2d::CCObject* sender);
	void onFB(cocos2d::CCObject* sender);

	SongObject* m_songObject; // 0x1a4
};

#endif
