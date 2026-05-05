/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║                                                                                  ║
║              B-TREE COMPLETE MASTERY FILE                                        ║
║              Study once. Understand everything. Ace the exam.                    ║
║                                                                                  ║
╚══════════════════════════════════════════════════════════════════════════════════╝

TABLE OF CONTENTS
─────────────────────────────────────────────────────────────────────────────────
  §0  THE MENTAL MODEL  ........ What IS a B-Tree? Why does it exist?
  §1  THE RULES         ........ Every constraint you must know cold
  §2  DATA STRUCTURES   ........ BTreeNode, BTree
  §3  UTILITY           ........ createNode, freeNode, createTree, freeTree
  §4  SEARCH            ........ searchKey, traverseBTree
  §5  INSERTION         ........ splitChild, insertIntoNonFull, insertKey
  §6  DELETION          ........ findKeyIndex, removeFromLeaf, getPredecessor,
                                  getSuccessor, removeFromInternalNode,
                                  borrowFromLeftSibling, borrowFromRightSibling,
                                  mergeWithRightSibling, fillDeficientChild,
                                  deleteFromSubtree, deleteKey
  §7  EXAM CHEAT SHEET  ........ One-page summary of every critical fact
─────────────────────────────────────────────────────────────────────────────────
*/

#include <stdio.h>
#include <stdlib.h>
#include "b_tree.h"


/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║  §0  THE MENTAL MODEL — Read this before anything else                           ║
╚══════════════════════════════════════════════════════════════════════════════════╝

  WHY DOES A B-TREE EXIST?
  ─────────────────────────
  Imagine a sorted array on a hard disk. Searching it costs O(log n) comparisons,
  but EACH comparison requires a DISK ACCESS (extremely slow). A balanced BST has
  the same problem — every node is a separate disk read.

  A B-Tree solves this by packing MANY keys into a single node (one disk read),
  massively reducing tree height and therefore the number of disk accesses.

  A database index on 1 billion rows needs only ~3-4 levels with t=1000.

  ┌─────────────────────────────────────────────────────────────────────────────┐
  │  WHAT A B-TREE WITH t=3 LOOKS LIKE (t = minimum degree)                    │
  │                                                                             │
  │               ┌──────────────┐                                              │
  │               │   30  │  60  │   ← root node, 2 keys                       │
  │               └──────────────┘                                              │
  │              /        |        \                                            │
  │    ┌────────────┐  ┌────────────┐  ┌──────────────┐                        │
  │    │  10 │ 20   │  │  40 │ 50   │  │  70 │ 80 │ 90│                        │
  │    └────────────┘  └────────────┘  └──────────────┘                        │
  │     ↑ leaf node     ↑ leaf node     ↑ leaf node (full! has 2t-1=5 keys)    │
  │                                                                             │
  │  Every key in the left subtree of 30 is < 30.                              │
  │  Every key between 30 and 60 is in the middle subtree.                     │
  │  Every key in the right subtree of 60 is > 60.                             │
  │  This is exactly like a BST, just generalized for n keys per node.         │
  └─────────────────────────────────────────────────────────────────────────────┘

  THE PARAMETER t (minimum degree)
  ──────────────────────────────────
  t is the SINGLE parameter that controls everything:

    ┌──────────────────────────────────────────────────────────────────────┐
    │                  MINIMUM        MAXIMUM                              │
    │  Keys per node:    t-1           2t-1       (root: 1 to 2t-1)        │
    │  Children/node:     t            2t         (leaves have 0)          │
    │  Tree height:       —          log_t(n)     (grows very slowly!)     │
    └──────────────────────────────────────────────────────────────────────┘

  With t=3:  every non-root node holds 2 to 5 keys, and 3 to 6 children.
  With t=1000: every node holds 999 to 1999 keys, crushing the tree height.

  INSERTION PHILOSOPHY: "Proactive Splitting"
  ─────────────────────────────────────────────
  On the way DOWN to insert, split any full (2t-1 key) node you encounter.
  Guarantee: when you need to push a median UP into the parent, the parent
  was already pre-split, so it ALWAYS has room. No upward cascading needed.

  DELETION PHILOSOPHY: "Proactive Filling"
  ──────────────────────────────────────────
  On the way DOWN to delete, fatten any starving (t-1 key) node you encounter.
  Guarantee: when you actually delete from a node, it has AT LEAST t keys,
  so dropping to t-1 is legal — never below the minimum. No upward cascading.

  BOTH operations are single-pass, top-down. Elegant and efficient.
*/


/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║  §1  THE RULES — Memorize these cold                                             ║
╚══════════════════════════════════════════════════════════════════════════════════╝

  RULE 1 — KEY COUNT BOUNDS
    Every non-root node has between (t-1) and (2t-1) keys.
    The root has between 1 and (2t-1) keys (or 0 if tree is empty).

  RULE 2 — CHILD COUNT
    A node with k keys has exactly k+1 children (internal nodes only).
    Leaves have zero children.

  RULE 3 — KEY ORDERING
    Keys within a node are stored in sorted order (ascending).
    keys[0] < keys[1] < keys[2] < ... < keys[num_keys-1]

  RULE 4 — SUBTREE ORDERING (BST property, generalized)
    All keys in children[i] are STRICTLY between keys[i-1] and keys[i].
    All keys in children[0] are LESS THAN keys[0].
    All keys in children[num_keys] are GREATER THAN keys[num_keys-1].

  RULE 5 — PERFECT LEAF DEPTH
    ALL leaves are at the SAME depth. This is what keeps the tree balanced
    without any rotations. The tree only grows/shrinks at the ROOT.

  RULE 6 — FULL NODE
    A node is "full" when it has exactly 2t-1 keys.
    A full node must be SPLIT before insertion descends into it.

  RULE 7 — DEFICIENT NODE (also called "thin" or "starving")
    A node is "deficient" when it has exactly t-1 keys.
    A deficient node must be FILLED before deletion descends into it.
