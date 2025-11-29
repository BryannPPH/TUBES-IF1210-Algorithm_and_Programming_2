#include "../../include/core/sistem_voting.h"

SistemVoting *sistem_voting_create()
{
    SistemVoting *sv = (SistemVoting *)malloc(sizeof(SistemVoting));
    if (sv == NULL)
    {
        return NULL;
    }
    sv->votes = list_create();
    return sv;
}

void sistem_voting_delete(SistemVoting *sv)
{
    if (sv == NULL)
        return;

    Node *current = sv->votes->first; // ambil vote yang pertama
    while (current != NULL)
    {
        Vote *vote = (Vote *)current->data; // ambil isi dari vote pertama
        vote_delete(vote);                  // delete
        current = current->next;            // lanjut ke vote berikutnya
    }
    list_delete(sv->votes);
    free(sv);
}

Vote *getVote(SistemVoting *sv, int target_id, VoteTarget target)
{
    Node *current = sv->votes->first;

    while (current != NULL)
    {
        Vote *v = (Vote *)current->data;
        if (v->user_id == loggedInUser->id && v->target_id == target_id && v->target == target)
        {
            return v;
        }
        current = current->next;
    }

    return NULL;
}
boolean addVote(SistemVoting *sv, int target_id, VoteTarget target, VoteType type, int author_id)
{
    // di cek dulu udah pernah vote apa belum
    Vote *udahAdaVote = getVote(sv, loggedInUser->id, target);
    if (udahAdaVote != NULL)
    {
        return false; // kalo udah nanti return false
    }

    Vote *voteBaru = vote_create(loggedInUser->id, target_id, target, type);
    if (voteBaru == NULL)
    {
        return false;
    }
    list_insertLast(sv->votes, voteBaru);

    User *author = user_getById(userList, author_id);
    if (author != NULL)
    {
        if (type == UPVOTE)
        {
            author->karma += 1;
        }
        else
        { // DOWNVOTE
            author->karma -= 1;
        }
    }
    return true;
}

boolean ubahVote(SistemVoting *sv, VoteTarget target,
                 VoteType typeBaru, int author_id)
{
    Vote *vote = getVote(sv, loggedInUser->id, target);

    if (vote == NULL)
    {
        return false; // kalo false berarti belum pernah vote
    }

    User *author = user_getById(userList, author_id); // akun yang bikin post/comment - nya
    if (author != NULL)
    {
        if (vote->type == UPVOTE && typeBaru == DOWNVOTE)
        {
            author->karma -= 2;
        }
        else if (vote->type == DOWNVOTE && typeBaru == UPVOTE)
        {
            author->karma += 2;
        }
    }

    vote->type = typeBaru;
    return true;
}

boolean removeVote(SistemVoting *sv, int target_id, VoteTarget target,
                   int author_id)
{
    VoteKeys key = {loggedInUser->id, target_id, target};
    int index = list_indexOf(sv->votes, &key, vote_cmpById);

    if (index == IDX_UNDEF)
    {
        return false;
    }

    // Ambil vote sebelum dihapus untuk cek tipenya
    Vote *vote = (Vote *)list_getAt(sv->votes, index);
    VoteType removed_type = vote->type;

    Vote *removed = (Vote *)list_removeAt(sv->votes, index); // hapus dari list

    User *author = user_getById(userList, author_id); // kembalikan karma
    if (author != NULL)
    {
        if (removed_type == UPVOTE)
        {
            author->karma -= 1;
        }
        else
        {
            author->karma += 1;
        }
    }

    vote_delete(removed);

    return true;
}

int countUpVotes(SistemVoting *sv, int target_id, VoteTarget target)
{
    int krk = 0;
    Node *current = sv->votes->first;

    while (current != NULL)
    {
        Vote *v = (Vote *)current->data;
        if (v->target_id == target_id && v->target == target && v->type == UPVOTE)
        {
            krk++;
        }
        current = current->next; // pindah ke vote berikutnya
    }

    return krk; // mengembalikan total upvote
}

