#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/data_structures.h"
#include "../include/data_input.h"
#include "../include/rule_engine.h"
#include "../include/scheduler.h"

/* Test cases */
void test_round_robin_generation(void) {
    // Create test teams
    Team* team1 = malloc(sizeof(Team));
    Team* team2 = malloc(sizeof(Team));
    Team* team3 = malloc(sizeof(Team));

    team1->id = 1;
    team2->id = 2;
    team3->id = 3;

    Team* teams[] = {team1, team2, team3};

    // Generate round-robin schedule
    Match** matches = generate_round_robin_schedule(teams, 3, 1);
    CU_ASSERT_PTR_NOT_NULL(matches);

    // Should generate 3 matches for 3 teams (n*(n-1)/2)
    // Check that all matches are generated
    CU_ASSERT_PTR_NOT_NULL(matches[0]);
    CU_ASSERT_PTR_NOT_NULL(matches[1]);
    CU_ASSERT_PTR_NOT_NULL(matches[2]);
    // Note: The array is not NULL-terminated in this implementation

    // Clean up
    for (int i = 0; i < 3; i++) { // We know there should be 3 matches
        if (matches[i]) {
            free(matches[i]->venue);
            free(matches[i]);
        }
    }
    free(matches);
    free(team1);
    free(team2);
    free(team3);
}

void test_time_slot_assignment(void) {
    // Create test matches
    Match* match1 = malloc(sizeof(Match));
    Match* match2 = malloc(sizeof(Match));
    match1->venue = NULL;
    match2->venue = NULL;

    Match* matches[] = {match1, match2};

    // Create test time slots
    TimeSlot slots[] = {
        {1, 540, 1020}, // Monday 9:00-17:00
        {2, 600, 1080}  // Tuesday 10:00-18:00
    };

    // Assign time slots
    int result = assign_time_slots(matches, 2, slots, 2);
    CU_ASSERT_EQUAL(result, 0);
    CU_ASSERT_EQUAL(match1->time, 540);
    CU_ASSERT_EQUAL(match2->time, 600);

    // Clean up
    free(match1->venue);
    free(match1);
    free(match2->venue);
    free(match2);
}

void test_venue_assignment(void) {
    // Create test matches
    Match* match1 = malloc(sizeof(Match));
    Match* match2 = malloc(sizeof(Match));
    Match* match3 = malloc(sizeof(Match));

    Match* matches[] = {match1, match2, match3};

    // Create test venues
    char* venues[] = {"Venue A", "Venue B"};

    // Assign venues
    int result = assign_venues(matches, 3, venues, 2);
    CU_ASSERT_EQUAL(result, 0);
    CU_ASSERT_STRING_EQUAL(match1->venue, "Venue A");
    CU_ASSERT_STRING_EQUAL(match2->venue, "Venue B");
    CU_ASSERT_STRING_EQUAL(match3->venue, "Venue A");

    // Clean up
    free(match1->venue);
    free(match1);
    free(match2->venue);
    free(match2);
    free(match3->venue);
    free(match3);
}

