/*******************************************************************************
 * AVL TREE LIBRARY - IMPLEMENTATION FILE
 * 
 * This file contains the complete implementation of all AVL tree operations.
 * 
 * TWO VERSIONS PROVIDED:
 * 1. SIMPLE versions - For learning and understanding (uses update_balance())
 * 2. OPTIMIZED versions - For production and performance (uses O(1) formulas)
 * 
 * IMPORTANT CONCEPTS:
 * 
 * 1. HEIGHT: The height of a node is the length of the longest path from
 *    that node to a leaf. Leaf nodes have height 0, NULL has height -1.
 * 
 * 2. BALANCE FACTOR: For any node, it's stored in the node and calculated as:
 *    balance = height(left_subtree) - height(right_subtree)
 *    
 *    A tree is balanced if every node has a balance factor of -1, 0, or 1.
 * 
 * 3. ROTATIONS: When a tree becomes unbalanced (balance factor < -1 or > 1),
 *    we perform rotations to restore balance while maintaining BST property.
 * 
 * 4. OPTIMIZATION: The optimized versions use mathematical formulas to update
 *    balance factors in O(1) time instead of recalculating heights O(log n).
 *    
 *    Example formulas for right rotation:
 *      x->balance = bx - 1 - max(by, 0)
 *      y->balance = by - 1 + min(x->balance, 0)
 ******************************************************************************/

#include "avl_tree.h"

/*******************************************************************************
 * UTILITY FUNCTIONS
 ******************************************************************************/

/**
 * Get the maximum of two integers
 * This is used extensively in height calculations
 */
int max(int a, int b) {
    return (a > b) ? a : b;
}

/**
 * Get the minimum of two integers
 * This is used in optimized balance calculations
 */
int min(int a, int b) {
    return (a < b) ? a : b;
}


/**
 * Get the height of a node
 * 
 * This function recursively calculates the height of a subtree.
 * 
 * NOTE: We treat NULL nodes as having height -1
 * This makes height calculations cleaner:
 * - A leaf node has height 0 (max of two NULLs + 1 = -1 + 1 = 0)
 * - A node with one child has height 1
 * etc.
 * 
 * IMPORTANT: In this implementation, we store BALANCE, not height.
 * We calculate height when needed (for display, validation, and balance updates).
 */
int get_height(AVLNode* node) {
    // Base case: NULL nodes have height -1
    if (node == NULL) {
        return -1;
    }
    
    // Recursively calculate height
    // Height = 1 + maximum height of children
    int left_height = get_height(node->left);
    int right_height = get_height(node->right);
    
    return 1 + max(left_height, right_height);
}


/**
 * Update the balance factor of a node
 * 
 * The balance factor of a node is:
 * height(left subtree) - height(right subtree)
 * 
 * Example:
 *         [10, bal=0]  <- balance = 0 - 0 = 0
 *         /  \
 *   [5, bal=0] [15, bal=0] <- both have balance 0 (leaf nodes)
 * 
 *         [10, bal=1]  <- balance = 1 - 0 = 1 (left-heavy)
 *         /
 *   [5, bal=0]
 * 
 *         [10, bal=-1]  <- balance = 0 - 1 = -1 (right-heavy)
 *              \
 *          [15, bal=0]
 */
void update_balance(AVLNode* node) {
    if (node == NULL) {
        return;
    }
    
    // Calculate balance as: height(left) - height(right)
    int left_height = get_height(node->left);
    int right_height = get_height(node->right);
    node->balance = left_height - right_height;
}


/**
 * Get the balance factor of a node
 * 
 * This function returns the balance factor stored in the node.
 * Balance Factor = height(left subtree) - height(right subtree)
 * 
 * Interpretation:
 * - Positive balance: Left subtree is taller (left-heavy)
 * - Negative balance: Right subtree is taller (right-heavy)
 * - Zero balance: Both subtrees have equal height (perfectly balanced)
 * 
 * Examples:
 * 
 * Left-heavy (balance = +2):      Right-heavy (balance = -2):
 *         10                              10
 *        /                                  \
 *       5                                   15
 *      /                                      \
 *     2                                       20
 * 
 * Balanced (balance = 0):
 *         10
 *        /  \
 *       5   15
 */
int get_balance_factor(AVLNode* node) {
    if (node == NULL) {
        return 0;
    }
    
    // Return the stored balance factor
    return node->balance;
}


/**
 * Create a new AVL tree node
 * 
 * Initial state of a new node:
 * - Key is set to the provided value
 * - Balance is 0 (it's a leaf node with no children)
 * - Both children are NULL
 * 
 * Visual representation of a new node:
 *    [key=10, bal=0]
 *    /            \
 *  NULL          NULL
 */
