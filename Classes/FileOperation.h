#ifndef __GeometryDash__FileOperation__
#define __GeometryDash__FileOperation__

#include "cocos2d.h"
#include <string>

// The cocos2d-x TestCpp FileOperation helper RobTop kept (static functions only, never instantiated).
// In 1.71 only getFilePath is called (by DS_Dictionary::loadRootSubDictFromFile/saveRootSubDictToFile);
// readFile and saveFile have no callers.
class FileOperation {
public:
	static void saveFile();
	static void readFile();
	// @0x171d50. Defined in the engine (cocos2d-x/cocos2dx/robtop/xml/DS_Dictionary.cpp), which needs it;
	// CC_DLL so the win32 game can import it from the engine DLL.
	static CC_DLL std::string getFilePath();
};

#endif /* defined(__GeometryDash__FileOperation__) */
