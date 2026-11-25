#include "GManager.h"
#include "PlatformToolbox.h"
USING_NS_CC;

bool GManager::init(){
	unk_0xec = true;
	unk_0xed = false;
    return true;
}

void GManager::setup(){
	unk_0xec = true;
	load();
}

void GManager::encodeDataTo(DS_Dictionary* dict){}

void GManager::dataLoaded(DS_Dictionary* dict){}

void GManager::firstLoad(){}

void GManager::save(){
	if (unk_0xed)
		return;
	unk_0xed = true;
	saveGMTo(m_saveFile.c_str());
}

void GManager::saveGMTo(char const* file){
	DS_Dictionary* dict = new DS_Dictionary();
	encodeDataTo(dict);
	saveData(dict, file);
	unk_0xed = false;
	CCLog("%s Saved", file);
	delete dict;
}

void GManager::load(){
	loadDataFromFile(m_saveFile.c_str());
}

void GManager::loadDataFromFile(char const* file){
	DS_Dictionary* dict = new DS_Dictionary(); // the binary never deletes it
	CCLog("Load Android");
	bool loaded = dict->loadRootSubDictFromFile(file);
	if (!loaded) {
		CCLog("Load Android 2");
		std::string data = PlatformToolbox::loadAndDecryptFileToString(file, "/data/data/com.robtopx.geometryjump/");
		loaded = dict->loadRootSubDictFromString(data);
	}
	if (loaded) {
		CCLog("Loaded %s", file);
		dataLoaded(dict);
	}
	else {
		CCLog("First time loading %s", file);
		firstLoad();
	}
}

void GManager::saveData(DS_Dictionary* dict, char const* file) {
	dict->saveRootSubDictToFile(file);
}