#ifndef _LEVEL_DOWNLOAD_DELEGATE_H
#define _LEVEL_DOWNLOAD_DELEGATE_H

class GJGameLevel;

class LevelDownloadDelegate {
public:
	virtual void levelDownloadFinished(GJGameLevel* level) {}
	virtual void levelDownloadFailed(int levelID) {}
};

#endif
