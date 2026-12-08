#include "SongsLayer.h"
#include "SongObject.h"
#include "CustomListView.h"
USING_NS_CC;

SongsLayer* SongsLayer::create()
{
	SongsLayer* pRet = new SongsLayer();
	if (pRet->init("Soundtracks")) {
		pRet->autorelease();
		return pRet;
	}
	CC_SAFE_DELETE(pRet);
	return NULL;
}

void SongsLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCArray* songs = CCArray::create();
	int i = 0;
	do {
		songs->addObject(SongObject::create(i++));
	} while (i != 18);
	songs->addObject(SongObject::create(-1));

	// 1.93 passes 10 for the song list (9 in 1.8)
	CustomListView* listView = CustomListView::create(songs, 220.0f, 356.0f, 0, kBoomListTypeSong);
	m_listLayer->addChild(listView, 6);
}
