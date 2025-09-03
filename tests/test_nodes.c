#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/data_structures.h"
#include "../include/data_input.h"
#include "../include/rule_engine.h"

/* Test cases */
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