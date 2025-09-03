#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/data_structures.h"
#include "../include/data_input.h"
#include "../include/rule_engine.h"
#include "../include/scheduler.h"

/* Test suite setup and teardown */
int init_test_suite(void) {
    return 0; // Success
}

int clean_test_suite(void) {
    return 0; // Success
}

/* Test cases */
void test_example(void) {
    CU_ASSERT(1 == 1);
    CU_ASSERT_STRING_EQUAL("test", "test");
}

void test_club_structure(void) {
    // Test Club structure creation and basic properties
    Club* club = (Club*)malloc(sizeof(Club));
    CU_ASSERT_PTR_NOT_NULL(club);

    club->id = 1;
    club->name = malloc(strlen("Test Club") + 1);
    strcpy(club->name, "Test Club");
    club->num_teams = 0;
    club->teams = NULL;
    club->num_preferences = 0;
    club->preferences = NULL;

    CU_ASSERT_EQUAL(club->id, 1);
    CU_ASSERT_STRING_EQUAL(club->name, "Test Club");
    CU_ASSERT_EQUAL(club->num_teams, 0);
    CU_ASSERT_PTR_NULL(club->teams);

    // Clean up
    free(club->name);
    free(club);
}

void test_preference_enum(void) {
    // Test preference enumeration values
    CU_ASSERT_EQUAL(PREFERENCE_REQUIRED, 0);
    CU_ASSERT_EQUAL(PREFERENCE_PREFERRED, 1);
    CU_ASSERT_EQUAL(PREFERENCE_ACCEPTABLE, 2);
    CU_ASSERT_EQUAL(PREFERENCE_AVOID, 3);
    CU_ASSERT_EQUAL(PREFERENCE_FORBIDDEN, 4);
}

void test_csv_parsing(void) {
    // Test CSV parsing functionality
    int result = load_club_data_csv("tests/test_data.csv");
    CU_ASSERT_EQUAL(result, 0);

    // Check if data was loaded
    AppData* data = get_app_data();
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->num_clubs, 2);
    CU_ASSERT_EQUAL(data->num_divisions, 2);
    CU_ASSERT_EQUAL(data->num_preferences, 2);

    // Check first club
    CU_ASSERT_EQUAL(data->clubs[0]->id, 1);
    CU_ASSERT_STRING_EQUAL(data->clubs[0]->name, "Club A");
    CU_ASSERT_STRING_EQUAL(data->clubs[0]->contact, "contact@a.com");
    CU_ASSERT_STRING_EQUAL(data->clubs[0]->venue, "Venue A");
    CU_ASSERT_EQUAL(data->clubs[0]->num_teams, 2);
}

void test_data_validation(void) {
    // Test data validation
    int result = validate_data();
    CU_ASSERT_EQUAL(result, 0); // Should pass for valid data
}

void test_season_config_loading(void) {
    // Test loading season configuration
    int result = load_season_config("tests/test_season.txt");
    CU_ASSERT_EQUAL(result, 0);

    // Check if season was loaded
    AppData* data = get_app_data();
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_PTR_NOT_NULL(data->season);

    // Check season dates (basic check, dates are parsed)
    CU_ASSERT(data->season->start_date > 0);
    CU_ASSERT(data->season->end_date > data->season->start_date);

    // Check available slots
    CU_ASSERT_EQUAL(data->season->num_slots, 2);
    CU_ASSERT_PTR_NOT_NULL(data->season->available_slots);
    CU_ASSERT_EQUAL(data->season->available_slots[0].day_of_week, 1);
    CU_ASSERT_EQUAL(data->season->available_slots[0].start_time, 540);
    CU_ASSERT_EQUAL(data->season->available_slots[0].end_time, 1020);

    // Check blackout dates
    CU_ASSERT_EQUAL(data->season->num_blackout_dates, 2);
    CU_ASSERT_PTR_NOT_NULL(data->season->blackout_dates);
}