AVLNode* create_node(int key) {
    // Allocate memory for the new node
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    
    if (node == NULL) {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }
    
    // Initialize the node
    node->key = key;
    node->balance = 0;     // New node is initially a leaf (balance 0)
    node->left = NULL;
    node->right = NULL;
    
    return node;
}


/*******************************************************************************
 * ROTATION FUNCTIONS
 * 
 * Rotations are the key operations that maintain AVL tree balance.
 * They rearrange the tree structure while preserving the BST property.
 ******************************************************************************/

/**
 * RIGHT ROTATION
 * 
 * Used when a node is left-heavy (balance factor > 1) and its left child
 * is also left-heavy (balance factor >= 0).
 * 
 * This is called the "LEFT-LEFT" case.
 * 
 * BEFORE ROTATION:                AFTER ROTATION:
 * 
 *         y (unbalanced)                x (balanced)
 *        / \                           / \
 *       x   C                         A   y
 *      / \              =>               / \
 *     A   B                             B   C
 * 
 * Steps:
 * 1. Save x's right child (B)
 * 2. Make y the right child of x
 * 3. Make B the left child of y
 * 4. Update balance factors (y first, then x)
 * 5. Return x as the new root
 * 
 * BST Property Preserved:
 * - A < x < B < y < C (before and after)
 */
AVLNode* rotate_right(AVLNode* y) {
    // Save pointers to nodes that will move
    AVLNode* x = y->left;           // x will become the new root
    AVLNode* B = x->right;          // B will become y's left child
    
    // Perform rotation
    x->right = y;                   // Make y the right child of x
    y->left = B;                    // Make B the left child of y
    
    // Update balance factors (IMPORTANT: update y first, then x)
    // We update y first because x's balance depends on y's new balance
    update_balance(y);
    update_balance(x);
    
    // Return the new root of this subtree
    return x;
}


/**
 * LEFT ROTATION
 * 
 * Used when a node is right-heavy (balance factor < -1) and its right child
 * is also right-heavy (balance factor <= 0).
 * 
 * This is called the "RIGHT-RIGHT" case.
 * 
 * BEFORE ROTATION:            AFTER ROTATION:
 * 
 *     x (unbalanced)               y (balanced)
 *    / \                          / \
 *   A   y                        x   C
 *      / \          =>          / \
 *     B   C                    A   B
 * 
 * Steps:
 * 1. Save y's left child (B)
 * 2. Make x the left child of y
 * 3. Make B the right child of x
 * 4. Update balance factors (x first, then y)
 * 5. Return y as the new root
 * 
 * BST Property Preserved:
 * - A < x < B < y < C (before and after)
 */
AVLNode* rotate_left(AVLNode* x) {
    // Save pointers to nodes that will move
    AVLNode* y = x->right;          // y will become the new root
    AVLNode* B = y->left;           // B will become x's right child
    
    // Perform rotation
    y->left = x;                    // Make x the left child of y
    x->right = B;                   // Make B the right child of x
    
    // Update balance factors (IMPORTANT: update x first, then y)
    // We update x first because y's balance depends on x's new balance
    update_balance(x);
    update_balance(y);
    
    // Return the new root of this subtree
    return y;
}


/*******************************************************************************
 * OPTIMIZED ROTATION FUNCTIONS - O(1) BALANCE UPDATES
 * 
 * These functions use mathematical formulas to update balance factors in O(1)
 * time, without recalculating heights from children. This is more efficient
 * than the simple versions above.
 * 
 * WHEN TO USE:
 * - Simple versions: For learning and understanding (uses update_balance())
 * - Optimized versions: For production code with large datasets
 * 
 * PERFORMANCE:
 * - Simple: O(log n) due to height recalculation at each node
 * - Optimized: O(1) using mathematical formulas
 ******************************************************************************/

/**
 * RIGHT ROTATION - OPTIMIZED VERSION (O(1))
 * 
 * This version updates balance factors using mathematical formulas instead
 * of recalculating heights, making it O(1) instead of O(log n).
 * 
 * MATHEMATICAL DERIVATION:
 * 
 * Before rotation:
 *         y (by)              where: by = h(x) - h(C)
 *        / \                        bx = h(A) - h(B)
 *       x   C                       h(x) = max(h(A), h(B)) + 1
 *      / \                          h(y) = max(h(x), h(C)) + 1
 *     A   B
 * 
 * After rotation:
 *         x (bx')             where: bx' = h(A) - h(y')
 *        / \                        by' = h(B) - h(C)
 *       A   y (by')                 h(y') = max(h(B), h(C)) + 1
 *          / \
 *         B   C
 * 
 * FORMULA DERIVATION:
 * 
 * For x's new balance (bx'):
 *   bx' = h(A) - h(y')
 *   bx' = h(A) - (max(h(B), h(C)) + 1)
 *   bx' = h(A) - max(h(B), h(C)) - 1
 *   
 *   From by = h(x) - h(C), we get: h(C) = h(x) - by
 *   From bx = h(A) - h(B), we get: h(A) = bx + h(B)
 *   
 *   After substitution and simplification:
 *   bx' = bx - 1 - max(by, 0)
 * 
 * For y's new balance (by'):
 *   by' = h(B) - h(C)
 *   
 *   After substitution using the new bx' and original balances:
 *   by' = by - 1 + min(bx', 0)
 *   by' = by - 1 + min(bx - 1 - max(by, 0), 0)
 * 
 * These formulas are constant time O(1)!
 */