*/


/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║  §2  DATA STRUCTURES                                                             ║
╚══════════════════════════════════════════════════════════════════════════════════╝
*/

/*
  BTreeNode — A single node in the tree
  ────────────────────────────────────────────────────────────────────────────────
  Visualized for t=3, a node with 3 keys and 4 children:

    node->keys:      [ 20 | 40 | 60 ]
                    /     |     |     \
    node->children: [c0]  [c1] [c2]  [c3]
                    ↓      ↓    ↓     ↓
                  <20   20-40 40-60  >60

  Array sizes are pre-allocated to their MAX capacity to avoid realloc:
    keys     → 2t-1 slots
    children → 2t   slots
*/
typedef struct BTreeNode {
    int  min_degree;              // t — same for every node in the tree
    int  num_keys;                // how many keys are currently stored
    int  is_leaf;                 // 1 = leaf node, 0 = internal node
    int* keys;                    // sorted key array [capacity = 2t-1]
    struct BTreeNode** children;  // child pointer array [capacity = 2t]
} BTreeNode;

/*
  BTree — The thin wrapper that tracks the whole tree
  ────────────────────────────────────────────────────
  All we need is the root pointer and the global t value.
  The root is special: it is allowed to have as few as 1 key (even 0 when empty).
*/
typedef struct {
    int        min_degree;  // t — the single parameter governing everything
    BTreeNode* root;        // pointer to the topmost node
} BTree;


/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║  §3  UTILITY & CREATION                                                          ║
╚══════════════════════════════════════════════════════════════════════════════════╝
*/

/*
  createNode — Allocate and zero-initialize a fresh node
  ────────────────────────────────────────────────────────
  We pre-allocate for MAXIMUM capacity (2t-1 keys, 2t children) once.
  This avoids realloc later and makes the code much simpler everywhere else.

  @param min_degree   The global t parameter
  @param is_leaf      1 if this node will be a leaf, 0 if internal
  @returns            A pointer to a ready-to-use empty node
*/
BTreeNode* createNode(int min_degree, int is_leaf) {
    BTreeNode* new_node = (BTreeNode*)malloc(sizeof(BTreeNode));

    new_node->min_degree = min_degree;
    new_node->is_leaf    = is_leaf;
    new_node->num_keys   = 0;

    // Max keys a node can ever hold = 2t-1
    new_node->keys = (int*)malloc((2 * min_degree - 1) * sizeof(int));

    // Max children a node can ever hold = 2t
    new_node->children = (BTreeNode**)malloc(2 * min_degree * sizeof(BTreeNode*));

    // Null-initialize all child pointers — crucial for safety
    for (int slot = 0; slot < 2 * min_degree; slot++) {
        new_node->children[slot] = NULL;
    }

    return new_node;
}

/*
  freeBTreeNode — Recursively free a node and its entire subtree
*/
void freeBTreeNode(BTreeNode* node) {
    if (node == NULL) return;

    if (!node->is_leaf) {
        for (int child_idx = 0; child_idx <= node->num_keys; child_idx++) {
            freeBTreeNode(node->children[child_idx]);
        }
    }

    free(node->keys);
    free(node->children);
    free(node);
}

/*
  createBTree — Initialize an empty tree
  ────────────────────────────────────────
  The initial state: a single empty leaf node as the root.
  Empty root is the ONE exception to Rule 1 (normally root needs ≥1 key).
*/
BTree* createBTree(int min_degree) {
    BTree* tree      = (BTree*)malloc(sizeof(BTree));
    tree->min_degree = min_degree;
    tree->root       = createNode(min_degree, /*is_leaf=*/1);
    return tree;
}

/*
  freeBTree — Free all memory used by the entire tree
*/
void freeBTree(BTree* tree) {
    if (tree == NULL) return;
    freeBTreeNode(tree->root);
    free(tree);
}


/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║  §4  SEARCH & TRAVERSAL                                                          ║
╚══════════════════════════════════════════════════════════════════════════════════╝
*/

/*
  traverseBTree — In-order traversal (prints all keys in sorted order)
  ─────────────────────────────────────────────────────────────────────
  For a node with k keys, we interleave children and keys like this:

    visit children[0] → print keys[0] → visit children[1] → print keys[1] → ...

  This visits every key in the entire tree in ascending order.
*/
void traverseBTree(BTreeNode* node) {
    if (node == NULL) return;

    int key_pos;
    for (key_pos = 0; key_pos < node->num_keys; key_pos++) {
        // Visit the left subtree before printing this key
        if (!node->is_leaf) {
            traverseBTree(node->children[key_pos]);
        }
        printf("%d ", node->keys[key_pos]);
    }

    // Don't forget the LAST (rightmost) child after the last key
    if (!node->is_leaf) {
        traverseBTree(node->children[key_pos]);
    }
}