void test_node_creation(void) {
    // Test creating a node
    Node* node = create_node(NODE_TYPE_TEAM, "Test Team Node", 100.0f, 200.0f);
    CU_ASSERT_PTR_NOT_NULL(node);
    CU_ASSERT_EQUAL(node->type, NODE_TYPE_TEAM);
    CU_ASSERT_STRING_EQUAL(node->title, "Test Team Node");
    CU_ASSERT_EQUAL(node->x, 100.0f);
    CU_ASSERT_EQUAL(node->y, 200.0f);
    CU_ASSERT_EQUAL(node->num_inputs, 0);
    CU_ASSERT_EQUAL(node->num_outputs, 0);

    // Check it's added to app data
    AppData* data = get_app_data();
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->num_nodes, 1);
    CU_ASSERT_PTR_EQUAL(data->nodes[0], node);

    // Clean up
    delete_node(node);
    CU_ASSERT_EQUAL(data->num_nodes, 0);
}

void test_node_connections(void) {
    // Create two nodes
    Node* node1 = create_node(NODE_TYPE_TEAM, "Node 1", 0.0f, 0.0f);
    Node* node2 = create_node(NODE_TYPE_CONSTRAINT, "Node 2", 100.0f, 100.0f);
    CU_ASSERT_PTR_NOT_NULL(node1);
    CU_ASSERT_PTR_NOT_NULL(node2);

    // Test adding connections
    int result = add_node_output(node1, node2->id, "connection_label");
    CU_ASSERT_EQUAL(result, 0);
    CU_ASSERT_EQUAL(node1->num_outputs, 1);
    CU_ASSERT_EQUAL(node2->num_inputs, 1);

    // Test finding nodes
    Node* found = find_node_by_id(node1->id);
    CU_ASSERT_PTR_EQUAL(found, node1);
    found = find_node_by_id(node2->id);
    CU_ASSERT_PTR_EQUAL(found, node2);
    found = find_node_by_id(999); // Non-existent
    CU_ASSERT_PTR_NULL(found);

    // Test validation
    result = validate_node_connections(node1);
    CU_ASSERT_EQUAL(result, 0);
    result = validate_node_connections(node2);
    CU_ASSERT_EQUAL(result, 0);

    // Test removing connections
    result = remove_node_output(node1, node2->id);
    CU_ASSERT_EQUAL(result, 0);
    CU_ASSERT_EQUAL(node1->num_outputs, 0);
    CU_ASSERT_EQUAL(node2->num_inputs, 0);

    // Clean up
    delete_node(node1);
    delete_node(node2);
}

void test_team_node_creation(void) {
    // Load test data first
    int result = load_club_data_csv("tests/test_data.csv");
    CU_ASSERT_EQUAL(result, 0);

    // Test creating TeamNode for all teams
    Node* all_teams_node = create_team_node("All Teams", 0.0f, 0.0f,
                                           TEAM_SELECT_ALL, NULL, 0, 0, 0);
    CU_ASSERT_PTR_NOT_NULL(all_teams_node);
    CU_ASSERT_EQUAL(all_teams_node->type, NODE_TYPE_TEAM);
    CU_ASSERT_PTR_NOT_NULL(all_teams_node->data);

    // Test creating TeamNode for specific teams
    int team_ids[] = {1, 2};
    Node* specific_teams_node = create_team_node("Specific Teams", 50.0f, 50.0f,
                                                TEAM_SELECT_SPECIFIC, team_ids, 2, 0, 0);
    CU_ASSERT_PTR_NOT_NULL(specific_teams_node);

    // Test creating TeamNode for division
    Node* division_node = create_team_node("Division Teams", 100.0f, 100.0f,
                                          TEAM_SELECT_DIVISION, NULL, 0, 1, 0);
    CU_ASSERT_PTR_NOT_NULL(division_node);

    // Test creating TeamNode for club
    Node* club_node = create_team_node("Club Teams", 150.0f, 150.0f,
                                      TEAM_SELECT_CLUB, NULL, 0, 0, 1);
    CU_ASSERT_PTR_NOT_NULL(club_node);

    // Clean up
    delete_node(all_teams_node);
    delete_node(specific_teams_node);
    delete_node(division_node);
    delete_node(club_node);
}

