#ifndef _SONG_INFO_LAYER_H_
#define _SONG_INFO_LAYER_H_

#include "cocos2d.h"
#include "FLAlertLayer.h"

class SongInfoLayer : public FLAlertLayer {
public:
	virtual ~SongInfoLayer();
	static SongInfoLayer* create(int audio);
	static SongInfoLayer* create(std::string songName, std::string artistName, std::string downloadURL, std::string ngURL, std::string ytURL, std::string fbURL);
	bool init(std::string songName, std::string artistName, std::string downloadURL, std::string ngURL, std::string ytURL, std::string fbURL);

	virtual void keyBackClicked();

	void onClose(cocos2d::CCObject* sender);
	void onDownload(cocos2d::CCObject* sender);
	void onNG(cocos2d::CCObject* sender);
	void onYT(cocos2d::CCObject* sender);
	void onFB(cocos2d::CCObject* sender);

	std::string m_downloadURL; // 0x1bc
	std::string m_ngURL; // 0x1c0
	std::string m_ytURL; // 0x1c4
	std::string m_fbURL; // 0x1c8
};

#endif
