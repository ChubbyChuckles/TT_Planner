#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/scheduler.h"
#include "../include/data_input.h"
#include "../include/rule_engine.h"

/**
 * @brief Generate round-robin match schedule
 */
Match** generate_round_robin_schedule(Team** teams, int num_teams, int rounds) {
    if (!teams || num_teams < 2 || rounds < 1) return NULL;

    // Calculate total matches: each team plays every other team 'rounds' times
    int matches_per_round = num_teams * (num_teams - 1) / 2;
    int total_matches = matches_per_round * rounds;

    Match** matches = malloc(total_matches * sizeof(Match*));
    if (!matches) return NULL;

    int match_index = 0;

    // Generate matches for each round
    for (int round = 0; round < rounds; round++) {
        // Simple round-robin algorithm
        for (int i = 0; i < num_teams; i++) {
            for (int j = i + 1; j < num_teams; j++) {
                Match* match = malloc(sizeof(Match));
                if (!match) {
                    // Free previously allocated matches
                    for (int k = 0; k < match_index; k++) {
                        free(matches[k]->venue);
                        free(matches[k]);
                    }
                    free(matches);
                    return NULL;
                }

                match->date = 0; // To be assigned later
                match->time = 0; // To be assigned later
                match->home_team_id = teams[i]->id;
                match->away_team_id = teams[j]->id;
                match->venue = NULL; // To be assigned later

                matches[match_index++] = match;
            }
        }
    }

    return matches;
}

/**
 * @brief Assign time slots to matches
 */
int assign_time_slots(Match** matches, int num_matches,
                     TimeSlot* available_slots, int num_slots) {
    if (!matches || !available_slots || num_slots == 0) return -1;

    // Simple assignment: assign slots in order
    for (int i = 0; i < num_matches && i < num_slots; i++) {
        matches[i]->time = available_slots[i % num_slots].start_time;
    }

    return 0;
}

/**
 * @brief Assign venues to matches
 */
int assign_venues(Match** matches, int num_matches,
                 char** venues, int num_venues) {
    if (!matches || !venues || num_venues == 0) return -1;

    // Simple assignment: assign venues in order
    for (int i = 0; i < num_matches; i++) {
        int venue_index = i % num_venues;
        matches[i]->venue = malloc(strlen(venues[venue_index]) + 1);
        if (!matches[i]->venue) return -1;
        strcpy(matches[i]->venue, venues[venue_index]);
    }

    return 0;
}

/**
 * @brief Solve constraint satisfaction problem for scheduling
 */
int solve_csp(CSPProblem* csp) {
    if (!csp) return -1;

    // For now, implement a simple backtracking solver
    return backtracking_search(csp, 0);
}

/**
 * @brief Check if current assignment satisfies all constraints
 */
int check_constraints_satisfied(CSPProblem* csp) {
    if (!csp) return -1;

    // For now, assume all constraints are satisfied
    // In a real implementation, this would check each constraint
    return 1;
}

/**
 * @brief Apply constraint propagation to reduce domains
 */
int apply_constraint_propagation(CSPProblem* csp) {
    if (!csp) return -1;

    // For now, no propagation implemented
    // In a real implementation, this would reduce variable domains
    return 0;
}

/**
 * @brief Backtracking search with heuristics
 */
int backtracking_search(CSPProblem* csp, int current_variable) {
    if (!csp) return -1;

    // Base case: all variables assigned
    if (current_variable >= csp->num_variables) {
        return check_constraints_satisfied(csp);
    }

    // Try each value in the domain
    CSPVariable* var = &csp->variables[current_variable];
    for (int i = 0; i < var->domain_size; i++) {
        var->assigned_value = var->domain[i];

        // Recurse to next variable
        if (backtracking_search(csp, current_variable + 1)) {
            return 1; // Solution found
        }

        // Backtrack
        var->assigned_value = -1;
    }

    return 0; // No solution found
}

/**
 * @brief Calculate preference weight based on preference level
 */
