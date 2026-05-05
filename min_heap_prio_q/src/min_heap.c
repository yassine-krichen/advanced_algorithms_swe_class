/*******************************************************************************
 * MIN-HEAP PRIORITY QUEUE LIBRARY - IMPLEMENTATION FILE
 * 
 * This file contains the complete implementation of all Min-Heap operations.
 * 
 * CORE CONCEPTS TO REMEMBER:
 * 
 * 1. ARRAY-TO-TREE MAPPING (The Foundation):
 *    For any element at index i:
 *    - Parent:      (i - 1) / 2
 *    - Left Child:  2*i + 1
 *    - Right Child: 2*i + 2
 *    
 *    Example array: [1, 3, 2, 7, 5]
 *    Index:          0  1  2  3  4
 *    
 *    Tree visualization:
 *           1 (i=0)
 *          / \
 *         3   2   (i=1, i=2)
 *        / \
 *       7   5     (i=3, i=4)
 * 
 * 2. HEAP PROPERTY (Min-Heap):
 *    parent.priority <= child.priority (for ALL nodes)
 *    This keeps the minimum always at the root (index 0)
 * 
 * 3. THE TWO FUNDAMENTAL OPERATIONS:
 *    
 *    a) HEAPIFY-UP (Bubble Up / Percolate Up):
 *       - Used after INSERT or when priority DECREASES
 *       - Compare with PARENT, swap if needed, move up
 *       - Think: "The item is too urgent, move it UP"
 *    
 *    b) HEAPIFY-DOWN (Sink Down / Percolate Down):
 *       - Used after EXTRACT-MIN or when priority INCREASES
 *       - Compare with BOTH CHILDREN, swap with smaller, move down
 *       - Think: "The item is not urgent enough, sink it DOWN"
 * 
 * 4. MEMORY EFFICIENCY:
 *    No pointers! Just a simple array. The tree structure is implicit
 *    through the mathematical relationships between indices.
 * 
 * 5. MEMORIZATION TRIGGERS (How to recall in exams):
 *    - "Parent is half": (i-1)/2
 *    - "Children double": 2i+1, 2i+2
 *    - "Up = parent check only"
 *    - "Down = find smallest child first, then check"
 ******************************************************************************/

#include "min_heap.h"

/*******************************************************************************
 * HELPER UTILITY FUNCTIONS
 ******************************************************************************/

/**
 * Swap two items in the heap array
 * 
 * Simple utility used throughout heapify operations.
 * 
 * Example:
 *   Before: a->priority=5, b->priority=2
 *   swap(a, b)
 *   After:  a->priority=2, b->priority=5
 */
void swap(Item* a, Item* b) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}


/*******************************************************************************
 * CORE HEAP CREATION AND MANAGEMENT
 ******************************************************************************/

/**
 * Create a new Min-Heap with specified capacity
 * 
 * Allocates memory for the heap structure. The array is empty initially.
 * 
 * Memory layout:
 *   MinHeap structure in stack:
 *   ┌──────────┬────────┐
 *   │ array ───┼───┐    │
 *   │ size: 0  │   │    │
 *   └──────────┴───┼────┘
 *                  ↓
 *   Allocated array in heap:
 *   ┌───┬───┬───┬───┬─────────┬───┐
 *   │ ? │ ? │ ? │ ? │   ...   │ ? │  (capacity items)
 *   └───┴───┴───┴───┴─────────┴───┘
 *   All uninitialized - ready to be filled
 */
MinHeap createMinHeap(int max_capacity) {
    MinHeap heap;
    heap.size = 0;
    heap.array = (Item*)malloc(max_capacity * sizeof(Item));
    
    if (heap.array == NULL) {
        fprintf(stderr, "Error: Memory allocation failed for heap array!\n");
        exit(1);
    }
    
    return heap;
}


/**
 * Free the dynamically allocated heap array
 * 
 * IMPORTANT: Always call this when done to prevent memory leaks!
 */
void freeMinHeap(MinHeap* heap) {
    if (heap->array != NULL) {
        free(heap->array);
        heap->array = NULL;
        heap->size = 0;
    }
}


/**
 * Check if heap is empty
 */
int isEmpty(MinHeap* heap) {
    return heap->size == 0;
}


/**
 * Get current number of elements
 */
int getSize(MinHeap* heap) {
    return heap->size;
}