int countDownVotes(SistemVoting *sv, int target_id, VoteTarget target)
{
    int krk = 0; // variabel count
    Node *current = sv->votes->first;

    while (current != NULL)
    {
        Vote *v = (Vote *)current->data;
        if (v->target_id == target_id && v->target == target && v->type == DOWNVOTE)
        {
            krk++; // count bertambah
        }
        current = current->next; // pindah ke vote berikutnya
    }

    return krk; // mengembalikan total upvote
}

void command_upVotePost(SistemVoting *sv, int post_id)
{

    Post *post = post_getById(postList, post_id);

    if (post == NULL)
    {
        printf("Post dengan ID [P%03d] tidak ditemukan!\n", post_id);
        return;
    }

    if (loggedInUser->id == post->author_id)
    {
        printf("No no no, gabisa gitu dong! :3\n");
        return;
    }

    Vote *udahPernahVote = getVote(sv, post_id, POST);

    if (udahPernahVote == NULL)
    {
        addVote(sv, post_id, POST, UPVOTE, post->author_id);

        post->upvotes++;
        printf("BERHASIL UPVOTE PADA POST [P%03d]. \n", post_id);
    }
    else if (udahPernahVote->type == UPVOTE)
    {
        printf("ANDA SUDAH MEMBERIKAN UPVOTE PADA POST [P%03D].\n", post_id);
    }
    else
    {
        ubahVote(sv, POST, UPVOTE, post->author_id);
        post->upvotes++;
        post->downvotes--;
        printf("VOTE ANDA PADA POST [P%03d] BERHASIL DIUBAH MENJADI UPVOTE.\n", post_id);
    }
}

void command_downVotePost(SistemVoting *sv, int post_id)
{

    Post *post = post_getById(postList, post_id);
    if (post == NULL)
    {
        printf("POST DENGAN ID [P%03d] TIDAK DITEMUKAN!\n", post_id);
        return;
    }

    if (loggedInUser->id == post->author_id)
    {
        printf("No no no, gabisa gitu dong! :3\n");
        return;
    }

    Vote *udahPernahVote = getVote(sv, post_id, POST);

    if (udahPernahVote == NULL)
    {
        addVote(sv, post_id, POST, DOWNVOTE, post->author_id);

        post->downvotes++;
        printf("BERHASIL DOWNVOTE PADA POST [P%03d]. \n", post_id);
    }
    else if (udahPernahVote->type == DOWNVOTE)
    {
        printf("ANDA SUDAH MEMBERIKAN DOWNVOTE PADA POST [P%03D].\n", post_id);
    }
    else
    {
        ubahVote(sv, POST, DOWNVOTE, post->author_id);
        post->upvotes--;
        post->downvotes++;
        printf("VOTE ANDA PADA POST [P%03d] BERHASIL DIUBAH MENJADI DOWNVOTE.\n", post_id);
    }
}

void command_undoVotePost(SistemVoting *sv, int post_id)
{

    Post *post = post_getById(postList, post_id);
    if (post == NULL)
    {
        printf("POST DENGAN ID [P%03d] TIDAK DITEMUKAN!\n", post_id);
        return;
    }

    Vote *udahPernahVote = getVote(sv, post_id, POST);

    if (udahPernahVote == NULL)
    {
        printf("ANDA BELUM MEMBERIKAN VOTE PADA POST [P%03d].\n", post_id);
        return;
    }

    if (udahPernahVote->type == UPVOTE)
    {
        post->upvotes--;
    }
    else
    {
        post->downvotes--;
    }

    removeVote(sv, post_id, POST, post->author_id);

    printf("VOTE ANDA PADA POST [P%03d] BERHASIL DIBATALKAN! \n", post_id);
}

