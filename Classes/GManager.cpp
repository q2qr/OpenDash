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

void GManager::loadDataFromFile(std::string file){
	DS_Dictionary* dict = new DS_Dictionary(); // the binary never deletes it
	if (dict->loadRootSubDictFromFile(file.c_str()))
		dataLoaded(dict);
	else
		firstLoad();
}

void GManager::saveData(DS_Dictionary* dict, std::string file) {
	dict->saveRootSubDictToFile(file.c_str());
}