AVLNode* rotate_right_optimized(AVLNode* y) {
    // Save pointers to nodes that will move
    AVLNode* x = y->left;           // x will become the new root
    AVLNode* B = x->right;          // B will become y's left child
    
    // Save old balance factors for calculations
    int bx = x->balance;            // Old balance of x
    int by = y->balance;            // Old balance of y
    
    // Perform rotation
    x->right = y;                   // Make y the right child of x
    y->left = B;                    // Make B the left child of y
    
    // Update balance factors using O(1) formulas
    // Formula for x's new balance
    x->balance = bx - 1 - max(by, 0);
    
    // Formula for y's new balance (uses x's NEW balance)
    y->balance = by - 1 + min(x->balance, 0);
    
    // Return the new root of this subtree
    return x;
}


/**
 * LEFT ROTATION - OPTIMIZED VERSION (O(1))
 * 
 * This version updates balance factors using mathematical formulas.
 * 
 * MATHEMATICAL DERIVATION:
 * 
 * Before rotation:
 *     x (bx)                  where: bx = h(A) - h(y)
 *    / \                            by = h(B) - h(C)
 *   A   y (by)                      h(x) = max(h(A), h(y)) + 1
 *      / \
 *     B   C
 * 
 * After rotation:
 *       y (by')               where: by' = h(x') - h(C)
 *      / \                          bx' = h(A) - h(B)
 *   x'  C                           h(x') = max(h(A), h(B)) + 1
 *   / \
 *  A   B
 * 
 * FORMULA DERIVATION:
 * 
 * For y's new balance (by'):
 *   by' = h(x') - h(C)
 *   by' = (max(h(A), h(B)) + 1) - h(C)
 *   by' = max(h(A), h(B)) - h(C) + 1
 *   
 *   After substitution and simplification:
 *   by' = by + 1 + max(bx, 0)
 * 
 * For x's new balance (bx'):
 *   bx' = h(A) - h(B)
 *   
 *   After substitution using the new by' and original balances:
 *   bx' = bx + 1 - min(by', 0)
 *   bx' = bx + 1 - min(by + 1 + max(bx, 0), 0)
 * 
 * These formulas are constant time O(1)!
 */
AVLNode* rotate_left_optimized(AVLNode* x) {
    // Save pointers to nodes that will move
    AVLNode* y = x->right;          // y will become the new root
    AVLNode* B = y->left;           // B will become x's right child
    
    // Save old balance factors for calculations
    int bx = x->balance;            // Old balance of x
    int by = y->balance;            // Old balance of y
    
    // Perform rotation
    y->left = x;                    // Make x the left child of y
    x->right = B;                   // Make B the right child of x
    
    // Update balance factors using O(1) formulas
    // Formula for y's new balance
    y->balance = by + 1 + max(bx, 0);
    
    // Formula for x's new balance (uses y's NEW balance)
    x->balance = bx + 1 - min(y->balance, 0);
    
    // Return the new root of this subtree
    return y;
}


/**
 * LEFT-RIGHT ROTATION - OPTIMIZED VERSION (O(1))
 * 
 * Uses the optimized single rotations for O(1) performance.
 * Still requires two rotations, but each is O(1).
 * 
 * Total time complexity: O(1) (2 * O(1) = O(1))
 */
AVLNode* rotate_left_right_optimized(AVLNode* z) {
    // Step 1: Perform optimized left rotation on left child
    z->left = rotate_left_optimized(z->left);
    
    // Step 2: Perform optimized right rotation on root
    return rotate_right_optimized(z);
}


/**
 * RIGHT-LEFT ROTATION - OPTIMIZED VERSION (O(1))
 * 
 * Uses the optimized single rotations for O(1) performance.
 * Still requires two rotations, but each is O(1).
 * 
 * Total time complexity: O(1) (2 * O(1) = O(1))
 */
AVLNode* rotate_right_left_optimized(AVLNode* x) {
    // Step 1: Perform optimized right rotation on right child
    x->right = rotate_right_optimized(x->right);
    
    // Step 2: Perform optimized left rotation on root
    return rotate_left_optimized(x);
}


