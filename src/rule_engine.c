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
 * @brief Create a ConditionalNode for if-then logic
 */
Node* create_conditional_node(const char* title, float x, float y,
                              ConditionalOperator operator,
                              int condition_node_id, int consequence_node_id,
                              PreferenceLevel level) {
    // Create base node
    Node* node = create_node(NODE_TYPE_CONDITION, title, x, y);
    if (!node) return NULL;

    // Allocate ConditionalNodeData
    ConditionalNodeData* data = malloc(sizeof(ConditionalNodeData));
    if (!data) {
        delete_node(node);
        return NULL;
    }

    data->operator = operator;
    data->condition_node_id = condition_node_id;
    data->consequence_node_id = consequence_node_id;
    data->level = level;

    node->data = data;
    return node;
}

/**
 * @brief Evaluate a PreferenceNode
 */
float evaluate_preference_node(Node* preference_node) {
    if (!preference_node || preference_node->type != NODE_TYPE_PREFERENCE) {
        return -1.0f; // Error
    }

    PreferenceNodeData* data = (PreferenceNodeData*)preference_node->data;
    if (!data) return -1.0f;

    // For now, return the weight as the preference score
    // In a real implementation, this would evaluate based on pref_type
    // and check against current schedule state
    return data->weight;
}

/**
 * @brief Translate rule nodes to CSP problem
 */
RuleTranslationResult* translate_rules_to_csp(void) {
    AppData* app_data = get_app_data();
    if (!app_data) return NULL;

    // Allocate result
    RuleTranslationResult* result = malloc(sizeof(RuleTranslationResult));
    if (!result) return NULL;

    result->csp = NULL;
    result->node_mapping = NULL;
    result->num_mappings = 0;
    result->error_message = NULL;

    // For now, create a basic CSP structure
    // In a full implementation, this would analyze all nodes and create appropriate variables and constraints

    result->csp = malloc(sizeof(CSPProblem));
    if (!result->csp) {
        free(result);
        return NULL;
    }

    // Initialize with placeholder values
    result->csp->variables = NULL;
    result->csp->num_variables = 0;
    result->csp->constraints = NULL;
    result->csp->num_constraints = 0;
    result->csp->adjacency_matrix = NULL;

    // Create node mapping (simple identity mapping for now)
    result->node_mapping = malloc(app_data->num_nodes * sizeof(int));
    if (!result->node_mapping) {
        free(result->csp);
        free(result);
        return NULL;
    }

    result->num_mappings = app_data->num_nodes;
    for (int i = 0; i < app_data->num_nodes; i++) {
        result->node_mapping[i] = app_data->nodes[i]->id;
    }

    return result;
}

/**
 * @brief Free a rule translation result
 */
void free_translation_result(RuleTranslationResult* result) {
    if (!result) return;

    if (result->csp) {
        // Free variables
        for (int i = 0; i < result->csp->num_variables; i++) {
            free(result->csp->variables[i].name);
            free(result->csp->variables[i].domain);
        }
        free(result->csp->variables);

        // Free constraints
        for (int i = 0; i < result->csp->num_constraints; i++) {
            free(result->csp->constraints[i].name);
            free(result->csp->constraints[i].variables);
            free(result->csp->constraints[i].parameters);
        }
        free(result->csp->constraints);

        // Free adjacency matrix
        if (result->csp->adjacency_matrix) {
            for (int i = 0; i < result->csp->num_variables; i++) {
                free(result->csp->adjacency_matrix[i]);
            }
            free(result->csp->adjacency_matrix);
        }

        free(result->csp);
    }

    free(result->node_mapping);
    free(result->error_message);
    free(result);
}

/**
 * @brief Analyze dependencies between rules
 */
