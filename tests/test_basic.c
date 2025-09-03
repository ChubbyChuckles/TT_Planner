#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/data_structures.h"
#include "../include/data_input.h"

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