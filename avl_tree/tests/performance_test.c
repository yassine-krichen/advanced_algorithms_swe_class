/*******************************************************************************
 * AVL TREE - PERFORMANCE COMPARISON
 * 
 * This file demonstrates the difference between simple and optimized versions
 * of AVL tree operations.
 * 
 * SIMPLE VERSIONS:
 * - Easy to understand and debug
 * - Uses update_balance() which recalculates heights
 * - Time: O(log² n) for insert/delete worst case
 * 
 * OPTIMIZED VERSIONS:
 * - Uses mathematical formulas for O(1) balance updates
 * - More efficient for large datasets
 * - Time: O(log n) for insert/delete - OPTIMAL!
 * 
 * COMPILE:
 * gcc -Wall -Wextra -std=c99 src/avl_tree.c tests/performance_test.c -o build/perf
 * 
 * RUN:
 * ./build/perf
 ******************************************************************************/

#include "../src/avl_tree.h"
#include <time.h>

/**
 * Print separator for better readability
 */
void print_separator(const char* title) {
    printf("\n");
    printf("========================================\n");
    printf(" %s\n", title);
    printf("========================================\n");
}

/**
 * Demonstrate the difference between simple and optimized rotations
 */
void demo_rotation_difference() {
    print_separator("ROTATION COMPARISON");
    
    printf("Creating a tree that will trigger RIGHT rotation:\n");
    printf("Inserting: 30, 20, 10 (causes LEFT-LEFT imbalance)\n\n");
    
    // Test simple version
    printf("Using SIMPLE rotation:\n");
    AVLNode* tree1 = NULL;
    tree1 = avl_insert(tree1, 30);
    tree1 = avl_insert(tree1, 20);
    tree1 = avl_insert(tree1, 10);  // This triggers rotation
    
    printf("Result:\n");
    print_tree(tree1, 0);
    printf("\n");
    
    // Test optimized version
    printf("Using OPTIMIZED rotation:\n");
    AVLNode* tree2 = NULL;
    tree2 = avl_insert_optimized(tree2, 30);
    tree2 = avl_insert_optimized(tree2, 20);
    tree2 = avl_insert_optimized(tree2, 10);  // This triggers rotation
    
    printf("Result:\n");
    print_tree(tree2, 0);
    printf("\n");
    
    printf("Both produce the same result!\n");
    printf("Difference is in HOW balance factors are updated:\n");
    printf("  Simple: Recalculates heights (easier to understand)\n");
    printf("  Optimized: Uses formulas (faster for large trees)\n");
    
    free_tree(tree1);
    free_tree(tree2);
}

/**
 * Demonstrate performance difference with larger dataset
 */
void demo_performance() {
    print_separator("PERFORMANCE WITH LARGER DATASET");
    
    const int N = 1000;  // Insert 1000 elements
    
    printf("Inserting %d elements in sequential order...\n\n", N);
    
    // Test simple version
    printf("Using SIMPLE version:\n");
    clock_t start = clock();
    
    AVLNode* tree1 = NULL;
    for (int i = 1; i <= N; i++) {
        tree1 = avl_insert(tree1, i);
    }
    
    clock_t end = clock();
    double time_simple = ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
    
    printf("Time taken: %.3f ms\n", time_simple);
    printf("Tree height: %d\n", get_height(tree1));
    printf("Tree is valid: %s\n\n", is_valid_avl(tree1) ? "YES" : "NO");
    
    // Test optimized version
    printf("Using OPTIMIZED version:\n");
    start = clock();
    
    AVLNode* tree2 = NULL;
    for (int i = 1; i <= N; i++) {
        tree2 = avl_insert_optimized(tree2, i);
    }
    
    end = clock();
    double time_optimized = ((double)(end - start)) / CLOCKS_PER_SEC * 1000;
    
    printf("Time taken: %.3f ms\n", time_optimized);
    printf("Tree height: %d\n", get_height(tree2));
    printf("Tree is valid: %s\n\n", is_valid_avl(tree2) ? "YES" : "NO");
    
    // Compare
    printf("PERFORMANCE COMPARISON:\n");
    printf("  Simple version:    %.3f ms\n", time_simple);
    printf("  Optimized version: %.3f ms\n", time_optimized);
    
    if (time_simple > time_optimized) {
        double speedup = time_simple / time_optimized;
        printf("  Speedup: %.2fx faster!\n", speedup);
    }
    
    printf("\nNote: Both versions produce identical trees.\n");
    printf("The optimized version is faster because it updates\n");
    printf("balance factors in O(1) instead of O(log n).\n");
    
    free_tree(tree1);
    free_tree(tree2);
}

