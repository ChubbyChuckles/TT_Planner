#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Generate match schedule for a division
 *
 * @param division_id ID of the division to schedule
 * @return int 0 on success, -1 on failure
 */
int generate_schedule(int division_id);

/**
 * @brief Apply constraints to the scheduling algorithm
 *
 * @param constraints Array of constraint definitions
 * @param num_constraints Number of constraints
 * @return int 0 on success, -1 on failure
 */
int apply_constraints(void* constraints, int num_constraints);

/**
 * @brief Optimize schedule based on preferences
 *
 * @param preferences Array of preference definitions
 * @param num_preferences Number of preferences
 * @return int 0 on success, -1 on failure
 */
int optimize_schedule(void* preferences, int num_preferences);

/**
 * @brief Validate generated schedule for conflicts
 *
 * @return int 0 if valid, -1 if conflicts found
 */
int validate_schedule(void);

/**
 * @brief Get schedule statistics
 *
 * @param stats Pointer to statistics structure
 * @return int 0 on success, -1 on failure
 */
int get_schedule_stats(void* stats);

#endif /* SCHEDULER_H */