#include <stdio.h>
#include <stdlib.h>
#include "csvParser.h"
#include "mesinKarakter.h"

void parseUserCSV(const char *filename, User *userList[]) {
    startCharacter(filename);
    setCSVMode(true);

    /* Skip header */
    startWord();         
    advanceWord();       
    advanceWord();       
    advanceWord();       
    advanceWord();
    advanceWord();

    while (!EOP)
    {
        char idbuf[10];
        copyWordToString(currentWord, idbuf, sizeof(idbuf));

        int id = 0;
        for (int i = 4; idbuf[i] != '\0'; i++)
            id = id * 10 + (idbuf[i] - '0');

        advanceWord();

        char username[USERNAME_MAX_LENGTH];
        copyWordToString(currentWord, username, USERNAME_MAX_LENGTH);
        advanceWord();

        char password[PASSWORD_MAX_LENGTH];
        copyWordToString(currentWord, password, PASSWORD_MAX_LENGTH);
        advanceWord();

        int karma = wordToInt(currentWord);
        advanceWord();

        char tsbuf[25];
        copyWordToString(currentWord, tsbuf, sizeof(tsbuf));
        TimeStamp ts = timeStamp_fromString(tsbuf);

        if (id >= 0 && id < MAX_USER_ID) {
            user_create(userList, id, username, password, ts, karma);
        }
        printf("AMAN %s\n", username);
        startWord();
    }
    printf("CLOSE FILE\n");
    // fclose(pita);
    printf("FILE CLOSED\n");
}

void parsePostCSV(const char *filename, Post *postList[]) {
    startCharacter(filename);
    setCSVMode(true);

    // Skip header
    startWord(); 
    advanceWord(); 
    advanceWord(); 
    advanceWord(); 
    advanceWord(); 
    advanceWord();
    advanceWord();
    advanceWord();
    advanceWord();

    while (!EOP) {
        char post_id_buf[10];
        copyWordToString(currentWord, post_id_buf, sizeof(post_id_buf));
        int post_id = 0;
        for (int i = 1; post_id_buf[i] != '\0'; i++)
            post_id = post_id * 10 + (post_id_buf[i] - '0');
        advanceWord();

        char subgroddit_id_buf[10];
        copyWordToString(currentWord, subgroddit_id_buf, sizeof(subgroddit_id_buf));
        int subgroddit_id = 0;
        for (int i = 1; subgroddit_id_buf[i] != '\0'; i++)
            subgroddit_id = subgroddit_id * 10 + (subgroddit_id_buf[i] - '0');
        advanceWord();

        char author_id_buf[10];
        copyWordToString(currentWord, author_id_buf, sizeof(author_id_buf));
        int author_id = 0;
        for (int i = 4; author_id_buf[i] != '\0'; i++)
            author_id = author_id * 10 + (author_id_buf[i] - '0');
        advanceWord();

        char title[TITLE_MAX_LENGTH];
        copyWordToString(currentWord, title, TITLE_MAX_LENGTH);
        advanceWord();

        char content[CONTENT_MAX_LENGTH];
        copyWordToString(currentWord, content, CONTENT_MAX_LENGTH);
        advanceWord();

        char tsbuf[25];
        copyWordToString(currentWord, tsbuf, sizeof(tsbuf));
        TimeStamp ts = timeStamp_fromString(tsbuf);
        advanceWord();

        int upvotes = wordToInt(currentWord);
        advanceWord();

        int downvotes = wordToInt(currentWord);

        if (post_id >= 0 && post_id < POST_MAX_ID) {
            Post *p = post_create(postList, post_id, subgroddit_id, author_id, ts);
            post_addContent(p, title, content, upvotes, downvotes);

            Subgroddit *sg = subgroddit_getById(subgrodditList, subgroddit_id);
            if (sg != NULL) {
                list_insertLast(sg->posts, p);
            }
                }
        printf("AMAN %s\n", post_id_buf);
        startWord();
    }
}

void parseCommentCSV(const char *filename, Post *postList[]) {
    startCharacter(filename);
    setCSVMode(true);

    // Skip header
    startWord(); 
    advanceWord(); 
    advanceWord();
    advanceWord(); 
    advanceWord(); 
    advanceWord(); 
    advanceWord();
    advanceWord();

    while (!EOP) {
        int comment_id = wordToInt(currentWord);
        advanceWord();

        char post_id_buf[10];
        copyWordToString(currentWord, post_id_buf, sizeof(post_id_buf));
        int post_id = 0;
        for (int i = 1; post_id_buf[i] != '\0'; i++)
            post_id = post_id * 10 + (post_id_buf[i] - '0');
        advanceWord();

        char author_id_buf[10];
        copyWordToString(currentWord, author_id_buf, sizeof(author_id_buf));
        int author_id = 0;
        for (int i = 4; author_id_buf[i] != '\0'; i++)
            author_id = author_id * 10 + (author_id_buf[i] - '0');
        advanceWord();

        int parent_comment_id = wordToInt(currentWord);
        advanceWord();

        char content[COMMENT_MAX_LENGTH];
        copyWordToString(currentWord, content, COMMENT_MAX_LENGTH);
        advanceWord();

        int upvotes = wordToInt(currentWord);
        advanceWord();

        int downvotes = wordToInt(currentWord);

        // Buat comment dan masukkan ke post terkait
        Post *parentPost = post_getById(postList, post_id);
        if (parentPost != NULL) {
            Comment *c = comment_create(comment_id, post_id, author_id, parent_comment_id, parentPost->created_at);
            printf("Created comment ID %d for post ID %d\n", comment_id, post_id);
            comment_addContent(c, content, upvotes, downvotes);
            printf("Added content to comment ID %d\n", comment_id);

            if (parent_comment_id == -1) {
                printf("Parent comment location: %p (post)\n", (void*)parentPost);
                comment_addToParent(c, parentPost);
            } else {
                printf("Parent comment location: %p (comment)\n", (void*)parentPost);
                Comment *parentComment = comment_getFromPost(parentPost, parent_comment_id);
                printf("Found parent comment ID %d for comment ID %d\n", parent_comment_id, comment_id);
                if (parentComment != NULL) {
                    comment_addToParent(c, parentComment);
                    printf("Added comment ID %d to parent comment ID %d\n", comment_id, parent_comment_id);
                } 
            }
        }
        printf("AMAN %s\n", post_id_buf);
        startWord();
    }
}