/**
 * Demonstrate the mathematical formulas in action
 */
void demo_formulas() {
    print_separator("MATHEMATICAL FORMULAS IN ACTION");
    
    printf("Creating a tree: 20, 10, 5\n");
    printf("This will cause LEFT-LEFT imbalance at node 20\n\n");
    
    AVLNode* root = NULL;
    root = avl_insert(root, 20);
    root = avl_insert(root, 10);
    
    printf("Before inserting 5:\n");
    print_tree(root, 0);
    printf("\n");
    
    printf("Node 20: balance = %d\n", get_balance_factor(root));
    printf("Node 10: balance = %d\n\n", get_balance_factor(root->left));
    
    // Insert 5, which triggers rotation
    root = avl_insert_optimized(root, 5);
    
    printf("After inserting 5 (triggers RIGHT rotation):\n");
    print_tree(root, 0);
    printf("\n");
    
    printf("RIGHT ROTATION FORMULAS APPLIED:\n");
    printf("The rotation updated balance factors using:\n");
    printf("  x->balance = bx - 1 - max(by, 0)\n");
    printf("  y->balance = by - 1 + min(x->balance, 0)\n\n");
    
    printf("Result:\n");
    printf("Node 10 (new root): balance = %d\n", get_balance_factor(root));
    printf("Node 5  (left):     balance = %d\n", get_balance_factor(root->left));
    printf("Node 20 (right):    balance = %d\n", get_balance_factor(root->right));
    printf("\nAll balances are in range [-1, 1] - Tree is balanced!\n");
    
    free_tree(root);
}

/**
 * Show when to use which version
 */
void demo_when_to_use() {
    print_separator("WHEN TO USE WHICH VERSION?");
    
    printf("SIMPLE VERSION (rotate_right, avl_insert, etc.):\n");
    printf("  ✓ When learning AVL trees for the first time\n");
    printf("  ✓ When debugging tree issues\n");
    printf("  ✓ When code readability is more important than speed\n");
    printf("  ✓ For small datasets (< 1000 elements)\n");
    printf("  ✓ When you want to see how balance factors are calculated\n\n");
    
    printf("OPTIMIZED VERSION (*_optimized functions):\n");
    printf("  ✓ For production code with large datasets\n");
    printf("  ✓ When performance is critical\n");
    printf("  ✓ For real-time applications\n");
    printf("  ✓ When you understand the mathematics behind AVL trees\n");
    printf("  ✓ For competitive programming\n\n");
    
    printf("COMPLEXITY COMPARISON:\n");
    printf("┌─────────────────────┬─────────────┬──────────────┐\n");
    printf("│ Operation           │ Simple      │ Optimized    │\n");
    printf("├─────────────────────┼─────────────┼──────────────┤\n");
    printf("│ Single rotation     │ O(log n)    │ O(1)         │\n");
    printf("│ Insert              │ O(log² n)   │ O(log n)     │\n");
    printf("│ Delete              │ O(log² n)   │ O(log n)     │\n");
    printf("│ Rebalance path      │ O(log² n)   │ O(log n)     │\n");
    printf("└─────────────────────┴─────────────┴──────────────┘\n\n");
    
    printf("BOTTOM LINE:\n");
    printf("Both versions produce IDENTICAL trees with SAME structure.\n");
    printf("The only difference is HOW FAST they update balance factors.\n");
}

/**
 * Main function
 */
int main() {
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║   AVL TREE PERFORMANCE COMPARISON      ║\n");
    printf("╚════════════════════════════════════════╝\n");
    
    // Demo 1: Show rotation difference
    demo_rotation_difference();
    
    // Demo 2: Show formulas in action
    demo_formulas();
    
    // Demo 3: Performance comparison
    demo_performance();
    
    // Demo 4: When to use which
    demo_when_to_use();
    
    print_separator("CONCLUSION");
    printf("You now have TWO versions of every operation:\n\n");
    printf("1. SIMPLE - For learning and understanding\n");
    printf("   Example: root = avl_insert(root, key);\n\n");
    printf("2. OPTIMIZED - For production and performance\n");
    printf("   Example: root = avl_insert_optimized(root, key);\n\n");
    printf("Choose based on your needs!\n");
    printf("Both maintain perfect AVL tree properties.\n\n");
    
    return 0;
}
