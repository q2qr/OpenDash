#ifndef __GeometryDash__GManager__
#define __GeometryDash__GManager__

#include "cocos2d.h"

class GManager : public cocos2d::CCNode {
public:
	// inlined into every subclass sharedState (e.g. LocalLevelManager 0x2347dc, GameManager 0x1aafa2)
	GManager() : unk_0xec(false), unk_0xed(false), m_quickSave(false) {}
    virtual bool init();
    virtual void setup();
	virtual void encodeDataTo(DS_Dictionary* dict);
	virtual void dataLoaded(DS_Dictionary* dict);
	virtual void firstLoad();
    void save();
	void load();
	void saveData(DS_Dictionary* dict, std::string file);
	void saveGMTo(std::string file);
	void loadDataFromFile(std::string file);
	bool tryLoadData(DS_Dictionary* dict, std::string file);
	// 1.93
	std::string getSaveString();
	std::string getCompressedSaveString();
	void loadFromString(std::string str);
	void loadFromCompressedString(std::string str);

	std::string m_saveFile; // 0xe8
	
	bool unk_0xec; // 0xec
	bool unk_0xed; // 0xed
	CC_SYNTHESIZE(bool, m_quickSave, QuickSave); // 0xee, 1.93
};


#endif