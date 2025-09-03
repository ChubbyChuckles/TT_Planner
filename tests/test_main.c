#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/data_structures.h"
#include "../include/data_input.h"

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

    /* Run all tests using the basic interface */
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();

    /* Clean up registry and return */
    CU_cleanup_registry();
    return CU_get_error();
}