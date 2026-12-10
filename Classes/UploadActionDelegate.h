#ifndef _UPLOAD_ACTION_DELEGATE_H
#define _UPLOAD_ACTION_DELEGATE_H

// vtable order from _ZTV20UploadActionDelegate (2.011); the second argument is the request GJHttpType
class UploadActionDelegate {
public:
	virtual void uploadActionFinished(int id, int type) {}
	virtual void uploadActionFailed(int id, int type) {}
};

#endif
