/*******************************************************************************
 * AVL TREE LIBRARY - HEADER FILE
 * 
 * This header file defines the interface for a complete AVL (Adelson-Velsky 
 * and Landis) tree implementation. An AVL tree is a self-balancing binary 
 * search tree where the heights of the two child subtrees of any node differ 
 * by at most one.
 * 
 * BALANCE FACTOR DEFINITION:
 * balance = height(left_subtree) - height(right_subtree)
 * 
 * Valid balance factors: -1, 0, 1
 * If balance factor is outside this range, rebalancing is needed
 * 
 * TWO VERSIONS PROVIDED:
 * 1. Simple versions (rotate_right, avl_insert, etc.)
 *    - Easy to understand and debug
 *    - Perfect for learning
 *    - Time: O(log² n) worst case for insert/delete
 * 
 * 2. Optimized versions (*_optimized functions)
 *    - Uses O(1) mathematical formulas for balance updates
 *    - Recommended for production code
 *    - Time: O(log n) for insert/delete - OPTIMAL!
 ******************************************************************************/

#ifndef AVL_TREE_H
#define AVL_TREE_H

#include <stdio.h>
#include <stdlib.h>

/*******************************************************************************
 * DATA STRUCTURES
 ******************************************************************************/

/**
 * AVL Tree Node Structure
 * 
 * Each node contains:
 * - key: The value stored in the node (integer for this implementation)
 * - balance: The balance factor of this node
 *            (height of left subtree - height of right subtree)
 * - left: Pointer to the left child
 * - right: Pointer to the right child
 * 
 * Visual representation:
 *        [key=10, bal=0]
 *        /             \
 *   [key=5, bal=0]  [key=15, bal=0]
 * 
 * Balance factor interpretation:
 * - balance = 0:  Both subtrees have equal height (perfectly balanced)
 * - balance > 0:  Left subtree is taller (left-heavy)
 * - balance < 0:  Right subtree is taller (right-heavy)
 * - Valid range: -1, 0, or 1 (for balanced AVL tree)
 */
typedef struct AVLNode {
    int key;                    // Value stored in the node
    int balance;                // Balance factor (left height - right height)
    struct AVLNode* left;       // Pointer to left child
    struct AVLNode* right;      // Pointer to right child
} AVLNode;


/*******************************************************************************
 * CORE FUNCTIONS - Node Creation and Utility
 ******************************************************************************/

/**
 * Create a new AVL tree node
 * 
 * @param key The integer value to store in the node
 * @return Pointer to the newly created node
 */
AVLNode* create_node(int key);

/**
 * Get the height of a node
 * 
 * This function recursively calculates the height of a subtree.
 * Height is the length of the longest path from this node to a leaf.
 * - Leaf nodes have height 0
 * - NULL nodes have height -1
 * 
 * Note: This is a helper function. The balance factor is stored in each node,
 * but we sometimes need to calculate height for validation and display.
 * 
 * @param node The node to get the height of
 * @return Height of the node (-1 if node is NULL)
 */
int get_height(AVLNode* node);

/**
 * Get the balance factor of a node
 * 
 * This simply returns the balance field stored in the node.
 * Balance Factor = height(left subtree) - height(right subtree)
 * 
 * For a balanced AVL tree, this should always be -1, 0, or 1.
 * 
 * @param node The node to get the balance factor from
 * @return Balance factor stored in the node (0 if node is NULL)
 */
int get_balance_factor(AVLNode* node);

/**
 * Update the balance factor of a node based on its children's heights
 * 
 * This function calculates the heights of the left and right subtrees
 * and updates the balance field of the node.
 * 
 * Balance = height(left subtree) - height(right subtree)
 * 
 * @param node The node to update
 */
void update_balance(AVLNode* node);


/*******************************************************************************
 * ROTATION FUNCTIONS
 * 
 * These functions perform tree rotations to maintain AVL tree balance.
 * Each rotation maintains the binary search tree property while adjusting
 * the tree structure to balance it.
 ******************************************************************************/

/**
 * RIGHT ROTATION (for Left-Heavy trees)
 * 
 * Before:           After:
 *       y           x
 *      / \         / \
 *     x   C  =>   A   y
 *    / \             / \
 *   A   B           B   C
 * 
 * @param y The root of the unbalanced subtree
 * @return The new root of the rotated subtree (x)
 */
AVLNode* rotate_right(AVLNode* y);

/**
 * LEFT ROTATION (for Right-Heavy trees)
 * 
 * Before:         After:
 *     x             y
 *    / \           / \
 *   A   y    =>   x   C
 *      / \       / \
 *     B   C     A   B
 * 
 * @param x The root of the unbalanced subtree
 * @return The new root of the rotated subtree (y)
 */
AVLNode* rotate_left(AVLNode* x);

