#ifndef __PLATFORM_DOWNLOAD_DELEGATE_H__
#define __PLATFORM_DOWNLOAD_DELEGATE_H__

// 1.93: vtable has only these two slots (no virtual dtor); both are empty in the binary (0x2e9970, 0x2e9980)
class PlatformDownloadDelegate {
public:
	virtual void downloadFinished(char const* path) {}
	virtual void downloadFailed(char const* path) {}
};

#endif
