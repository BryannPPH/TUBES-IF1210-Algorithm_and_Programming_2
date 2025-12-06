#include "post_handler.h"

#include <stdio.h>
#include <stdlib.h>

#include "boolean.h"
#include "comment.h"
#include "post.h"
#include "subgroddit.h"
#include "time_stamp.h"
#include "user.h"

#include "auth_handler.h"

#include "cli_parser.h"
#include "color.h"
#include "string_utils.h"
#include "user_interface.h"

#define COMMENT_PREFIX_MAX 256

void comment_printRecursive(Comment *comment, const char *prefix, boolean isLast) {
    if (comment == NULL) {
        return;
    }

    const char *connector = isLast ? "╚" : "╠";
    const char *pad = isLast ? "    " : "║   ";

    char idLabel[4];
    snprintf(idLabel, sizeof(idLabel), "%d", comment->id);

    User *author = user_getById(userList, comment->author_id);

    char tsBuf[TIME_STAMP_LENGTH];
    timeStamp_toString(comment->created_at, tsBuf);

    printf(CYAN "%s%s══ " RESET BOLD "[%s] " YELLOW "%s\n" RESET, prefix, connector, idLabel, author->username);
    printf(WHITE "%s%s%s\n" RESET, prefix, pad, comment->content);
    printf("%s%s" GREY "📅 %s | " GREEN "↑ %d " RESET GREY "| " RED "↓ %d\n" RESET, prefix, pad, tsBuf, comment->upvotes, comment->downvotes);

    if (comment->replies == NULL || comment->replies->length == 0) {
        return;
    }

    char childPrefix[COMMENT_PREFIX_MAX];
    int written = snprintf(childPrefix, sizeof(childPrefix), "%s%s", prefix, pad);
    if (written < 0 || written >= COMMENT_PREFIX_MAX) {
        childPrefix[COMMENT_PREFIX_MAX - 1] = '\0';
    }

    Node *current = comment->replies->first;
    while (current != NULL) {
        Comment *reply = (Comment *)current->data;
        boolean childIsLast = (current->next == NULL);
        comment_printRecursive(reply, childPrefix, childIsLast);
        current = current->next;
    }
}

int parsePostId(const char *idToken) {
    if (idToken == NULL || str_length(idToken) < 4 || idToken[0] != 'P') {
        return -1;
    }

    int pid = 0;
    for (int i = 1; idToken[i] != '\0'; i++) {
        if (idToken[i] < '0' || idToken[i] > '9') {
            return -1;
        }
        pid = pid * 10 + (idToken[i] - '0');
    }

    return pid;
}

void post_handleCreate() {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu untuk membuat post!\n" RESET);
        return;
    }

    char buf[MAX_NAME_LENGTH];

    int newId = 0;
    for (int i = 0; i < POST_MAX_ID; i++) {
        if (postList[i] != NULL) newId = i;
    }
    newId++;

    if (newId <= 0 || newId >= POST_MAX_ID) {
        printf(RED "Kapasitas post penuh.\n" RESET);
        return;
    }

    printf(CYAN "Masukkan nama Subgroddit >> " RESET);
    cli_getInput(buf, sizeof(buf));

    Subgroddit *sg = subgroddit_getByName(buf);

    if (sg == NULL) {
        printf(RED "Subgroddit %s tidak ditemukan!\n" RESET, buf);
        printf(MAGENTA "Gunakan perintah CREATE_SUBGRODDIT untuk membuat Subgroddit baru.\n" RESET);
        return;
    }

    char title[TITLE_MAX_LENGTH];
    printf(CYAN "Masukkan judul post >> " RESET);
    cli_getInput(title, sizeof(title));
    str_trim(title);
    if (title[0] == '\0') {
        printf(RED "Judul tidak boleh kosong.\n" RESET);
        return;
    }

    char content[CONTENT_MAX_LENGTH];
    printf(CYAN "Masukkan konten post >> " RESET);
    cli_getInput(content, sizeof(content));
    str_trim(content);
    if (content[0] == '\0') {
        printf(RED "Konten tidak boleh kosong.\n" RESET);
        return;
    }

    TimeStamp ts = timeStamp_now();

    Post *p = post_create(newId, sg->id, loggedInUser->id, ts);
    if (p == NULL) {
        printf(RED "Gagal membuat post.\n" RESET);
        return;
    }

    post_addContent(p, title, content, 0, 0);
    post_addToSubgroddit(p);

    printf(GREEN "Post berhasil dibuat dengan ID: " BOLD "P%03d" RESET GREEN " di Subgroddit " BOLD "%s" RESET GREEN "!\n" RESET, newId, sg->name);
}