/**
 * LEFT-RIGHT ROTATION (for Left-Right case)
 * 
 * First do left rotation on left child, then right rotation on root
 * 
 * Step 1: Left rotation on x    Step 2: Right rotation on z
 *       z                            z                      y
 *      / \                          / \                    / \
 *     x   D                        y   D                  x   z
 *    / \          =>              / \         =>         / \ / \
 *   A   y                        x   C                  A  B C  D
 *      / \                      / \
 *     B   C                    A   B
 * 
 * @param z The root of the unbalanced subtree
 * @return The new root of the rotated subtree (y)
 */
AVLNode* rotate_left_right(AVLNode* z);

/**
 * RIGHT-LEFT ROTATION (for Right-Left case)
 * 
 * First do right rotation on right child, then left rotation on root
 * 
 * Step 1: Right rotation on z   Step 2: Left rotation on x
 *     x                            x                        y
 *    / \                          / \                      / \
 *   A   z                        A   y                    x   z
 *      / \        =>                / \        =>        / \ / \
 *     y   D                        B   z                A  B C  D
 *    / \                              / \
 *   B   C                            C   D
 * 
 * @param x The root of the unbalanced subtree
 * @return The new root of the rotated subtree (y)
 */
AVLNode* rotate_right_left(AVLNode* x);


/*******************************************************************************
 * OPTIMIZED ROTATION FUNCTIONS - O(1) BALANCE UPDATES
 * 
 * These functions use mathematical formulas to update balance factors in O(1)
 * time instead of recalculating heights. This is significantly more efficient
 * for large datasets.
 * 
 * PERFORMANCE:
 * - Simple rotations: O(log n) per rotation (due to height recalculation)
 * - Optimized rotations: O(1) per rotation (using mathematical formulas)
 * 
 * RECOMMENDED USAGE:
 * - Use simple versions (above) for: Learning, debugging, small datasets
 * - Use optimized versions (below) for: Production code, large datasets
 ******************************************************************************/

/**
 * RIGHT ROTATION - OPTIMIZED (O(1))
 * 
 * Updates balance factors using mathematical formulas:
 *   x->balance = bx - 1 - max(by, 0)
 *   y->balance = by - 1 + min(x->balance, 0)
 * 
 * @param y The root of the unbalanced subtree
 * @return The new root of the rotated subtree (x)
 */
AVLNode* rotate_right_optimized(AVLNode* y);

/**
 * LEFT ROTATION - OPTIMIZED (O(1))
 * 
 * Updates balance factors using mathematical formulas:
 *   y->balance = by + 1 + max(bx, 0)
 *   x->balance = bx + 1 - min(y->balance, 0)
 * 
 * @param x The root of the unbalanced subtree
 * @return The new root of the rotated subtree (y)
 */
AVLNode* rotate_left_optimized(AVLNode* x);

/**
 * LEFT-RIGHT ROTATION - OPTIMIZED (O(1))
 * 
 * Performs two optimized rotations (each O(1))
 * Total: O(1)
 * 
 * @param z The root of the unbalanced subtree
 * @return The new root of the rotated subtree
 */
AVLNode* rotate_left_right_optimized(AVLNode* z);

/**
 * RIGHT-LEFT ROTATION - OPTIMIZED (O(1))
 * 
 * Performs two optimized rotations (each O(1))
 * Total: O(1)
 * 
 * @param x The root of the unbalanced subtree
 * @return The new root of the rotated subtree
 */
AVLNode* rotate_right_left_optimized(AVLNode* x);


/*******************************************************************************
 * REBALANCING FUNCTION
 ******************************************************************************/

/**
 * Rebalance a node if it has become unbalanced
 * 
 * This function checks the balance factor and performs the appropriate
 * rotation(s) to restore balance. It handles all four cases:
 * 
 * 1. LEFT-LEFT case (balance > 1 and left child is left-heavy)
 *    Solution: Single right rotation
 * 
 * 2. LEFT-RIGHT case (balance > 1 and left child is right-heavy)
 *    Solution: Left-Right double rotation
 * 
 * 3. RIGHT-RIGHT case (balance < -1 and right child is right-heavy)
 *    Solution: Single left rotation
 * 
 * 4. RIGHT-LEFT case (balance < -1 and right child is left-heavy)
 *    Solution: Right-Left double rotation
 * 
 * @param node The node to rebalance
 * @return The new root of the rebalanced subtree
 */
AVLNode* rebalance(AVLNode* node);

/**
 * Rebalance a node - OPTIMIZED VERSION (O(1) per rotation)
 * 
 * This version uses optimized rotations with O(1) balance factor updates.
 * 
 * PERFORMANCE:
 * - Simple version: O(log n) per node on rebalancing path
 * - Optimized version: O(1) per node on rebalancing path
 * 
 * For rebalancing after insert/delete:
 * - Simple: O(h) nodes * O(h) per node = O(h²) worst case
 * - Optimized: O(h) nodes * O(1) per node = O(h) - OPTIMAL!
 * 
 * @param node The node to rebalance
 * @return The new root of the rebalanced subtree
 */