int analyze_rule_dependencies(RuleTranslationResult* result) {
    if (!result || !result->csp) return -1;

    // For now, create a simple adjacency matrix
    // In a full implementation, this would analyze node connections

    int n = result->csp->num_variables;
    if (n == 0) return 0;

    result->csp->adjacency_matrix = malloc(n * sizeof(int*));
    if (!result->csp->adjacency_matrix) return -1;

    for (int i = 0; i < n; i++) {
        result->csp->adjacency_matrix[i] = calloc(n, sizeof(int));
        if (!result->csp->adjacency_matrix[i]) {
            // Free previously allocated
            for (int j = 0; j < i; j++) {
                free(result->csp->adjacency_matrix[j]);
            }
            free(result->csp->adjacency_matrix);
            result->csp->adjacency_matrix = NULL;
            return -1;
        }
    }

    // For now, assume no dependencies (identity matrix)
    // In a real implementation, this would analyze the node graph

    return 0;
}

/**
 * @brief Resolve conflicts between rules based on priority
 */
int resolve_rule_conflicts(RuleTranslationResult* result) {
    if (!result || !result->csp) return -1;

    // For now, sort constraints by priority
    // In a full implementation, this would detect and resolve conflicts

    for (int i = 0; i < result->csp->num_constraints - 1; i++) {
        for (int j = i + 1; j < result->csp->num_constraints; j++) {
            if (result->csp->constraints[i].priority < result->csp->constraints[j].priority) {
                // Swap
                CSPConstraint temp = result->csp->constraints[i];
                result->csp->constraints[i] = result->csp->constraints[j];
                result->csp->constraints[j] = temp;
            }
        }
    }

    return 0;
}

/**
 * @brief Evaluate a ConstraintNode
 */
PreferenceLevel evaluate_constraint_node(Node* constraint_node) {
    if (!constraint_node || constraint_node->type != NODE_TYPE_CONSTRAINT) {
        return -1; // Error
    }

    ConstraintNodeData* data = (ConstraintNodeData*)constraint_node->data;
    if (!data) return -1;

    // For now, return the preference level as a placeholder
    // In a real implementation, this would evaluate based on constraint_type
    // and check against current schedule state
    return data->level;
}

/**
 * @brief Evaluate if a match schedule satisfies a FrequencyNode
 */
PreferenceLevel evaluate_frequency_node(Node* freq_node, int team_id,
                                       time_t* match_dates, int num_matches,
                                       time_t proposed_date) {
    if (!freq_node || freq_node->type != NODE_TYPE_FREQUENCY) {
        return -1; // Error
    }

    FrequencyNodeData* data = (FrequencyNodeData*)freq_node->data;
    if (!data) return -1;

    // Check if constraint applies to this team
    if (data->team_id != 0 && data->team_id != team_id) {
        return PREFERENCE_ACCEPTABLE; // Constraint doesn't apply
    }

    switch (data->freq_type) {
        case FREQUENCY_MAX_PER_PERIOD: {
            // Count matches in the current period
            int matches_in_period = 0;
            time_t period_start = proposed_date - (data->period_days * 24 * 60 * 60);

            for (int i = 0; i < num_matches; i++) {
                if (match_dates[i] >= period_start && match_dates[i] <= proposed_date) {
                    matches_in_period++;
                }
            }

            if (matches_in_period >= data->max_matches) {
                return PREFERENCE_FORBIDDEN;
            } else if (matches_in_period + 1 == data->max_matches) {
                return PREFERENCE_AVOID;
            } else {
                return PREFERENCE_PREFERRED;
            }
        }

        case FREQUENCY_MIN_DAYS_BETWEEN: {
            // Check minimum days between matches
            for (int i = 0; i < num_matches; i++) {
                time_t diff = proposed_date - match_dates[i];
                int days_diff = abs((int)(diff / (24 * 60 * 60)));
                if (days_diff < data->min_days_between) {
                    return PREFERENCE_FORBIDDEN;
                }
            }
            return PREFERENCE_ACCEPTABLE;
        }

        case FREQUENCY_DISTRIBUTION: {
            // For distribution, we'd need more complex logic
            // For now, return acceptable
            return PREFERENCE_ACCEPTABLE;
        }

        default:
            return PREFERENCE_ACCEPTABLE;
    }
}

