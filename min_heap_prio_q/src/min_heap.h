/*******************************************************************************
 * MIN-HEAP PRIORITY QUEUE LIBRARY - HEADER FILE
 * 
 * This header file defines the interface for a complete Min-Heap based Priority
 * Queue implementation. A Min-Heap is a specialized tree-based data structure
 * where the parent is always smaller than its children, making the minimum 
 * element always accessible at the root in O(1) time.
 * 
 * KEY CONCEPTS:
 * 
 * 1. HEAP PROPERTY (Min-Heap):
 *    For any node at index i, the value of node[i] <= values of its children.
 *    This ensures the minimum element is always at the root (index 0).
 * 
 * 2. COMPLETE BINARY TREE:
 *    All levels are fully filled except possibly the last level, which is 
 *    filled from left to right. This property allows efficient array storage.
 * 
 * 3. ARRAY REPRESENTATION:
 *    Instead of using pointers, we store the heap in a simple array where:
 *    - Parent of node at index i:     (i - 1) / 2
 *    - Left child of node at index i:  2*i + 1
 *    - Right child of node at index i: 2*i + 2
 * 
 *    Visual example of array-to-tree mapping:
 *    
 *    Array:  [1, 3, 2, 7, 5, 8, 9]
 *    Indices: 0  1  2  3  4  5  6
 *    
 *    Tree representation:
 *                 1 (idx=0)
 *               /   \
 *             3       2    (idx=1,2)
 *            / \     / \
 *           7   5   8   9  (idx=3,4,5,6)
 * 
 * 4. PRIORITY QUEUE vs HEAP:
 *    - Priority Queue: Abstract concept - "most important item first"
 *    - Min-Heap: Concrete implementation that makes it fast
 *    - Think: Priority Queue = job description, Min-Heap = the employee
 * 
 * 5. WHY TWO FIELDS (priority & value)?
 *    - priority: The sorting key (what determines order)
 *    - value: The actual data payload (what we care about)
 *    - Real-world analogy: Hospital ER
 *      * value = Patient ID (the person)
 *      * priority = Severity level (determines treatment order)
 * 
 * TIME COMPLEXITY:
 * - Get minimum:      O(1) - Always at root (index 0)
 * - Insert:           O(log n) - Add to end, bubble up
 * - Extract minimum:  O(log n) - Remove root, sink down last element
 * - Change priority:  O(n) search + O(log n) adjustment
 * 
 * OPERATIONS:
 * - HeapifyUp: When priority decreases (becomes more urgent), bubble up
 * - HeapifyDown: When priority increases (becomes less urgent), sink down
 ******************************************************************************/

#ifndef MIN_HEAP_H
#define MIN_HEAP_H

#include <stdio.h>
#include <stdlib.h>

/*******************************************************************************
 * DATA STRUCTURES
 ******************************************************************************/

/**
 * Item Structure
 * 
 * Represents an element in the priority queue with two components:
 * 
 * - priority: The urgency/importance level (lower number = higher priority)
 *             This is what the heap uses to determine the order
 * 
 * - value: The actual data/payload (e.g., patient ID, process ID, task ID)
 *          This is what we actually want to process
 * 
 * Example real-world usage:
 * 
 *   Hospital Emergency Room:
 *   Item patient1 = {priority: 1, value: 405};  // Critical patient #405
 *   Item patient2 = {priority: 5, value: 892};  // Minor case patient #892
 *   
 *   Operating System Scheduler:
 *   Item process1 = {priority: 10, value: 7823};  // High priority process
 *   Item process2 = {priority: 50, value: 9012};  // Background process
 */
typedef struct {
    int priority;    // Sorting key (lower = more urgent)
    int value;       // Data payload (the actual item we care about)
} Item;


/**
 * MinHeap Structure
 * 
 * Represents the complete Min-Heap data structure.
 * 
 * - array: Dynamically allocated array storing Items in heap order
 *          The tree structure is implicit via index calculations
 * 
 * - size: Current number of elements in the heap (NOT the capacity)
 *         Valid element indices: 0 to (size - 1)
 * 
 * Visual memory layout:
 * 
 *   MinHeap heap:
 *   ┌─────────┬────────┐
 *   │ array ──┼───┐    │  Points to dynamic array
 *   │ size: 5 │   │    │  5 elements in heap
 *   └─────────┴───┼────┘
 *                 ↓
 *   Heap Array (in memory):
 *   ┌────┬────┬────┬────┬────┬────┬────┬─────────┐
 *   │ 1  │ 3  │ 2  │ 7  │ 5  │ ?  │ ?  │   ...   │
 *   └────┴────┴────┴────┴────┴────┴────┴─────────┘
 *     0    1    2    3    4    5    6   (indices)
 *   └────────────────────┘  └──────────────────────┘
 *    Used (size=5)          Unused capacity
 */
