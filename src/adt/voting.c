#include "voting.h"

#include <stdio.h>
#include <stdlib.h>

Vote *vote_create(int user_id, int target_id, VoteTarget target, VoteType type) {
    Vote *v = (Vote *)malloc(sizeof(Vote));
    if (v == NULL) {
        fprintf(stderr, "Memory allocation failed for Vote\n");
        return NULL;
    }
    v->user_id = user_id;
    v->target_id = target_id;
    v->target = target;
    v->type = type;
    return v;
}

void vote_delete(Vote *vote) {
    free(vote);
    vote = NULL;
}

int vote_cmpById(const void *a, const void *b) {
    const Vote *voteA = (const Vote *)a;
    const Vote *voteB = (const Vote *)b;
    
    return (voteA->user_id - voteB->user_id);
}