void parseVotingCSV(const char *filename, Post *postList[]) {
    startCharacter(filename);
    setCSVMode(true);

    // Skip header
    startWord(); 
    advanceWord(); 
    advanceWord(); 
    advanceWord();
    advanceWord();

    while (!EOP) {
        char user_id_buf[10];
        copyWordToString(currentWord, user_id_buf, sizeof(user_id_buf));
        int user_id = 0;
        for (int i = 4; user_id_buf[i] != '\0'; i++)
            user_id = user_id * 10 + (user_id_buf[i] - '0');
        advanceWord();

        char target_type_buf[10];
        copyWordToString(currentWord, target_type_buf, sizeof(target_type_buf));
        VoteTarget target = (str_compare(target_type_buf, "POST") == 0) ? POST : COMMENT;
        advanceWord();

        char target_id_buf[10];
        copyWordToString(currentWord, target_id_buf, sizeof(target_id_buf));
        int target_id = 0;
        if (target == POST) {
            for (int i = 1; target_id_buf[i] != '\0'; i++)
                target_id = target_id * 10 + (target_id_buf[i] - '0');
        } else {
            int i = 0;
            while (target_id_buf[i] >= '0' && target_id_buf[i] <= '9') {
                target_id = target_id * 10 + (target_id_buf[i] - '0');
                i++;
            }
        }
        advanceWord();

        char vote_type_buf[10];
        copyWordToString(currentWord, vote_type_buf, sizeof(vote_type_buf));
        VoteType type = (str_compare(vote_type_buf, "UPVOTE") == 0) ? UPVOTE : DOWNVOTE;


        if (target == POST) {
            Post *p = post_getById(postList, target_id);
            if (p == NULL) {
                printf("WARNING: Post ID %d not found for vote\n", target_id);
            } else {
                post_addVote(p, user_id, type);
            }
        } else if (target == COMMENT) {
            int found = 0;
            for (int i = 0; i < POST_MAX_ID; i++) {
                Post *p = postList[i];
                if (p != NULL) {
                    Comment *c = comment_getFromPost(p, target_id);
                    if (c != NULL) {
                        comment_addVote(c, user_id, type);
                        found = 1;
                        break;
                    }
                }
            }
            if (!found) {
                printf("WARNING: Comment ID %d not found for vote\n", target_id);
            }
        }
        printf("AMAN %s\n", vote_type_buf);
        startWord();
    }
}

void parseSocialCSV(const char *filename, Social *social) {
    startCharacter(filename);
    setCSVMode(true);

    // Skip header
    startWord(); // user_id
    advanceWord();
    advanceWord();

    while (!EOP) {
        char user_id_buf[16];
        copyWordToString(currentWord, user_id_buf, sizeof(user_id_buf));
        int user_id = 0;
        for (int i = 4; user_id_buf[i] != '\0'; i++)
            user_id = user_id * 10 + (user_id_buf[i] - '0');
        advanceWord();

        char following_id_buf[16];
        copyWordToString(currentWord, following_id_buf, sizeof(following_id_buf));
        int following_id = 0;
        for (int i = 4; following_id_buf[i] != '\0'; i++)
            following_id = following_id * 10 + (following_id_buf[i] - '0');

        // Tambahkan hubungan sosial
        social_follow(social, user_id, following_id);
        printf("AMAN %s\n", following_id_buf);
        startWord();
    }
}

void parseSubgrodditCSV(const char *filename, Subgroddit *subgrodditList[]) {
    printf("MULAI PARSE SUBGRODDIT\n");
    startCharacter(filename);
    printf("SET CSV MODE\n");
    setCSVMode(true);

    // Skip header
    startWord();
    advanceWord(); 
    advanceWord();

    while (!EOP) {
        char sub_id_buf[10];
        copyWordToString(currentWord, sub_id_buf, sizeof(sub_id_buf));
        int sub_id = 0;
        for (int i = 1; sub_id_buf[i] != '\0'; i++)
            sub_id = sub_id * 10 + (sub_id_buf[i] - '0');
        advanceWord();

        char name[MAX_NAME_LENGTH];
        copyWordToString(currentWord, name, MAX_NAME_LENGTH);

        if (sub_id >= 0 && sub_id < MAX_SUB_ID) {
            subgroddit_create(subgrodditList, sub_id, name);
        }

        printf("AMAN %s\n", name);
        startWord();
    }
}