void test_team_selection(void) {
    // Clear any existing data
    clear_app_data();

    // Load test data first
    int result = load_club_data_csv("tests/test_data.csv");
    CU_ASSERT_EQUAL(result, 0);

    // Verify data was loaded
    AppData* data = get_app_data();
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->num_clubs, 2);

    // Test selecting all teams
    Node* all_teams_node = create_team_node("All Teams", 0.0f, 0.0f,
                                           TEAM_SELECT_ALL, NULL, 0, 0, 0);
    CU_ASSERT_PTR_NOT_NULL(all_teams_node);

    int selected_teams[10];
    int num_selected = get_selected_teams(all_teams_node, selected_teams, 10);
    CU_ASSERT_EQUAL(num_selected, 3); // Should select all 3 teams from test data

    // Test selecting specific teams
    int team_ids[] = {1, 2};
    Node* specific_node = create_team_node("Specific", 0.0f, 0.0f,
                                          TEAM_SELECT_SPECIFIC, team_ids, 2, 0, 0);
    CU_ASSERT_PTR_NOT_NULL(specific_node);

    num_selected = get_selected_teams(specific_node, selected_teams, 10);
    CU_ASSERT_EQUAL(num_selected, 2);

    // Test selecting division teams
    Node* division_node = create_team_node("Division", 0.0f, 0.0f,
                                          TEAM_SELECT_DIVISION, NULL, 0, 1, 0);
    CU_ASSERT_PTR_NOT_NULL(division_node);

    num_selected = get_selected_teams(division_node, selected_teams, 10);
    CU_ASSERT_EQUAL(num_selected, 2); // Division 1 has 2 teams

    // Test selecting club teams
    Node* club_node = create_team_node("Club", 0.0f, 0.0f,
                                      TEAM_SELECT_CLUB, NULL, 0, 0, 1);
    CU_ASSERT_PTR_NOT_NULL(club_node);

    num_selected = get_selected_teams(club_node, selected_teams, 10);
    CU_ASSERT_EQUAL(num_selected, 2); // Club 1 has 2 teams

    // Clean up
    delete_node(all_teams_node);
    delete_node(specific_node);
    delete_node(division_node);
    delete_node(club_node);
}

void test_time_constraint_node_creation(void) {
    // Test creating TimeConstraintNode
    int preferred_days[] = {1, 3, 5}; // Monday, Wednesday, Friday
    TimeSlot preferred_slots[] = {
        {1, 540, 1020}, // Monday 9:00-17:00
        {3, 600, 1080}  // Wednesday 10:00-18:00
    };
    int blackout_days[] = {0, 6}; // Sunday, Saturday

    Node* time_node = create_time_constraint_node("Time Constraints", 0.0f, 0.0f,
                                                preferred_days, 3,
                                                preferred_slots, 2,
                                                blackout_days, 2,
                                                PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(time_node);
    CU_ASSERT_EQUAL(time_node->type, NODE_TYPE_TIME_CONSTRAINT);
    CU_ASSERT_STRING_EQUAL(time_node->title, "Time Constraints");
    CU_ASSERT_PTR_NOT_NULL(time_node->data);

    TimeConstraintNodeData* data = (TimeConstraintNodeData*)time_node->data;
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->level, PREFERENCE_PREFERRED);
    CU_ASSERT_EQUAL(data->num_preferred_days, 3);
    CU_ASSERT_EQUAL(data->preferred_days[0], 1);
    CU_ASSERT_EQUAL(data->preferred_days[1], 3);
    CU_ASSERT_EQUAL(data->preferred_days[2], 5);
    CU_ASSERT_EQUAL(data->num_preferred_slots, 2);
    CU_ASSERT_EQUAL(data->preferred_slots[0].day_of_week, 1);
    CU_ASSERT_EQUAL(data->preferred_slots[0].start_time, 540);
    CU_ASSERT_EQUAL(data->preferred_slots[0].end_time, 1020);
    CU_ASSERT_EQUAL(data->num_blackout_days, 2);
    CU_ASSERT_EQUAL(data->blackout_days[0], 0);
    CU_ASSERT_EQUAL(data->blackout_days[1], 6);

    // Clean up
    delete_node(time_node);
}