/*
  searchKey — Find the node containing a given key
  ──────────────────────────────────────────────────
  ALGORITHM:
    1. Scan right through the current node's keys until keys[i] >= target_key
    2. If keys[i] == target_key, found it — return this node
    3. If this is a leaf and we haven't found it — it doesn't exist, return NULL
    4. Otherwise descend into children[i] (the subtree where it must live)

  TIME: O(t · log_t(n))  — log_t(n) levels, scanning up to 2t keys per level

  @returns  The node containing the key, or NULL if not found
*/
BTreeNode* searchKey(BTreeNode* node, int target_key) {
    if (node == NULL) return NULL;

    // Step 1: advance past all keys smaller than target
    int i = 0;
    while (i < node->num_keys && target_key > node->keys[i]) {
        i++;
    }

    // Step 2: did we land on the exact key?
    if (i < node->num_keys && target_key == node->keys[i]) {
        return node;  // ✓ Found!
    }

    // Step 3: hit a leaf without finding it — key is absent
    if (node->is_leaf) {
        return NULL;
    }

    // Step 4: descend into the correct child subtree
    return searchKey(node->children[i], target_key);
}


/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║  §5  INSERTION                                                                   ║
╚══════════════════════════════════════════════════════════════════════════════════╝

  THE CORE IDEA: Insert always lands at a LEAF.
  To get there, walk down the tree. Along the way, PRE-SPLIT any full node.
  This guarantees that if a split pushes a key UP, the parent has room.

  Call stack for insertKey(tree, 35) on the tree above:
    insertKey          → root not full? → insertIntoNonFull(root, 35)
    insertIntoNonFull  → find child for 35, check if child is full
                       → if full, splitChild first, then re-route
                       → recurse down until leaf
                       → insert 35 into the leaf by shifting
*/

/*
  splitChild — The heart of insertion
  ─────────────────────────────────────────────────────────────────────────────
  A full child (2t-1 keys) is split into TWO nodes of (t-1) keys each.
  The median key (the t-th key, at index t-1) is PROMOTED to the parent.

  VISUAL EXAMPLE (t=3, so nodes hold 2–5 keys, median is at index 2):

  BEFORE:
    parent:     [  5  │  80  ]          (has room — was pre-checked!)
                        ↓
    full_child: [ 10 │ 20 │ 30 │ 40 │ 50 ]   ← children[split_index] of parent

  THE CUT:
    left half  = [ 10 │ 20 ]            (indices 0 .. t-2)
    median     =         30             (index t-1)  → goes UP to parent
    right half =               [ 40 │ 50 ] (indices t .. 2t-2) → new node

  AFTER:
    parent:     [  5  │  30  │  80  ]   ← median 30 inserted at split_index
               /           |             \
          [ 10│20 ]    [ 40│50 ]        ...   ← right half is new node

  @param parent        The parent node (guaranteed non-full)
  @param split_index   The index in parent where the split child lives
  @param full_child    The child node that is currently full
*/
void splitChild(BTreeNode* parent, int split_index, BTreeNode* full_child) {
    int t = parent->min_degree;

    // ── Step 1: Create a new node to receive the RIGHT half of keys ───────────
    BTreeNode* right_half = createNode(t, full_child->is_leaf);
    right_half->num_keys  = t - 1;  // exactly t-1 keys from the right side

    // ── Step 2: Copy the right-side keys (indices t .. 2t-2) to right_half ───
    for (int key_offset = 0; key_offset < t - 1; key_offset++) {
        right_half->keys[key_offset] = full_child->keys[key_offset + t];
    }

    // ── Step 3: Copy the right-side children (indices t .. 2t-1) if not leaf ─
    if (!full_child->is_leaf) {
        for (int child_offset = 0; child_offset < t; child_offset++) {
            right_half->children[child_offset] = full_child->children[child_offset + t];
        }
    }

    // ── Step 4: Shrink full_child to only its LEFT half ───────────────────────
    full_child->num_keys = t - 1;  // left half also has t-1 keys
    // (the key at index t-1 — the median — goes to parent, not either child)

    // ── Step 5: Open a slot in parent->children for right_half ───────────────
    //    Shift children from split_index+1 onward one position to the RIGHT
    for (int child_slot = parent->num_keys; child_slot >= split_index + 1; child_slot--) {
        parent->children[child_slot + 1] = parent->children[child_slot];
    }
    parent->children[split_index + 1] = right_half;  // plug right_half in

    // ── Step 6: Open a slot in parent->keys for the median ───────────────────
    //    Shift keys from split_index onward one position to the RIGHT
    for (int key_slot = parent->num_keys - 1; key_slot >= split_index; key_slot--) {
        parent->keys[key_slot + 1] = parent->keys[key_slot];
    }
    parent->keys[split_index] = full_child->keys[t - 1];  // median rises!
    parent->num_keys++;
}