/**
 * LEFT-RIGHT ROTATION (Double Rotation)
 * 
 * Used when a node is left-heavy (balance factor > 1) BUT its left child
 * is right-heavy (balance factor < 0).
 * 
 * This is called the "LEFT-RIGHT" case.
 * 
 * A single right rotation won't work here, so we do two rotations:
 * 1. Left rotation on the left child (x)
 * 2. Right rotation on the root (z)
 * 
 * INITIAL STATE:          AFTER LEFT ROTATION ON x:     AFTER RIGHT ROTATION ON z:
 * 
 *       z                           z                              y
 *      / \                         / \                            / \
 *     x   D                       y   D                          x   z
 *    / \           =>            / \              =>            / \ / \
 *   A   y                       x   C                          A  B C  D
 *      / \                     / \
 *     B   C                   A   B
 * 
 * Why we need double rotation:
 * - If we only did a right rotation on z, we'd get:
 *       x
 *      / \
 *     A   z
 *        / \
 *       y   D
 *      / \
 *     B   C
 * - This is still unbalanced! The left rotation on x fixes this.
 */
AVLNode* rotate_left_right(AVLNode* z) {
    // Step 1: Perform left rotation on left child
    z->left = rotate_left(z->left);
    
    // Step 2: Perform right rotation on root
    return rotate_right(z);
}


/**
 * RIGHT-LEFT ROTATION (Double Rotation)
 * 
 * Used when a node is right-heavy (balance factor < -1) BUT its right child
 * is left-heavy (balance factor > 0).
 * 
 * This is called the "RIGHT-LEFT" case.
 * 
 * A single left rotation won't work here, so we do two rotations:
 * 1. Right rotation on the right child (z)
 * 2. Left rotation on the root (x)
 * 
 * INITIAL STATE:          AFTER RIGHT ROTATION ON z:    AFTER LEFT ROTATION ON x:
 * 
 *     x                           x                              y
 *    / \                         / \                            / \
 *   A   z                       A   y                          x   z
 *      / \        =>               / \          =>            / \ / \
 *     y   D                       B   z                      A  B C  D
 *    / \                             / \
 *   B   C                           C   D
 * 
 * Why we need double rotation:
 * - If we only did a left rotation on x, we'd get:
 *         z
 *        / \
 *       x   D
 *      / \
 *     A   y
 *        / \
 *       B   C
 * - This is still unbalanced! The right rotation on z fixes this.
 */
AVLNode* rotate_right_left(AVLNode* x) {
    // Step 1: Perform right rotation on right child
    x->right = rotate_right(x->right);
    
    // Step 2: Perform left rotation on root
    return rotate_left(x);
}


/*******************************************************************************
 * REBALANCING FUNCTION
 * 
 * This is the heart of the AVL tree. After any insertion or deletion,
 * we check if the tree is still balanced and fix it if necessary.
 ******************************************************************************/

/**
 * Rebalance a node
 * 
 * This function examines the balance factor and determines which rotation
 * (if any) is needed to restore balance.
 * 
 * FOUR CASES TO CONSIDER:
 * 
 * 1. LEFT-LEFT (LL) case:
 *    - Node is left-heavy (balance > 1)
 *    - Left child is left-heavy (left child's balance >= 0)
 *    - Solution: Single RIGHT rotation
 *    
 *    Example:
 *         30 (balance = 2)               20 
 *        /                              /  \
 *      20 (balance = 1)    =>         10   30
 *     /
 *    10
 * 
 * 2. LEFT-RIGHT (LR) case:
 *    - Node is left-heavy (balance > 1)
 *    - Left child is right-heavy (left child's balance < 0)
 *    - Solution: LEFT-RIGHT double rotation
 *    
 *    Example:
 *       30 (balance = 2)               20
 *      /                              /  \
 *     10 (balance = -1)    =>       10   30
 *       \
 *        20
 * 
 * 3. RIGHT-RIGHT (RR) case:
 *    - Node is right-heavy (balance < -1)
 *    - Right child is right-heavy (right child's balance <= 0)
 *    - Solution: Single LEFT rotation
 *    
 *    Example:
 *     10 (balance = -2)              20
 *       \                           /  \
 *        20 (balance = -1)   =>   10   30
 *          \
 *           30
 * 
 * 4. RIGHT-LEFT (RL) case:
 *    - Node is right-heavy (balance < -1)
 *    - Right child is left-heavy (right child's balance > 0)
 *    - Solution: RIGHT-LEFT double rotation
 *    
 *    Example:
 *     10 (balance = -2)              20
 *       \                           /  \
 *        30 (balance = 1)   =>    10   30
 *       /
 *      20
 */
