#ifndef _LEVEL_DELETE_DELEGATE_H
#define _LEVEL_DELETE_DELEGATE_H

class LevelDeleteDelegate {
public:
	virtual void levelDeleteFinished(int levelID) {}
	virtual void levelDeleteFailed(int levelID) {}
};

#endif
