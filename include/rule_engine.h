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

/**
 * @brief Create a TimeConstraintNode for defining time-based constraints
 *
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @param preferred_days Array of preferred days (0=Monday, 6=Sunday)
 * @param num_preferred_days Number of preferred days
 * @param preferred_slots Array of preferred time slots
 * @param num_preferred_slots Number of preferred time slots
 * @param blackout_days Array of blackout days
 * @param num_blackout_days Number of blackout days
 * @param level Preference level for this constraint
 * @return Node* Created TimeConstraintNode, NULL on failure
 */
Node* create_time_constraint_node(const char* title, float x, float y,
                                  int* preferred_days, int num_preferred_days,
                                  TimeSlot* preferred_slots, int num_preferred_slots,
                                  int* blackout_days, int num_blackout_days,
                                  PreferenceLevel level);

/**
 * @brief Evaluate if a time slot satisfies a TimeConstraintNode
 *
 * @param time_node The TimeConstraintNode
 * @param day_of_week Day of week (0=Monday, 6=Sunday)
 * @param start_time Start time in minutes since midnight
 * @param end_time End time in minutes since midnight
 * @return PreferenceLevel The satisfaction level, or -1 on error
 */
PreferenceLevel evaluate_time_constraint(Node* time_node, int day_of_week, int start_time, int end_time);

/**
 * @brief Create a VenueConstraintNode for defining venue-based constraints
 *
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @param team_id Team this constraint applies to
 * @param pref_type Type of venue preference
 * @param preferred_venues Array of preferred venue names
 * @param num_preferred_venues Number of preferred venues
 * @param forbidden_venues Array of forbidden venue names
 * @param num_forbidden_venues Number of forbidden venues
 * @param level Preference level for this constraint
 * @return Node* Created VenueConstraintNode, NULL on failure
 */
Node* create_venue_constraint_node(const char* title, float x, float y,
                                   int team_id, VenuePreferenceType pref_type,
                                   char** preferred_venues, int num_preferred_venues,
                                   char** forbidden_venues, int num_forbidden_venues,
                                   PreferenceLevel level);

/**
 * @brief Evaluate if a venue assignment satisfies a VenueConstraintNode
 *
 * @param venue_node The VenueConstraintNode
 * @param venue_name Name of the proposed venue
 * @param is_home Whether this is a home game for the team
 * @return PreferenceLevel The satisfaction level, or -1 on error
 */
PreferenceLevel evaluate_venue_constraint(Node* venue_node, const char* venue_name, int is_home);

/**
 * @brief Create a ConditionalNode for if-then logic
 *
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @param operator Conditional operator (IF or IF_NOT)
 * @param condition_node_id ID of the condition node
 * @param consequence_node_id ID of the consequence node
 * @param level Preference level for this conditional
 * @return Node* Created ConditionalNode, NULL on failure
 */
Node* create_conditional_node(const char* title, float x, float y,
                              ConditionalOperator operator,
                              int condition_node_id, int consequence_node_id,
                              PreferenceLevel level);

/**
 * @brief Evaluate a ConditionalNode
 *
 * @param conditional_node The ConditionalNode
 * @return PreferenceLevel The satisfaction level, or -1 on error
 */
PreferenceLevel evaluate_conditional_node(Node* conditional_node);

/**
 * @brief Create a DateRangeNode for defining date range constraints
 *
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @param range_type Type of date range constraint
 * @param start_date Start date of the range
 * @param end_date End date of the range
 * @param is_recurring Whether this is a recurring range
 * @param recurring_interval Recurring interval in days (0 = one-time)
 * @param level Preference level for this constraint
 * @return Node* Created DateRangeNode, NULL on failure
 */
Node* create_date_range_node(const char* title, float x, float y,
                             DateRangeType range_type, time_t start_date, time_t end_date,
                             int is_recurring, int recurring_interval, PreferenceLevel level);

/**
 * @brief Evaluate if a date satisfies a DateRangeNode
 *
 * @param date_node The DateRangeNode
 * @param date Date to evaluate
 * @return PreferenceLevel The satisfaction level, or -1 on error
 */
