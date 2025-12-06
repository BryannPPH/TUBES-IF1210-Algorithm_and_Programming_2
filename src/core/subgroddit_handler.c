#include "subgroddit_handler.h"

#include <stdio.h>

#include "boolean.h"
#include "linked_list.h"
#include "post.h"
#include "subgroddit.h"
#include "time_stamp.h"
#include "user.h"

#include "auth_handler.h"

#include "color.h"
#include "string_utils.h"
#include "user_interface.h"

// Helper
List *subgroddit_sortPostsByHot(Subgroddit *subgroddit, boolean ascending) {
    if (subgroddit == NULL || subgroddit->posts == NULL) return NULL;

    // ascending (INCR) : skor rendah -> tinggi, descending (DECR) : skor tinggi -> rendah
    boolean descending = !ascending;
    list_sort(subgroddit->posts, post_compareHotter, descending);

    return subgroddit->posts;
}

// Helper
List *subgroddit_sortPostsByNew(Subgroddit *subgroddit, boolean ascending) {
    if (subgroddit == NULL || subgroddit->posts == NULL) return NULL;

    // ascending (INCR) : lama -> baru, descending (DECR) : baru -> lama
    boolean descending = ascending;
    list_sort(subgroddit->posts, post_compareNewer, descending);

    return subgroddit->posts;
}

// Helper
void subgroddit_printPosts(List *sortedPosts) {
    if (sortedPosts == NULL || sortedPosts->length == 0) {
        printf(YELLOW "Belum ada postingan di Subgroddit ini.\n" RESET);
        return;
    }

    int index = 1;
    Node *current = sortedPosts->first;
    while (current != NULL) {
        Post *p = (Post *)current->data;
        char postId[8];
        snprintf(postId, sizeof(postId), "P%03d", p->id);

        User *author = user_getById(userList, p->author_id);

        char ts[20];
        timeStamp_toString(p->created_at, ts);

        printf(WHITE "%02d. " BOLD YELLOW "[%d] " RESET WHITE "%s\n" RESET, index, p->id, p->title);
        printf(GREY "    oleh " BOLD "%s" RESET GREY " | 📅 %s | " GREEN "↑ %d " RESET GREY "| " RED "↓ %d\n" RESET, 
               author->username, ts, p->upvotes, p->downvotes);
        index++;
        current = current->next;
    }
}

Subgroddit *validateViewArgs(char *name, char *mode, char *order) {
    if (str_compare(mode, "HOT") != 0 && str_compare(mode, "NEW") != 0) {
        printf(RED "Mode %s tidak dikenali!\n" RESET, mode);
        printf(MAGENTA "Gunakan HOT atau NEW sebagai mode yang valid.\n" RESET);
        return NULL;
    }

    if (str_compare(order, "INCR") != 0 && str_compare(order, "DECR") != 0) {
        printf(RED "Order %s tidak dikenali!\n" RESET, order);
        printf(MAGENTA "Gunakan INCR atau DECR sebagai mode yang valid.\n" RESET);
        return NULL;
    }

    Subgroddit *hit = subgroddit_getByName(name);
    if (hit == NULL) {
        printf(RED "Subgroddit %s tidak ditemukan!\n" RESET, name);
        printf(MAGENTA "Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n" RESET);
        return NULL;
    }

    return hit;
}

void subgroddit_handleView(char *name, char *mode, char *order) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu untuk melihat Subgroddit!\n" RESET);
        return;
    }

    if (name == NULL || mode == NULL || order == NULL) return;

    Subgroddit *target = validateViewArgs(name, mode, order);
    if (target == NULL) return;

    boolean sortByHot = (str_compare(mode, "HOT") == 0);
    boolean orderIncr = (str_compare(order, "INCR") == 0);

    List *sortedPosts = NULL;
    if (sortByHot) {
        sortedPosts = subgroddit_sortPostsByHot(target, orderIncr);
    } else {
        sortedPosts = subgroddit_sortPostsByNew(target, orderIncr);
    }

    const char *icon = sortByHot ? "🔥" : "🕓";
    const char *orderSymbol = orderIncr ? "↑" : "↓";

    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);
    printf(BOLD "SUBGRODDIT: " MAGENTA "%s" RESET GREY " | Sorted " CYAN "%s %s %s\n" RESET, target->name, mode, icon, orderSymbol);
    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);

    subgroddit_printPosts(sortedPosts);

    printf(CYAN "══════════════════════════════════════════════════════════\n" RESET);
    if (sortedPosts != NULL && sortedPosts->length > 0) {
        printf(MAGENTA "Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n" RESET);
    }
}

void subgroddit_handleCreate(char *name) {
    if (loggedInUser == NULL) {
        printf(RED "Anda harus login terlebih dahulu untuk membuat Subgroddit!\n" RESET);
        return;
    }

    if (subgroddit_isFull()) {
        printf(RED "Mohon maaf, database Subgroddit sudah penuh.\n" RESET);
        return;
    }

    if (str_length(name) < 3 || name[0] != 'r' || name[1] != '/') {
        printf(RED "Nama Subgroddit harus diawali dengan \"r/\"!\n" RESET);
        return;
    }

    if (!subgroddit_nameAvailable(name)) {
        printf(RED "Subgroddit %s sudah ada!\n" RESET, name);
        printf(MAGENTA "Gunakan nama lain untuk Subgroddit baru.\n" RESET);
        return;
    }

    int id = subgroddit_availableId();
    subgroddit_create(id, name);
    printf(GREEN  "Subgroddit " BOLD "%s" RESET GREEN " berhasil dibuat!\n" RESET, name);
    printf(MAGENTA "Gunakan perintah POST untuk membuat postingan di Subgroddit ini.\n" RESET);
}