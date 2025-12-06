#ifndef COMMENT_HANDLER_H
#define COMMENT_HANDLER_H


/**
 * @brief Handle command COMMENT <POST ID> <PARENT COMMENT ID>
 * @param postID ID post target dalam format string (mis. "P001").
 * @param parentCommentID ID komentar induk atau "-1" untuk komentar baru.
 */
void comment_handleCreate(char *postID, char *parentCommentID);

/**
 * @brief Handle command DELETE_COMMENT <POST ID> <COMMENT ID>
 * @param postID ID post tempat komentar berada.
 * @param commentID ID komentar yang ingin dihapus.
 */
void comment_handleDelete(char *postID, char *commentID);

#endif
