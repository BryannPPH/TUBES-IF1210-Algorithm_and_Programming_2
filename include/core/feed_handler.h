#ifndef FEED_HANDLER_H
#define FEED_HANDLER_H

/**
 * @brief Menampilkan feed post dari user yang difollow.
 * @param mode "LATEST" untuk post terbaru dulu, "NEWEST" untuk post terlama dulu.
 * @param limit Jumlah maksimal post yang ditampilkan (0 = semua).
 */
void feed_handleShow(const char *mode, int limit);

#endif
