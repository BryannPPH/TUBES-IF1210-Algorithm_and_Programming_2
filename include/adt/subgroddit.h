#ifndef SUBGRODDIT_H
#define SUBGRODDIT_H

#define MAX_NAME_LENGTH 256
#define MAX_SUB_ID 1000

#include "linked_list.h"
#include "boolean.h"

typedef struct Subgroddit {
    int id;
    char name[MAX_NAME_LENGTH];
    List *posts;
} Subgroddit;

/**
 * @brief Array of pointers ke objek Subgroddit.
 * Konsepnya subgrodditList[id] -> Subgroddit dengan id sesuai indexnya.
 * 
 * Kalau ga ada, `subgrodditList[id] == NULL`
 */
extern Subgroddit *subgrodditList[MAX_SUB_ID];

/**
 * @brief Membuat objek Subgroddit baru dengan id dan nama tertentu.
 * @param id Nilai id unik yang akan diberikan ke Subgroddit baru.
 * @param name Nama Subgroddit yang akan diikat pada objek baru.
 * @return Pointer ke Subgroddit yang berhasil dibuat, atau `NULL` jika gagal.
 */
Subgroddit *subgroddit_create(int id, char *name);


/**
 * @brief Mengecek apakah sebuah nama Subgroddit masih tersedia.
 * @param name Nama yang akan dicek ketersediaannya.
 * @return true jika nama belum digunakan, false jika nama sudah terdaftar.
 */
boolean subgroddit_nameAvailable(char *name);

/**
 * @brief Mengembalikan id terkecil yang belum terpakai oleh Subgroddit manapun.
 * @return Nilai id yang tersedia, atau MAX_SUB_ID jika seluruh id sudah terpakai.
 */
int subgroddit_availableId();


/**
 * @brief Mengecek apakah jumlah Subgroddit telah mencapai kapasitas maksimum.
 * @return true jika seluruh slot Subgroddit telah terisi, false jika masih ada ruang.
 */
boolean subgroddit_isFull();

 
/**
 * @brief Mendapatkan Subgroddit berdasarkan nama.
 * @param name Nama Subgroddit yang ingin dicari.
 * @return Pointer ke Subgroddit yang sesuai, atau `NULL` jika tidak ditemukan.
 */
Subgroddit *subgroddit_getByName(char *name);

/**
 * @brief Mendapatkan Subgroddit berdasarkan id.
 * @param id Nilai id yang ingin dicari.
 * @return Pointer ke Subgroddit dengan id tersebut, atau `NULL` jika tidak ditemukan.
 */
Subgroddit *subgroddit_getById(int id);

/**
 * @brief Menghapus Subgroddit dari memori dan membersihkan slot di subgrodditList.
 * @param subgroddit_id ID Subgroddit yang ingin dihapus.
 */
void subgroddit_delete(int subgroddit_id);

#endif