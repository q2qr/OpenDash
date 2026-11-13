#ifndef _SERVER_CONFIG_H
#define _SERVER_CONFIG_H

#include "cocos2d.h"

// Base URL for every online request; the endpoint names appended to it are unchanged from 1.71.
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
// Win32 port: points at the local server in server/ (dotnet run --project server) instead of RobTop's servers.
#define GD_SERVER_URL "http://127.0.0.1:7171/database"
#else
// GD 1.71 binary
#define GD_SERVER_URL "http://www.boomlings.com/database"
#endif

#endif
