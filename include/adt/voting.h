#ifndef VOTING_H
#define VOTING_H

typedef enum VoteType {
    UPVOTE,
    DOWNVOTE
} VoteType;

typedef enum VoteTarget {
    POST,
    COMMENT
} VoteTarget;

typedef struct Vote {
    int user_id;
    int target_id;
    VoteTarget target;
    VoteType type;
} Vote;

Vote *vote_create(int user_id, int target_id, VoteTarget target, VoteType type);

void vote_delete(Vote *vote);

int vote_cmpById(const void *a, const void *b);

#endif