/**
 * Peek at minimum without removing it
 * 
 * The beauty of a heap: minimum is ALWAYS at index 0!
 * No searching needed - just return array[0].
 */
Item peekMin(MinHeap* heap) {
    if (isEmpty(heap)) {
        fprintf(stderr, "Error: Cannot peek at empty heap!\n");
        Item dummy = {-1, -1};
        return dummy;
    }
    return heap->array[0];
}


/*******************************************************************************
 * HEAPIFY OPERATIONS - The Heart of the Heap
 ******************************************************************************/

/**
 * Heapify-Up (Percolate Up / Bubble Up)
 * 
 * PURPOSE: Restore heap property when an item is TOO SMALL (too urgent).
 * 
 * WHEN USED:
 * - After inserting a new item at the end
 * - After decreasing an item's priority (changePriority with smaller value)
 * 
 * ALGORITHM:
 * 1. Start at the given index
 * 2. Calculate parent index: (index - 1) / 2
 * 3. While not at root AND current is smaller than parent:
 *    a. Swap current with parent
 *    b. Move index up to parent's position
 *    c. Recalculate new parent
 * 4. Stop when current >= parent OR at root (index 0)
 * 
 * DETAILED EXAMPLE:
 * 
 *   Scenario: Insert item with priority 2 into existing heap
 *   
 *   Step 0: Initial heap (before insertion)
 *   
 *                    5
 *                  /   \
 *                 8     7
 *                / \
 *              10   15
 *   
 *   Array: [5, 8, 7, 10, 15]
 *   Index:  0  1  2   3   4
 *   
 *   Step 1: Add new item (priority 2) at end (index 5)
 *   
 *                    5
 *                  /   \
 *                 8     7
 *                / \   /
 *              10  15 2  ← New item at wrong position!
 *   
 *   Array: [5, 8, 7, 10, 15, 2]
 *   Index:  0  1  2   3   4  5
 *                            ↑
 *                         current
 *   
 *   Step 2: HeapifyUp iteration 1
 *   - current = 5, parent = (5-1)/2 = 2
 *   - array[5].priority (2) < array[2].priority (7)? YES!
 *   - SWAP(array[5], array[2])
 *   
 *                    5
 *                  /   \
 *                 8     2  ← Moved up
 *                / \   /
 *              10  15 7    ← Swapped down
 *   
 *   Array: [5, 8, 2, 10, 15, 7]
 *   Index:  0  1  2   3   4  5
 *                 ↑
 *              current
 *   
 *   Step 3: HeapifyUp iteration 2
 *   - current = 2, parent = (2-1)/2 = 0
 *   - array[2].priority (2) < array[0].priority (5)? YES!
 *   - SWAP(array[2], array[0])
 *   
 *                    2  ← Reached root!
 *                  /   \
 *                 8     5
 *                / \   /
 *              10  15 7
 *   
 *   Array: [2, 8, 5, 10, 15, 7]
 *   Index:  0  1  2   3   4  5
 *           ↑
 *        current (at root now)
 *   
 *   Step 4: Check again
 *   - current = 0 (at root), while condition False
 *   - DONE! Heap property restored.
 * 
 * TIME COMPLEXITY: O(log n)
 * - Worst case: bubble up from bottom to root
 * - Tree height = log₂(n), so at most log₂(n) swaps
 */
void heapifyUp(MinHeap* heap, int index) {
    // Calculate parent index
    int parent = (index - 1) / 2;
    
    // Keep bubbling up while:
    // 1. We haven't reached the root (index > 0)
    // 2. Current item is smaller than its parent (violates heap property)
    while (index > 0 && heap->array[index].priority < heap->array[parent].priority) {
        // Swap current with parent
        swap(&heap->array[index], &heap->array[parent]);
        
        // Move up: current position is now where parent was
        index = parent;
        
        // Recalculate the new parent
        parent = (index - 1) / 2;
    }
    
    // When loop exits, heap property is satisfied!
}

// void heapifyUp(MinHeap* heap, int index) {
//     // Base case 1: We've reached the root, nowhere else to go
//     if (index <= 0) {
//         return;
//     }

//     // Calculate parent index
//     int parent = (index - 1) / 2;

//     // Check for violation: Current item is smaller than its parent
//     if (heap->array[index].priority < heap->array[parent].priority) {
//         // Swap current with parent
//         swap(&heap->array[index], &heap->array[parent]);
        
