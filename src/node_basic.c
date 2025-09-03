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

    // Free type-specific data
    if (node->data) {
        switch (node->type) {
            case NODE_TYPE_TEAM: {
                TeamNodeData* team_data = (TeamNodeData*)node->data;
                free(team_data->team_ids);
                break;
            }
            case NODE_TYPE_TIME_CONSTRAINT: {
                TimeConstraintNodeData* time_data = (TimeConstraintNodeData*)node->data;
                free(time_data->preferred_days);
                free(time_data->preferred_slots);
                free(time_data->blackout_days);
                break;
            }
            case NODE_TYPE_VENUE_CONSTRAINT: {
                VenueConstraintNodeData* venue_data = (VenueConstraintNodeData*)node->data;
                for (int i = 0; i < venue_data->num_preferred_venues; i++) {
                    free(venue_data->preferred_venues[i]);
                }
                free(venue_data->preferred_venues);
                for (int i = 0; i < venue_data->num_forbidden_venues; i++) {
                    free(venue_data->forbidden_venues[i]);
                }
                free(venue_data->forbidden_venues);
                break;
            }
            case NODE_TYPE_CONDITION: {
                // ConditionalNodeData has no dynamic memory
                break;
            }
            case NODE_TYPE_DATE_RANGE: {
                // DateRangeNodeData has no dynamic memory
                break;
            }
            case NODE_TYPE_FREQUENCY: {
                FrequencyNodeData* freq_data = (FrequencyNodeData*)node->data;
                free(freq_data->preferred_distribution);
                break;
            }
            case NODE_TYPE_CONSTRAINT: {
                ConstraintNodeData* constraint_data = (ConstraintNodeData*)node->data;
                free(constraint_data->description);
                free(constraint_data->parameters);
                break;
            }
            case NODE_TYPE_PREFERENCE: {
                PreferenceNodeData* pref_data = (PreferenceNodeData*)node->data;
                free(pref_data->description);
                free(pref_data->parameters);
                break;
            }
            // Add other types as needed
            default:
                break;
        }
        free(node->data);
    }

    // Free title
    free(node->title);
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