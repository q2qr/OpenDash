#ifndef _SERVER_CONFIG_H
#define _SERVER_CONFIG_H

// Win32 port: points at a local GMDprivateServer instead of RobTop's servers.
// This is the only deviation from the 1.71 binary in the online code. The binary uses
//   http://www.boomlings.com/database/<endpoint>.php
// for every request; the endpoint names below it are unchanged.
#define GD_SERVER_URL "http://localhost/database"

#endif
