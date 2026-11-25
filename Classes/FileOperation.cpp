#include "FileOperation.h"
#include <stdio.h>
#include "cocos2d.h"

// FileOperation::getFilePath (@0x171d50) lives in cocos2d-x/cocos2dx/robtop/xml/DS_Dictionary.cpp, see FileOperation.h.

// @0x171f20
void FileOperation::saveFile()
{
	std::string path = getFilePath();
	FILE* fp = fopen(path.c_str(), "w");
	if (!fp) {
		cocos2d::CCLog("can not create file %s", path.c_str());
		return;
	}
	fputs("file example", fp);
	fclose(fp);
}

// @0x171dd0 (1.71 address)
void FileOperation::readFile()
{
	std::string path = getFilePath();
	FILE* fp = fopen(path.c_str(), "r");
	char buf[50] = {0};
	if (!fp) {
		cocos2d::CCLog("can not open file %s", path.c_str());
		return;
	}
	fgets(buf, 50, fp);
	cocos2d::CCLog("read content %s", buf);
	fclose(fp);
}
