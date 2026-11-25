#ifndef _SERVER_CONFIG_H
#define _SERVER_CONFIG_H

#include "cocos2d.h"

// Base URL for every online request; the endpoint names appended to it are unchanged from 1.3.
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
// Win32 port: points at the 1.3 GDPS (onepointthree.app) instead of RobTop's servers.
// For the local server in server/ (dotnet run --project server) use "http://127.0.0.1:7171/database".
#define GD_SERVER_URL "http://onepointthree.app/database"
#else
// GD 1.3 binary
#define GD_SERVER_URL "http://www.boomlings.com/database"
#endif

#endif
