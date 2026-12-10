#ifndef _UPLOAD_MESSAGE_DELEGATE_H
#define _UPLOAD_MESSAGE_DELEGATE_H

// vtable order from _ZTV21UploadMessageDelegate (2.011)
class UploadMessageDelegate {
public:
	virtual void uploadMessageFinished(int accountID) {}
	virtual void uploadMessageFailed(int accountID) {}
};

#endif