void command_upVoteComment(SistemVoting *sv, int post_id, int comment_id)
{
    Post *post = post_getById(postList, post_id);
    if (post == NULL)
    {
        printf("POST DENGAN ID [P%03d] tidak ditemukan!\n", post_id);
        return;
    }

    Comment *comment = comment_getFromPost(post, comment_id);
    if (comment == NULL)
    {
        printf("KOMENTAR #%d di POST [P%03d] tidak ditemukan!\n", comment_id, post_id);
    }

    if (loggedInUser->id == comment->author_id)
    {
        printf("NO NO NO, gabisa gitu dong :3\n");
        return;
    }

    Vote *udahPernahVote = getVote(sv, comment_id, COMMENT);

    if (udahPernahVote == NULL)
    {
        addVote(sv, comment_id, COMMENT, UPVOTE, comment->author_id);

        comment->upvotes++;
        printf("ANDA BERHASIL MEMBERIKAN UPVOTE PADA KOMENTAR #%d di post [P%03d]. \n", comment_id, post_id);
    }
    else if (udahPernahVote->type == UPVOTE)
    {
        printf("ANDA SUDAH MEMBERIKAN UPVOTE PADA KOMENTAR #%d di post [P%03d].\n", comment_id, post_id);
    }
    else
    {
        ubahVote(sv, COMMENT, UPVOTE, comment->author_id);

        comment->upvotes++;
        comment->downvotes--;

        printf("VOTE ANDA PADA KOMENTAR #%d DI POST [P%03d] BERHASIL DIUBAH!.\n", comment_id, post_id);
    }
}

void command_downVoteComment(SistemVoting *sv, int post_id, int comment_id)
{
    Post *post = post_getById(postList, post_id);
    if (post == NULL)
    {
        printf("POST DENGAN ID [P%03d] tidak ditemukan!.\n", post_id);
        return;
    }
    Comment *comment = comment_getFromPost(post, comment_id); // mencari komen yang sesuai
    if (comment == NULL)
    {
        printf("COMMENT DI POST DENGAN ID [P%03d] TIDAK DITEMUKAN!\n", post_id);
        return;
    }

    Vote *udahPernahVote = getVote(sv, comment_id, COMMENT);

    if (udahPernahVote == NULL)
    {
        addVote(sv, comment_id, COMMENT, DOWNVOTE, comment->author_id);

        comment->downvotes++;
        printf("ANDA BERHASIL MEMBERIKAN DOWNVOTE PADA KOMENTAR #%d DI POST [P%03d]. \n", comment_id, post_id);
    }
    else if (udahPernahVote->type == DOWNVOTE)
    {
        printf("ANDA SUDAH MEMBERIKAN DOWNVOTE PADA KOMENTAR #%d DI POST [P%03d].\n", comment_id, post_id);
    }
    else
    {
        ubahVote(sv, COMMENT, DOWNVOTE, comment->author_id);

        comment->upvotes--;
        comment->downvotes++;

        printf("VOTE ANDA PADA KOMENTAR #%d DI POST [P%03d] BERHASIL DIUBAH!.\n", comment_id, post_id);
    }
}

void command_undoVoteComment(SistemVoting *sv, int post_id, int comment_id)
{
    Post *post = post_getById(postList, post_id);
    if (post == NULL)
    {
        printf("POST DENGAN ID [P%03d] TIDAK DITEMUKAN!\n", post_id);
        return;
    }
    Comment *comment = comment_getFromPost(post, comment_id);
    if (comment == NULL)
    {
        printf("KOMENTAR #%d TIDAK DITEMUKAN DI POST [P%03d].\n", comment_id, post_id);
        return;
    }

    Vote *udahPernahVote = getVote(sv, loggedInUser->id, COMMENT);

    if (udahPernahVote == NULL)
    {
        printf("ANDA BELUM MEMBERIKAN VOTE PADA KOMENTAR #%d di post [P%03d].\n", comment_id, post_id);
        return;
    }

    if (udahPernahVote->type == UPVOTE)
    {
        comment->upvotes--;
    }
    else
    {
        comment->downvotes--;
    }
    removeVote(sv, post_id, COMMENT, comment->author_id);

    printf("COMMENT DENGAN ID %03d DI POST [P%03d] BERHASIL DIBATALKAN! \n", comment_id, post_id);
}