#ifndef SOCIAL_HANDLER_H
#define SOCIAL_HANDLER_H

/**
 * @brief Menangani perintah FOLLOW <username>.
 */
void social_handleFollow(char *username);

/**
 * @brief Menangani perintah UNFOLLOW <username>.
 */
void social_handleUnfollow(char *username);

/**
 * @brief Menangani perintah FOLLOWERS <username>.
 */
void social_handleViewFollowers(char *username);

/**
 * @brief Menangani perintah FOLLOWING <username>.
 */
void social_handleViewFollowing(char *username);

#endif