/*
  insertIntoNonFull — Recursive descent with proactive splitting
  ────────────────────────────────────────────────────────────────
  CONTRACT: This function is ONLY ever called on a node that is NOT full.
            (The caller guarantees this before every call.)

  CASE A — We reached a leaf: just slide the key into its sorted position.
  CASE B — Internal node: find which child to descend into, but FIRST split
            that child if it's full (proactive!), then recurse.
*/
void insertIntoNonFull(BTreeNode* node, int key_to_insert) {
    // Start scanning from the rightmost key and walk left
    int i = node->num_keys - 1;

    // ── CASE A: We are at a leaf — insert the key directly ────────────────────
    if (node->is_leaf) {
        // Shift keys right to make room for the new key in sorted position
        while (i >= 0 && node->keys[i] > key_to_insert) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }
        // Place the key in the gap we just opened
        node->keys[i + 1] = key_to_insert;
        node->num_keys++;
    }
    // ── CASE B: Internal node — navigate to the correct child ────────────────
    else {
        // Walk left past all keys LARGER than key_to_insert
        while (i >= 0 && node->keys[i] > key_to_insert) {
            i--;
        }
        // Now children[i+1] is the subtree where key_to_insert belongs
        int child_index = i + 1;

        // PROACTIVE CHECK: Is that child full?
        int child_is_full = (node->children[child_index]->num_keys == 2 * node->min_degree - 1);

        if (child_is_full) {
            // Split BEFORE descending. This pushes a median key up into `node`
            // (which is safe — we were guaranteed node is not full).
            splitChild(node, child_index, node->children[child_index]);

            // After the split, node->keys[child_index] is the new median.
            // Decide which of the two resulting children to descend into:
            if (node->keys[child_index] < key_to_insert) {
                child_index++;  // key_to_insert goes in the RIGHT half
            }
            // else: key_to_insert goes in the LEFT half (child_index unchanged)
        }

        insertIntoNonFull(node->children[child_index], key_to_insert);
    }
}

/*
  insertKey — The public insertion interface
  ────────────────────────────────────────────────────────────────────────────
  This is the ONLY place in the entire B-Tree where HEIGHT INCREASES.

  NORMAL CASE: Root is not full → just call insertIntoNonFull on the root.

  SPECIAL CASE: Root IS full (has 2t-1 keys):
    We cannot insert the median of a root split "up" into a parent — there is
    no parent! So we:
      1. Create a brand new empty root
      2. Make the old full root the new root's first child
      3. Split the old root (median rises into the new empty root)
      4. Now the new root has 1 key and 2 children → call insertIntoNonFull

  VISUAL (t=3, old root is full with 5 keys):

  BEFORE:                  AFTER (step 3 + 4):
   OLD ROOT:                NEW ROOT:
  [10│20│30│40│50]             [ 30 ]
                              /     \
                        [10│20]   [40│50]
*/
void insertKey(BTree* tree, int key_to_insert) {
    BTreeNode* current_root = tree->root;
    int root_is_full = (current_root->num_keys == 2 * tree->min_degree - 1);

    if (root_is_full) {
        // ── Grow the tree upward ──────────────────────────────────────────────
        BTreeNode* new_root = createNode(tree->min_degree, /*is_leaf=*/0);

        // The old root becomes the new root's first child
        new_root->children[0] = current_root;

        // Split the old root — its median rises into new_root
        splitChild(new_root, /*split_index=*/0, current_root);

        // new_root now has exactly 1 key and 2 children — it's not full
        tree->root = new_root;
        insertIntoNonFull(new_root, key_to_insert);

    } else {
        // ── Normal path: root has room, just descend ──────────────────────────
        insertIntoNonFull(current_root, key_to_insert);
    }
}


/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║  §6  DELETION                                                                    ║
╚══════════════════════════════════════════════════════════════════════════════════╝

  DELETION IS MORE COMPLEX THAN INSERTION because removing a key can make a
  node drop below the (t-1) minimum. Three broad scenarios:

  ┌──────────────────────────────────────────────────────────────────────────┐
  │  WHERE IS THE KEY?       →  WHAT DO WE DO?                               │
  ├──────────────────────────────────────────────────────────────────────────┤
  │  CASE 1: Key is in a LEAF                                                │
  │    → Just remove it. Done.                                               │
  │                                                                          │
  │  CASE 2: Key is in an INTERNAL node                                      │
  │    2a. Left child has ≥ t keys  → Replace key with its PREDECESSOR,     │
  │                                    then delete predecessor from left     │
  │    2b. Right child has ≥ t keys → Replace key with its SUCCESSOR,       │
  │                                    then delete successor from right      │
  │    2c. Both children have t-1   → MERGE both children + key into one,   │
  │                                    then delete key from merged node      │
  │                                                                          │
  │  CASE 3: Key is NOT in this node, we need to descend                    │
  │    → BEFORE descending, ensure the target child has ≥ t keys (filling): │
  │    3a. Left sibling has ≥ t keys → Borrow from left (rotate right)      │
  │    3b. Right sibling has ≥ t keys → Borrow from right (rotate left)     │
  │    3c. Both siblings have t-1    → MERGE child with a sibling           │
  └──────────────────────────────────────────────────────────────────────────┘

  Forward declarations for mutual recursion:
*/
void deleteFromSubtree(BTreeNode* node, int key_to_delete);
void fillDeficientChild(BTreeNode* node, int deficient_child_index);
void mergeWithRightSibling(BTreeNode* parent, int left_child_index);
void borrowFromLeftSibling(BTreeNode* parent, int deficient_child_index);
void borrowFromRightSibling(BTreeNode* parent, int deficient_child_index);

