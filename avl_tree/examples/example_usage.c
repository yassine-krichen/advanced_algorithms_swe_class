/*******************************************************************************
 * AVL TREE - EXAMPLE USAGE
 * 
 * This file demonstrates how to use the AVL tree library.
 * It shows all the major operations:
 * - Creating nodes
 * - Inserting elements
 * - Deleting elements
 * - Searching for elements
 * - Traversing the tree
 * - Visualizing the tree structure
 * - Validating the tree
 * - Cleaning up memory
 * 
 * COMPILE:
 * gcc -Wall -Wextra -std=c99 src/avl_tree.c examples/example_usage.c -o build/example
 * 
 * RUN:
 * ./build/example
 ******************************************************************************/

#include "../src/avl_tree.h"

/**
 * Function to print a separator line for better readability
 */
void print_separator(const char* title) {
    printf("\n");
    printf("========================================\n");
    printf(" %s\n", title);
    printf("========================================\n");
}

/**
 * Main function demonstrating AVL tree operations
 */
int main() {
    AVLNode* root = NULL;  // Initialize empty tree
    
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   AVL TREE DEMONSTRATION PROGRAM       ║\n");
    printf("╔════════════════════════════════════════╗\n");
    
    
    /***************************************************************************
     * DEMONSTRATION 1: Basic Insertions
     ***************************************************************************/
    print_separator("DEMO 1: Basic Insertions");
    
    printf("Inserting values: 10, 20, 30\n");
    printf("Note: Inserting 10, 20, 30 in sequence would create\n");
    printf("an unbalanced tree, but AVL tree will rebalance automatically!\n\n");
    
    root = avl_insert(root, 10);
    printf("After inserting 10:\n");
    print_tree(root, 0);
    
    root = avl_insert(root, 20);
    printf("\nAfter inserting 20:\n");
    print_tree(root, 0);
    
    root = avl_insert(root, 30);
    printf("\nAfter inserting 30 (triggers LEFT rotation):\n");
    print_tree(root, 0);
    
    printf("\nTree is now balanced! Root changed from 10 to 20.\n");
    
    
    /***************************************************************************
     * DEMONSTRATION 2: More Complex Insertions
     ***************************************************************************/
    print_separator("DEMO 2: Building a Larger Tree");
    
    printf("Inserting more values: 40, 50, 25, 15, 5\n\n");
    
    int values[] = {40, 50, 25, 15, 5};
    int num_values = sizeof(values) / sizeof(values[0]);
    
    for (int i = 0; i < num_values; i++) {
        root = avl_insert(root, values[i]);
        printf("After inserting %d:\n", values[i]);
        print_tree(root, 0);
        printf("\n");
    }
    
    
    /***************************************************************************
     * DEMONSTRATION 3: Tree Traversals
     ***************************************************************************/
    print_separator("DEMO 3: Tree Traversals");
    
    printf("Current tree structure:\n");
    print_tree(root, 0);
    printf("\n");
    
    printf("Inorder traversal (Left -> Root -> Right):\n");
    printf("This gives us sorted order: ");
    inorder_traversal(root);
    printf("\n\n");
    
    printf("Preorder traversal (Root -> Left -> Right):\n");
    printf("Useful for copying the tree: ");
    preorder_traversal(root);
    printf("\n\n");
    
    printf("Postorder traversal (Left -> Right -> Root):\n");
    printf("Useful for deleting the tree: ");
    postorder_traversal(root);
    printf("\n");
    
    
    /***************************************************************************
     * DEMONSTRATION 4: Searching
     ***************************************************************************/
    print_separator("DEMO 4: Searching for Elements");
    
    int search_keys[] = {25, 100, 5};
    int num_search = sizeof(search_keys) / sizeof(search_keys[0]);
    
    for (int i = 0; i < num_search; i++) {
        int key = search_keys[i];
        printf("Searching for %d: ", key);
        
        AVLNode* result = avl_search(root, key);
        if (result != NULL) {
            printf("FOUND! ");
            print_node_info(result);
        } else {
            printf("NOT FOUND\n");
        }
    }
    
    
    /***************************************************************************
     * DEMONSTRATION 5: Deletion
     ***************************************************************************/
    print_separator("DEMO 5: Deletion Operations");
    
    printf("Current tree before deletions:\n");
    print_tree(root, 0);
    printf("\n");
    
    // Delete a leaf node
    printf("Deleting 5 (leaf node):\n");
    root = avl_delete(root, 5);
    print_tree(root, 0);
    printf("\n");
    
    // Delete a node with one child
    printf("Deleting 50 (node with potential one child):\n");
    root = avl_delete(root, 50);
    print_tree(root, 0);
    printf("\n");
    
    // Delete a node with two children
    printf("Deleting 20 (node with two children):\n");
    root = avl_delete(root, 20);
    print_tree(root, 0);
    printf("\n");
    
    printf("Final tree after deletions:\n");
    printf("Inorder: ");
    inorder_traversal(root);
    printf("\n");
    
    
    /***************************************************************************
     * DEMONSTRATION 6: Validation
     ***************************************************************************/
    print_separator("DEMO 6: Tree Validation");
    
    printf("Checking if the tree is a valid AVL tree...\n");
    if (is_valid_avl(root)) {
        printf("✓ Tree is a VALID AVL tree!\n");
        printf("  - BST property satisfied\n");
        printf("  - Balance property satisfied (all balance factors in [-1, 1])\n");
        printf("  - Balance factors are correctly stored and updated\n");
    } else {
        printf("✗ Tree is INVALID!\n");
    }
    
    
    /***************************************************************************
     * DEMONSTRATION 7: Trigger Different Rotation Cases
     ***************************************************************************/
    print_separator("DEMO 7: Demonstrating All Rotation Types");
    
    // Clean up and create a fresh tree for demonstrations
    free_tree(root);
    root = NULL;
    
    // LEFT-LEFT case (Right Rotation)
    printf("LEFT-LEFT case (triggers RIGHT rotation):\n");
    printf("Inserting: 30, 20, 10\n\n");
    root = avl_insert(root, 30);
    root = avl_insert(root, 20);
    root = avl_insert(root, 10);
    print_tree(root, 0);
    printf("\n");
    
    free_tree(root);
    root = NULL;
    
    // RIGHT-RIGHT case (Left Rotation)
    printf("\nRIGHT-RIGHT case (triggers LEFT rotation):\n");
    printf("Inserting: 10, 20, 30\n\n");
    root = avl_insert(root, 10);
    root = avl_insert(root, 20);
    root = avl_insert(root, 30);
    print_tree(root, 0);
    printf("\n");
    
    free_tree(root);
    root = NULL;
    
    // LEFT-RIGHT case (Double Rotation)
    printf("\nLEFT-RIGHT case (triggers LEFT-RIGHT double rotation):\n");
    printf("Inserting: 30, 10, 20\n\n");
    root = avl_insert(root, 30);
    root = avl_insert(root, 10);
    root = avl_insert(root, 20);
    print_tree(root, 0);
    printf("\n");
    
    free_tree(root);
    root = NULL;
    
    // RIGHT-LEFT case (Double Rotation)
    printf("\nRIGHT-LEFT case (triggers RIGHT-LEFT double rotation):\n");
    printf("Inserting: 10, 30, 20\n\n");
    root = avl_insert(root, 10);
    root = avl_insert(root, 30);
    root = avl_insert(root, 20);
    print_tree(root, 0);
    
    
    /***************************************************************************
     * DEMONSTRATION 8: Large Tree
     ***************************************************************************/
    print_separator("DEMO 8: Inserting Many Elements");
    
    free_tree(root);
    root = NULL;
    
    printf("Inserting numbers 1 to 15 in sequence:\n");
    printf("A regular BST would become a linked list!\n");
    printf("But AVL tree stays balanced.\n\n");
    
    for (int i = 1; i <= 15; i++) {
        root = avl_insert(root, i);
    }
    
    printf("Final tree structure:\n");
    print_tree(root, 0);
    printf("\n");
    
    printf("Tree height: %d\n", get_height(root));
    printf("For 15 nodes, minimum height is 3, maximum (unbalanced) would be 14\n");
    printf("Our AVL tree achieved height %d - well balanced!\n", get_height(root));
    
    printf("\nInorder traversal (should be sorted 1-15):\n");
    inorder_traversal(root);
    printf("\n");
    
    
    /***************************************************************************
     * DEMONSTRATION 9: Duplicate Insertion
     ***************************************************************************/
    print_separator("DEMO 9: Duplicate Key Handling");
    
    printf("Attempting to insert duplicate key (10):\n");
    root = avl_insert(root, 10);
    printf("Tree remains unchanged when duplicate is inserted.\n");
    
    
    /***************************************************************************
     * DEMONSTRATION 10: Edge Cases
     ***************************************************************************/
    print_separator("DEMO 10: Edge Cases");
    
    printf("1. Deleting from an already deleted position:\n");
    root = avl_delete(root, 100);  // Not in tree
    
    printf("\n2. Searching in empty tree:\n");
    AVLNode* empty_tree = NULL;
    AVLNode* result = avl_search(empty_tree, 42);
    printf("Search result: %s\n", result == NULL ? "NULL (not found)" : "Found");
    
    printf("\n3. Creating a single-node tree:\n");
    AVLNode* single = create_node(42);
    printf("Single node - ");
    print_node_info(single);
    print_tree(single, 0);
    free(single);
    
    
    /***************************************************************************
     * CLEANUP
     ***************************************************************************/
    print_separator("CLEANUP");
    
    printf("Freeing all memory...\n");
    free_tree(root);
    printf("Memory freed successfully!\n");
    printf("Always remember to free your dynamically allocated memory!\n");
    
    
    print_separator("END OF DEMONSTRATION");
    printf("This concludes the AVL tree demonstration.\n");
    printf("You now know how to:\n");
    printf("  ✓ Insert elements\n");
    printf("  ✓ Delete elements\n");
    printf("  ✓ Search for elements\n");
    printf("  ✓ Traverse the tree\n");
    printf("  ✓ Visualize the tree structure\n");
    printf("  ✓ Validate the tree\n");
    printf("  ✓ Understand all rotation cases\n");
    printf("\nHappy coding!\n\n");
    
    return 0;
}
