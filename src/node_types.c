#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/rule_engine.h"
#include "../include/data_input.h"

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