#ifndef __GeometryDash__ColorChannelSprite__
#define __GeometryDash__ColorChannelSprite__

#include "cocos2d.h"

class ColorAction;

// 2.011: sizeof 0x1c4 (ColorChannelSprite::create @0x3dd590); the color button that previews a
// channel (copy index, opacity and blending labels on top of GJ_colorBtn_001.png)
class ColorChannelSprite : public cocos2d::CCSprite {
public:
	ColorChannelSprite();
	static ColorChannelSprite* create();
	virtual bool init();

	void updateCopyLabel(int colorIdx, bool red);
	void updateOpacity(float opacity);
	void updateBlending(bool blending);
	void updateValues(ColorAction* action);

protected:
	cocos2d::CCLabelBMFont* m_copyLabel; // 0x1b8
	cocos2d::CCLabelBMFont* m_opacityLabel; // 0x1bc
	cocos2d::CCLabelBMFont* m_blendingLabel; // 0x1c0
};

#endif