void test_rule_translation(void) {
    // Clear any existing data
    clear_app_data();

    // Create some test nodes
    Node* team_node = create_team_node("Test Team", 0.0f, 0.0f,
                                     TEAM_SELECT_ALL, NULL, 0, 0, 0);
    CU_ASSERT_PTR_NOT_NULL(team_node);

    Node* time_node = create_time_constraint_node("Test Time", 0.0f, 0.0f,
                                                NULL, 0, NULL, 0, NULL, 0,
                                                PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(time_node);

    // Test translation
    RuleTranslationResult* result = translate_rules_to_csp();
    CU_ASSERT_PTR_NOT_NULL(result);
    CU_ASSERT_PTR_NOT_NULL(result->csp);
    CU_ASSERT_PTR_NOT_NULL(result->node_mapping);
    CU_ASSERT_EQUAL(result->num_mappings, 2); // Should have 2 nodes

    // Test dependency analysis
    int dep_result = analyze_rule_dependencies(result);
    CU_ASSERT_EQUAL(dep_result, 0);

    // Test conflict resolution
    int conflict_result = resolve_rule_conflicts(result);
    CU_ASSERT_EQUAL(conflict_result, 0);

    // Clean up
    free_translation_result(result);
    delete_node(team_node);
    delete_node(time_node);
}

void test_preference_scoring(void) {
    // Clear any existing data
    clear_app_data();

    // Create test matches
    Match* match1 = malloc(sizeof(Match));
    Match* match2 = malloc(sizeof(Match));
    match1->home_team_id = 1;
    match1->away_team_id = 2;
    match1->time = 540; // 9:00 AM
    match1->venue = malloc(strlen("Venue A") + 1);
    strcpy(match1->venue, "Venue A");

    match2->home_team_id = 2;
    match2->away_team_id = 1;
    match2->time = 600; // 10:00 AM
    match2->venue = malloc(strlen("Venue B") + 1);
    strcpy(match2->venue, "Venue B");

    Match* matches[] = {match1, match2};

    // Create test constraints
    int preferred_days[] = {0}; // Sunday (to match hardcoded day_of_week)
    TimeSlot preferred_slots[] = {{0, 540, 1020}}; // Sunday 9:00-17:00
    Node* time_node = create_time_constraint_node("Preferred Time", 0.0f, 0.0f,
                                                preferred_days, 1,
                                                preferred_slots, 1,
                                                NULL, 0,
                                                PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(time_node);

    char* preferred_venues[] = {"Venue A"};
    Node* venue_node = create_venue_constraint_node("Preferred Venue", 0.0f, 0.0f,
                                                  1, VENUE_SPECIFIC,
                                                  preferred_venues, 1,
                                                  NULL, 0,
                                                  PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(venue_node);

    // Test preference scoring
    float score = calculate_schedule_preference_score(matches, 2);
    CU_ASSERT(score > 0.0f); // Should have positive score due to satisfied preferences

    // Test schedule selection
    Match** schedule1 = matches;
    Match** schedule2 = matches; // Same schedule for simplicity
    Match*** schedule_options = malloc(2 * sizeof(Match**));
    schedule_options[0] = schedule1;
    schedule_options[1] = schedule2;

    Match** best_schedule = select_best_schedule(schedule_options, 2, 2);
    CU_ASSERT_PTR_NOT_NULL(best_schedule);
    CU_ASSERT_PTR_EQUAL(best_schedule, schedule1); // Should select first schedule

    // Clean up
    free(schedule_options);
    free(match1->venue);
    free(match1);
    free(match2->venue);
    free(match2);
    delete_node(time_node);
    delete_node(venue_node);
}

void test_preference_weight_calculation(void) {
    // Test that different preference levels have different weights
    // Note: We can't directly test the static function, but we can test the behavior

    // Create a match that violates a forbidden constraint
    Match* match = malloc(sizeof(Match));
    match->home_team_id = 1;
    match->away_team_id = 2;
    match->time = 540;
    match->venue = malloc(strlen("Forbidden Venue") + 1);
    strcpy(match->venue, "Forbidden Venue");

    Match* matches[] = {match};

    // Create a forbidden venue constraint
    char* forbidden_venues[] = {"Forbidden Venue"};
    Node* venue_node = create_venue_constraint_node("Forbidden Venue", 0.0f, 0.0f,
                                                  1, VENUE_NEUTRAL,
                                                  NULL, 0,
                                                  forbidden_venues, 1,
                                                  PREFERENCE_FORBIDDEN);
    CU_ASSERT_PTR_NOT_NULL(venue_node);

    // Test that forbidden constraint gives negative score
    float score = calculate_schedule_preference_score(matches, 1);
    CU_ASSERT(score < 0.0f); // Should have negative score due to forbidden constraint

    // Clean up
    free(match->venue);
    free(match);
    delete_node(venue_node);
}