void test_venue_constraint_node_creation(void) {
    // Test creating VenueConstraintNode
    char* preferred_venues[] = {"Venue A", "Venue B"};
    char* forbidden_venues[] = {"Venue C"};

    Node* venue_node = create_venue_constraint_node("Venue Constraints", 0.0f, 0.0f,
                                                   1, VENUE_SPECIFIC,
                                                   preferred_venues, 2,
                                                   forbidden_venues, 1,
                                                   PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(venue_node);
    CU_ASSERT_EQUAL(venue_node->type, NODE_TYPE_VENUE_CONSTRAINT);
    CU_ASSERT_STRING_EQUAL(venue_node->title, "Venue Constraints");
    CU_ASSERT_PTR_NOT_NULL(venue_node->data);

    VenueConstraintNodeData* data = (VenueConstraintNodeData*)venue_node->data;
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->team_id, 1);
    CU_ASSERT_EQUAL(data->pref_type, VENUE_SPECIFIC);
    CU_ASSERT_EQUAL(data->level, PREFERENCE_PREFERRED);
    CU_ASSERT_EQUAL(data->num_preferred_venues, 2);
    CU_ASSERT_STRING_EQUAL(data->preferred_venues[0], "Venue A");
    CU_ASSERT_STRING_EQUAL(data->preferred_venues[1], "Venue B");
    CU_ASSERT_EQUAL(data->num_forbidden_venues, 1);
    CU_ASSERT_STRING_EQUAL(data->forbidden_venues[0], "Venue C");

    // Clean up
    delete_node(venue_node);
}

