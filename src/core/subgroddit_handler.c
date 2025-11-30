#include "subgroddit_handler.h"

#include "mesin_kata.h"
#include "auth_handler.h"

boolean isSubgrodditFull(Subgroddit **subgrodditList) {
    return subgrodditList[MAX_SUB_ID - 1] != NULL;
}

int availableIdSubgroddit(Subgroddit **subgrodditList) {
    int i = 1;
    while (i < MAX_SUB_ID && subgrodditList[i] != NULL) {
        i++;
    }
    return i;
}

List *subgroddit_clonePosts(Subgroddit *subgroddit) {
    List *copy = list_create();
    if (copy == NULL || subgroddit == NULL || subgroddit->posts == NULL) {
        return copy;
    }

    Node *current = subgroddit->posts->first;
    while (current != NULL) {
        list_insertLast(copy, current->data);
        current = current->next;
    }

    return copy;
}

List *subgroddit_sortPostsByHot(Subgroddit *subgroddit, boolean ascending) {
    List *sorted = subgroddit_clonePosts(subgroddit);
    if (sorted == NULL) return NULL;

    // ascending (INCR) : skor rendah -> tinggi, descending (DECR) : skor tinggi -> rendah
    boolean descending = !ascending;
    list_sort(sorted, post_compareHotter, descending);

    return sorted;
}

List *subgroddit_sortPostsByNew(Subgroddit *subgroddit, boolean ascending) {
    List *sorted = subgroddit_clonePosts(subgroddit);
    if (sorted == NULL) return NULL;

    // ascending (INCR) : lama -> baru, descending (DECR) : baru -> lama
    boolean descending = ascending;
    list_sort(sorted, post_compareNewer, descending);

    return sorted;
}

void subgroddit_printPosts(List *sortedPosts, char *mode) {
    if (sortedPosts == NULL || sortedPosts->length == 0) {
        printf("Belum ada postingan di Subgroddit ini.\n");
        return;
    }

    boolean sortByHot = (mode != NULL && str_compare(mode, "HOT") == 0);

    int index = 1;
    Node *current = sortedPosts->first;
    while (current != NULL) {
        Post *p = (Post *)current->data;
        char postId[8];
        snprintf(postId, sizeof(postId), "P%03d", p->id);

        User *author = user_getById(userList, p->author_id);
        const char *authorName = author ? author->username : "Unknown";

        if (sortByHot) {
            printf("%d. [%s] %s (%d↑ / %d↓) - oleh %s\n", index, postId, p->title, p->upvotes, p->downvotes, authorName);
        } else {
            char ts[20];
            timeStamp_toString(p->created_at, ts);
            printf("%d. [%s] %s (%s) - oleh %s\n", index, postId, p->title, ts, authorName);
        }

        index++;
        current = current->next;
    }
}

boolean validateViewArgs(char *name, char *mode, char *order) {
    if (str_compare(mode, "HOT") != 0 && str_compare(mode, "NEW") != 0) {
        printf("Mode %s tidak dikenali!\nGunakan HOT atau NEW sebagai mode yang valid.\n", mode);
        return false;
    }

    if (str_compare(order, "INCR") != 0 && str_compare(order, "DECR") != 0) {
        printf("Order %s tidak dikenali!\nGunakan INCR atau DECR sebagai mode yang valid.\n", order);
        return false;
    }

    Subgroddit *hit = subgroddit_getByName(subgrodditList, name);
    if (hit == NULL) {
        printf("Subgroddit %s belum ditemukan!\nGunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n", name);
        return false;
    }

    return true;
}

void subgroddit_view(Subgroddit **subgrodditList, char *name, char *mode, char *order) {
    if (name == NULL || mode == NULL || order == NULL) return;

    Subgroddit *target = subgroddit_getByName(subgrodditList, name);
    if (target == NULL) {
        printf("Subgroddit %s belum ditemukan!\n", name);
        printf("Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n");
        return;
    }

    boolean sortByHot = (str_compare(mode, "HOT") == 0);

    boolean orderIncr;
    if (str_compare(order, "INCR") == 0) {
        orderIncr = true;
    } else if (str_compare(order, "DECR") == 0) {
        orderIncr = false;
    } else {
        printf("Order %s tidak dikenali!\n", order);
        printf("Gunakan INCR atau DECR sebagai mode yang valid.\n");
        return;
    }

    List *sortedPosts = sortByHot ? subgroddit_sortPostsByHot(target, orderIncr) : subgroddit_sortPostsByNew(target, orderIncr);
    if (sortedPosts == NULL) {
        printf("Terjadi kesalahan saat memproses Subgroddit.\n");
        return;
    }

    const char *separator = "═════════════════════════════════════════";
    const char *icon = sortByHot ? "🔥" : "🕓";
    const char *orderSymbol = orderIncr ? "↑" : "↓";

    printf("%s\n", separator);
    printf("%s  Subgroddit: %s (sorted by %s %s)\n", icon, target->name, mode, orderSymbol);
    printf("%s\n", separator);

    subgroddit_printPosts(sortedPosts, mode);

    printf("%s\n\n", separator);
    printf("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");

    list_delete(sortedPosts);
}

void createSubgrodditByName(char *name) {
    if (isSubgrodditFull(subgrodditList)) {
        printf("Mohon maaf, database Subgroddit sudah penuh\n");
        return;
    }

    if (str_length(name) < 3 || name[0] != 'r' || name[1] != '/') {
        printf("Nama Subgroddit harus diawali dengan \"r/\"!\n");
        return;
    }

    if (!subgroddit_nameAvailable(subgrodditList, name)) {
        printf("Subgroddit %s sudah ada!\nGunakan nama lain untuk Subgroddit baru\n", name);
        return;
    }

    int id = availableIdSubgroddit(subgrodditList);
    subgroddit_create(subgrodditList, id, name);
    printf("Subgroddit %s berhasil dibuat!\n", name);
    printf("Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n");
}

/* ------------ Public handlers ------------ */

void handleCreateSubgroddit(char *command) {
    if (command == NULL) return;

    if (loggedInUser == NULL) {
        printf("Kamu harus login terlebih dahulu untuk membuat Subgroddit!\n");
        return;
    }

    char name[MAX_INPUT] = {0};
    cli_getKata(command, 1, name);
    createSubgrodditByName(name);
}

void handleViewSubgroddit(char *command) {
    if (command == NULL) return;

    if (loggedInUser == NULL) {
        printf("Kamu harus login terlebih dahulu untuk membuat Subgroddit!\n");
        return;
    }

    char name[MAX_INPUT] = {0};
    char mode[MAX_INPUT] = {0};
    char order[MAX_INPUT] = {0};
    cli_getKata(command, 1, name);
    cli_getKata(command, 2, mode);
    cli_getKata(command, 3, order);

    if (name[0] == '\0' || mode[0] == '\0' || order[0] == '\0') {
        printf("Format VIEW_SUBGRODDIT tidak valid!\n");
        printf("Gunakan: VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>\n");
        return;
    }

    if (!validateViewArgs(name, mode, order)) return;

    subgroddit_view(subgrodditList, name, mode, order);
}
