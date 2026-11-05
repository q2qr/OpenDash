#ifndef _LEVEL_UPDATE_DELEGATE_H
#define _LEVEL_UPDATE_DELEGATE_H

class GJGameLevel;

// TODO: values not confirmed from the 1.71 binary yet (names from geode)
enum class UpdateResponse {
	Unknown = 0,
	UpToDate = 1,
	GameVersionOutOfDate = 2,
	UpdateSuccess = 3
};

class LevelUpdateDelegate {
public:
	virtual void levelUpdateFinished(GJGameLevel* level, UpdateResponse response) {}
	virtual void levelUpdateFailed(int levelID) {}
};

#endif