PreferenceLevel evaluate_date_range_node(Node* date_node, time_t date);

/**
 * @brief Create a FrequencyNode for defining frequency constraints
 *
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @param freq_type Type of frequency constraint
 * @param team_id Team this constraint applies to (0 = all teams)
 * @param max_matches Maximum matches per period
 * @param period_days Period length in days
 * @param min_days_between Minimum days between matches
 * @param preferred_distribution Array of preferred match counts per period
 * @param num_distribution_periods Number of distribution periods
 * @param level Preference level for this constraint
 * @return Node* Created FrequencyNode, NULL on failure
 */
Node* create_frequency_node(const char* title, float x, float y,
                           FrequencyType freq_type, int team_id,
                           int max_matches, int period_days, int min_days_between,
                           int* preferred_distribution, int num_distribution_periods,
                           PreferenceLevel level);

/**
 * @brief Evaluate if a match schedule satisfies a FrequencyNode
 *
 * @param freq_node The FrequencyNode
 * @param team_id Team ID to check
 * @param match_dates Array of existing match dates for the team
 * @param num_matches Number of existing matches
 * @param proposed_date Proposed date for new match
 * @return PreferenceLevel The satisfaction level, or -1 on error
 */
PreferenceLevel evaluate_frequency_node(Node* freq_node, int team_id,
                                       time_t* match_dates, int num_matches,
                                       time_t proposed_date);

/**
 * @brief Create a ConstraintNode for generic constraint representation
 *
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @param constraint_type Type of constraint
 * @param target_id Target ID this constraint applies to
 * @param description Human-readable description
 * @param parameters Type-specific parameters (can be NULL)
 * @param priority Constraint priority
 * @param level Preference level for this constraint
 * @return Node* Created ConstraintNode, NULL on failure
 */
Node* create_constraint_node(const char* title, float x, float y,
                            ConstraintNodeType constraint_type, int target_id,
                            const char* description, void* parameters,
                            int priority, PreferenceLevel level);

/**
 * @brief Evaluate a ConstraintNode
 *
 * @param constraint_node The ConstraintNode
 * @return PreferenceLevel The satisfaction level, or -1 on error
 */
PreferenceLevel evaluate_constraint_node(Node* constraint_node);

/**
 * @brief Create a PreferenceNode for soft constraints and optimization goals
 *
 * @param title Node title
 * @param x X position
 * @param y Y position
 * @param pref_type Type of preference
 * @param target_id Target ID this preference applies to
 * @param description Human-readable description
 * @param weight Weight/score for this preference
 * @param parameters Type-specific parameters (can be NULL)
 * @param level Preference level for this preference
 * @return Node* Created PreferenceNode, NULL on failure
 */
Node* create_preference_node(const char* title, float x, float y,
                            PreferenceNodeType pref_type, int target_id,
                            const char* description, float weight,
                            void* parameters, PreferenceLevel level);

/**
 * @brief Evaluate a PreferenceNode
 *
 * @param preference_node The PreferenceNode
 * @return float The preference score/weight, or -1.0 on error
 */
float evaluate_preference_node(Node* preference_node);

/**
 * @brief Translate rule nodes to CSP problem
 *
 * @return RuleTranslationResult* Translation result, NULL on failure
 */
RuleTranslationResult* translate_rules_to_csp(void);

/**
 * @brief Free a rule translation result
 *
 * @param result Result to free
 */
void free_translation_result(RuleTranslationResult* result);

/**
 * @brief Analyze dependencies between rules
 *
 * @param result Translation result with dependency information
 * @return int 0 on success, -1 on failure
 */
int analyze_rule_dependencies(RuleTranslationResult* result);

/**
 * @brief Resolve conflicts between rules based on priority
 *
 * @param result Translation result to resolve conflicts in
 * @return int 0 on success, -1 on failure
 */
int resolve_rule_conflicts(RuleTranslationResult* result);

#endif /* RULE_ENGINE_H */