/**
 * @brief Evaluate if a date satisfies a DateRangeNode
 */
PreferenceLevel evaluate_date_range_node(Node* date_node, time_t date) {
    if (!date_node || date_node->type != NODE_TYPE_DATE_RANGE) {
        return -1; // Error
    }

    DateRangeNodeData* data = (DateRangeNodeData*)date_node->data;
    if (!data) return -1;

    // Check if date falls within the range
    int in_range = (date >= data->start_date && date <= data->end_date);

    // For recurring ranges, check if date matches the recurring pattern
    if (data->is_recurring && data->recurring_interval > 0) {
        // Calculate time difference from start date
        time_t diff = date - data->start_date;
        int days_diff = diff / (24 * 60 * 60); // Convert to days
        in_range = (days_diff % data->recurring_interval == 0);
    }

    // Determine satisfaction level based on range type
    switch (data->range_type) {
        case DATE_RANGE_AVAILABLE:
            return in_range ? PREFERENCE_ACCEPTABLE : PREFERENCE_FORBIDDEN;

        case DATE_RANGE_BLACKOUT:
            return in_range ? PREFERENCE_FORBIDDEN : PREFERENCE_ACCEPTABLE;

        case DATE_RANGE_PREFERRED:
            return in_range ? PREFERENCE_PREFERRED : PREFERENCE_AVOID;

        default:
            return PREFERENCE_ACCEPTABLE;
    }
}

/**
 * @brief Evaluate a ConditionalNode
 */
PreferenceLevel evaluate_conditional_node(Node* conditional_node) {
    if (!conditional_node || conditional_node->type != NODE_TYPE_CONDITION) {
        return -1; // Error
    }

    ConditionalNodeData* data = (ConditionalNodeData*)conditional_node->data;
    if (!data) return -1;

    // Find condition node
    Node* condition_node = find_node_by_id(data->condition_node_id);
    if (!condition_node) return -1;

    // For now, simple evaluation: if condition node exists and is not forbidden, consider condition true
    // This is a placeholder - in a real implementation, each node type would have its own evaluation logic
    int condition_satisfied = 1; // Assume true for now

    // Find consequence node
    Node* consequence_node = find_node_by_id(data->consequence_node_id);
    if (!consequence_node) return -1;

    // Apply conditional logic
    if (data->operator == CONDITION_IF) {
        if (condition_satisfied) {
            // Condition is true, so consequence should be satisfied
            return data->level;
        } else {
            // Condition is false, consequence doesn't apply
            return PREFERENCE_ACCEPTABLE;
        }
    } else if (data->operator == CONDITION_IF_NOT) {
        if (!condition_satisfied) {
            // Condition is false, so consequence should be satisfied
            return data->level;
        } else {
            // Condition is true, consequence doesn't apply
            return PREFERENCE_ACCEPTABLE;
        }
    }

    return PREFERENCE_ACCEPTABLE;
}

/**
 * @brief Evaluate if a venue assignment satisfies a VenueConstraintNode
 */
PreferenceLevel evaluate_venue_constraint(Node* venue_node, const char* venue_name, int is_home) {
    if (!venue_node || venue_node->type != NODE_TYPE_VENUE_CONSTRAINT || !venue_name) {
        return -1; // Error
    }

    VenueConstraintNodeData* data = (VenueConstraintNodeData*)venue_node->data;
    if (!data) return -1;

    // Check forbidden venues first
    for (int i = 0; i < data->num_forbidden_venues; i++) {
        if (strcmp(data->forbidden_venues[i], venue_name) == 0) {
            return PREFERENCE_FORBIDDEN;
        }
    }

    // Check preference type
    switch (data->pref_type) {
        case VENUE_HOME:
            if (is_home) {
                return PREFERENCE_PREFERRED;
            } else {
                return PREFERENCE_AVOID;
            }

        case VENUE_AWAY:
            if (!is_home) {
                return PREFERENCE_PREFERRED;
            } else {
                return PREFERENCE_AVOID;
            }

        case VENUE_NEUTRAL:
            return PREFERENCE_ACCEPTABLE;

        case VENUE_SPECIFIC:
            // Check if venue is in preferred list
            for (int i = 0; i < data->num_preferred_venues; i++) {
                if (strcmp(data->preferred_venues[i], venue_name) == 0) {
                    return PREFERENCE_PREFERRED;
                }
            }
            return PREFERENCE_AVOID;

        default:
            return PREFERENCE_ACCEPTABLE;
    }
}

