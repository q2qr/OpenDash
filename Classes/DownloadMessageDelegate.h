#ifndef _DOWNLOAD_MESSAGE_DELEGATE_H
#define _DOWNLOAD_MESSAGE_DELEGATE_H

class GJUserMessage;

// vtable order from _ZTV23DownloadMessageDelegate (2.011)
class DownloadMessageDelegate {
public:
	virtual void downloadMessageFinished(GJUserMessage* message) {}
	virtual void downloadMessageFailed(int messageID) {}
};

#endif
