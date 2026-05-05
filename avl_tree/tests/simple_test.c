/*******************************************************************************
 * AVL TREE - SIMPLE TEST FILE
 * 
 * This is a simpler test file that you can modify to test specific operations
 * without all the demonstration output from example_usage.c
 * 
 * COMPILE:
 * gcc -Wall -Wextra -std=c99 src/avl_tree.c tests/simple_test.c -o build/simple_test
 * 
 * RUN:
 * ./build/simple_test
 ******************************************************************************/

#include "../src/avl_tree.h"

int main() {
    // Create an empty tree
    AVLNode* root = NULL;
    
    printf("=== AVL Tree Simple Test ===\n\n");
    
    // Test 1: Insert some elements
    printf("Inserting: 50, 30, 70, 20, 40, 60, 80\n");
    root = avl_insert(root, 50);
    root = avl_insert(root, 30);
    root = avl_insert(root, 70);
    root = avl_insert(root, 20);
    root = avl_insert(root, 40);
    root = avl_insert(root, 60);
    root = avl_insert(root, 80);
    
    // Print the tree structure
    printf("\nTree structure:\n");
    print_tree(root, 0);
    
    // Print inorder traversal (should be sorted)
    printf("\nInorder traversal: ");
    inorder_traversal(root);
    printf("\n");
    
    // Test 2: Search for elements
    printf("\nSearching for 40: ");
    AVLNode* result = avl_search(root, 40);
    if (result != NULL) {
        printf("FOUND (balance=%d, height=%d)\n", 
               get_balance_factor(result), get_height(result));
    } else {
        printf("NOT FOUND\n");
    }
    
    printf("Searching for 100: ");
    result = avl_search(root, 100);
    if (result != NULL) {
        printf("FOUND\n");
    } else {
        printf("NOT FOUND\n");
    }
    
    // Test 3: Delete an element
    printf("\nDeleting 30...\n");
    root = avl_delete(root, 30);
    
    printf("Tree after deletion:\n");
    print_tree(root, 0);
    
    printf("\nInorder traversal: ");
    inorder_traversal(root);
    printf("\n");
    
    // Test 4: Validate the tree
    printf("\nValidating tree: ");
    if (is_valid_avl(root)) {
        printf("✓ Tree is VALID\n");
    } else {
        printf("✗ Tree is INVALID\n");
    }
    
    // Test 5: Root info
    printf("\nRoot node info:\n");
    print_node_info(root);
    
    // Clean up
    printf("\nFreeing memory...\n");
    free_tree(root);
    printf("Done!\n");
    
    return 0;
}