static float calculate_preference_weight(PreferenceLevel level) {
    switch (level) {
        case PREFERENCE_FORBIDDEN:
            return -1000.0f; // Strong negative penalty
        case PREFERENCE_AVOID:
            return -100.0f;  // Negative penalty
        case PREFERENCE_ACCEPTABLE:
            return 0.0f;     // Neutral
        case PREFERENCE_PREFERRED:
            return 100.0f;   // Positive reward
        case PREFERENCE_REQUIRED:
            return 1000.0f;  // Strong positive reward
        default:
            return 0.0f;
    }
}

/**
 * @brief Evaluate time constraint satisfaction for a match
 */
static float evaluate_time_constraint_for_match(Match* match, Node* time_node) {
    if (!match || !time_node || time_node->type != NODE_TYPE_TIME_CONSTRAINT) {
        return 0.0f;
    }

    TimeConstraintNodeData* data = (TimeConstraintNodeData*)time_node->data;
    if (!data) return 0.0f;

    // Convert match time to day of week and time
    // For now, assume we have day_of_week available or can calculate it
    int day_of_week = 0; // TODO: Calculate from match date
    int start_time = match->time;
    int end_time = match->time + 120; // Assume 2-hour matches

    PreferenceLevel satisfaction = evaluate_time_constraint(time_node, day_of_week, start_time, end_time);
    return calculate_preference_weight(satisfaction);
}

/**
 * @brief Evaluate venue constraint satisfaction for a match
 */
static float evaluate_venue_constraint_for_match(Match* match, Node* venue_node) {
    if (!match || !venue_node || venue_node->type != NODE_TYPE_VENUE_CONSTRAINT) {
        return 0.0f;
    }

    VenueConstraintNodeData* data = (VenueConstraintNodeData*)venue_node->data;
    if (!data) return 0.0f;

    // Determine if this is a home game for the team
    int is_home = (match->home_team_id == data->team_id);

    PreferenceLevel satisfaction = evaluate_venue_constraint(venue_node, match->venue, is_home);
    return calculate_preference_weight(satisfaction);
}

/**
 * @brief Calculate overall preference score for a schedule
 */
float calculate_schedule_preference_score(Match** matches, int num_matches) {
    if (!matches || num_matches == 0) return 0.0f;

    AppData* app_data = get_app_data();
    if (!app_data) return 0.0f;

    float total_score = 0.0f;
    int constraint_count = 0;

    // Evaluate each match against all time and venue constraints
    for (int i = 0; i < num_matches; i++) {
        Match* match = matches[i];
        if (!match) continue;

        // Check time constraints
        for (int j = 0; j < app_data->num_nodes; j++) {
            Node* node = app_data->nodes[j];
            if (node && node->type == NODE_TYPE_TIME_CONSTRAINT) {
                float score = evaluate_time_constraint_for_match(match, node);
                total_score += score;
                constraint_count++;
            }
        }

        // Check venue constraints
        for (int j = 0; j < app_data->num_nodes; j++) {
            Node* node = app_data->nodes[j];
            if (node && node->type == NODE_TYPE_VENUE_CONSTRAINT) {
                VenueConstraintNodeData* data = (VenueConstraintNodeData*)node->data;
                if (data && (data->team_id == match->home_team_id || data->team_id == match->away_team_id)) {
                    float score = evaluate_venue_constraint_for_match(match, node);
                    total_score += score;
                    constraint_count++;
                }
            }
        }
    }

    // Return average score if we have constraints, otherwise return 0
    return constraint_count > 0 ? total_score / constraint_count : 0.0f;
}

/**
 * @brief Find the best schedule among multiple options using preference scoring
 */
Match** select_best_schedule(Match*** schedule_options, int num_options, int matches_per_schedule) {
    if (!schedule_options || num_options == 0 || matches_per_schedule == 0) {
        return NULL;
    }

    float best_score = -999999.0f;
    Match** best_schedule = NULL;

    // Evaluate each schedule option
    for (int i = 0; i < num_options; i++) {
        Match** schedule = schedule_options[i];
        if (!schedule) continue;

        float score = calculate_schedule_preference_score(schedule, matches_per_schedule);

        if (score > best_score) {
            best_score = score;
            best_schedule = schedule;
        }
    }

    return best_schedule;
}