typedef struct {
    Item* array;     // Dynamic array storing heap elements
    int size;        // Current number of elements in the heap
} MinHeap;


/*******************************************************************************
 * CORE FUNCTIONS - Heap Creation and Utility
 ******************************************************************************/

/**
 * Create a new Min-Heap with specified capacity
 * 
 * Allocates memory for a heap that can hold up to max_capacity items.
 * The heap starts empty (size = 0).
 * 
 * @param max_capacity Maximum number of items the heap can store
 * @return Initialized MinHeap structure
 * 
 * Example:
 *   MinHeap pq = createMinHeap(100);  // Can hold 100 items
 *   // Now heap.size = 0, heap.array is allocated for 100 Items
 * 
 * Note: Caller is responsible for freeing the array when done
 */
MinHeap createMinHeap(int max_capacity);


/**
 * Free the memory allocated for the heap
 * 
 * Releases the dynamically allocated array to prevent memory leaks.
 * 
 * @param heap Pointer to the MinHeap to free
 * 
 * Example:
 *   MinHeap heap = createMinHeap(100);
 *   // ... use the heap ...
 *   freeMinHeap(&heap);  // Clean up when done
 */
void freeMinHeap(MinHeap* heap);


/**
 * Check if the heap is empty
 * 
 * @param heap Pointer to the MinHeap to check
 * @return 1 if empty (size == 0), 0 otherwise
 */
int isEmpty(MinHeap* heap);


/**
 * Get the current number of elements in the heap
 * 
 * @param heap Pointer to the MinHeap
 * @return The number of items currently in the heap
 */
int getSize(MinHeap* heap);


/**
 * Peek at the minimum item without removing it
 * 
 * @param heap Pointer to the MinHeap
 * @return The Item at the root (minimum priority)
 * 
 * Note: Does not check if heap is empty - caller's responsibility
 */
Item peekMin(MinHeap* heap);


/*******************************************************************************
 * INTERNAL HELPER FUNCTIONS - Heap Maintenance
 ******************************************************************************/

/**
 * Swap two items in the heap
 * 
 * Used internally during heapify operations.
 * 
 * @param a Pointer to first item
 * @param b Pointer to second item
 */
void swap(Item* a, Item* b);


/**
 * Heapify-Up (Percolate Up / Bubble Up)
 * 
 * Moves an item UP the tree until heap property is restored.
 * Used when a priority DECREASES (becomes more urgent).
 * 
 * Algorithm:
 * 1. Start at given index
 * 2. While not at root AND current < parent:
 *    a. Swap current with parent
 *    b. Move up to parent's position
 * 3. Stop when current >= parent OR at root
 * 
 * Visual example:
 * 
 *   Initial (after inserting 2 at end):   After heapifyUp(heap, 4):
 *   
 *          5                                    2  ← New root!
 *        /   \                                /   \
 *       8     7              →              5     7
 *      / \                                 / \
 *     10  2  ← New insert                8   10
 * 
 *   Steps: 2 < 8? Yes, swap → 2 < 5? Yes, swap → 2 at root, done!
 * 
 * @param heap Pointer to the MinHeap
 * @param index Starting index to heapify up from
 * 
 * Time Complexity: O(log n) - worst case travels up the height
 */
void heapifyUp(MinHeap* heap, int index);


/**
 * Heapify-Down (Percolate Down / Sink Down)
 * 
 * Moves an item DOWN the tree until heap property is restored.
 * Used when a priority INCREASES (becomes less urgent).
 * 
 * Algorithm:
 * 1. Start at given index
 * 2. While has at least a left child:
 *    a. Find the smaller child (left vs right)
 *    b. If current > smaller child:
 *       - Swap with smaller child
 *       - Move down to that child's position
 *    c. Else: heap property satisfied, break
 * 3. Stop when current <= both children OR at leaf
 * 
 * Visual example:
 * 
 *   Initial (after moving 10 to root):   After heapifyDown(heap, 0):
 *   
 *         10  ← Moved from bottom             2
 *        /  \                                /   \
 *       2    5             →                3     5
 *      / \  / \                            / \   / \
 *     3  7 8  9                           10 7  8  9
 * 
 *   Steps: 10 > min(2,5)=2? Yes, swap with 2 → 
 *          10 > min(3,7)=3? Yes, swap with 3 → 
 *          10 is now leaf, done!
 * 
 * @param heap Pointer to the MinHeap
 * @param index Starting index to heapify down from
 * 
 * Time Complexity: O(log n) - worst case travels down the height
 */
