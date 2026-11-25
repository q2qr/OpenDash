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

	void onClose(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onDownload(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onNG(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onYT(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onFB(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

	SongObject* m_songObject; // 0x1a4
};

#endif