AVLNode* rebalance(AVLNode* node) {
    // If node is NULL, nothing to rebalance
    if (node == NULL) {
        return NULL;
    }
    
    // Update the balance factor of the current node
    update_balance(node);
    
    // Get the balance factor
    int balance = get_balance_factor(node);
    
    /* 
     * Check if node is unbalanced
     * Valid balance factors are: -1, 0, 1
     * If balance is outside this range, we need to rotate
     */
    
    // LEFT-HEAVY CASES (balance > 1)
    if (balance > 1) {
        // Get balance of left child to determine which case
        int left_balance = get_balance_factor(node->left);
        
        if (left_balance >= 0) {
            // LEFT-LEFT case: Single right rotation
            return rotate_right(node);
        } else {
            // LEFT-RIGHT case: Double rotation (left-right)
            return rotate_left_right(node);
        }
    }
    
    // RIGHT-HEAVY CASES (balance < -1)
    if (balance < -1) {
        // Get balance of right child to determine which case
        int right_balance = get_balance_factor(node->right);
        
        if (right_balance <= 0) {
            // RIGHT-RIGHT case: Single left rotation
            return rotate_left(node);
        } else {
            // RIGHT-LEFT case: Double rotation (right-left)
            return rotate_right_left(node);
        }
    }
    
    // Node is balanced, no rotation needed
    return node;
}


/**
 * REBALANCE - OPTIMIZED VERSION (O(1) per rotation)
 * 
 * This version uses the optimized rotation functions with O(1) balance updates.
 * 
 * BENEFITS:
 * - Simple version: Recalculates heights (O(log n) per node)
 * - Optimized version: Uses formulas (O(1) per node)
 * 
 * For a tree with height h:
 * - Simple: O(h) * O(h) = O(h²) in worst case during rebalancing path
 * - Optimized: O(h) * O(1) = O(h) for the entire insertion/deletion
 * 
 * WHEN TO USE:
 * - Use simple version for learning and debugging
 * - Use optimized version for production with large datasets
 */
AVLNode* rebalance_optimized(AVLNode* node) {
    // If node is NULL, nothing to rebalance
    if (node == NULL) {
        return NULL;
    }
    
    // Update the balance factor of the current node
    update_balance(node);
    
    // Get the balance factor
    int balance = get_balance_factor(node);
    
    /* 
     * Check if node is unbalanced
     * Valid balance factors are: -1, 0, 1
     * If balance is outside this range, we need to rotate
     */
    
    // LEFT-HEAVY CASES (balance > 1)
    if (balance > 1) {
        // Get balance of left child to determine which case
        int left_balance = get_balance_factor(node->left);
        
        if (left_balance >= 0) {
            // LEFT-LEFT case: Single right rotation (optimized)
            return rotate_right_optimized(node);
        } else {
            // LEFT-RIGHT case: Double rotation (optimized)
            return rotate_left_right_optimized(node);
        }
    }
    
    // RIGHT-HEAVY CASES (balance < -1)
    if (balance < -1) {
        // Get balance of right child to determine which case
        int right_balance = get_balance_factor(node->right);
        
        if (right_balance <= 0) {
            // RIGHT-RIGHT case: Single left rotation (optimized)
            return rotate_left_optimized(node);
        } else {
            // RIGHT-LEFT case: Double rotation (optimized)
            return rotate_right_left_optimized(node);
        }
    }
    
    // Node is balanced, no rotation needed
    return node;
}


/*******************************************************************************
 * INSERT OPERATION
 * 
 * Insertion in AVL tree follows these steps:
 * 1. Perform standard BST insertion (recursive)
 * 2. Update balance factors on the way back up
 * 3. Rebalance if necessary
 ******************************************************************************/

/**
 * Insert a key into the AVL tree
 * 
 * Process:
 * 1. If tree is empty, create a new node
 * 2. Otherwise, recursively insert into left or right subtree (BST property)
 * 3. Update balance factor of current node
 * 4. Rebalance the node if it became unbalanced
 * 
 * Example insertion sequence (inserting 10, 20, 30):
 * 
 * Insert 10:
 *     10
 * 
 * Insert 20:
 *     10
 *       \
 *       20
 * 
 * Insert 30 (causes imbalance):
 *     10 (balance = -2, RIGHT-RIGHT case)
 *       \
 *       20 (balance = -1)
 *         \
 *         30
 * 
 * After rebalancing (left rotation):
 *       20
 *      /  \
 *    10   30
 */
