#ifndef SUBGRODDIT_HANDLER_H
#define SUBGRODDIT_HANDLER_H

/**
 * @brief Menangani perintah CREATE_SUBGRODDIT <NAME>.
 * @param name Nama Subgroddit yang akan dibuat.
 */
void subgroddit_handleCreate(char *name);

/**
 * @brief Menangani perintah VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>.
 * @param name Nama Subgroddit yang akan dilihat.
 * @param mode Mode penyortiran post: "HOT" atau "NEW".
 * @param order Urutan penyortiran: "INCR" atau "DECR".
 */
void subgroddit_handleView(char *name, char* mode, char *order);

#endif
