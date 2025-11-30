#include "comment_handler.h"


static boolean parsePostId(const char *token, int *postId) {
    if (token == NULL || token[0] == '\0') return false;
    if (token[0] != 'P' && token[0] != 'p') return false;

    int value = 0;
    for (int i = 1; token[i] != '\0'; i++) {
        char ch = token[i];
        if (ch < '0' || ch > '9') return false;
        value = value * 10 + (ch - '0');
    }

    *postId = value;
    return true;
}

static boolean parseInt(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') return false;

    char *endptr;
    long parsed = strtol(text, &endptr, 10);
    if (*endptr != '\0') return false;

    *value = (int)parsed;
    return true;
}

static void updateMaxIdFromList(List *list, int *maxId) {
    Node *current = (list != NULL) ? list->first : NULL;
    while (current != NULL) {
        Comment *c = (Comment *)current->data;
        if (c->id > *maxId) *maxId = c->id;
        updateMaxIdFromList(c->replies, maxId);
        current = current->next;
    }
}

static int nextCommentId() {
    int maxId = 0;
    for (int i = 0; i < POST_MAX_ID; i++) {
        Post *p = postList[i];
        if (p != NULL) {
            updateMaxIdFromList(p->comments, &maxId);
        }
    }
    return maxId + 1;
}

static List *getParentList(Comment *comment) {
    if (comment == NULL) return NULL;

    if (comment->parent_comment_id == -1) {
        Post *parentPost = (Post *)comment->parent;
        if (parentPost == NULL) {
            parentPost = post_getById(postList, comment->post_id);
        }
        return parentPost ? parentPost->comments : NULL;
    }

    Comment *parentComment = (Comment *)comment->parent;
    if (parentComment == NULL) {
        Post *post = post_getById(postList, comment->post_id);
        if (post != NULL) {
            parentComment = comment_getFromPost(post, comment->parent_comment_id);
        }
    }
    return parentComment ? parentComment->replies : NULL;
}

static void detachComment(Comment *comment) {
    List *parentList = getParentList(comment);
    if (parentList == NULL) return;

    Node *current = parentList->first;
    while (current != NULL) {
        if (current->data == comment) {
            if (current->prev) current->prev->next = current->next;
            else parentList->first = current->next;

            if (current->next) current->next->prev = current->prev;
            else parentList->last = current->prev;

            node_delete(current);
            parentList->length--;
            return;
        }
        current = current->next;
    }
}

void handleComment(char *command, int commandLength) {
    if (loggedInUser == NULL) {
        printf("Anda belum login, silakan login terlebih dahulu.\n");
        return;
    }

    if (commandLength != 3) {
        printf("Format COMMENT tidak valid!\n");
        printf("Gunakan: COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char postIdToken[16] = {0};
    char parentIdToken[16] = {0};
    cli_getKata(command, 1, postIdToken);
    cli_getKata(command, 2, parentIdToken);

    int postId = 0;
    if (!parsePostId(postIdToken, &postId)) {
        printf("ID post tidak valid.\n");
        return;
    }

    Post *post = post_getById(postList, postId);
    if (post == NULL) {
        printf("Post P%03d tidak ditemukan.\n", postId);
        return;
    }

    int parentId = -1;
    if (!parseInt(parentIdToken, &parentId)) {
        printf("ID komentar tidak valid.\n");
        return;
    }

    Comment *parentComment = NULL;
    if (parentId != -1) {
        parentComment = comment_getFromPost(post, parentId);
        if (parentComment == NULL) {
            printf("Komentar #%d tidak ditemukan pada post P%03d.\n", parentId, postId);
            return;
        }
    }

    char content[COMMENT_MAX_LENGTH];
    printf("Masukkan isi komentar: ");
    cli_getInput(content, COMMENT_MAX_LENGTH);
    if (str_length(content) == 0) {
        printf("Komentar tidak boleh kosong.\n");
        return;
    }

    int newId = nextCommentId();
    Comment *newComment = comment_create(newId, postId, loggedInUser->id, parentId, timeStamp_now());
    if (newComment == NULL) {
        printf("Gagal membuat komentar baru.\n");
        return;
    }

    comment_addContent(newComment, content, 0, 0);
    if (parentComment != NULL) {
        comment_addToParent(newComment, parentComment);
    } else {
        comment_addToParent(newComment, post);
    }

    if (parentId == -1) {
        printf("Komentar berhasil ditambahkan ke post P%03d.\n", postId);
    } else {
        printf("Balasan berhasil ditambahkan ke komentar #%d.\n", parentId);
    }
}

void handleDeleteComment(char *command, int commandLength) {
    if (loggedInUser == NULL) {
        printf("Anda belum login, silakan login terlebih dahulu.\n");
        return;
    }

    if (commandLength != 3) {
        printf("Format DELETE_COMMENT tidak valid!\n");
        printf("Gunakan: DELETE_COMMENT <POST_ID> <COMMENT_ID>\n");
        return;
    }

    char postIdToken[16] = {0};
    char commentIdToken[16] = {0};
    cli_getKata(command, 1, postIdToken);
    cli_getKata(command, 2, commentIdToken);

    int postId = 0;
    if (!parsePostId(postIdToken, &postId)) {
        printf("ID post tidak valid.\n");
        return;
    }

    Post *post = post_getById(postList, postId);
    if (post == NULL) {
        printf("Post P%03d tidak ditemukan.\n", postId);
        return;
    }

    int commentId = 0;
    if (!parseInt(commentIdToken, &commentId)) {
        printf("ID komentar tidak valid.\n");
        return;
    }

    Comment *target = comment_getFromPost(post, commentId);
    if (target == NULL) {
        printf("Komentar #%d tidak ditemukan pada post P%03d.\n", commentId, postId);
        return;
    }

    if (target->author_id != loggedInUser->id) {
        printf("Anda hanya dapat menghapus komentar milik Anda sendiri.\n");
        return;
    }

    detachComment(target);
    comment_delete(target);

    printf("Komentar #%d dan semua reply di bawahnya berhasil dihapus.\n", commentId);
}
