#ifndef POST_HANDLER_H
#define POST_HANDLER_H

/**
 * @brief Menangani perintah POST;
 */
void post_handleCreate();

/**
 * @brief Menampilkan detail post beserta semua komentar, diformat dalam bentuk tree.
 * @param idToken ID post dalam format string (mis. "P001").
 */
void post_handleView(const char *idToken);

/**
 * @brief Menghapus post tertentu bila pemanggil adalah pemiliknya.
 * @param idToken ID post target.
 */
void post_handleDelete(const char *idToken);

#endif