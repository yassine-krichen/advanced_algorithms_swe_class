/*******************************************************************************
 * AVL TREE - COMPREHENSIVE TEST SUITE
 * 
 * This file thoroughly tests all AVL tree operations including edge cases,
 * both simple and optimized versions, and validates correctness.
 * 
 * COMPILE:
 * gcc -Wall -Wextra -std=c99 src/avl_tree.c tests/comprehensive_test.c -o build/comp_test
 * 
 * RUN:
 * ./build/comp_test
 ******************************************************************************/

#include "../src/avl_tree.h"
#include <assert.h>
#include <string.h>

// Test statistics
int tests_passed = 0;
int tests_failed = 0;

/**
 * Print test header
 */
void test_header(const char* test_name) {
    printf("\n");
    printf("========================================\n");
    printf("TEST: %s\n", test_name);
    printf("========================================\n");
}

/**
 * Assert with message
 */
void assert_test(int condition, const char* message) {
    if (condition) {
        printf("✓ PASS: %s\n", message);
        tests_passed++;
    } else {
        printf("✗ FAIL: %s\n", message);
        tests_failed++;
    }
}

/**
 * Test 1: Basic insertion and structure
 */
void test_basic_insertion() {
    test_header("Basic Insertion");
    
    AVLNode* root = NULL;
    
    // Insert single element
    root = avl_insert(root, 10);
    assert_test(root != NULL, "Root should not be NULL after insertion");
    assert_test(root->key == 10, "Root key should be 10");
    assert_test(root->balance == 0, "Single node should have balance 0");
    
    // Insert left and right children
    root = avl_insert(root, 5);
    root = avl_insert(root, 15);
    
    assert_test(root->left != NULL, "Left child should exist");
    assert_test(root->right != NULL, "Right child should exist");
    assert_test(root->left->key == 5, "Left child should be 5");
    assert_test(root->right->key == 15, "Right child should be 15");
    assert_test(root->balance == 0, "Balanced tree should have balance 0 at root");
    assert_test(is_valid_avl(root), "Tree should be valid AVL");
    
    free_tree(root);
}

/**
 * Test 2: All rotation cases
 */
void test_all_rotations() {
    test_header("All Rotation Cases");
    
    // Test LEFT-LEFT case (right rotation)
    printf("\n--- LEFT-LEFT Case (Right Rotation) ---\n");
    AVLNode* root1 = NULL;
    root1 = avl_insert(root1, 30);
    root1 = avl_insert(root1, 20);
    root1 = avl_insert(root1, 10);  // Triggers rotation
    
    assert_test(root1->key == 20, "LL case: Root should be 20 after rotation");
    assert_test(root1->left->key == 10, "LL case: Left child should be 10");
    assert_test(root1->right->key == 30, "LL case: Right child should be 30");
    assert_test(is_valid_avl(root1), "LL case: Tree should be valid");
    free_tree(root1);
    
    // Test RIGHT-RIGHT case (left rotation)
    printf("\n--- RIGHT-RIGHT Case (Left Rotation) ---\n");
    AVLNode* root2 = NULL;
    root2 = avl_insert(root2, 10);
    root2 = avl_insert(root2, 20);
    root2 = avl_insert(root2, 30);  // Triggers rotation
    
    assert_test(root2->key == 20, "RR case: Root should be 20 after rotation");
    assert_test(root2->left->key == 10, "RR case: Left child should be 10");
    assert_test(root2->right->key == 30, "RR case: Right child should be 30");
    assert_test(is_valid_avl(root2), "RR case: Tree should be valid");
    free_tree(root2);
    
    // Test LEFT-RIGHT case (double rotation)
    printf("\n--- LEFT-RIGHT Case (Double Rotation) ---\n");
    AVLNode* root3 = NULL;
    root3 = avl_insert(root3, 30);
    root3 = avl_insert(root3, 10);
    root3 = avl_insert(root3, 20);  // Triggers rotation
    
    assert_test(root3->key == 20, "LR case: Root should be 20 after rotation");
    assert_test(root3->left->key == 10, "LR case: Left child should be 10");
    assert_test(root3->right->key == 30, "LR case: Right child should be 30");
    assert_test(is_valid_avl(root3), "LR case: Tree should be valid");
    free_tree(root3);
    
    // Test RIGHT-LEFT case (double rotation)
    printf("\n--- RIGHT-LEFT Case (Double Rotation) ---\n");
    AVLNode* root4 = NULL;
    root4 = avl_insert(root4, 10);
    root4 = avl_insert(root4, 30);
    root4 = avl_insert(root4, 20);  // Triggers rotation
    
    assert_test(root4->key == 20, "RL case: Root should be 20 after rotation");
    assert_test(root4->left->key == 10, "RL case: Left child should be 10");
    assert_test(root4->right->key == 30, "RL case: Right child should be 30");
    assert_test(is_valid_avl(root4), "RL case: Tree should be valid");
    free_tree(root4);
}