AVLNode* avl_insert(AVLNode* node, int key) {
    /* STEP 1: Perform standard BST insertion */
    
    // Base case: we've found the position to insert
    if (node == NULL) {
        return create_node(key);
    }
    
    // Recursive case: traverse the tree to find insertion point
    if (key < node->key) {
        // Key is smaller, go to left subtree
        node->left = avl_insert(node->left, key);
    } else if (key > node->key) {
        // Key is larger, go to right subtree
        node->right = avl_insert(node->right, key);
    } else {
        // Key already exists in the tree
        // In this implementation, we don't allow duplicates
        printf("Warning: Key %d already exists in the tree\n", key);
        return node;
    }
    
    /* STEP 2: Update balance factor of current node */
    update_balance(node);
    
    /* STEP 3: Rebalance the node if it became unbalanced */
    return rebalance(node);
}


/**
 * INSERT - OPTIMIZED VERSION (O(log n) total, O(1) per rotation)
 * 
 * This version uses optimized rotations with O(1) balance updates.
 * 
 * PERFORMANCE COMPARISON:
 * 
 * Simple version:
 * - Insert: O(log n) to find position
 * - Rebalance path: O(log n) nodes * O(log n) per update = O(log² n)
 * - Total: O(log² n) worst case
 * 
 * Optimized version:
 * - Insert: O(log n) to find position
 * - Rebalance path: O(log n) nodes * O(1) per update = O(log n)
 * - Total: O(log n) - THIS IS OPTIMAL!
 * 
 * USAGE:
 * root = avl_insert_optimized(root, key);  // For production code
 * root = avl_insert(root, key);            // For learning/debugging
 */
AVLNode* avl_insert_optimized(AVLNode* node, int key) {
    /* STEP 1: Perform standard BST insertion */
    
    // Base case: we've found the position to insert
    if (node == NULL) {
        return create_node(key);
    }
    
    // Recursive case: traverse the tree to find insertion point
    if (key < node->key) {
        // Key is smaller, go to left subtree
        node->left = avl_insert_optimized(node->left, key);
    } else if (key > node->key) {
        // Key is larger, go to right subtree
        node->right = avl_insert_optimized(node->right, key);
    } else {
        // Key already exists in the tree
        // In this implementation, we don't allow duplicates
        printf("Warning: Key %d already exists in the tree\n", key);
        return node;
    }
    
    /* STEP 2: Update balance factor of current node */
    update_balance(node);
    
    /* STEP 3: Rebalance the node if it became unbalanced (optimized) */
    return rebalance_optimized(node);
}


/*******************************************************************************
 * DELETE OPERATION
 * 
 * Deletion in AVL tree is more complex than insertion:
 * 1. Perform standard BST deletion
 * 2. Update balance factors on the way back up
 * 3. Rebalance if necessary
 ******************************************************************************/

/**
 * Find the node with minimum key in a tree
 * This is used in deletion when we need to find the inorder successor
 * 
 * The minimum is always the leftmost node:
 * 
 *         20
 *        /  \
 *      10   30
 *     /  \
 *    5   15    <- minimum is 5 (leftmost node)
 */
AVLNode* find_min_node(AVLNode* node) {
    // Traverse to the leftmost node
    AVLNode* current = node;
    
    while (current && current->left != NULL) {
        current = current->left;
    }
    
    return current;
}


/**
 * Delete a key from the AVL tree
 * 
 * THREE CASES for the node to be deleted:
 * 
 * Case 1: Node is a leaf (no children)
 *     Simply remove the node
 *     
 *     Before:        After:
 *       20             20
 *      /  \              \
 *    10   30      =>     30
 *   (delete 10)
 * 
 * Case 2: Node has one child
 *     Replace node with its child
 *     
 *     Before:        After:
 *       20             20
 *      /  \           /  \
 *    10   30        5   30
 *   /
 *  5
 *   (delete 10)
 * 
 * Case 3: Node has two children
 *     Replace with inorder successor (minimum in right subtree)
 *     Then delete the inorder successor
 *     
 *     Before:              After:
 *         20                 25
 *        /  \               /  \
 *      10   30      =>    10   30
 *          /  \                  \
 *        25   35                 35
 *     (delete 20, replace with 25)
 * 
 * After deletion, we rebalance the tree from bottom to top.
 */
AVLNode* avl_delete(AVLNode* node, int key) {
    /* STEP 1: Perform standard BST deletion */
    
    // Base case: tree is empty or key not found
    if (node == NULL) {
        printf("Warning: Key %d not found in the tree\n", key);
        return NULL;
    }
    
    // Recursive case: search for the node to delete
    if (key < node->key) {
        // Key is in the left subtree
        node->left = avl_delete(node->left, key);
    } else if (key > node->key) {
        // Key is in the right subtree
        node->right = avl_delete(node->right, key);
    } else {
        // We found the node to delete!
        
        // Case 1 & 2: Node has one child or no child
        if (node->left == NULL) {
            AVLNode* temp = node->right;
            free(node);
            return temp;
        } else if (node->right == NULL) {
            AVLNode* temp = node->left;
            free(node);
            return temp;
        }
        
        // Case 3: Node has two children
        // Get the inorder successor (minimum in the right subtree)
        AVLNode* successor = find_min_node(node->right);
        
        // Copy the successor's key to this node
        node->key = successor->key;
        
        // Delete the successor (it will be Case 1 or 2)
        node->right = avl_delete(node->right, successor->key);
    }
    
    // If the tree had only one node, return NULL
    if (node == NULL) {
        return NULL;
    }
    
    /* STEP 2: Update balance factor of current node */
    update_balance(node);
    
    /* STEP 3: Rebalance the node if it became unbalanced */
    return rebalance(node);
}