/* ─────────────────────────────────────────────────────────────────────────────
   HELPER: findKeyIndex
   Find the first index where keys[index] >= key_to_find.
   After this call, if keys[index] == key, the key IS in this node.
   If keys[index] > key or index == num_keys, we must descend to children[index].
   ───────────────────────────────────────────────────────────────────────────── */
int findKeyIndex(BTreeNode* node, int key_to_find) {
    int index = 0;
    while (index < node->num_keys && node->keys[index] < key_to_find) {
        index++;
    }
    return index;
}

/* ─────────────────────────────────────────────────────────────────────────────
   CASE 1: removeFromLeaf
   The simplest case. Key is confirmed to be at leaf->keys[key_index].
   Shift everything left to fill the gap.

     [ 10 │ 20 │ 30 │ 40 ]  → delete 20 →  [ 10 │ 30 │ 40 ]
   ───────────────────────────────────────────────────────────────────────────── */
void removeFromLeaf(BTreeNode* leaf, int key_index) {
    for (int shift = key_index + 1; shift < leaf->num_keys; shift++) {
        leaf->keys[shift - 1] = leaf->keys[shift];
    }
    leaf->num_keys--;
}

/* ─────────────────────────────────────────────────────────────────────────────
   HELPER: getPredecessor
   The in-order predecessor of keys[key_index] in `node` is the LARGEST key
   in the LEFT subtree (children[key_index]).
   To find it: go to children[key_index], then keep taking the rightmost child
   until you hit a leaf. The last key in that leaf is the predecessor.
   ───────────────────────────────────────────────────────────────────────────── */
int getPredecessor(BTreeNode* node, int key_index) {
    BTreeNode* current = node->children[key_index];
    while (!current->is_leaf) {
        current = current->children[current->num_keys];  // always go right
    }
    return current->keys[current->num_keys - 1];  // rightmost key of rightmost leaf
}

/* ─────────────────────────────────────────────────────────────────────────────
   HELPER: getSuccessor
   The in-order successor of keys[key_index] is the SMALLEST key in the
   RIGHT subtree (children[key_index+1]).
   To find it: go to children[key_index+1], then keep taking the leftmost child.
   ───────────────────────────────────────────────────────────────────────────── */
int getSuccessor(BTreeNode* node, int key_index) {
    BTreeNode* current = node->children[key_index + 1];
    while (!current->is_leaf) {
        current = current->children[0];  // always go left
    }
    return current->keys[0];  // leftmost key of leftmost leaf
}

/* ─────────────────────────────────────────────────────────────────────────────
   CASE 2: removeFromInternalNode
   The key IS found in this internal node at keys[key_index].
   Three sub-cases; see §6 overview above.
   ───────────────────────────────────────────────────────────────────────────── */
void removeFromInternalNode(BTreeNode* node, int key_index) {
    int t   = node->min_degree;
    int key = node->keys[key_index];

    int left_child_has_spare  = (node->children[key_index]->num_keys >= t);
    int right_child_has_spare = (node->children[key_index + 1]->num_keys >= t);

    if (left_child_has_spare) {
        // ── Case 2a: Replace key with its in-order predecessor ────────────────
        //
        //   Internal:  [ ... │  KEY  │ ... ]
        //                    ↓
        //   Replace KEY with PRED (largest in left subtree), then delete PRED
        //
        int predecessor = getPredecessor(node, key_index);
        node->keys[key_index] = predecessor;
        deleteFromSubtree(node->children[key_index], predecessor);

    } else if (right_child_has_spare) {
        // ── Case 2b: Replace key with its in-order successor ─────────────────
        int successor = getSuccessor(node, key_index);
        node->keys[key_index] = successor;
        deleteFromSubtree(node->children[key_index + 1], successor);

    } else {
        // ── Case 2c: Both children are at minimum (t-1 keys) — MERGE ─────────
        //
        //  Before merge:
        //    parent: [ A │  KEY  │ B ]
        //               ↓          ↓
        //            left_child  right_child  (both have t-1 keys)
        //
        //  After merge (KEY drops down into merged child):
        //    parent: [ A │ B ]
        //               ↓
        //            [ left_keys │ KEY │ right_keys ]   (now has 2t-1 keys)
        //
        //  Then recursively delete KEY from the merged node.
        //
        mergeWithRightSibling(node, key_index);
        deleteFromSubtree(node->children[key_index], key);
    }
}

/* ─────────────────────────────────────────────────────────────────────────────
   CASE 3a: borrowFromLeftSibling  (rotate right through parent)
   The child at `deficient_child_index` needs a key.
   Its left sibling has a spare (≥ t keys).
   We route: sibling's largest → parent → child's front.

   VISUAL:
     Parent:          [   40   ]
                     /           \
     Left sibling: [10│20│30]   [ 50 ] ← deficient child

     Step 1: parent's separator (40) drops into front of deficient child
     Step 2: sibling's largest key (30) rises up into parent
     Step 3: sibling's rightmost child pointer (if any) moves to child's front

     Result:
     Parent:          [   30   ]
                     /           \
                [10│20]         [40│50]
   ───────────────────────────────────────────────────────────────────────────── */