/**
 * Test 3: Sequential insertions (worst case for unbalanced BST)
 */
void test_sequential_insertion() {
    test_header("Sequential Insertions (1 to 100)");
    
    AVLNode* root = NULL;
    
    // Insert 1 to 100 in order (would create linked list in normal BST)
    for (int i = 1; i <= 100; i++) {
        root = avl_insert(root, i);
    }
    
    int height = get_height(root);
    assert_test(height <= 10, "Height should be log(n) - around 7 for 100 nodes");
    printf("  Height of 100-node sequential tree: %d (optimal: ~7)\n", height);
    assert_test(is_valid_avl(root), "Sequential insertion tree should be valid");
    
    // Verify inorder traversal
    printf("  Verifying all 100 elements are present...\n");
    int all_found = 1;
    for (int i = 1; i <= 100; i++) {
        if (avl_search(root, i) == NULL) {
            all_found = 0;
            break;
        }
    }
    assert_test(all_found, "All 100 elements should be searchable");
    
    free_tree(root);
}

/**
 * Test 4: Deletions
 */
void test_deletions() {
    test_header("Deletion Operations");
    
    AVLNode* root = NULL;
    
    // Build a tree
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    int n = sizeof(values) / sizeof(values[0]);
    
    for (int i = 0; i < n; i++) {
        root = avl_insert(root, values[i]);
    }
    
    printf("\n--- Initial tree ---\n");
    print_tree(root, 0);
    
    // Test deletion of leaf node
    printf("\n--- Deleting leaf (10) ---\n");
    root = avl_delete(root, 10);
    assert_test(avl_search(root, 10) == NULL, "10 should not be found after deletion");
    assert_test(is_valid_avl(root), "Tree should be valid after leaf deletion");
    
    // Test deletion of node with one child
    printf("\n--- Deleting node with one child (25) ---\n");
    root = avl_delete(root, 25);
    assert_test(avl_search(root, 25) == NULL, "25 should not be found after deletion");
    assert_test(is_valid_avl(root), "Tree should be valid after one-child deletion");
    
    // Test deletion of node with two children
    printf("\n--- Deleting node with two children (30) ---\n");
    root = avl_delete(root, 30);
    assert_test(avl_search(root, 30) == NULL, "30 should not be found after deletion");
    assert_test(is_valid_avl(root), "Tree should be valid after two-children deletion");
    
    // Delete root
    printf("\n--- Deleting root ---\n");
    int root_key = root->key;
    root = avl_delete(root, root_key);
    assert_test(avl_search(root, root_key) == NULL, "Old root should not be found");
    assert_test(is_valid_avl(root), "Tree should be valid after root deletion");
    
    printf("\n--- Final tree ---\n");
    print_tree(root, 0);
    
    free_tree(root);
}

/**
 * Test 5: Search operations
 */
void test_search() {
    test_header("Search Operations");
    
    AVLNode* root = NULL;
    
    // Insert elements
    for (int i = 10; i <= 100; i += 10) {
        root = avl_insert(root, i);
    }
    
    // Test successful searches
    for (int i = 10; i <= 100; i += 10) {
        AVLNode* result = avl_search(root, i);
        assert_test(result != NULL && result->key == i, "Should find existing key");
    }
    
    // Test unsuccessful searches
    int not_present[] = {5, 15, 25, 105, -10};
    for (int i = 0; i < 5; i++) {
        AVLNode* result = avl_search(root, not_present[i]);
        assert_test(result == NULL, "Should not find non-existent key");
    }
    
    free_tree(root);
}

/**
 * Test 6: Edge cases
 */
void test_edge_cases() {
    test_header("Edge Cases");
    
    // Test 1: Empty tree operations
    AVLNode* root = NULL;
    assert_test(avl_search(root, 10) == NULL, "Search in empty tree should return NULL");
    assert_test(get_height(root) == -1, "Height of empty tree should be -1");
    assert_test(is_valid_avl(root), "Empty tree is valid");
    
    // Test 2: Single node
    root = avl_insert(root, 42);
    assert_test(get_height(root) == 0, "Height of single node should be 0");
    assert_test(root->balance == 0, "Balance of single node should be 0");
    
    // Delete single node
    root = avl_delete(root, 42);
    assert_test(root == NULL, "Tree should be NULL after deleting only node");
    
    // Test 3: Duplicate insertion
    root = avl_insert(root, 10);
    root = avl_insert(root, 10);  // Duplicate
    int count = 0;
    if (root->key == 10) count++;
    if (root->left && root->left->key == 10) count++;
    if (root->right && root->right->key == 10) count++;
    assert_test(count == 1, "Duplicate should not be inserted");
    
    free_tree(root);
}

/**
 * Test 7: Optimized vs Simple versions
 */