//         // Recursively call heapifyUp from the new position
//         heapifyUp(heap, parent);
//     }
    
//     // Base case 2 is implied: If the if-condition is false, 
//     // the heap property is satisfied and the function just returns.
// }


/**
 * Heapify-Down (Percolate Down / Sink Down)
 * 
 * PURPOSE: Restore heap property when an item is TOO LARGE (not urgent enough).
 * 
 * WHEN USED:
 * - After extracting the minimum and moving last item to root
 * - After increasing an item's priority (changePriority with larger value)
 * 
 * ALGORITHM:
 * 1. Start at the given index
 * 2. While the node has at least a left child:
 *    a. Calculate left child: 2*index + 1
 *    b. Calculate right child: 2*index + 2
 *    c. Find the SMALLER child (important: not just left!)
 *    d. If current > smaller child:
 *       - Swap current with smaller child
 *       - Move index down to that child's position
 *    e. Else: heap property satisfied, break
 * 3. Stop when current <= both children OR node is a leaf
 * 
 * DETAILED EXAMPLE:
 * 
 *   Scenario: Extract minimum, move last element to root, then heapify down
 *   
 *   Step 0: Initial heap
 *   
 *                    2  ← Extract this (minimum)
 *                  /   \
 *                 3     5
 *                / \   / \
 *               7  8  9  10
 *   
 *   Array: [2, 3, 5, 7, 8, 9, 10]
 *   Index:  0  1  2  3  4  5   6
 *   
 *   Step 1: Move last element (10) to root, shrink size
 *   
 *                   10  ← Wrong position! Too large
 *                  /  \
 *                 3    5
 *                / \  /
 *               7  8 9
 *   
 *   Array: [10, 3, 5, 7, 8, 9]  (removed 10 from end, placed at root)
 *   Index:  0   1  2  3  4  5
 *           ↑
 *        current
 *   
 *   Step 2: HeapifyDown iteration 1
 *   - current = 0
 *   - left = 2*0+1 = 1, right = 2*0+2 = 2
 *   - array[1].priority = 3, array[2].priority = 5
 *   - minChild = 1 (left is smaller)
 *   - array[0].priority (10) > array[1].priority (3)? YES!
 *   - SWAP(array[0], array[1])
 *   
 *                    3  ← Moved up
 *                  /   \
 *                10    5  ← Still wrong position
 *                / \  /
 *               7  8 9
 *   
 *   Array: [3, 10, 5, 7, 8, 9]
 *   Index:  0   1  2  3  4  5
 *               ↑
 *            current
 *   
 *   Step 3: HeapifyDown iteration 2
 *   - current = 1
 *   - left = 2*1+1 = 3, right = 2*1+2 = 4
 *   - array[3].priority = 7, array[4].priority = 8
 *   - minChild = 3 (left is smaller)
 *   - array[1].priority (10) > array[3].priority (7)? YES!
 *   - SWAP(array[1], array[3])
 *   
 *                    3
 *                  /   \
 *                 7     5
 *                / \   /
 *              10  8  9  ← Finally in correct position!
 *   
 *   Array: [3, 7, 5, 10, 8, 9]
 *   Index:  0  1  2   3  4  5
 *                     ↑
 *                  current
 *   
 *   Step 4: Check again
 *   - current = 3
 *   - left = 2*3+1 = 7 (out of bounds, size = 6)
 *   - No children! Node is a leaf.
 *   - DONE! Heap property restored.
 * 
 * WHY CHECK BOTH CHILDREN?
 *   If we only checked left, we might swap with wrong child:
 *   
 *        10  ← Need to sink
 *       /  \
 *      9    3  ← Right is smaller!
 *   
 *   If we blindly swap with left (9), we get:
 *        9
 *       / \
 *     10   3  ← WRONG! 3 < 9 violates heap property
 *   
 *   Correct: Find SMALLEST child (3), then swap:
 *        3
 *       / \
 *      9  10  ← Correct!
 * 
 * TIME COMPLEXITY: O(log n)
 * - Worst case: sink down from root to bottom
 * - Tree height = log₂(n), so at most log₂(n) swaps
 */