AVLNode* rebalance_optimized(AVLNode* node);


/*******************************************************************************
 * INSERT AND DELETE OPERATIONS
 ******************************************************************************/

/**
 * Insert a new key into the AVL tree
 * 
 * This function inserts a new key while maintaining the AVL tree properties:
 * 1. Binary search tree property (left < root < right)
 * 2. Balance property (balance factor in range [-1, 1])
 * 
 * @param node The root of the tree/subtree
 * @param key The key to insert
 * @return The new root of the tree after insertion and rebalancing
 */
AVLNode* avl_insert(AVLNode* node, int key);

/**
 * Delete a key from the AVL tree
 * 
 * This function removes a key while maintaining AVL tree properties.
 * Handles three cases:
 * 1. Node with no children (leaf node)
 * 2. Node with one child
 * 3. Node with two children (replace with inorder successor)
 * 
 * @param node The root of the tree/subtree
 * @param key The key to delete
 * @return The new root of the tree after deletion and rebalancing
 */
AVLNode* avl_delete(AVLNode* node, int key);

/**
 * Insert a new key - OPTIMIZED VERSION (O(log n) total)
 * 
 * Uses optimized rotations with O(1) balance updates.
 * 
 * PERFORMANCE:
 * - Simple version: O(log² n) worst case
 * - Optimized version: O(log n) - OPTIMAL!
 * 
 * RECOMMENDATION: Use this for production code with large datasets.
 * 
 * @param node The root of the tree/subtree
 * @param key The key to insert
 * @return The new root of the tree after insertion and rebalancing
 */
AVLNode* avl_insert_optimized(AVLNode* node, int key);

/**
 * Delete a key - OPTIMIZED VERSION (O(log n) total)
 * 
 * Uses optimized rotations with O(1) balance updates.
 * 
 * PERFORMANCE:
 * - Simple version: O(log² n) worst case
 * - Optimized version: O(log n) - OPTIMAL!
 * 
 * RECOMMENDATION: Use this for production code with large datasets.
 * 
 * @param node The root of the tree/subtree
 * @param key The key to delete
 * @return The new root of the tree after deletion and rebalancing
 */
AVLNode* avl_delete_optimized(AVLNode* node, int key);


/*******************************************************************************
 * HELPER FUNCTIONS
 ******************************************************************************/

/**
 * Find the node with minimum key value in a tree
 * (The leftmost node in the tree)
 * 
 * @param node The root of the tree/subtree
 * @return Pointer to the node with minimum key
 */
AVLNode* find_min_node(AVLNode* node);

/**
 * Search for a key in the AVL tree
 * 
 * @param node The root of the tree/subtree
 * @param key The key to search for
 * @return Pointer to the node if found, NULL otherwise
 */
AVLNode* avl_search(AVLNode* node, int key);


/*******************************************************************************
 * TREE TRAVERSAL AND DISPLAY FUNCTIONS
 ******************************************************************************/

/**
 * Inorder traversal (Left -> Root -> Right)
 * Prints keys in ascending order for a BST
 * 
 * @param node The root of the tree/subtree
 */
void inorder_traversal(AVLNode* node);

/**
 * Preorder traversal (Root -> Left -> Right)
 * 
 * @param node The root of the tree/subtree
 */
void preorder_traversal(AVLNode* node);

/**
 * Postorder traversal (Left -> Right -> Root)
 * 
 * @param node The root of the tree/subtree
 */
void postorder_traversal(AVLNode* node);

/**
 * Print the tree structure in a visual format
 * Shows the tree structure with indentation to represent levels
 * 
 * @param node The root of the tree/subtree
 * @param space The spacing for indentation (pass 0 initially)
 */
void print_tree(AVLNode* node, int space);

/**
 * Print a single node's information (key, balance factor, height)
 * 
 * @param node The node to print
 */
void print_node_info(AVLNode* node);


/*******************************************************************************
 * MEMORY MANAGEMENT
 ******************************************************************************/

/**
 * Free all nodes in the tree (postorder deletion)
 * 
 * @param node The root of the tree to free
 */
void free_tree(AVLNode* node);


/*******************************************************************************
 * VALIDATION FUNCTIONS
 ******************************************************************************/

/**
 * Check if a tree is a valid AVL tree
 * Verifies both BST property and balance property
 * 
 * @param node The root of the tree
 * @return 1 if valid, 0 otherwise
 */
int is_valid_avl(AVLNode* node);

/**
 * Get the maximum of two integers
 * Helper function for height calculations
 * 
 * @param a First integer
 * @param b Second integer
 * @return The maximum of a and b
 */
int max(int a, int b);

#endif /* AVL_TREE_H */