/**
 * @brief Evaluate if a time slot satisfies a TimeConstraintNode
 */
PreferenceLevel evaluate_time_constraint(Node* time_node, int day_of_week, int start_time, int end_time) {
    if (!time_node || time_node->type != NODE_TYPE_TIME_CONSTRAINT) {
        return -1; // Error
    }

    TimeConstraintNodeData* data = (TimeConstraintNodeData*)time_node->data;
    if (!data) return -1;

    // Check blackout days first
    for (int i = 0; i < data->num_blackout_days; i++) {
        if (data->blackout_days[i] == day_of_week) {
            return PREFERENCE_FORBIDDEN;
        }
    }

    // Check if day is preferred
    int day_preferred = 0;
    for (int i = 0; i < data->num_preferred_days; i++) {
        if (data->preferred_days[i] == day_of_week) {
            day_preferred = 1;
            break;
        }
    }

    // Check if time slot is preferred
    int time_preferred = 0;
    for (int i = 0; i < data->num_preferred_slots; i++) {
        TimeSlot slot = data->preferred_slots[i];
        if (slot.day_of_week == day_of_week &&
            start_time >= slot.start_time && end_time <= slot.end_time) {
            time_preferred = 1;
            break;
        }
    }

    // Determine satisfaction level
    if (day_preferred && time_preferred) {
        return PREFERENCE_PREFERRED;
    } else if (day_preferred || time_preferred) {
        return PREFERENCE_ACCEPTABLE;
    } else if (data->num_preferred_days == 0 && data->num_preferred_slots == 0) {
        // No preferences specified, so acceptable
        return PREFERENCE_ACCEPTABLE;
    } else {
        return PREFERENCE_AVOID;
    }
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

/**
 * @brief Create a PreferenceNode for soft constraints and optimization goals
 */
Node* create_preference_node(const char* title, float x, float y,
                            PreferenceNodeType pref_type, int target_id,
                            const char* description, float weight,
                            void* parameters, PreferenceLevel level) {
    // Create base node
    Node* node = create_node(NODE_TYPE_PREFERENCE, title, x, y);
    if (!node) return NULL;

    // Allocate PreferenceNodeData
    PreferenceNodeData* data = malloc(sizeof(PreferenceNodeData));
    if (!data) {
        delete_node(node);
        return NULL;
    }

    data->pref_type = pref_type;
    data->target_id = target_id;
    data->weight = weight;
    data->level = level;

    // Copy description
    if (description) {
        data->description = malloc(strlen(description) + 1);
        if (!data->description) {
            free(data);
            delete_node(node);
            return NULL;
        }
        strcpy(data->description, description);
    } else {
        data->description = NULL;
    }

    // Copy parameters (shallow copy for now)
    data->parameters = parameters;

    node->data = data;
    return node;
}

/**
 * @brief Create a ConstraintNode for generic constraint representation
 */
Node* create_constraint_node(const char* title, float x, float y,
                            ConstraintNodeType constraint_type, int target_id,
                            const char* description, void* parameters,
                            int priority, PreferenceLevel level) {
    // Create base node
    Node* node = create_node(NODE_TYPE_CONSTRAINT, title, x, y);
    if (!node) return NULL;

    // Allocate ConstraintNodeData
    ConstraintNodeData* data = malloc(sizeof(ConstraintNodeData));
    if (!data) {
        delete_node(node);
        return NULL;
    }

    data->constraint_type = constraint_type;
    data->target_id = target_id;
    data->priority = priority;
    data->level = level;

    // Copy description
    if (description) {
        data->description = malloc(strlen(description) + 1);
        if (!data->description) {
            free(data);
            delete_node(node);
            return NULL;
        }
        strcpy(data->description, description);
    } else {
        data->description = NULL;
    }

    // Copy parameters (shallow copy for now)
    data->parameters = parameters;

    node->data = data;
    return node;
}

/**
 * @brief Create a FrequencyNode for defining frequency constraints
 */
Node* create_frequency_node(const char* title, float x, float y,
                           FrequencyType freq_type, int team_id,
                           int max_matches, int period_days, int min_days_between,
                           int* preferred_distribution, int num_distribution_periods,
                           PreferenceLevel level) {
    // Create base node
    Node* node = create_node(NODE_TYPE_FREQUENCY, title, x, y);
    if (!node) return NULL;

    // Allocate FrequencyNodeData
    FrequencyNodeData* data = malloc(sizeof(FrequencyNodeData));
    if (!data) {
        delete_node(node);
        return NULL;
    }

    data->freq_type = freq_type;
    data->team_id = team_id;
    data->max_matches = max_matches;
    data->period_days = period_days;
    data->min_days_between = min_days_between;
    data->level = level;

    // Copy preferred distribution
    if (preferred_distribution && num_distribution_periods > 0) {
        data->preferred_distribution = malloc(num_distribution_periods * sizeof(int));
        if (!data->preferred_distribution) {
            free(data);
            delete_node(node);
            return NULL;
        }
        memcpy(data->preferred_distribution, preferred_distribution, num_distribution_periods * sizeof(int));
        data->num_distribution_periods = num_distribution_periods;
    } else {
        data->preferred_distribution = NULL;
        data->num_distribution_periods = 0;
    }

    node->data = data;
    return node;
}

/**
 * @brief Create a DateRangeNode for defining date range constraints
 */
Node* create_date_range_node(const char* title, float x, float y,
                             DateRangeType range_type, time_t start_date, time_t end_date,
                             int is_recurring, int recurring_interval, PreferenceLevel level) {
    // Create base node
    Node* node = create_node(NODE_TYPE_DATE_RANGE, title, x, y);
    if (!node) return NULL;

    // Allocate DateRangeNodeData
    DateRangeNodeData* data = malloc(sizeof(DateRangeNodeData));
    if (!data) {
        delete_node(node);
        return NULL;
    }

    data->range_type = range_type;
    data->start_date = start_date;
    data->end_date = end_date;
    data->is_recurring = is_recurring;
    data->recurring_interval = recurring_interval;
    data->level = level;

    node->data = data;
    return node;
}

/**
 * @brief Create a VenueConstraintNode for defining venue-based constraints
 */
Node* create_venue_constraint_node(const char* title, float x, float y,
                                   int team_id, VenuePreferenceType pref_type,
                                   char** preferred_venues, int num_preferred_venues,
                                   char** forbidden_venues, int num_forbidden_venues,
                                   PreferenceLevel level) {
    // Create base node
    Node* node = create_node(NODE_TYPE_VENUE_CONSTRAINT, title, x, y);
    if (!node) return NULL;

    // Allocate VenueConstraintNodeData
    VenueConstraintNodeData* data = malloc(sizeof(VenueConstraintNodeData));
    if (!data) {
        delete_node(node);
        return NULL;
    }

    data->team_id = team_id;
    data->pref_type = pref_type;
    data->level = level;

    // Copy preferred venues
    if (preferred_venues && num_preferred_venues > 0) {
        data->preferred_venues = malloc(num_preferred_venues * sizeof(char*));
        if (!data->preferred_venues) {
            free(data);
            delete_node(node);
            return NULL;
        }
        for (int i = 0; i < num_preferred_venues; i++) {
            data->preferred_venues[i] = malloc(strlen(preferred_venues[i]) + 1);
            if (!data->preferred_venues[i]) {
                // Free previously allocated
                for (int j = 0; j < i; j++) {
                    free(data->preferred_venues[j]);
                }
                free(data->preferred_venues);
                free(data);
                delete_node(node);
                return NULL;
            }
            strcpy(data->preferred_venues[i], preferred_venues[i]);
        }
        data->num_preferred_venues = num_preferred_venues;
    } else {
        data->preferred_venues = NULL;
        data->num_preferred_venues = 0;
    }

    // Copy forbidden venues
    if (forbidden_venues && num_forbidden_venues > 0) {
        data->forbidden_venues = malloc(num_forbidden_venues * sizeof(char*));
        if (!data->forbidden_venues) {
            // Free preferred venues
            for (int i = 0; i < data->num_preferred_venues; i++) {
                free(data->preferred_venues[i]);
            }
            free(data->preferred_venues);
            free(data);
            delete_node(node);
            return NULL;
        }
        for (int i = 0; i < num_forbidden_venues; i++) {
            data->forbidden_venues[i] = malloc(strlen(forbidden_venues[i]) + 1);
            if (!data->forbidden_venues[i]) {
                // Free previously allocated
                for (int j = 0; j < i; j++) {
                    free(data->forbidden_venues[j]);
                }
                free(data->forbidden_venues);
                // Free preferred venues
                for (int j = 0; j < data->num_preferred_venues; j++) {
                    free(data->preferred_venues[j]);
                }
                free(data->preferred_venues);
                free(data);
                delete_node(node);
                return NULL;
            }
            strcpy(data->forbidden_venues[i], forbidden_venues[i]);
        }
        data->num_forbidden_venues = num_forbidden_venues;
    } else {
        data->forbidden_venues = NULL;
        data->num_forbidden_venues = 0;
    }

    node->data = data;
    return node;
}

/**
 * @brief Create a TimeConstraintNode for defining time-based constraints
 */
Node* create_time_constraint_node(const char* title, float x, float y,
                                  int* preferred_days, int num_preferred_days,
                                  TimeSlot* preferred_slots, int num_preferred_slots,
                                  int* blackout_days, int num_blackout_days,
                                  PreferenceLevel level) {
    // Create base node
    Node* node = create_node(NODE_TYPE_TIME_CONSTRAINT, title, x, y);
    if (!node) return NULL;

    // Allocate TimeConstraintNodeData
    TimeConstraintNodeData* data = malloc(sizeof(TimeConstraintNodeData));
    if (!data) {
        delete_node(node);
        return NULL;
    }

    data->level = level;

    // Copy preferred days
    if (preferred_days && num_preferred_days > 0) {
        data->preferred_days = malloc(num_preferred_days * sizeof(int));
        if (!data->preferred_days) {
            free(data);
            delete_node(node);
            return NULL;
        }
        memcpy(data->preferred_days, preferred_days, num_preferred_days * sizeof(int));
        data->num_preferred_days = num_preferred_days;
    } else {
        data->preferred_days = NULL;
        data->num_preferred_days = 0;
    }

    // Copy preferred slots
    if (preferred_slots && num_preferred_slots > 0) {
        data->preferred_slots = malloc(num_preferred_slots * sizeof(TimeSlot));
        if (!data->preferred_slots) {
            free(data->preferred_days);
            free(data);
            delete_node(node);
            return NULL;
        }
        memcpy(data->preferred_slots, preferred_slots, num_preferred_slots * sizeof(TimeSlot));
        data->num_preferred_slots = num_preferred_slots;
    } else {
        data->preferred_slots = NULL;
        data->num_preferred_slots = 0;
    }

    // Copy blackout days
    if (blackout_days && num_blackout_days > 0) {
        data->blackout_days = malloc(num_blackout_days * sizeof(int));
        if (!data->blackout_days) {
            free(data->preferred_days);
            free(data->preferred_slots);
            free(data);
            delete_node(node);
            return NULL;
        }
        memcpy(data->blackout_days, blackout_days, num_blackout_days * sizeof(int));
        data->num_blackout_days = num_blackout_days;
    } else {
        data->blackout_days = NULL;
        data->num_blackout_days = 0;
    }

    node->data = data;
    return node;
}