void heapifyDown(MinHeap* heap, int index) {
    // Keep sinking down while the node has at least a left child
    // (If no left child, it's a leaf, nothing below to compare)
    while (2 * index + 1 < heap->size) {
        int left = 2 * index + 1;     // Left child index
        int right = 2 * index + 2;    // Right child index
        int minChild = left;          // Assume left is smaller initially
        
        // Check if right child exists AND is smaller than left child
        // We need to find the SMALLEST child to potentially swap with
        if (right < heap->size && 
            heap->array[right].priority < heap->array[left].priority) {
            minChild = right;
        }
        
        // If current is larger than the smallest child, sink it down
        if (heap->array[index].priority > heap->array[minChild].priority) {
            swap(&heap->array[index], &heap->array[minChild]);
            
            // Move down: current position is now where minChild was
            index = minChild;
        } else {
            // Heap property satisfied! Current is smaller than both children.
            break;
        }
    }
    
    // When loop exits, heap property is restored!
}

// void heapifyDown(MinHeap* heap, int index) {
//     int left = 2 * index + 1;     // Left child index
//     int right = 2 * index + 2;    // Right child index
//     int smallest = index;         // Assume current node is the smallest initially

//     // 1. Check if left child exists AND is smaller than current smallest
//     if (left < heap->size && heap->array[left].priority < heap->array[smallest].priority) {
//         smallest = left;
//     }

//     // 2. Check if right child exists AND is smaller than current smallest
//     if (right < heap->size && heap->array[right].priority < heap->array[smallest].priority) {
//         smallest = right;
//     }

//     // 3. If the smallest is NOT the current index, we have a violation
//     if (smallest != index) {
//         // Swap current with the smallest child
//         swap(&heap->array[index], &heap->array[smallest]);

//         // Recursively sink the node down from its new position
//         heapifyDown(heap, smallest);
//     }
    
//     // Base case: If smallest == index, the node is smaller than both children.
//     // The heap property is satisfied, the if-condition fails, and the function returns.
// }


/*******************************************************************************
 * PRIMARY HEAP OPERATIONS
 ******************************************************************************/

/**
 * Insert a new item into the heap
 * 
 * STRATEGY: "Add to end, then bubble up"
 * 
 * WHY THIS WORKS:
 * - Adding to the end maintains the "complete binary tree" property
 * - HeapifyUp then restores the "heap property" (parent <= children)
 * 
 * STEP-BY-STEP VISUALIZATION:
 * 
 *   Example: Insert item {priority: 2, value: 999} into heap
 *   
 *   Initial heap:
 *                5
 *              /   \
 *             8     7
 *            / \
 *          10   15
 *   
 *   Array before: [5, 8, 7, 10, 15]  size = 5
 *   
 *   Step 1: Place at end (index = size = 5)
 *   Array after:  [5, 8, 7, 10, 15, 2]  size = 6
 *   
 *                5
 *              /   \
 *             8     7
 *            / \   /
 *          10  15 2  ← Added here (might violate heap property!)
 *   
 *   Step 2: Call heapifyUp(heap, 5)
 *   (See detailed heapifyUp visualization above)
 *   
 *   Final result:
 *                2  ← New minimum!
 *              /   \
 *             8     5
 *            / \   /
 *          10  15 7
 *   
 *   Array final: [2, 8, 5, 10, 15, 7]  size = 6
 * 
 * TIME COMPLEXITY: O(log n)
 * - O(1) to add to end
 * - O(log n) for heapifyUp
 * - Total: O(log n)
 */
void insert(MinHeap* heap, Item newItem) {
    // Get the next available position (end of array)
    int current = heap->size;
    
    // Place the new item at the end
    heap->array[current] = newItem;
    
    // Increase the size (heap now has one more element)
    heap->size++;
    
    // Restore heap property by bubbling up the new item
    heapifyUp(heap, current);
}


