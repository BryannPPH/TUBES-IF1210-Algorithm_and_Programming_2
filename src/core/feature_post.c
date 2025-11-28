#include "../core/feature_post.h"

#include <stdio.h>
#include <stdlib.h>

#include "app.h"
#include "time_stamp.h"
#include "post.h"
#include "subgroddit.h"
#include "cliParser.h"
#include "user.h"
#include "string_utils.h"

// global list (sudah ada deklarasinya di header masing-masing)
extern Post *postList[];
extern Subgroddit *subgrodditList[];
extern User *userList[];

extern User *currentUser;

// hanya fungsi tanpa header yang perlu di-extern
extern void printCommentRecursive(Comment *c, int indent);

int parsePostId(const char *idStr) {
    if (idStr == NULL) return -1;
    if (idStr[0] != 'P' && idStr[0] != 'p') return -1;

    int id = 0;
    for (int i = 1; idStr[i] != '\0'; i++) {
        if (idStr[i] < '0' || idStr[i] > '9') return -1;
        id = id * 10 + (idStr[i] - '0');
    }
    if (id <= 0 || id >= POST_MAX_ID) return -1;
    return id;
}

void command_post() {
    if (currentUser == NULL) {
        printf("Anda harus login untuk membuat post!\n");
        return;
    }

    char buf[MAX_NAME_LENGTH];

    printf("Masukkan nama Subgroddit:\n>> ");
    getInput(buf, sizeof(buf));

    if (buf[0] == '\0') {
        printf("Input Subgroddit kosong.\n");
        return;
    }

    Subgroddit *sg = subgroddit_getByName(subgrodditList, buf);
    if (sg == NULL) {
        printf("Subgroddit %s belum ditemukan!\n", buf);
        return;
    }

    char title[TITLE_MAX_LENGTH];
    printf("Masukkan judul post:\n>> ");
    getInput(title, sizeof(title));

    if (title[0] == '\0') {
        printf("Judul tidak boleh kosong.\n");
        return;
    }

    char content[CONTENT_MAX_LENGTH];
    printf("Masukkan konten post:\n>> ");
    getInput(content, sizeof(content));

    if (content[0] == '\0') {
        printf("Konten tidak boleh kosong.\n");
        return;
    }

    // cari id kosong berikutnya
    int newId = 0;
    for (int i = 0; i < POST_MAX_ID; i++) {
        if (postList[i] != NULL) newId = i;
    }
    newId++;

    if (newId <= 0 || newId >= POST_MAX_ID) {
        printf("Kapasitas post penuh.\n");
        return;
    }

    TimeStamp ts = timeStamp_now();

    Post *p = post_create(postList, newId, sg->id, currentUser->id, ts);
    if (p == NULL) {
        printf("Gagal membuat post.\n");
        return;
    }

    post_addContent(p, title, content, 0, 0);
    post_addToSubgroddit(p, subgrodditList);

    printf("Post berhasil dibuat dengan ID: P%03d di Subgroddit %s!\n", newId, sg->name);
}

void command_view_post(const char *idToken) {
    if (idToken == NULL) {
        printf("VIEW_POST butuh argumen.\n");
        return;
    }

    int pid = parsePostId(idToken);
    if (pid < 0) {
        printf("Format ID post invalid.\n");
        return;
    }

    Post *p = post_getById(postList, pid);
    if (p == NULL) {
        printf("Post %s tidak ditemukan.\n", idToken);
        return;
    }

    Subgroddit *sg = subgroddit_getById(subgrodditList, p->subgroddit_id);
    User *author = user_getById(userList, p->author_id);

    char tsBuf[32];
    timeStamp_toString(p->created_at, tsBuf);

    printf("═══════════════════════════════════════\n");
    printf("[%s] %s\n", sg ? sg->name : "unknown", p->title);
    printf("oleh: %s (%s)\n", author ? author->username : "unknown", tsBuf);
    printf("═══════════════════════════════════════\n");
    printf("%s\n", p->content);
    printf("↑ %d ↓ %d\n", p->upvotes, p->downvotes);

    printf("Komentar:\n");
    Node *cnode = p->comments ? p->comments->first : NULL;
    while (cnode) {
        printCommentRecursive((Comment *)cnode->data, 0);
        cnode = cnode->next;
    }
}

void command_delete_post(const char *idToken) {
    if (currentUser == NULL) {
        printf("Anda harus login.\n");
        return;
    }
    if (idToken == NULL) {
        printf("DELETE_POST butuh argumen.\n");
        return;
    }

    int pid = parsePostId(idToken);
    if (pid < 0) {
        printf("Format ID post invalid.\n");
        return;
    }

    Post *p = post_getById(postList, pid);
    if (p == NULL) {
        printf("Post %s tidak ditemukan.\n", idToken);
        return;
    }

    if (p->author_id != currentUser->id) {
        printf("Anda tidak berhak menghapus post ini.\n");
        return;
    }

    printf("Yakin hapus [%s] \"%s\"? (Y/N)\n>> ", idToken, p->title);
    char ans[8];
    getInput(ans, sizeof(ans));

    if (ans[0] == 'Y' || ans[0] == 'y') {
        post_delete(postList, pid);
        printf("Post %s berhasil dihapus.\n", idToken);
    } else {
        printf("Dibatalkan.\n");
    }
}
