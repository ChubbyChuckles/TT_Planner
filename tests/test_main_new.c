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

/* Include test functions from other files */
#include "test_basic.c"
#include "test_data.c"
#include "test_nodes.c"
#include "test_constraints.c"
#include "test_scheduler.c"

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
    // Basic tests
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

    // Data tests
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

    // Node tests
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

    // Constraint tests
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

    if ((NULL == CU_add_test(pSuite, "test_preference_node_creation", test_preference_node_creation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_preference_node_evaluation", test_preference_node_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_constraint_node_evaluation", test_constraint_node_evaluation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    // Scheduler tests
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

    if ((NULL == CU_add_test(pSuite, "test_rule_translation", test_rule_translation))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_preference_scoring", test_preference_scoring))) {
        CU_cleanup_registry();
        return CU_get_error();
    }

    if ((NULL == CU_add_test(pSuite, "test_preference_weight_calculation", test_preference_weight_calculation))) {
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