/**
 * Extract and return the minimum item from the heap
 * 
 * STRATEGY: "Save root, move last to root, shrink, then sink down"
 * 
 * WHY THIS WORKS:
 * - Root always contains minimum (by heap property)
 * - Moving last to root maintains "complete binary tree" structure
 * - HeapifyDown restores the "heap property"
 * 
 * WHY NOT JUST REMOVE ROOT AND PROMOTE LEFT CHILD?
 *   That would create a "hole" and break the complete tree property:
 *   
 *        2  ← Remove this              3  ← Just promote left?
 *       / \                            / \
 *      3   5              →           7   5
 *     / \                            /
 *    7   8                          8
 *   
 *   Problem: Tree becomes unbalanced, loses array representation benefits!
 * 
 * STEP-BY-STEP VISUALIZATION:
 * 
 *   Example: Extract minimum from heap
 *   
 *   Initial heap:
 *                2  ← This is minimum, extract it
 *              /   \
 *             3     5
 *            / \   / \
 *           7  8  9  10  ← Last element
 *   
 *   Array before: [2, 3, 5, 7, 8, 9, 10]  size = 7
 *                  ↑                  ↑
 *                root              last
 *   
 *   Step 1: Save the root (to return it)
 *   minItem = {priority: 2, ...}
 *   
 *   Step 2: Move last element to root
 *   array[0] = array[6]  // array[0] = {priority: 10, ...}
 *   
 *                10  ← Moved here (violates heap property!)
 *              /  \
 *             3    5
 *            / \  /
 *           7  8 9
 *   
 *   Array: [10, 3, 5, 7, 8, 9]  (conceptually removed last)
 *   
 *   Step 3: Decrease size
 *   size = 6
 *   
 *   Step 4: Call heapifyDown(heap, 0)
 *   (See detailed heapifyDown visualization above)
 *   
 *   Final result:
 *                3  ← New minimum
 *              /   \
 *             7     5
 *            / \   /
 *          10  8  9
 *   
 *   Array final: [3, 7, 5, 10, 8, 9]  size = 6
 *   
 *   Step 5: Return the saved minimum
 *   return {priority: 2, ...}
 * 
 * TIME COMPLEXITY: O(log n)
 * - O(1) to save root and move last to root
 * - O(log n) for heapifyDown
 * - Total: O(log n)
 */
Item extractMin(MinHeap* heap) {
    // Save the minimum item (at root) to return it later
    Item minItem = heap->array[0];
    
    // Move the last item to the root position
    heap->array[0] = heap->array[heap->size - 1];
    
    // Shrink the heap (last item is now "removed")
    heap->size--;
    
    // Restore heap property by sinking down the root
    heapifyDown(heap, 0);
    
    // Return the minimum item we saved
    return minItem;
}


/**
 * Change the priority of an item in the heap
 * 
 * STRATEGY: "Find it, update it, then route it (up or down)"
 * 
 * THE ROUTING DECISION (Most Important Part):
 * 
 *   If newPriority < oldPriority:
 *     → Item became MORE URGENT
 *     → Needs to move UP the tree (closer to root)
 *     → Use heapifyUp
 *   
 *   If newPriority > oldPriority:
 *     → Item became LESS URGENT
 *     → Needs to move DOWN the tree (away from root)
 *     → Use heapifyDown
 *   
 *   If newPriority == oldPriority:
 *     → No change needed, early return
 * 
 * REAL-WORLD ANALOGY (Hospital Emergency Room):
 * 
 *   Initial state:
 *                1 (critical)
 *              /   \
 *             3     2
 *            / \
 *           4   5 (stomach ache) ← Patient ID: 405
 *   
 *   Scenario 1: Patient 405 suddenly faints! Priority 5 → 1
 *   - priority DECREASED (became more urgent)
 *   - Route: heapifyUp
 *   
 *                1 (critical)
 *              /   \
 *             1     2  ← Patient 405 moved up!
 *            / \
 *           4   3
 *   
 *   Scenario 2: Critical patient stabilizes: Priority 1 → 4
 *   - priority INCREASED (became less urgent)
 *   - Route: heapifyDown
 *   
 *                2
 *              /   \
 *             3     4  ← Patient moved down!
 *            /
 *           4
 * 
 * STEP-BY-STEP VISUALIZATION:
 * 
 *   Example: Change value=405's priority from 5 to 1
 *   
 *   Initial heap:
 *                1
 *              /   \
 *             3     2
 *            / \   / \
 *           7  5  8  9
 *              ↑
 *         value=405, priority=5
 *   
 *   Array: [{1,101}, {3,202}, {2,303}, {7,404}, {5,405}, {8,606}, {9,707}]
 *   Index:     0         1         2         3         4         5         6
 *                                                      ↑
 *                                                   Found it!
 *   
 *   Step 1: Linear search for value=405
 *   Found at index 4
 *   
 *   Step 2: Save old priority and update
 *   oldPriority = 5
 *   array[4].priority = 1 (new priority)
 *   
 *   Step 3: Decide routing
 *   newPriority (1) < oldPriority (5)? YES!
 *   → Call heapifyUp(heap, 4)
 *   
 *   Step 4: HeapifyUp execution
 *   (Item bubbles up from index 4 → 1 → 0)
 *   
 *   Final result:
 *                1  ← value=405 now at root!
 *              /   \
 *             1     2
 *            / \   / \
 *           7  3  8  9
 *   
 *   Array: [{1,405}, {1,101}, {2,303}, {7,404}, {3,202}, {8,606}, {9,707}]
 * 
 * PERFORMANCE NOTE:
 * - Search: O(n) - Must scan entire array to find the value
 * - Adjustment: O(log n) - HeapifyUp or HeapifyDown
 * - Total: O(n) - Dominated by linear search
 * 
 * OPTIMIZATION IDEA (For Advanced Implementation):
 *   Maintain a hash map: value → index
 *   - Search becomes O(1)
 *   - Update hash map when items move (during swaps)
 *   - Total complexity becomes O(log n)
 */
