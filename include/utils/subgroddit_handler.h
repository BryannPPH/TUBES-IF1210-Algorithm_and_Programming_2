#ifndef SUBGRODDIT_HANDLER_H
#define SUBGRODDIT_HANDLER_H

#include "cli_parser.h"
#include "subgroddit.h"
#include <stdio.h>
#include "linked_list.h"
#include "post.h"
#include "time_stamp.h"
#include "user.h"
#include "string_utils.h"

/**
 * @brief Menangani perintah CREATE_SUBGRODDIT <NAME>.
 */
void handleCreateSubgroddit(char *command);

/**
 * @brief Menangani perintah VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>.
 */
void handleViewSubgroddit(char *command);

#endif
