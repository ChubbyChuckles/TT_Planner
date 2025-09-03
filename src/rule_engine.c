#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/rule_engine.h"
#include "../include/data_input.h"

// Static variable to track next node ID
static int next_node_id = 1;

/**
 * @brief Create a new node
 */
Node* create_node(NodeType type, const char* title, float x, float y) {
    Node* node = malloc(sizeof(Node));
    if (!node) return NULL;

    node->id = next_node_id++;
    node->type = type;
    node->x = x;
    node->y = y;
    node->title = malloc(strlen(title) + 1);
    if (!node->title) {
        free(node);
        return NULL;
    }
    strcpy(node->title, title);
    node->data = NULL;
    node->inputs = NULL;
    node->num_inputs = 0;
    node->outputs = NULL;
    node->num_outputs = 0;

    // Add to global app data
    AppData* app_data = get_app_data();
    if (app_data) {
        app_data->nodes = realloc(app_data->nodes, (app_data->num_nodes + 1) * sizeof(Node*));
        if (!app_data->nodes) {
            free(node->title);
            free(node);
            return NULL;
        }
        app_data->nodes[app_data->num_nodes] = node;
        app_data->num_nodes++;
    }

    return node;
}

/**
 * @brief Delete a node and free its memory
 */
void delete_node(Node* node) {
    if (!node) return;

    // Remove from global app data
    AppData* app_data = get_app_data();
    if (app_data) {
        for (int i = 0; i < app_data->num_nodes; i++) {
            if (app_data->nodes[i] == node) {
                // Shift remaining nodes
                for (int j = i; j < app_data->num_nodes - 1; j++) {
                    app_data->nodes[j] = app_data->nodes[j + 1];
                }
                app_data->num_nodes--;
                break;
            }
        }
    }

    // Free connections
    for (int i = 0; i < node->num_inputs; i++) {
        free(node->inputs[i].label);
    }
    free(node->inputs);

    for (int i = 0; i < node->num_outputs; i++) {
        free(node->outputs[i].label);
    }
    free(node->outputs);

    // Free title and data
    free(node->title);
    free(node->data);
    free(node);
}

/**
 * @brief Add an input connection to a node
 */
int add_node_input(Node* node, int from_node_id, const char* label) {
    if (!node) return -1;

    // Check if connection already exists
    for (int i = 0; i < node->num_inputs; i++) {
        if (node->inputs[i].from_node_id == from_node_id) {
            return -1; // Already connected
        }
    }

    // Reallocate inputs array
    node->inputs = realloc(node->inputs, (node->num_inputs + 1) * sizeof(Connection));
    if (!node->inputs) return -1;

    node->inputs[node->num_inputs].from_node_id = from_node_id;
    node->inputs[node->num_inputs].to_node_id = node->id;
    node->inputs[node->num_inputs].label = malloc(strlen(label) + 1);
    if (!node->inputs[node->num_inputs].label) return -1;
    strcpy(node->inputs[node->num_inputs].label, label);

    node->num_inputs++;
    return 0;
}

/**
 * @brief Add an output connection from a node
 */
int add_node_output(Node* node, int to_node_id, const char* label) {
    if (!node) return -1;

    // Check if connection already exists
    for (int i = 0; i < node->num_outputs; i++) {
        if (node->outputs[i].to_node_id == to_node_id) {
            return -1; // Already connected
        }
    }

    // Find target node
    Node* target_node = find_node_by_id(to_node_id);
    if (!target_node) return -1; // Target node doesn't exist

    // Reallocate outputs array
    node->outputs = realloc(node->outputs, (node->num_outputs + 1) * sizeof(Connection));
    if (!node->outputs) return -1;

    node->outputs[node->num_outputs].from_node_id = node->id;
    node->outputs[node->num_outputs].to_node_id = to_node_id;
    node->outputs[node->num_outputs].label = malloc(strlen(label) + 1);
    if (!node->outputs[node->num_outputs].label) return -1;
    strcpy(node->outputs[node->num_outputs].label, label);

    node->num_outputs++;

    // Add corresponding input to target node
    return add_node_input(target_node, node->id, label);
}

/**
 * @brief Remove an input connection from a node
 */
int remove_node_input(Node* node, int from_node_id) {
    if (!node) return -1;

    for (int i = 0; i < node->num_inputs; i++) {
        if (node->inputs[i].from_node_id == from_node_id) {
            // Free label
            free(node->inputs[i].label);

            // Shift remaining connections
            for (int j = i; j < node->num_inputs - 1; j++) {
                node->inputs[j] = node->inputs[j + 1];
            }
            node->num_inputs--;

            // Reallocate if needed
            if (node->num_inputs > 0) {
                node->inputs = realloc(node->inputs, node->num_inputs * sizeof(Connection));
            } else {
                free(node->inputs);
                node->inputs = NULL;
            }
            return 0;
        }
    }
    return -1; // Connection not found
}

/**
 * @brief Remove an output connection from a node
 */