void changePriority(MinHeap* heap, int targetValue, int newPriority) {
    // Step 1: Linear search for the item with targetValue
    int current = 0;
    while (current < heap->size && heap->array[current].value != targetValue) {
        current++;
    }
    
    // Step 2: Validate search results
    // Case 1: Value not found in heap
    if (current == heap->size) {
        // Optionally: fprintf(stderr, "Warning: Value %d not found\n", targetValue);
        return;
    }
    
    // Case 2: Priority is already the same (no work needed)
    if (heap->array[current].priority == newPriority) {
        return;
    }
    
    // Step 3: Save old priority (for routing decision)
    int oldPriority = heap->array[current].priority;
    
    // Step 4: Update the priority
    heap->array[current].priority = newPriority;
    
    // Step 5: Routing decision - THE MAGIC!
    if (newPriority < oldPriority) {
        // Priority DECREASED (became more urgent)
        // Item needs to move UP towards root
        heapifyUp(heap, current);
    } else {
        // Priority INCREASED (became less urgent)
        // Item needs to move DOWN away from root
        heapifyDown(heap, current);
    }
    
    // Heap property is now restored!
}


/*******************************************************************************
 * UTILITY FUNCTIONS - Display and Debugging
 ******************************************************************************/

/**
 * Print the heap in array format
 * 
 * Shows the raw array representation. Good for seeing the actual storage.
 */
void printHeap(MinHeap* heap) {
    printf("╔══════════════════════════════════════╗\n");
    printf("║         Min-Heap (Array View)        ║\n");
    printf("╚══════════════════════════════════════╝\n");
    printf("Size: %d\n", heap->size);
    printf("Elements: ");
    
    if (heap->size == 0) {
        printf("(empty)\n");
        return;
    }
    
    for (int i = 0; i < heap->size; i++) {
        printf("[P:%d,V:%d] ", heap->array[i].priority, heap->array[i].value);
    }
    printf("\n\n");
}


/**
 * Print a single item with formatting
 */
void printItem(Item item) {
    printf("[P:%d,V:%d]", item.priority, item.value);
}


/**
 * Helper function to print tree recursively with proper formatting
 */
void printTreeHelper(MinHeap* heap, int index, int depth, char* prefix) {
    if (index >= heap->size) {
        return;
    }
    
    // Print current node
    printf("%s", prefix);
    if (depth > 0) {
        printf("├── ");
    }
    printItem(heap->array[index]);
    printf("\n");
    
    // Prepare prefix for children
    char childPrefix[256];
    sprintf(childPrefix, "%s%s", prefix, (depth > 0) ? "│   " : "");
    
    // Print left and right children
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    
    if (left < heap->size) {
        printTreeHelper(heap, left, depth + 1, childPrefix);
    }
    if (right < heap->size) {
        sprintf(childPrefix, "%s%s", prefix, (depth > 0) ? "    " : "");
        printTreeHelper(heap, right, depth + 1, childPrefix);
    }
}


/**
 * Print the heap in tree format
 * 
 * Visual representation that shows parent-child relationships.
 * Great for understanding the tree structure!
 */
void printTree(MinHeap* heap) {
    printf("╔══════════════════════════════════════╗\n");
    printf("║         Min-Heap (Tree View)         ║\n");
    printf("╚══════════════════════════════════════╝\n");
    
    if (heap->size == 0) {
        printf("(empty heap)\n\n");
        return;
    }
    
    printTreeHelper(heap, 0, 0, "");
    printf("\n");
}