void test_optimized_vs_simple() {
    test_header("Optimized vs Simple Versions");
    
    printf("\nBuilding identical trees with both versions...\n");
    
    AVLNode* root_simple = NULL;
    AVLNode* root_optimized = NULL;
    
    // Insert same values in both trees
    int values[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45, 65, 75, 85, 90};
    int n = sizeof(values) / sizeof(values[0]);
    
    for (int i = 0; i < n; i++) {
        root_simple = avl_insert(root_simple, values[i]);
        root_optimized = avl_insert_optimized(root_optimized, values[i]);
    }
    
    // Compare structures
    assert_test(root_simple->key == root_optimized->key, "Both should have same root");
    assert_test(get_height(root_simple) == get_height(root_optimized), "Both should have same height");
    assert_test(is_valid_avl(root_simple), "Simple version tree should be valid");
    assert_test(is_valid_avl(root_optimized), "Optimized version tree should be valid");
    
    // Test deletions
    for (int i = 0; i < 5; i++) {
        root_simple = avl_delete(root_simple, values[i]);
        root_optimized = avl_delete_optimized(root_optimized, values[i]);
    }
    
    assert_test(is_valid_avl(root_simple), "Simple version after deletions should be valid");
    assert_test(is_valid_avl(root_optimized), "Optimized version after deletions should be valid");
    
    printf("\nSimple tree structure:\n");
    print_tree(root_simple, 0);
    
    printf("\nOptimized tree structure:\n");
    print_tree(root_optimized, 0);
    
    free_tree(root_simple);
    free_tree(root_optimized);
}

/**
 * Test 8: Stress test
 */
void test_stress() {
    test_header("Stress Test (1000 random operations)");
    
    AVLNode* root = NULL;
    int inserted[1000] = {0};
    int insert_count = 0;
    
    printf("\nPerforming 500 insertions of random values...\n");
    for (int i = 0; i < 500; i++) {
        int value = rand() % 10000;
        if (!inserted[value % 1000]) {
            root = avl_insert(root, value);
            inserted[value % 1000] = 1;
            insert_count++;
        }
    }
    
    assert_test(is_valid_avl(root), "Tree should be valid after random insertions");
    int height = get_height(root);
    printf("  Inserted %d unique values, tree height: %d\n", insert_count, height);
    
    printf("\nPerforming 250 deletions...\n");
    int delete_count = 0;
    for (int i = 0; i < 1000 && delete_count < 250; i++) {
        if (inserted[i]) {
            root = avl_delete(root, i);
            delete_count++;
            if (delete_count % 50 == 0) {
                assert_test(is_valid_avl(root), "Tree should remain valid during deletions");
            }
        }
    }
    
    printf("  Deleted %d values\n", delete_count);
    assert_test(is_valid_avl(root), "Tree should be valid after random deletions");
    
    free_tree(root);
}

/**
 * Test 9: Balance factor correctness
 */
void test_balance_factors() {
    test_header("Balance Factor Correctness");
    
    AVLNode* root = NULL;
    
    // Build a specific tree
    root = avl_insert(root, 50);
    root = avl_insert(root, 30);
    root = avl_insert(root, 70);
    root = avl_insert(root, 20);
    root = avl_insert(root, 40);
    root = avl_insert(root, 60);
    root = avl_insert(root, 80);
    
    printf("\nTree structure with balance factors:\n");
    print_tree(root, 0);
    
    // Check that stored balance matches calculated balance
    int check_balances(AVLNode* node) {
        if (!node) return 1;
        
        int calc_balance = get_height(node->left) - get_height(node->right);
        if (node->balance != calc_balance) {
            printf("  Balance mismatch at node %d: stored=%d, calculated=%d\n",
                   node->key, node->balance, calc_balance);
            return 0;
        }
        
        return check_balances(node->left) && check_balances(node->right);
    }
    
    assert_test(check_balances(root), "All balance factors should be correctly stored");
    
    free_tree(root);
}

/**
 * Main test runner
 */
int main() {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   AVL TREE COMPREHENSIVE TEST SUITE   ║\n");
    printf("╚════════════════════════════════════════╝\n");
    
    // Run all tests
    test_basic_insertion();
    test_all_rotations();
    test_sequential_insertion();
    test_deletions();
    test_search();
    test_edge_cases();
    test_optimized_vs_simple();
    test_balance_factors();
    test_stress();
    
    // Print summary
    printf("\n");
    printf("════════════════════════════════════════\n");
    printf("TEST SUMMARY\n");
    printf("════════════════════════════════════════\n");
    printf("Tests Passed: %d\n", tests_passed);
    printf("Tests Failed: %d\n", tests_failed);
    printf("Total Tests:  %d\n", tests_passed + tests_failed);
    
    if (tests_failed == 0) {
        printf("\n✓ ALL TESTS PASSED! 🎉\n");
        printf("\nYour AVL tree implementation is working correctly!\n");
    } else {
        printf("\n✗ SOME TESTS FAILED\n");
        printf("\nPlease review the failed tests above.\n");
    }
    
    printf("\n");
    
    return tests_failed == 0 ? 0 : 1;
}
