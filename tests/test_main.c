#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/data_structures.h"
#include "../include/data_input.h"
#include "../include/rule_engine.h"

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

    /* Run all tests using the basic interface */
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();

    /* Clean up registry and return */
    CU_cleanup_registry();
    return CU_get_error();
}