void borrowFromLeftSibling(BTreeNode* parent, int deficient_child_index) {
    BTreeNode* deficient_child = parent->children[deficient_child_index];
    BTreeNode* left_sibling    = parent->children[deficient_child_index - 1];

    // ── Step 1: Shift deficient_child's keys and children RIGHT to make room ──
    for (int key_slot = deficient_child->num_keys - 1; key_slot >= 0; key_slot--) {
        deficient_child->keys[key_slot + 1] = deficient_child->keys[key_slot];
    }
    if (!deficient_child->is_leaf) {
        for (int child_slot = deficient_child->num_keys; child_slot >= 0; child_slot--) {
            deficient_child->children[child_slot + 1] = deficient_child->children[child_slot];
        }
    }

    // ── Step 2: Parent's separator key drops into deficient_child's front ─────
    deficient_child->keys[0] = parent->keys[deficient_child_index - 1];

    // ── Step 3: Left sibling's rightmost child moves to deficient_child front ─
    if (!deficient_child->is_leaf) {
        deficient_child->children[0] = left_sibling->children[left_sibling->num_keys];
    }

    // ── Step 4: Left sibling's last key rises up into parent ──────────────────
    parent->keys[deficient_child_index - 1] = left_sibling->keys[left_sibling->num_keys - 1];

    deficient_child->num_keys++;
    left_sibling->num_keys--;
}

/* ─────────────────────────────────────────────────────────────────────────────
   CASE 3b: borrowFromRightSibling  (rotate left through parent)
   The deficient child needs a key. Its right sibling has a spare (≥ t keys).
   We route: sibling's smallest → parent → child's back.

   VISUAL:
     Parent:              [   40   ]
                         /           \
     Deficient child: [ 30 ]       [50│60│70] ← right sibling

     Step 1: parent's separator (40) drops to end of deficient child
     Step 2: sibling's smallest key (50) rises up into parent
     Step 3: sibling's leftmost child pointer moves to deficient child's back

     Result:
     Parent:              [   50   ]
                         /           \
                      [30│40]       [60│70]
   ───────────────────────────────────────────────────────────────────────────── */
void borrowFromRightSibling(BTreeNode* parent, int deficient_child_index) {
    BTreeNode* deficient_child = parent->children[deficient_child_index];
    BTreeNode* right_sibling   = parent->children[deficient_child_index + 1];

    // ── Step 1: Parent's separator drops to end of deficient_child ────────────
    deficient_child->keys[deficient_child->num_keys] = parent->keys[deficient_child_index];

    // ── Step 2: Right sibling's leftmost child moves to deficient_child's back ─
    if (!deficient_child->is_leaf) {
        deficient_child->children[deficient_child->num_keys + 1] = right_sibling->children[0];
    }

    // ── Step 3: Right sibling's first key rises into parent ───────────────────
    parent->keys[deficient_child_index] = right_sibling->keys[0];

    // ── Step 4: Shift right sibling's keys and children LEFT ──────────────────
    for (int key_slot = 1; key_slot < right_sibling->num_keys; key_slot++) {
        right_sibling->keys[key_slot - 1] = right_sibling->keys[key_slot];
    }
    if (!right_sibling->is_leaf) {
        for (int child_slot = 1; child_slot <= right_sibling->num_keys; child_slot++) {
            right_sibling->children[child_slot - 1] = right_sibling->children[child_slot];
        }
    }

    deficient_child->num_keys++;
    right_sibling->num_keys--;
}

/* ─────────────────────────────────────────────────────────────────────────────
   CASE 3c: mergeWithRightSibling
   Neither sibling can spare a key. Merge left_child + separator + right_child
   into one fat node with (2t-1) keys. Parent loses a key and a child pointer.

   @param parent            The parent node
   @param left_child_index  Index of the LEFT child to merge (right child
                            is at left_child_index + 1)

   VISUAL (t=3, each child has t-1=2 keys):
     Parent:   [ 5 │  30  │ 80 ]
                       ↓
               left:  [10│20]   right: [40│50]

   After merge (30 drops down, right absorbed into left):
     Parent:   [ 5 │ 80 ]
                   ↓
               merged: [ 10│20│30│40│50 ]  ← size = 2t-1 = 5 ✓
   ───────────────────────────────────────────────────────────────────────────── */
void mergeWithRightSibling(BTreeNode* parent, int left_child_index) {
    int t = parent->min_degree;

    BTreeNode* left_child  = parent->children[left_child_index];
    BTreeNode* right_child = parent->children[left_child_index + 1];

    // ── Step 1: Separator key from parent drops into middle of left_child ─────
    left_child->keys[t - 1] = parent->keys[left_child_index];

    // ── Step 2: Absorb all of right_child's keys into left_child ──────────────
    for (int key_offset = 0; key_offset < right_child->num_keys; key_offset++) {
        left_child->keys[t + key_offset] = right_child->keys[key_offset];
    }

    // ── Step 3: Absorb all of right_child's children (if internal) ────────────
    if (!left_child->is_leaf) {
        for (int child_offset = 0; child_offset <= right_child->num_keys; child_offset++) {
            left_child->children[t + child_offset] = right_child->children[child_offset];
        }
    }

    // ── Step 4: Remove the separator from parent and close the gap ────────────
    for (int key_slot = left_child_index + 1; key_slot < parent->num_keys; key_slot++) {
        parent->keys[key_slot - 1] = parent->keys[key_slot];
    }
    for (int child_slot = left_child_index + 2; child_slot <= parent->num_keys; child_slot++) {
        parent->children[child_slot - 1] = parent->children[child_slot];
    }

    left_child->num_keys = 2 * t - 1;  // t-1 + 1(separator) + t-1 = 2t-1
    parent->num_keys--;

    // right_child is now fully absorbed — free its memory
    free(right_child->keys);
    free(right_child->children);
    free(right_child);
}

