#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>
#include "data_structures.h"

/**
 * @brief Generate round-robin match schedule
 *
 * @param teams Array of teams to schedule
 * @param num_teams Number of teams
 * @param rounds Number of rounds (each team plays every other team 'rounds' times)
 * @return Match** Array of generated matches, NULL on failure
 */
Match** generate_round_robin_schedule(Team** teams, int num_teams, int rounds);

/**
 * @brief Assign time slots to matches
 *
 * @param matches Array of matches to schedule
 * @param num_matches Number of matches
 * @param available_slots Array of available time slots
 * @param num_slots Number of available slots
 * @return int 0 on success, -1 on failure
 */
int assign_time_slots(Match** matches, int num_matches,
                     TimeSlot* available_slots, int num_slots);

/**
 * @brief Assign venues to matches
 *
 * @param matches Array of matches to schedule
 * @param num_matches Number of matches
 * @param venues Array of available venues
 * @param num_venues Number of venues
 * @return int 0 on success, -1 on failure
 */
int assign_venues(Match** matches, int num_matches,
                 char** venues, int num_venues);

/**
 * @brief Solve constraint satisfaction problem for scheduling
 *
 * @param csp CSP problem to solve
 * @return int 0 on success, -1 on failure
 */
int solve_csp(CSPProblem* csp);

/**
 * @brief Check if current assignment satisfies all constraints
 *
 * @param csp CSP problem
 * @return int 1 if satisfied, 0 if not, -1 on error
 */
int check_constraints_satisfied(CSPProblem* csp);

/**
 * @brief Apply constraint propagation to reduce domains
 *
 * @param csp CSP problem
 * @return int 0 on success, -1 on failure
 */
int apply_constraint_propagation(CSPProblem* csp);

/**
 * @brief Backtracking search with heuristics
 *
 * @param csp CSP problem
 * @param current_variable Index of current variable to assign
 * @return int 1 if solution found, 0 if not, -1 on error
 */
int backtracking_search(CSPProblem* csp, int current_variable);

/**
 * @brief Calculate overall preference score for a schedule
 *
 * @param matches Array of matches in the schedule
 * @param num_matches Number of matches
 * @return float Preference score (higher is better)
 */
float calculate_schedule_preference_score(Match** matches, int num_matches);

/**
 * @brief Find the best schedule among multiple options using preference scoring
 *
 * @param schedule_options Array of schedule options
 * @param num_options Number of schedule options
 * @param matches_per_schedule Number of matches in each schedule
 * @return Match** Best schedule, NULL on failure
 */
Match** select_best_schedule(Match*** schedule_options, int num_options, int matches_per_schedule);

#endif /* SCHEDULER_H */