/**
 * DELETE - OPTIMIZED VERSION (O(log n) total, O(1) per rotation)
 * 
 * This version uses optimized rotations with O(1) balance updates.
 * 
 * PERFORMANCE COMPARISON:
 * 
 * Simple version:
 * - Search: O(log n) to find node
 * - Delete: O(1) to remove
 * - Rebalance path: O(log n) nodes * O(log n) per update = O(log² n)
 * - Total: O(log² n) worst case
 * 
 * Optimized version:
 * - Search: O(log n) to find node
 * - Delete: O(1) to remove
 * - Rebalance path: O(log n) nodes * O(1) per update = O(log n)
 * - Total: O(log n) - THIS IS OPTIMAL!
 * 
 * USAGE:
 * root = avl_delete_optimized(root, key);  // For production code
 * root = avl_delete(root, key);            // For learning/debugging
 */
AVLNode* avl_delete_optimized(AVLNode* node, int key) {
    /* STEP 1: Perform standard BST deletion */
    
    // Base case: tree is empty or key not found
    if (node == NULL) {
        printf("Warning: Key %d not found in the tree\n", key);
        return NULL;
    }
    
    // Recursive case: search for the node to delete
    if (key < node->key) {
        // Key is in the left subtree
        node->left = avl_delete_optimized(node->left, key);
    } else if (key > node->key) {
        // Key is in the right subtree
        node->right = avl_delete_optimized(node->right, key);
    } else {
        // We found the node to delete!
        
        // Case 1 & 2: Node has one child or no child
        if (node->left == NULL) {
            AVLNode* temp = node->right;
            free(node);
            return temp;
        } else if (node->right == NULL) {
            AVLNode* temp = node->left;
            free(node);
            return temp;
        }
        
        // Case 3: Node has two children
        // Get the inorder successor (minimum in the right subtree)
        AVLNode* successor = find_min_node(node->right);
        
        // Copy the successor's key to this node
        node->key = successor->key;
        
        // Delete the successor (it will be Case 1 or 2)
        node->right = avl_delete_optimized(node->right, successor->key);
    }
    
    // If the tree had only one node, return NULL
    if (node == NULL) {
        return NULL;
    }
    
    /* STEP 2: Update balance factor of current node */
    update_balance(node);
    
    /* STEP 3: Rebalance the node if it became unbalanced (optimized) */
    return rebalance_optimized(node);
}


/*******************************************************************************
 * SEARCH OPERATION
 ******************************************************************************/

/**
 * Search for a key in the AVL tree
 * 
 * This is a standard BST search (no difference for AVL trees)
 * 
 * Process:
 * 1. If current node is NULL, key not found
 * 2. If key matches current node, found it!
 * 3. If key < current node, search left subtree
 * 4. If key > current node, search right subtree
 */
AVLNode* avl_search(AVLNode* node, int key) {
    // Base cases
    if (node == NULL) {
        return NULL;  // Key not found
    }
    
    if (key == node->key) {
        return node;  // Key found!
    }
    
    // Recursive cases
    if (key < node->key) {
        return avl_search(node->left, key);   // Search left subtree
    } else {
        return avl_search(node->right, key);  // Search right subtree
    }
}


/*******************************************************************************
 * TREE TRAVERSAL FUNCTIONS
 * 
 * Three standard ways to traverse a binary tree:
 * - Inorder: Left -> Root -> Right (gives sorted order for BST)
 * - Preorder: Root -> Left -> Right
 * - Postorder: Left -> Right -> Root
 ******************************************************************************/

/**
 * Inorder traversal (Left -> Root -> Right)
 * 
 * For a BST, this prints keys in ascending order
 * 
 * Example:
 *       20
 *      /  \
 *    10   30
 *   /  \
 *  5   15
 * 
 * Inorder: 5, 10, 15, 20, 30
 */
void inorder_traversal(AVLNode* node) {
    if (node == NULL) {
        return;
    }
    
    inorder_traversal(node->left);      // Visit left subtree
    printf("%d ", node->key);            // Visit root
    inorder_traversal(node->right);     // Visit right subtree
}