void test_venue_constraint_evaluation(void) {
    // Create a VenueConstraintNode with home preference
    Node* home_node = create_venue_constraint_node("Home Preference", 0.0f, 0.0f,
                                                  1, VENUE_HOME,
                                                  NULL, 0,
                                                  NULL, 0,
                                                  PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(home_node);

    // Test home game
    PreferenceLevel result = evaluate_venue_constraint(home_node, "Venue A", 1); // is_home = 1
    CU_ASSERT_EQUAL(result, PREFERENCE_PREFERRED);

    // Test away game
    result = evaluate_venue_constraint(home_node, "Venue B", 0); // is_home = 0
    CU_ASSERT_EQUAL(result, PREFERENCE_AVOID);

    // Create a VenueConstraintNode with specific venue preference
    char* preferred_venues[] = {"Venue A", "Venue B"};
    Node* specific_node = create_venue_constraint_node("Specific Venue", 0.0f, 0.0f,
                                                      1, VENUE_SPECIFIC,
                                                      preferred_venues, 2,
                                                      NULL, 0,
                                                      PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(specific_node);

    // Test preferred venue
    result = evaluate_venue_constraint(specific_node, "Venue A", 0);
    CU_ASSERT_EQUAL(result, PREFERENCE_PREFERRED);

    // Test non-preferred venue
    result = evaluate_venue_constraint(specific_node, "Venue C", 0);
    CU_ASSERT_EQUAL(result, PREFERENCE_AVOID);

    // Create a VenueConstraintNode with forbidden venue
    char* forbidden_venues[] = {"Venue C"};
    Node* forbidden_node = create_venue_constraint_node("Forbidden Venue", 0.0f, 0.0f,
                                                       1, VENUE_NEUTRAL,
                                                       NULL, 0,
                                                       forbidden_venues, 1,
                                                       PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(forbidden_node);

    // Test forbidden venue
    result = evaluate_venue_constraint(forbidden_node, "Venue C", 0);
    CU_ASSERT_EQUAL(result, PREFERENCE_FORBIDDEN);

    // Test allowed venue
    result = evaluate_venue_constraint(forbidden_node, "Venue A", 0);
    CU_ASSERT_EQUAL(result, PREFERENCE_ACCEPTABLE);

    // Clean up
    delete_node(home_node);
    delete_node(specific_node);
    delete_node(forbidden_node);
}

void test_conditional_node_creation(void) {
    // Create condition and consequence nodes first
    Node* condition_node = create_node(NODE_TYPE_TEAM, "Condition", 0.0f, 0.0f);
    Node* consequence_node = create_node(NODE_TYPE_VENUE_CONSTRAINT, "Consequence", 100.0f, 100.0f);
    CU_ASSERT_PTR_NOT_NULL(condition_node);
    CU_ASSERT_PTR_NOT_NULL(consequence_node);

    // Test creating ConditionalNode
    Node* conditional_node = create_conditional_node("If-Then Rule", 50.0f, 50.0f,
                                                    CONDITION_IF,
                                                    condition_node->id, consequence_node->id,
                                                    PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(conditional_node);
    CU_ASSERT_EQUAL(conditional_node->type, NODE_TYPE_CONDITION);
    CU_ASSERT_STRING_EQUAL(conditional_node->title, "If-Then Rule");
    CU_ASSERT_PTR_NOT_NULL(conditional_node->data);

    ConditionalNodeData* data = (ConditionalNodeData*)conditional_node->data;
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->operator, CONDITION_IF);
    CU_ASSERT_EQUAL(data->condition_node_id, condition_node->id);
    CU_ASSERT_EQUAL(data->consequence_node_id, consequence_node->id);
    CU_ASSERT_EQUAL(data->level, PREFERENCE_PREFERRED);

    // Clean up
    delete_node(conditional_node);
    delete_node(condition_node);
    delete_node(consequence_node);
}

void test_conditional_node_evaluation(void) {
    // Create condition and consequence nodes
    Node* condition_node = create_node(NODE_TYPE_TEAM, "Condition", 0.0f, 0.0f);
    Node* consequence_node = create_node(NODE_TYPE_VENUE_CONSTRAINT, "Consequence", 100.0f, 100.0f);
    CU_ASSERT_PTR_NOT_NULL(condition_node);
    CU_ASSERT_PTR_NOT_NULL(consequence_node);

    // Test IF conditional
    Node* if_node = create_conditional_node("If Rule", 0.0f, 0.0f,
                                           CONDITION_IF,
                                           condition_node->id, consequence_node->id,
                                           PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(if_node);

    PreferenceLevel result = evaluate_conditional_node(if_node);
    CU_ASSERT_EQUAL(result, PREFERENCE_PREFERRED); // Since condition is assumed true

    // Test IF_NOT conditional
    Node* if_not_node = create_conditional_node("If Not Rule", 0.0f, 0.0f,
                                               CONDITION_IF_NOT,
                                               condition_node->id, consequence_node->id,
                                               PREFERENCE_AVOID);
    CU_ASSERT_PTR_NOT_NULL(if_not_node);

    result = evaluate_conditional_node(if_not_node);
    CU_ASSERT_EQUAL(result, PREFERENCE_ACCEPTABLE); // Since condition is assumed true, if_not doesn't apply

    // Clean up
    delete_node(if_node);
    delete_node(if_not_node);
    delete_node(condition_node);
    delete_node(consequence_node);
}

void test_date_range_node_creation(void) {
    // Test creating DateRangeNode
    time_t start_date = 1640995200; // 2022-01-01
    time_t end_date = 1641081600;   // 2022-01-02

    Node* date_node = create_date_range_node("Date Range", 0.0f, 0.0f,
                                           DATE_RANGE_BLACKOUT, start_date, end_date,
                                           0, 0, PREFERENCE_FORBIDDEN);
    CU_ASSERT_PTR_NOT_NULL(date_node);
    CU_ASSERT_EQUAL(date_node->type, NODE_TYPE_DATE_RANGE);
    CU_ASSERT_STRING_EQUAL(date_node->title, "Date Range");
    CU_ASSERT_PTR_NOT_NULL(date_node->data);

    DateRangeNodeData* data = (DateRangeNodeData*)date_node->data;
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->range_type, DATE_RANGE_BLACKOUT);
    CU_ASSERT_EQUAL(data->start_date, start_date);
    CU_ASSERT_EQUAL(data->end_date, end_date);
    CU_ASSERT_EQUAL(data->is_recurring, 0);
    CU_ASSERT_EQUAL(data->recurring_interval, 0);
    CU_ASSERT_EQUAL(data->level, PREFERENCE_FORBIDDEN);

    // Clean up
    delete_node(date_node);
}

void test_date_range_node_evaluation(void) {
    // Create a blackout date range
    time_t start_date = 1640995200; // 2022-01-01
    time_t end_date = 1641081600;   // 2022-01-02

    Node* blackout_node = create_date_range_node("Blackout", 0.0f, 0.0f,
                                               DATE_RANGE_BLACKOUT, start_date, end_date,
                                               0, 0, PREFERENCE_FORBIDDEN);
    CU_ASSERT_PTR_NOT_NULL(blackout_node);

    // Test date within blackout range
    time_t test_date = 1641038400; // 2022-01-01 12:00
    PreferenceLevel result = evaluate_date_range_node(blackout_node, test_date);
    CU_ASSERT_EQUAL(result, PREFERENCE_FORBIDDEN);

    // Test date outside blackout range
    test_date = 1641168000; // 2022-01-03
    result = evaluate_date_range_node(blackout_node, test_date);
    CU_ASSERT_EQUAL(result, PREFERENCE_ACCEPTABLE);

    // Create a preferred date range
    Node* preferred_node = create_date_range_node("Preferred", 0.0f, 0.0f,
                                                DATE_RANGE_PREFERRED, start_date, end_date,
                                                0, 0, PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(preferred_node);

    // Test date within preferred range
    result = evaluate_date_range_node(preferred_node, test_date);
    CU_ASSERT_EQUAL(result, PREFERENCE_AVOID); // Outside range

    test_date = 1641038400; // Inside range
    result = evaluate_date_range_node(preferred_node, test_date);
    CU_ASSERT_EQUAL(result, PREFERENCE_PREFERRED);

    // Clean up
    delete_node(blackout_node);
    delete_node(preferred_node);
}

void test_frequency_node_creation(void) {
    // Test creating FrequencyNode
    int distribution[] = {2, 3, 2, 3};

    Node* freq_node = create_frequency_node("Frequency Limit", 0.0f, 0.0f,
                                           FREQUENCY_MAX_PER_PERIOD, 1,
                                           3, 7, 2,
                                           distribution, 4,
                                           PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(freq_node);
    CU_ASSERT_EQUAL(freq_node->type, NODE_TYPE_FREQUENCY);
    CU_ASSERT_STRING_EQUAL(freq_node->title, "Frequency Limit");
    CU_ASSERT_PTR_NOT_NULL(freq_node->data);

    FrequencyNodeData* data = (FrequencyNodeData*)freq_node->data;
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->freq_type, FREQUENCY_MAX_PER_PERIOD);
    CU_ASSERT_EQUAL(data->team_id, 1);
    CU_ASSERT_EQUAL(data->max_matches, 3);
    CU_ASSERT_EQUAL(data->period_days, 7);
    CU_ASSERT_EQUAL(data->min_days_between, 2);
    CU_ASSERT_EQUAL(data->num_distribution_periods, 4);
    CU_ASSERT_EQUAL(data->preferred_distribution[0], 2);
    CU_ASSERT_EQUAL(data->preferred_distribution[1], 3);
    CU_ASSERT_EQUAL(data->level, PREFERENCE_PREFERRED);

    // Clean up
    delete_node(freq_node);
}

void test_frequency_node_evaluation(void) {
    // Create a frequency node with max 2 matches per 7 days
    Node* freq_node = create_frequency_node("Max per Week", 0.0f, 0.0f,
                                           FREQUENCY_MAX_PER_PERIOD, 1,
                                           2, 7, 0,
                                           NULL, 0,
                                           PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(freq_node);

    // Test with existing matches
    time_t existing_dates[] = {1640995200, 1641081600}; // Two matches in same week
    time_t proposed_date = 1641168000; // Third match in same week

    PreferenceLevel result = evaluate_frequency_node(freq_node, 1,
                                                    existing_dates, 2,
                                                    proposed_date);
    CU_ASSERT_EQUAL(result, PREFERENCE_FORBIDDEN); // Exceeds max

    // Test with proposed date in next week
    proposed_date = 1641772800; // Next week
    result = evaluate_frequency_node(freq_node, 1,
                                    existing_dates, 2,
                                    proposed_date);
    CU_ASSERT_EQUAL(result, PREFERENCE_PREFERRED); // OK

    // Test minimum days between
    Node* min_days_node = create_frequency_node("Min Days", 0.0f, 0.0f,
                                               FREQUENCY_MIN_DAYS_BETWEEN, 1,
                                               0, 0, 3,
                                               NULL, 0,
                                               PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(min_days_node);

    time_t close_date = 1641081600 + (2 * 24 * 60 * 60); // 2 days after last match
    result = evaluate_frequency_node(min_days_node, 1,
                                    existing_dates, 2,
                                    close_date);
    CU_ASSERT_EQUAL(result, PREFERENCE_FORBIDDEN); // Too close

    time_t far_date = 1641081600 + (4 * 24 * 60 * 60); // 4 days after last match
    result = evaluate_frequency_node(min_days_node, 1,
                                    existing_dates, 2,
                                    far_date);
    CU_ASSERT_EQUAL(result, PREFERENCE_ACCEPTABLE); // OK

    // Clean up
    delete_node(freq_node);
    delete_node(min_days_node);
}

void test_constraint_node_creation(void) {
    // Test creating ConstraintNode
    Node* constraint_node = create_constraint_node("Generic Constraint", 0.0f, 0.0f,
                                                  CONSTRAINT_TYPE_GENERIC, 1,
                                                  "Test constraint description",
                                                  NULL, 5, PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(constraint_node);
    CU_ASSERT_EQUAL(constraint_node->type, NODE_TYPE_CONSTRAINT);
    CU_ASSERT_STRING_EQUAL(constraint_node->title, "Generic Constraint");
    CU_ASSERT_PTR_NOT_NULL(constraint_node->data);

    ConstraintNodeData* data = (ConstraintNodeData*)constraint_node->data;
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->constraint_type, CONSTRAINT_TYPE_GENERIC);
    CU_ASSERT_EQUAL(data->target_id, 1);
    CU_ASSERT_STRING_EQUAL(data->description, "Test constraint description");
    CU_ASSERT_EQUAL(data->priority, 5);
    CU_ASSERT_EQUAL(data->level, PREFERENCE_PREFERRED);

    // Clean up
    delete_node(constraint_node);
}

void test_preference_node_creation(void) {
    // Test creating PreferenceNode
    Node* pref_node = create_preference_node("Soft Preference", 0.0f, 0.0f,
                                           PREFERENCE_TYPE_SCORING, 1,
                                           "Scoring preference for team",
                                           2.5f, NULL, PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(pref_node);
    CU_ASSERT_EQUAL(pref_node->type, NODE_TYPE_PREFERENCE);
    CU_ASSERT_STRING_EQUAL(pref_node->title, "Soft Preference");
    CU_ASSERT_PTR_NOT_NULL(pref_node->data);

    PreferenceNodeData* data = (PreferenceNodeData*)pref_node->data;
    CU_ASSERT_PTR_NOT_NULL(data);
    CU_ASSERT_EQUAL(data->pref_type, PREFERENCE_TYPE_SCORING);
    CU_ASSERT_EQUAL(data->target_id, 1);
    CU_ASSERT_STRING_EQUAL(data->description, "Scoring preference for team");
    CU_ASSERT_EQUAL(data->weight, 2.5f);
    CU_ASSERT_EQUAL(data->level, PREFERENCE_PREFERRED);

    // Clean up
    delete_node(pref_node);
}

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

void test_preference_node_evaluation(void) {
    // Create a PreferenceNode
    Node* pref_node = create_preference_node("Test Preference", 0.0f, 0.0f,
                                           PREFERENCE_TYPE_OPTIMIZATION, 1,
                                           "Optimization goal",
                                           3.7f, NULL, PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(pref_node);

    // Test evaluation
    float result = evaluate_preference_node(pref_node);
    CU_ASSERT_EQUAL(result, 3.7f); // Should return the weight

    // Clean up
    delete_node(pref_node);
}

void test_constraint_node_evaluation(void) {
    // Create a ConstraintNode
    Node* constraint_node = create_constraint_node("Test Constraint", 0.0f, 0.0f,
                                                  CONSTRAINT_TYPE_TEAM, 1,
                                                  "Team constraint",
                                                  NULL, 3, PREFERENCE_REQUIRED);
    CU_ASSERT_PTR_NOT_NULL(constraint_node);

    // Test evaluation
    PreferenceLevel result = evaluate_constraint_node(constraint_node);
    CU_ASSERT_EQUAL(result, PREFERENCE_REQUIRED); // Should return the level

    // Clean up
    delete_node(constraint_node);
}

void test_time_constraint_evaluation(void) {
    // Create a TimeConstraintNode
    int preferred_days[] = {1, 3}; // Monday, Wednesday
    TimeSlot preferred_slots[] = {
        {1, 540, 1020} // Monday 9:00-17:00
    };
    int blackout_days[] = {0}; // Sunday

    Node* time_node = create_time_constraint_node("Test Time", 0.0f, 0.0f,
                                                preferred_days, 2,
                                                preferred_slots, 1,
                                                blackout_days, 1,
                                                PREFERENCE_PREFERRED);
    CU_ASSERT_PTR_NOT_NULL(time_node);

    // Test blackout day
    PreferenceLevel result = evaluate_time_constraint(time_node, 0, 540, 1020); // Sunday
    CU_ASSERT_EQUAL(result, PREFERENCE_FORBIDDEN);

    // Test preferred day and time
    result = evaluate_time_constraint(time_node, 1, 540, 1020); // Monday 9:00-17:00
    CU_ASSERT_EQUAL(result, PREFERENCE_PREFERRED);

    // Test preferred day but different time
    result = evaluate_time_constraint(time_node, 1, 1080, 1140); // Monday 18:00-19:00
    CU_ASSERT_EQUAL(result, PREFERENCE_ACCEPTABLE);

    // Test non-preferred day
    result = evaluate_time_constraint(time_node, 2, 540, 1020); // Tuesday
    CU_ASSERT_EQUAL(result, PREFERENCE_AVOID);

    // Test preferred day but overlapping time
    result = evaluate_time_constraint(time_node, 1, 480, 600); // Monday 8:00-10:00 (overlaps)
    CU_ASSERT_EQUAL(result, PREFERENCE_ACCEPTABLE);

    // Clean up
    delete_node(time_node);
}


/* Main test runner */
int main(int argc, char* argv[]) {
    (void)argc;  // Suppress unused parameter warning
    (void)argv;  // Suppress unused parameter warning
    CU_pSuite pSuite = NULL;

    /* Initialize CUnit test registry */
    if (CUE_SUCCESS != CU_initialize_registry()) {
        return CU_get_error();
    }

    /* Add a suite to the registry */
    pSuite = CU_add_suite("TT_Planner_Test_Suite", init_test_suite, clean_test_suite);
    if (NULL == pSuite) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    /* Add the tests to the suite */
    if ((NULL == CU_add_test(pSuite, "test_example", test_example))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_club_structure", test_club_structure))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_preference_enum", test_preference_enum))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_csv_parsing", test_csv_parsing))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_data_validation", test_data_validation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_season_config_loading", test_season_config_loading))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_node_creation", test_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_node_connections", test_node_connections))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_team_node_creation", test_team_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_team_selection", test_team_selection))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_time_constraint_node_creation", test_time_constraint_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_time_constraint_evaluation", test_time_constraint_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_venue_constraint_node_creation", test_venue_constraint_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_venue_constraint_evaluation", test_venue_constraint_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_conditional_node_creation", test_conditional_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_conditional_node_evaluation", test_conditional_node_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_date_range_node_creation", test_date_range_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_date_range_node_evaluation", test_date_range_node_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_frequency_node_creation", test_frequency_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_frequency_node_evaluation", test_frequency_node_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_constraint_node_creation", test_constraint_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_constraint_node_evaluation", test_constraint_node_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_preference_node_creation", test_preference_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_preference_node_evaluation", test_preference_node_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_rule_translation", test_rule_translation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_round_robin_generation", test_round_robin_generation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_time_slot_assignment", test_time_slot_assignment))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_venue_assignment", test_venue_assignment))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    /* Run all tests using the basic interface */
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();

    /* Clean up registry and return */
    CU_cleanup_registry();
    return CU_get_error();
}