#include "GManager.h"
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
	saveGMTo(m_saveFile);
}

void GManager::saveGMTo(std::string file){
	DS_Dictionary* dict = new DS_Dictionary();
	encodeDataTo(dict);
	saveData(dict, file);
	unk_0xed = false;
	delete dict;
}

void GManager::load(){
	loadDataFromFile(m_saveFile);
}

bool GManager::tryLoadData(DS_Dictionary* dict, std::string file){
	return dict->loadRootSubDictFromFile(file.c_str());
}

void GManager::loadDataFromFile(std::string file){
	DS_Dictionary* dict = new DS_Dictionary(); // the binary never deletes it
	if (tryLoadData(dict, file)) {
		dataLoaded(dict);
		return;
	}

	// 1.8: fall back to the backup copy and restore it over the main file
	std::string backup = file;
	backup.append(".bak");
	bool loaded = tryLoadData(dict, backup);
	if (loaded)
		DS_Dictionary::copyFile(backup.c_str(), file.c_str());
	if (loaded)
		dataLoaded(dict);
	else
		firstLoad();
}

void GManager::saveData(DS_Dictionary* dict, std::string file) {
	dict->saveRootSubDictToFile(file.c_str());
}