#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/data_structures.h"
#include "../include/data_input.h"

/* Test cases */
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