#include "FileOperation.h"
#include <stdio.h>

// FileOperation::getFilePath (@0x171d50) lives in cocos2d-x/cocos2dx/robtop/xml/DS_Dictionary.cpp, see FileOperation.h.

// @0x171f20
void FileOperation::saveFile()
{
	std::string path = getFilePath();
	FILE* fp = fopen(path.c_str(), "w");
	if (!fp)
		return;
	fputs("file example", fp);
	fclose(fp);
}

// @0x171dd0: reads the first line into a local buffer and throws it away
void FileOperation::readFile()
{
	std::string path = getFilePath();
	FILE* fp = fopen(path.c_str(), "r");
	char buf[50] = {0};
	if (!fp)
		return;
	fgets(buf, 50, fp);
	fclose(fp);
}
