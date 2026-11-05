#ifndef _LEVEL_UPLOAD_DELEGATE_H
#define _LEVEL_UPLOAD_DELEGATE_H

class GJGameLevel;

class LevelUploadDelegate {
public:
	virtual void levelUploadFinished(GJGameLevel* level) {}
	virtual void levelUploadFailed(GJGameLevel* level) {}
};

#endif
