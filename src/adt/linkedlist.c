#include "linkedlist.h"

/* *** Manajemen Memori & Konstruktor *** */
Address newNode(ElType x) {
    Address p = (Address)malloc(sizeof(Node));
    if (p != NIL) {
        INFO(p) = x;
        NEXT(p) = NIL;
    }
    return p;
}

void CreateList(List *l) { *l = NIL; }

/* *** Pemeriksaan Kondisi List *** */
boolean isEmpty(List l) { return (l == NIL); }

boolean isOneElmt(List l) { return (!isEmpty(l) && NEXT(l) == NIL); }

/* *** Primitif Pemrosesan List *** */
ElType head(List l) { return INFO(l); }

List tail(List l) { return NEXT(l); }

List konso(ElType e, List l) {
    Address p = newNode(e);
    if (p == NIL)
        return l;
    NEXT(p) = l;
    return p;
}

List konsDot(List l, ElType e) {
    Address p = newNode(e);
    if (p == NIL)
        return l;
    if (isEmpty(l))
        return p;
    Address last = l;
    while (NEXT(last) != NIL) {
        last = NEXT(last);
    }
    NEXT(last) = p;
    return l;
}

/* *** Akses berbasis indeks *** */
ElType getElmt(List l, int idx) {
    int ctr = 0;
    Address p = l;
    while (p != NIL && ctr < idx) {
        ctr++;
        p = NEXT(p);
    }
    return INFO(p);
}

void setElmt(List *l, int idx, ElType val) {
    int ctr = 0;
    Address p = *l;
    while (p != NIL && ctr < idx) {
        ctr++;
        p = NEXT(p);
    }
    if (p != NIL) {
        INFO(p) = val;
    }
}

int indexOf(List l, ElType val) {
    int idx = 0;
    Address p = l;
    while (p != NIL) {
        if (INFO(p) == val) {
            return idx;
        }
        idx++;
        p = NEXT(p);
    }
    return IDX_UNDEF;
}

/* *** Operasi Penyisipan *** */
void insertFirst(List *l, ElType val) {
    Address p = newNode(val);
    if (p != NIL) {
        NEXT(p) = *l;
        *l = p;
    }
}

void insertLast(List *l, ElType val) {
    if (isEmpty(*l)) {
        insertFirst(l, val);
        return;
    }
    Address p = newNode(val);
    if (p == NIL)
        return;
    Address last = *l;
    while (NEXT(last) != NIL) {
        last = NEXT(last);
    }
    NEXT(last) = p;
}

void insertAt(List *l, ElType val, int idx) {
    if (idx == 0) {
        insertFirst(l, val);
        return;
    }
    Address p = newNode(val);
    if (p == NIL)
        return;
    Address prev = *l;
    int ctr = 0;
    while (prev != NIL && ctr < idx - 1) {
        ctr++;
        prev = NEXT(prev);
    }
    if (prev == NIL)
        return;
    NEXT(p) = NEXT(prev);
    NEXT(prev) = p;
}

/* *** Operasi Penghapusan *** */
void deleteFirst(List *l, ElType *val) {
    Address p = *l;
    *val = INFO(p);
    *l = NEXT(p);
    free(p);
}

void deleteLast(List *l, ElType *val) {
    Address curr = *l;
    Address prev = NIL;
    while (NEXT(curr) != NIL) {
        prev = curr;
        curr = NEXT(curr);
    }
    if (prev == NIL) {
        *l = NIL;
    } else {
        NEXT(prev) = NIL;
    }
    *val = INFO(curr);
    free(curr);
}

void deleteAt(List *l, int idx, ElType *val) {
    if (idx == 0) {
        deleteFirst(l, val);
        return;
    }
    Address prev = *l;
    int ctr = 0;
    while (prev != NIL && ctr < idx - 1) {
        ctr++;
        prev = NEXT(prev);
    }
    if (prev == NIL || NEXT(prev) == NIL)
        return;
    Address target = NEXT(prev);
    *val = INFO(target);
    NEXT(prev) = NEXT(target);
    free(target);
}

void deleteX(List *l, ElType x) {
    Address p;
    if (!isEmpty(*l)) {
        deleteX(&NEXT(*l), x);
        if (INFO(*l) == x) {
            p = *l;
            *l = NEXT(*l);
            free(p);
        }
    }
}

/* *** Operasi dan Fungsi Lain *** */
void displayList(List l) {
    Address p = l;
    printf("[");
    while (p != NIL) {
        printf("%d", INFO(p));
        if (NEXT(p) != NIL) {
            printf(",");
        }
        p = NEXT(p);
    }
    printf("]");
}

int length(List l) {
    int ctr = 0;
    Address p = l;
    while (p != NIL) {
        ctr++;
        p = NEXT(p);
    }
    return ctr;
}

boolean search(List l, ElType x) { return indexOf(l, x) != IDX_UNDEF; }

List copy(List l) {
    if (isEmpty(l))
        return NIL;
    return konso(head(l), copy(tail(l)));
}

void mCopy(List lin, List *lout) {
    if (isEmpty(lin)) {
        *lout = NIL;
        return;
    }
    List tmp;
    mCopy(tail(lin), &tmp);
    *lout = konso(head(lin), tmp);
}

List concat(List l1, List l2) {
    if (isEmpty(l1))
        return copy(l2);
    return konso(head(l1), concat(tail(l1), l2));
}

void mConcat(List l1, List l2, List *result) {
    if (isEmpty(l1)) {
        *result = copy(l2);
        return;
    }
    List tmp;
    mConcat(tail(l1), l2, &tmp);
    *result = konso(head(l1), tmp);
}