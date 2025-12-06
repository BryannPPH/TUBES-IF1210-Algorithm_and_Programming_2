#ifndef RECOMMENDATION_HANDLER_H
#define RECOMMENDATION_HANDLER_H

#include "user.h"
#include "linked_list.h"

#define MAX_BFS_DEPTH 3
#define MAX_RECOMMENDATIONS 10

/**
 * @brief Struktur untuk kandidat rekomendasi
 */
typedef struct {
    User *user;
    int mutualCount;  // Jumlah mutual connections
} RecommendationCandidate;

/**
 * @brief Node untuk BFS queue
 */
typedef struct {
    int userId;  // Changed from User* to int
    int depth;
} BFSNode;

/**
 * @brief Handler untuk menampilkan rekomendasi following
 */
void recommendation_handleFriendRecommendation();

/**
 * @brief Mencari kandidat rekomendasi menggunakan BFS
 * @param startUser User yang jadi starting point
 * @param maxDepth Kedalaman maksimum BFS
 * @return List* berisi RecommendationCandidate*
 */
List *recommendation_findCandidates(User *startUser, int maxDepth);

/**
 * @brief Sort kandidat berdasarkan mutual count (descending)
 * @param candidates List kandidat
 */
void recommendation_sortByMutual(List *candidates);

#endif
