#ifndef _COMMENT_UPLOAD_DELEGATE_H
#define _COMMENT_UPLOAD_DELEGATE_H

// vtable order from _ZTV21CommentUploadDelegate
class CommentUploadDelegate {
public:
	virtual void commentUploadFinished(int levelID) {}
	virtual void commentUploadFailed(int levelID) {}
};

#endif