/* ─────────────────────────────────────────────────────────────────────────────
   fillDeficientChild — Ensures children[child_index] has at least t keys
   before we descend into it for deletion.

   Priority:
     1. Borrow from left sibling (if it has ≥ t keys)
     2. Borrow from right sibling (if it has ≥ t keys)
     3. Merge with a sibling (if neither can spare)
   ───────────────────────────────────────────────────────────────────────────── */
void fillDeficientChild(BTreeNode* parent, int deficient_child_index) {
    int t = parent->min_degree;

    int left_sibling_index  = deficient_child_index - 1;
    int right_sibling_index = deficient_child_index + 1;

    int has_left_sibling  = (deficient_child_index != 0);
    int has_right_sibling = (deficient_child_index != parent->num_keys);

    int left_sibling_has_spare  = has_left_sibling  &&
                                  (parent->children[left_sibling_index]->num_keys >= t);
    int right_sibling_has_spare = has_right_sibling &&
                                  (parent->children[right_sibling_index]->num_keys >= t);

    if (left_sibling_has_spare) {
        borrowFromLeftSibling(parent, deficient_child_index);
    } else if (right_sibling_has_spare) {
        borrowFromRightSibling(parent, deficient_child_index);
    } else {
        // Merge: if there is a right sibling, merge with it.
        // Otherwise (we ARE the rightmost child), merge with the left sibling.
        if (has_right_sibling) {
            mergeWithRightSibling(parent, deficient_child_index);      // merge me + right
        } else {
            mergeWithRightSibling(parent, deficient_child_index - 1);  // merge left + me
        }
    }
}

/* ─────────────────────────────────────────────────────────────────────────────
   deleteFromSubtree — The recursive deletion engine
   ─────────────────────────────────────────────────────────────────────────────
   Called on any node. Finds the key (or the path to it) and deletes it,
   ensuring every node it descends through has at least t keys BEFORE entering.
   ───────────────────────────────────────────────────────────────────────────── */
void deleteFromSubtree(BTreeNode* node, int key_to_delete) {
    int key_index = findKeyIndex(node, key_to_delete);
    int key_is_in_this_node = (key_index < node->num_keys &&
                               node->keys[key_index] == key_to_delete);

    if (key_is_in_this_node) {
        // ── KEY FOUND IN THIS NODE ────────────────────────────────────────────
        if (node->is_leaf) {
            removeFromLeaf(node, key_index);          // Case 1 — simple!
        } else {
            removeFromInternalNode(node, key_index);  // Cases 2a, 2b, 2c
        }
    } else {
        // ── KEY NOT IN THIS NODE — MUST DESCEND ──────────────────────────────
        if (node->is_leaf) {
            // Reached the bottom without finding the key
            printf("Key %d not found in the B-Tree.\n", key_to_delete);
            return;
        }

        // Determine if the target child is the LAST (rightmost) child.
        // We need this BEFORE filling because filling (merge) can reduce num_keys,
        // which would make "key_index == num_keys" stale.
        int target_is_last_child = (key_index == node->num_keys);

        // PROACTIVE FILLING: ensure the child has ≥ t keys before descending
        int child_is_deficient = (node->children[key_index]->num_keys < node->min_degree);
        if (child_is_deficient) {
            fillDeficientChild(node, key_index);
        }

        // After a merge, if we merged the last child leftward, the correct child
        // is now at key_index-1 (since key_index got absorbed into key_index-1).
        int actual_child_index;
        if (target_is_last_child && key_index > node->num_keys) {
            actual_child_index = key_index - 1;
        } else {
            actual_child_index = key_index;
        }

        deleteFromSubtree(node->children[actual_child_index], key_to_delete);
    }
}

/*
  deleteKey — The public deletion interface
  ────────────────────────────────────────────────────────────────────────────
  This is the ONLY place in the entire B-Tree where HEIGHT DECREASES.

  After deletion, the root might end up with 0 keys (if a final merge happened).
  When that occurs, the root's single remaining child becomes the new root.

  VISUAL (tree shrinks by one level):
    Root becomes empty after merge:
                [ ]
               ↓
          [merged node]   ← this becomes the new root
*/
void deleteKey(BTree* tree, int key_to_delete) {
    if (tree->root == NULL || tree->root->num_keys == 0) {
        printf("Tree is empty.\n");
        return;
    }

    deleteFromSubtree(tree->root, key_to_delete);

    // Check: did the root lose all its keys due to a merge?
    if (tree->root->num_keys == 0) {
        BTreeNode* empty_root = tree->root;

        if (empty_root->is_leaf) {
            // Tree is now completely empty
            tree->root = NULL;
        } else {
            // The single merged child becomes the new root — tree shrinks by 1 level
            tree->root = empty_root->children[0];
        }

        // Free only the empty root shell (NOT its children, which live on!)
        free(empty_root->keys);
        free(empty_root->children);
        free(empty_root);
    }
}


