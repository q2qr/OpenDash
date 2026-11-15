#ifndef __SONG_OBJECT_H__
#define __SONG_OBJECT_H__

#include "cocos2d.h"

class SongObject : public cocos2d::CCObject {
public:
	static SongObject* create(int track);
    bool init(int track); // non-virtual: binary vtable has getAudioTrack at 0x28
    
    CC_SYNTHESIZE_READONLY(int, m_audioTrack, AudioTrack);
};

#endif /* __SONG_OBJECT_H__ */