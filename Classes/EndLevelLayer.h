#ifndef _END_LEVEL_LAYER_H
#define _END_LEVEL_LAYER_H

#include "GJDropDownLayer.h"

// size 0x1b8
class EndLevelLayer : public GJDropDownLayer {
public:
	EndLevelLayer();
	virtual ~EndLevelLayer();
	static EndLevelLayer* create();

	virtual void customSetup();
	virtual void showLayer(bool instant);
	virtual void enterAnimFinished();
	virtual void keyBackClicked();

	char const* getEndText();

	void playStarEffect(float delay);
	void starEnterFinished();

	void onMenu(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onReplay(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onEveryplay(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments
	void onMoreGames(cocos2d::CCObject* = nullptr); // Win32 port: 1.3 has no parameter; this one matches the selector type it is called through, because MSVC __thiscall callees pop their arguments

protected:
	cocos2d::CCMenu* m_buttonMenu; // 0x1a8
	cocos2d::CCPoint m_starPos; // 0x1b0
};

#endif