void heapifyDown(MinHeap* heap, int index);


/*******************************************************************************
 * PRIMARY OPERATIONS - Priority Queue Interface
 ******************************************************************************/

/**
 * Insert a new item into the heap
 * 
 * Strategy: "Add to end, then bubble up"
 * 1. Place new item at the end of array (index = size)
 * 2. Increment size
 * 3. Heapify-Up from that position to restore heap property
 * 
 * Visual example (inserting priority=2):
 * 
 *   Step 1: Add to end        Step 2: HeapifyUp
 *   
 *        5                          2  ← Bubbled to top
 *       / \                        / \
 *      8   7          →           5   7
 *     /                          /
 *    2  ← New                   8
 * 
 * @param heap Pointer to the MinHeap
 * @param newItem The Item to insert
 * 
 * Time Complexity: O(log n)
 * 
 * Example usage:
 *   Item task = {priority: 3, value: 1001};
 *   insert(&heap, task);
 */
void insert(MinHeap* heap, Item newItem);


/**
 * Extract and return the minimum item (root of heap)
 * 
 * Strategy: "Move last to root, shrink, then sink down"
 * 1. Save the root item (to return it)
 * 2. Move the last item to the root position
 * 3. Decrease size by 1
 * 4. Heapify-Down from root to restore heap property
 * 
 * Visual example:
 * 
 *   Step 1: Save root (2)     Step 2: Move last to root     Step 3: HeapifyDown
 *   
 *        2  ← Extract              9  ← From bottom              3
 *       / \                       / \                           / \
 *      3   5          →          3   5            →            9   5
 *     / \                       /                             /
 *    7   9                     7                             7
 * 
 * @param heap Pointer to the MinHeap
 * @return The Item with minimum priority
 * 
 * Time Complexity: O(log n)
 * 
 * Example usage:
 *   Item urgent = extractMin(&heap);
 *   printf("Processing task %d (priority %d)\n", urgent.value, urgent.priority);
 * 
 * Note: Does not check if heap is empty - caller should verify first
 */
Item extractMin(MinHeap* heap);


/**
 * Change the priority of an item in the heap
 * 
 * Strategy: "Find it, update it, then route it (up or down)"
 * 1. Search for the item by its value (linear search through array)
 * 2. If found and priority actually changed:
 *    a. Update the priority
 *    b. If newPriority < oldPriority: Heapify-Up (became more urgent)
 *    c. If newPriority > oldPriority: Heapify-Down (became less urgent)
 * 
 * Real-world example:
 *   Hospital patient came in with stomach ache (priority 4),
 *   suddenly faints → update to critical (priority 1) → bubble up
 * 
 * Visual example (changing value=10 from priority 5 to priority 1):
 * 
 *   Initial:                Find value=10        Update to prio=1    HeapifyUp
 *   
 *        2                      2                     2                  1
 *       / \                    / \                   / \                / \
 *      3   8                  3   8                 3   8              2   8
 *     / \                    / \                   / \                / \
 *    5   7                  5   7  ← Found!       1   7  ← Changed   3   7
 *   val=10                 val=10                val=10              val=6
 *   prio=5                 prio=5                prio=1
 * 
 * @param heap Pointer to the MinHeap
 * @param targetValue The value field of the item to modify
 * @param newPriority The new priority to assign
 * 
 * Time Complexity: O(n) for search + O(log n) for adjustment = O(n) total
 * 
 * Note: This is the least efficient operation because of the linear search.
 *       For frequent updates, consider maintaining a hash map of value->index.
 * 
 * Example usage:
 *   changePriority(&heap, 405, 1);  // Patient 405 is now critical!
 */
void changePriority(MinHeap* heap, int targetValue, int newPriority);


/*******************************************************************************
 * UTILITY FUNCTIONS - Display and Debugging
 ******************************************************************************/

/**
 * Print the heap in array format
 * 
 * Shows all items with their priority and value in storage order.
 * 
 * @param heap Pointer to the MinHeap
 * 
 * Example output:
 *   Heap (size=5): [P:1,V:101] [P:3,V:202] [P:2,V:303] [P:7,V:404] [P:5,V:505]
 */
void printHeap(MinHeap* heap);


/**
 * Print the heap in tree format (visual representation)
 * 
 * Displays the heap structure as a tree for better understanding.
 * 
 * @param heap Pointer to the MinHeap
 * 
 * Example output:
 *                 [P:1,V:101]
 *               /             \
 *        [P:3,V:202]      [P:2,V:303]
 *        /        \
 *   [P:7,V:404] [P:5,V:505]
 */
void printTree(MinHeap* heap);

#endif /* MIN_HEAP_H */