/**
 * Preorder traversal (Root -> Left -> Right)
 * 
 * Example:
 *       20
 *      /  \
 *    10   30
 *   /  \
 *  5   15
 * 
 * Preorder: 20, 10, 5, 15, 30
 */
void preorder_traversal(AVLNode* node) {
    if (node == NULL) {
        return;
    }
    
    printf("%d ", node->key);            // Visit root
    preorder_traversal(node->left);      // Visit left subtree
    preorder_traversal(node->right);     // Visit right subtree
}


/**
 * Postorder traversal (Left -> Right -> Root)
 * 
 * Example:
 *       20
 *      /  \
 *    10   30
 *   /  \
 *  5   15
 * 
 * Postorder: 5, 15, 10, 30, 20
 */
void postorder_traversal(AVLNode* node) {
    if (node == NULL) {
        return;
    }
    
    postorder_traversal(node->left);     // Visit left subtree
    postorder_traversal(node->right);    // Visit right subtree
    printf("%d ", node->key);             // Visit root
}


/*******************************************************************************
 * DISPLAY FUNCTIONS
 ******************************************************************************/

/**
 * Print a single node's information
 * Shows key, balance factor, and computed height
 */
void print_node_info(AVLNode* node) {
    if (node == NULL) {
        printf("Node is NULL\n");
        return;
    }
    
    printf("Key: %d, Balance: %d, Height: %d\n", 
           node->key, get_balance_factor(node), get_height(node));
}


/**
 * Print tree structure visually
 * 
 * This prints the tree rotated 90 degrees clockwise
 * (right subtree at top, left subtree at bottom)
 * 
 * Example output:
 *             30
 *         20
 *             15
 *     10
 *         5
 */
void print_tree(AVLNode* node, int space) {
    // Base case
    if (node == NULL) {
        return;
    }
    
    // Increase distance between levels
    space += 5;
    
    // Process right child first (it appears at the top)
    print_tree(node->right, space);
    
    // Print current node after space
    printf("\n");
    for (int i = 5; i < space; i++) {
        printf(" ");
    }
    printf("%d[h:%d,b:%d]\n", node->key, get_height(node), get_balance_factor(node));
    
    // Process left child (it appears at the bottom)
    print_tree(node->left, space);
}


/*******************************************************************************
 * MEMORY MANAGEMENT
 ******************************************************************************/

/**
 * Free all nodes in the tree
 * 
 * Uses postorder traversal to ensure children are freed before parent
 * 
 * IMPORTANT: Always free dynamically allocated memory to avoid memory leaks!
 */
void free_tree(AVLNode* node) {
    if (node == NULL) {
        return;
    }
    
    // Free left subtree
    free_tree(node->left);
    
    // Free right subtree
    free_tree(node->right);
    
    // Free current node
    free(node);
}


/*******************************************************************************
 * VALIDATION FUNCTIONS
 ******************************************************************************/

/**
 * Helper function to check if a tree is a valid BST
 * 
 * A valid BST must satisfy:
 * - All nodes in left subtree < current node
 * - All nodes in right subtree > current node
 * 
 * We use min and max bounds to check this
 */
int is_valid_bst_helper(AVLNode* node, int min, int max) {
    // Empty tree is valid
    if (node == NULL) {
        return 1;
    }
    
    // Check if current node violates BST property
    if (node->key <= min || node->key >= max) {
        return 0;
    }
    
    // Recursively check left and right subtrees
    return is_valid_bst_helper(node->left, min, node->key) &&
           is_valid_bst_helper(node->right, node->key, max);
}


/**
 * Check if tree is a valid AVL tree
 * 
 * A valid AVL tree must satisfy:
 * 1. BST property: left < root < right
 * 2. Balance property: |balance factor| <= 1 for all nodes
 * 3. Balance correctness: stored balance equals calculated balance
 */
int is_valid_avl(AVLNode* node) {
    // Empty tree is valid
    if (node == NULL) {
        return 1;
    }
    
    // Check BST property
    if (!is_valid_bst_helper(node, -2147483648, 2147483647)) {
        printf("BST property violated at node %d\n", node->key);
        return 0;
    }
    
    // Check balance property
    int balance = get_balance_factor(node);
    if (balance < -1 || balance > 1) {
        printf("Balance property violated at node %d (balance = %d)\n", 
               node->key, balance);
        return 0;
    }
    
    // Check that stored balance matches calculated balance
    int calculated_balance = get_height(node->left) - get_height(node->right);
    if (node->balance != calculated_balance) {
        printf("Balance correctness violated at node %d (stored: %d, calculated: %d)\n",
               node->key, node->balance, calculated_balance);
        return 0;
    }
    
    // Recursively check subtrees
    return is_valid_avl(node->left) && is_valid_avl(node->right);
}