void post_handleView(const char *idToken) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login untuk melihat post!\n" RESET);
        return;
    }

    int pid = parsePostId(idToken);
    if (pid < 0 || pid >= POST_MAX_ID) {
        printf(RED "Format ID post invalid.\n" RESET);
        printf(MAGENTA "Gunakan format ID Pxxx, misal P001.\n" RESET);
        return;
    }

    Post *p = post_getById(pid);
    if (p == NULL) {
        printf(RED "Post dengan ID %s tidak ditemukan.\n" RESET, idToken);
        return;
    }

    Subgroddit *sg = subgroddit_getById(p->subgroddit_id);
    User *author = user_getById(userList, p->author_id);

    if (sg == NULL) {
        printf(RED "Terjadi kesalahan saat memuat Subgroddit.\n" RESET);
        return;
    }

    if (author == NULL) {
        printf(RED "Terjadi kesalahan saat memuat informasi author.\n" RESET);
        return;
    }

    char tsBuf[20];
    timeStamp_toString(p->created_at, tsBuf);

    printf(CYAN "════════════════════════════════════════════════════════════════════════════\n" RESET);
    printf(MAGENTA "SUBGRODDIT: " BOLD "%s\n" RESET, sg->name);
    printf(CYAN "────────────────────────────────────────────────────────────────────────────\n" RESET);
    printf(BOLD YELLOW "[P%03d] %s\n" RESET, p->id, p->title);
    printf(GREY "       oleh " BOLD "%s\n" RESET, author->username);
    printf(CYAN "────────────────────────────────────────────────────────────────────────────\n" RESET);
    printf(WHITE "%s\n" RESET, p->content);
    printf(CYAN "────────────────────────────────────────────────────────────────────────────\n" RESET);
    printf(GREY "%s | " GREEN "↑ %d " RESET GREY "| " RED "↓ %d\n" RESET, tsBuf, p->upvotes, p->downvotes);
    printf(CYAN "════════════════════════════════════════════════════════════════════════════\n" RESET);

    printf(BOLD "\nKOMENTAR\n" RESET);
    printf(CYAN "────────────────────────────────────────────────────────────────────────────\n" RESET);
    if (p->comments == NULL || p->comments->length == 0) {
        printf(GREY "(Belum ada komentar)\n" RESET);
        return;
    }

    Node *current = p->comments->first;
    while (current != NULL) {
        Comment *comment = (Comment *)current->data;
        boolean isLast = (current->next == NULL);
        comment_printRecursive(comment, "", isLast);
        current = current->next;
    }
}

void post_handleDelete(const char *idToken) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login untuk menghapus post!\n" RESET);
        return;
    }

    int pid = parsePostId(idToken);
    if (pid < 0 || pid >= POST_MAX_ID) {
        printf(RED "Format ID post invalid.\n" RESET);
        printf(MAGENTA "Gunakan format ID Pxxx, misal P001.\n" RESET);
        return;
    }

    Post *p = post_getById(pid);
    if (p == NULL) {
        printf(RED "Post dengan ID %s tidak ditemukan.\n" RESET, idToken);
        return;
    }

    if (p->author_id != loggedInUser->id) {
        printf(RED "Anda bukan pemilik post ini.\n" RESET);
        return;
    }

    printf(YELLOW "Yakin hapus [%s] \"%s\"?\n" RESET, idToken, p->title);
    printf(CYAN "(Y/N) >> " RESET);
    char ans[8];
    cli_getInput(ans, sizeof(ans));

    if (ans[0] == 'Y' || ans[0] == 'y') {
        post_delete(pid);
        printf(GREEN "Post %s berhasil dihapus.\n" RESET, idToken);
    } else {
        printf(CYAN "Penghapusan dibatalkan.\n" RESET);
    }
}