/*
╔══════════════════════════════════════════════════════════════════════════════════╗
║  §7  EXAM CHEAT SHEET                                                            ║
╚══════════════════════════════════════════════════════════════════════════════════╝

  ┌─────────────────────────────────────────────────────────────────────────────┐
  │  STRUCTURE AT A GLANCE                                                      │
  │                                                                             │
  │  Parameter t:     min_degree / minimum degree                               │
  │  Keys per node:   min = t-1,  max = 2t-1   (root: min = 1)                 │
  │  Children/node:   min = t,    max = 2t      (leaves have 0)                 │
  │  Node is FULL when:  num_keys == 2t-1                                       │
  │  Node is DEFICIENT when: num_keys == t-1                                    │
  │  Tree height:  O(log_t n)  — grows/shrinks ONLY at the root                 │
  └─────────────────────────────────────────────────────────────────────────────┘

  ┌─────────────────────────────────────────────────────────────────────────────┐
  │  INSERTION STEPS (single top-down pass)                                     │
  │                                                                             │
  │  insertKey(tree, k):                                                        │
  │    If root is FULL:                                                         │
  │      → Create new empty root                                                │
  │      → Old root becomes children[0] of new root                            │
  │      → splitChild(new_root, 0, old_root)   [tree grows here!]              │
  │    Call insertIntoNonFull(root, k)                                          │
  │                                                                             │
  │  insertIntoNonFull(node, k):                                                │
  │    If LEAF: shift keys right, insert k in sorted position                   │
  │    Else:    find correct child, if child is FULL → splitChild first        │
  │             then descend (possibly into right half after split)             │
  │                                                                             │
  │  splitChild(parent, i, full_child):                                         │
  │    full_child's median (at index t-1) goes UP to parent->keys[i]           │
  │    Keys [t..2t-2] go to new right_half node                                │
  │    full_child shrinks to t-1 keys                                           │
  └─────────────────────────────────────────────────────────────────────────────┘

  ┌─────────────────────────────────────────────────────────────────────────────┐
  │  DELETION STEPS (single top-down pass)                                      │
  │                                                                             │
  │  deleteKey(tree, k):                                                        │
  │    Call deleteFromSubtree(root, k)                                          │
  │    If root ends up with 0 keys: promote its child as new root [shrinks!]   │
  │                                                                             │
  │  deleteFromSubtree(node, k):                                                │
  │    key found in this node?                                                  │
  │      → leaf: removeFromLeaf (shift left)                                    │
  │      → internal:                                                            │
  │          left child has ≥ t keys? → swap with PREDECESSOR, delete pred     │
  │          right child has ≥ t keys? → swap with SUCCESSOR, delete succ      │
  │          both deficient?           → MERGE, then delete from merged node   │
  │    key NOT in this node:                                                    │
  │      → fill target child if deficient (borrow left / borrow right / merge) │
  │      → then recurse into (possibly re-indexed) child                        │
  │                                                                             │
  │  fillDeficientChild strategies:                                             │
  │    Borrow from left  → rotate RIGHT through parent (parent key drops down) │
  │    Borrow from right → rotate LEFT  through parent (parent key drops down) │
  │    Neither works     → MERGE two t-1 children + 1 parent key = 2t-1 node  │
  └─────────────────────────────────────────────────────────────────────────────┘

  ┌─────────────────────────────────────────────────────────────────────────────┐
  │  FUNCTION MAP                                                               │
  │                                                                             │
  │  createNode(t, is_leaf)        → allocate node (pre-sized to max)          │
  │  createBTree(t)                → empty tree with one empty leaf root        │
  │  traverseBTree(node)           → in-order print (sorted output)             │
  │  searchKey(node, k)            → O(t · log_t n) search                     │
  │  insertKey(tree, k)            → public insert, handles full root           │
  │    splitChild(parent, i, fc)   → split full child, median rises            │
  │    insertIntoNonFull(node, k)  → recursive descent with proactive split    │
  │  deleteKey(tree, k)            → public delete, handles empty root         │
  │    deleteFromSubtree(node, k)  → recursive descent with proactive fill     │
  │    removeFromLeaf(leaf, i)     → Case 1: simple shift-left                 │
  │    removeFromInternalNode(n,i) → Cases 2a/2b/2c                            │
  │    fillDeficientChild(p, i)    → Cases 3a/3b/3c                            │
  │    borrowFromLeftSibling(p,i)  → Case 3a: rotate right                     │
  │    borrowFromRightSibling(p,i) → Case 3b: rotate left                      │
  │    mergeWithRightSibling(p,i)  → Case 3c: merge two siblings               │
  │    getPredecessor(node, i)     → largest in left subtree                   │
  │    getSuccessor(node, i)       → smallest in right subtree                 │
  │    findKeyIndex(node, k)       → first index where keys[i] >= k            │
  └─────────────────────────────────────────────────────────────────────────────┘

  KEY INSIGHT TO REMEMBER:
  ─────────────────────────
  Both INSERT and DELETE use a SINGLE downward pass.
  INSERT pre-splits (to make room above).
  DELETE pre-fills  (to make room below).
  The tree NEVER needs to fix things on the way back up.
  Height changes only at the ROOT — never anywhere else in the tree.
*/