int remove_node_output(Node* node, int to_node_id) {
    if (!node) return -1;

    for (int i = 0; i < node->num_outputs; i++) {
        if (node->outputs[i].to_node_id == to_node_id) {
            // Find target node and remove corresponding input
            Node* target_node = find_node_by_id(to_node_id);
            if (target_node) {
                remove_node_input(target_node, node->id);
            }

            // Free label
            free(node->outputs[i].label);

            // Shift remaining connections
            for (int j = i; j < node->num_outputs - 1; j++) {
                node->outputs[j] = node->outputs[j + 1];
            }
            node->num_outputs--;

            // Reallocate if needed
            if (node->num_outputs > 0) {
                node->outputs = realloc(node->outputs, node->num_outputs * sizeof(Connection));
            } else {
                free(node->outputs);
                node->outputs = NULL;
            }
            return 0;
        }
    }
    return -1; // Connection not found
}

/**
 * @brief Find a node by ID
 */
Node* find_node_by_id(int node_id) {
    AppData* app_data = get_app_data();
    if (!app_data) return NULL;

    for (int i = 0; i < app_data->num_nodes; i++) {
        if (app_data->nodes[i]->id == node_id) {
            return app_data->nodes[i];
        }
    }
    return NULL;
}

/**
 * @brief Validate node connections
 */
int validate_node_connections(Node* node) {
    if (!node) return -1;

    // Check that all connected nodes exist
    for (int i = 0; i < node->num_inputs; i++) {
        if (!find_node_by_id(node->inputs[i].from_node_id)) {
            return -1; // Input node doesn't exist
        }
    }

    for (int i = 0; i < node->num_outputs; i++) {
        if (!find_node_by_id(node->outputs[i].to_node_id)) {
            return -1; // Output node doesn't exist
        }
    }

    return 0;
}

/**
 * @brief Create a TeamNode for selecting teams
 */
Node* create_team_node(const char* title, float x, float y,
                      TeamSelectionType selection_type,
                      int* team_ids, int num_team_ids,
                      int division_id, int club_id) {
    // Create base node
    Node* node = create_node(NODE_TYPE_TEAM, title, x, y);
    if (!node) return NULL;

    // Allocate TeamNodeData
    TeamNodeData* data = malloc(sizeof(TeamNodeData));
    if (!data) {
        delete_node(node);
        return NULL;
    }

    data->selection_type = selection_type;
    data->division_id = division_id;
    data->club_id = club_id;

    // Copy team IDs if provided
    if (selection_type == TEAM_SELECT_SPECIFIC && team_ids && num_team_ids > 0) {
        data->team_ids = malloc(num_team_ids * sizeof(int));
        if (!data->team_ids) {
            free(data);
            delete_node(node);
            return NULL;
        }
        memcpy(data->team_ids, team_ids, num_team_ids * sizeof(int));
        data->num_team_ids = num_team_ids;
    } else {
        data->team_ids = NULL;
        data->num_team_ids = 0;
    }

    node->data = data;
    return node;
}

/**
 * @brief Get teams selected by a TeamNode
 */
int get_selected_teams(Node* team_node, int* selected_teams, int max_teams) {
    if (!team_node || team_node->type != NODE_TYPE_TEAM || !selected_teams) {
        return -1;
    }

    TeamNodeData* data = (TeamNodeData*)team_node->data;
    if (!data) return -1;

    AppData* app_data = get_app_data();
    if (!app_data) return -1;

    int count = 0;

    switch (data->selection_type) {
        case TEAM_SELECT_ALL:
            // Select all teams
            for (int i = 0; i < app_data->num_clubs && count < max_teams; i++) {
                Club* club = app_data->clubs[i];
                for (int j = 0; j < club->num_teams && count < max_teams; j++) {
                    selected_teams[count++] = club->teams[j]->id;
                }
            }
            break;

        case TEAM_SELECT_SPECIFIC:
            // Select specific teams
            for (int i = 0; i < data->num_team_ids && count < max_teams; i++) {
                // Verify team exists
                int found = 0;
                for (int j = 0; j < app_data->num_clubs && !found; j++) {
                    Club* club = app_data->clubs[j];
                    for (int k = 0; k < club->num_teams && !found; k++) {
                        if (club->teams[k]->id == data->team_ids[i]) {
                            selected_teams[count++] = data->team_ids[i];
                            found = 1;
                        }
                    }
                }
            }
            break;

        case TEAM_SELECT_DIVISION:
            // Select teams in division
            for (int i = 0; i < app_data->num_divisions && count < max_teams; i++) {
                Division* division = app_data->divisions[i];
                if (division->id == data->division_id) {
                    for (int j = 0; j < division->num_teams && count < max_teams; j++) {
                        selected_teams[count++] = division->teams[j]->id;
                    }
                    break;
                }
            }
            break;

        case TEAM_SELECT_CLUB:
            // Select teams in club
            for (int i = 0; i < app_data->num_clubs && count < max_teams; i++) {
                Club* club = app_data->clubs[i];
                if (club->id == data->club_id) {
                    for (int j = 0; j < club->num_teams && count < max_teams; j++) {
                        selected_teams[count++] = club->teams[j]->id;
                    }
                    break;
                }
            }
            break;

        default:
            return -1;
    }

    return count;
}