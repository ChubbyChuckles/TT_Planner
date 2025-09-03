#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/rule_engine.h"
#include "../include/data_input.h"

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