
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "boolean.h"
#include <stdio.h>
#include <stdlib.h>

#define NIL NULL
#define IDX_UNDEF (-1)

typedef int ElType;
typedef struct node *Address;
typedef struct node {
    ElType info;
    Address next;
} Node;

typedef Address List;

#define INFO(p) (p)->info
#define NEXT(p) (p)->next
#define FIRST(l) (l)

/* *** Manajemen Memori & Konstruktor *** */
Address newNode(ElType x);
void CreateList(List *l);

/* *** Pemeriksaan Kondisi List *** */
boolean isEmpty(List l);
boolean isOneElmt(List l);

/* *** Primitif Pemrosesan List *** */
ElType head(List l);
List tail(List l);
List konso(ElType e, List l);
List konsDot(List l, ElType e);

/* *** Akses berbasis indeks *** */
ElType getElmt(List l, int idx);
void setElmt(List *l, int idx, ElType val);
int indexOf(List l, ElType val);

/* *** Operasi Penyisipan *** */
void insertFirst(List *l, ElType val);
void insertLast(List *l, ElType val);
void insertAt(List *l, ElType val, int idx);

/* *** Operasi Penghapusan *** */
void deleteFirst(List *l, ElType *val);
void deleteLast(List *l, ElType *val);
void deleteAt(List *l, int idx, ElType *val);
void deleteX(List *l, ElType x);

/* *** Operasi dan Fungsi Lain *** */
void displayList(List l);
int length(List l);
boolean search(List l, ElType x);
List copy(List l);
void mCopy(List lin, List *lout);
List concat(List l1, List l2);
void mConcat(List l1, List l2, List *result);

#endif