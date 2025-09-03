#ifndef RULE_ENGINE_H
#define RULE_ENGINE_H

#include <stdio.h>
#include <stdlib.h>
#include "data_structures.h"

/**
 * @brief Create a new node
 *
 * @param type Node type
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @return Node* Pointer to created node, NULL on failure
 */
Node* create_node(NodeType type, const char* title, float x, float y);

/**
 * @brief Delete a node and free its memory
 *
 * @param node Node to delete
 */
void delete_node(Node* node);

/**
 * @brief Add an input connection to a node
 *
 * @param node Target node
 * @param from_node_id Source node ID
 * @param label Connection label
 * @return int 0 on success, -1 on failure
 */
int add_node_input(Node* node, int from_node_id, const char* label);

/**
 * @brief Add an output connection from a node
 *
 * @param node Source node
 * @param to_node_id Target node ID
 * @param label Connection label
 * @return int 0 on success, -1 on failure
 */
int add_node_output(Node* node, int to_node_id, const char* label);

/**
 * @brief Remove an input connection from a node
 *
 * @param node Target node
 * @param from_node_id Source node ID to remove
 * @return int 0 on success, -1 on failure
 */
int remove_node_input(Node* node, int from_node_id);

/**
 * @brief Remove an output connection from a node
 *
 * @param node Source node
 * @param to_node_id Target node ID to remove
 * @return int 0 on success, -1 on failure
 */
int remove_node_output(Node* node, int to_node_id);

/**
 * @brief Find a node by ID
 *
 * @param node_id Node ID to find
 * @return Node* Pointer to node, NULL if not found
 */
Node* find_node_by_id(int node_id);

/**
 * @brief Validate node connections
 *
 * @param node Node to validate
 * @return int 0 if valid, -1 if invalid
 */
int validate_node_connections(Node* node);

/**
 * @brief Create a TeamNode for selecting teams
 *
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @param selection_type How teams are selected
 * @param team_ids Array of team IDs (for SPECIFIC, can be NULL)
 * @param num_team_ids Number of team IDs
 * @param division_id Division ID (for DIVISION)
 * @param club_id Club ID (for CLUB)
 * @return Node* Created TeamNode, NULL on failure
 */
Node* create_team_node(const char* title, float x, float y,
                      TeamSelectionType selection_type,
                      int* team_ids, int num_team_ids,
                      int division_id, int club_id);

/**
 * @brief Get teams selected by a TeamNode
 *
 * @param team_node The TeamNode
 * @param selected_teams Output array for selected team IDs
 * @param max_teams Maximum number of teams to return
 * @return int Number of selected teams, -1 on error
 */
int get_selected_teams(Node* team_node, int* selected_teams, int max_teams);

#endif /* RULE_ENGINE_H */