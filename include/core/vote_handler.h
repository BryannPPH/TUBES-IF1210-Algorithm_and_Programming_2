#ifndef VOTE_HANDLER_H
#define VOTE_HANDLER_H

#include "voting.h"

void vote_handleVotePost(char *postId, VoteType type);

void vote_handleVoteComment(char *postId, char *commentId, VoteType type);

void vote_handleUndoVotePost(char *postId);

void vote_handleUndoVoteComment(char *postId, char *commentId);

#endif