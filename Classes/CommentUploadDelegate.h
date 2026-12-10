#ifndef _COMMENT_UPLOAD_DELEGATE_H
#define _COMMENT_UPLOAD_DELEGATE_H

// vtable order from _ZTV21CommentUploadDelegate (2.011)
class CommentUploadDelegate {
public:
	virtual void commentUploadFinished(int levelID) {}
	virtual void commentUploadFailed(int levelID) {}
	virtual void commentDeleteFailed(int id, int commentID) {}
};

#endif
