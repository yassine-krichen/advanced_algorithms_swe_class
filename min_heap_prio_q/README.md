# Min-Heap Priority Queue Library - C Implementation

[![Language](https://img.shields.io/badge/language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Standard](https://img.shields.io/badge/std-C99-brightgreen.svg)](https://en.wikipedia.org/wiki/C99)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

A production-ready, educational Min-Heap implementation in C for implementing efficient priority queues. This library provides a complete implementation with comprehensive documentation, examples, and tests.

---

## 📂 Project Structure

```
min_heap_prio_q/
├── README.md                    # This file - complete documentation
├── Makefile                     # Build automation
├── .gitignore                   # Ignore build artifacts
├── src/                         # Source code
│   ├── min_heap.h              # Public API (declarations)
│   └── min_heap.c              # Implementation (~600 lines)
├── tests/                       # Test suite
│   └── comprehensive_test.c    # Full test suite (50+ tests)
└── examples/                    # Usage examples
    └── example_usage.c         # 5 practical demonstrations
```

---

## 🚀 Quick Start

### Prerequisites
- GCC compiler (MinGW on Windows, standard on Linux/Mac)
- Make (optional, for automated builds)

### Compile & Run

#### Option 1: Using Makefile (Recommended)
```bash
make all        # Build all programs
make test       # Run comprehensive test suite
make example    # Run usage examples
make clean      # Remove build artifacts
```

#### Option 2: Manual Compilation
```bash
# Comprehensive test suite
gcc -Wall -Wextra -std=c99 src/min_heap.c tests/comprehensive_test.c -o build/test

# Usage examples
gcc -Wall -Wextra -std=c99 src/min_heap.c examples/example_usage.c -o build/example
```

#### Run Tests
```bash
# Windows
.\build\test.exe

# Linux/Mac
./build/test
```

**Expected Output:**
```
╔════════════════════════════════════════╗
║  MIN-HEAP COMPREHENSIVE TEST SUITE     ║
╚════════════════════════════════════════╝

Tests Passed: 50
Tests Failed: 0

✓ ALL TESTS PASSED! 🎉
```

---

## 📚 What is a Min-Heap?

A **Min-Heap** is a specialized tree-based data structure that is essentially a **nearly complete binary tree**. It is primarily used to implement priority queues and for the Heapsort algorithm.

### Heap Types

- **Min-Heap**: For any given node I, the value of I is **less than or equal to** the values of its children. This means the **minimum element is always at the root** of the tree.
  
- **Max-Heap**: For any given node I, the value of I is **greater than or equal to** the values of its children. This means the **maximum element is always at the root**.

### Visual Example

```
Min-Heap Structure:

           1  ← Minimum (root)
         /   \
        3     2
       / \   / \
      7   5 8   9
```

Array representation: `[1, 3, 2, 7, 5, 8, 9]`

---

## ⚡ Why Use a Heap?

Heaps are **incredibly efficient** for specific operations:

| Operation | Time Complexity | Description |
|-----------|----------------|-------------|
| Find Min/Max | **O(1)** | Always at the root (index 0) |
| Insert | **O(log n)** | Add to end, bubble up |
| Extract Min/Max | **O(log n)** | Remove root, sink down |
| Change Priority | **O(n)** | Search + O(log n) adjustment |

### Memory Efficiency

A heap is represented as a **simple array** rather than using complex pointers, making it very memory-efficient.

For a node at index `i`:
- **Parent index**: `(i - 1) / 2`
- **Left child index**: `2*i + 1`
- **Right child index**: `2*i + 2`

---

## 🏗️ The Building Blocks

### Data Structures

#### 1. Item Structure

The **Item** structure represents an element with both a **priority** and a **value**:

```c
typedef struct {
    int priority;    // Sorting key (lower number = higher priority)
    int value;       // The actual data payload
} Item;
```

**Why separate priority and value?**

Think of a **hospital emergency room**:
- **value**: Patient ID (e.g., Patient #405) - the actual data
- **priority**: Severity level (1=Critical, 5=Minor) - determines treatment order

If we only stored values, we couldn't differentiate between urgency levels!

#### 2. MinHeap Structure

```c
typedef struct {
    Item* array;     // Dynamic array storing heap elements
    int size;        // Current number of elements
} MinHeap;
```

The tree structure is **implicit** - derived from array indices using mathematical relationships.

---

## 🎯 Heap vs. Priority Queue

### The Relationship

Think of a **Priority Queue** as a **job description** (abstract concept), and a **Heap** as the **person hired** to do the job (concrete implementation).

| Priority Queue | Min-Heap |
|----------------|----------|
| Abstract data type | Concrete implementation |
| "Most important first" rule | Organizes data to make this fast |
| Defines what operations exist | Defines how operations work |
| Interface/contract | The engine under the hood |

### Why Not Just Use an Array?

You *could* build a Priority Queue using a simple unsorted array, but finding the most important item would be **O(n)** time. A Heap organizes the data as it comes in, so grabbing the most important item is always **O(1)**.

---

## 🔄 Core Operations

### 1. Insert (Heapify-Up)

**Strategy**: "Add to end, then bubble up"

When you want to add a new item, you can't just put it at the top because you'd ruin the heap property. Instead:

1. **Place** the new item at the very end of the array (at index `size`)
2. **Compare** the new item to its parent using `(i - 1) / 2`
3. **Swap** them if the new item's priority is smaller than its parent's
4. **Repeat**, bubbling up until it's larger than its parent or reaches the root

**Visual Example:**

```
Step 1: Insert priority 2 at end    Step 2: Bubble up (2 < 7)
           5                                5
         /   \                            /   \
        8     7                          8     7
       / \   /                          / \   /
      10 15 2  ← New                  10 15 2

Step 3: Bubble up (2 < 7)            Step 4: Bubble up (2 < 5)
           5                                2  ← Final!
         /   \                            /   \
        8     2                          8     5
       / \   /                          / \   /
      10 15 7                          10 15 7
```

**Time Complexity**: O(log n) - worst case bubbles from bottom to root

---

### 2. Extract Min (Heapify-Down)

**Strategy**: "Save root, move last to root, shrink, then sink down"

Here's the step-by-step process:

1. **Save the root** (minimum item) to return it
2. **Move the last item** to the root position
3. **Shrink** the heap (decrease size by 1)
4. **Percolate down** to restore heap property:
   - Look at left child (`2*i + 1`) and right child (`2*i + 2`)
   - Find the **smallest** of the two children
   - If current is larger than the smallest child, swap
   - Repeat until properly positioned

**Visual Example:**

```
Step 1: Initial heap                 Step 2: Move last to root
           2  ← Extract                     10  ← Wrong position!
         /   \                            /   \
        3     5                          3     5
       / \   / \                        / \   /
      7  8  9  10                      7  8  9

Step 3: Sink down (10 > 3)           Step 4: Sink down (10 > 7)
           3  ← New root                     3
         /   \                             /   \
        10    5                           7     5
       / \   /                           / \   /
      7  8  9                           10 8  9  ← Done!
```

**Why find the smallest child?**

If we swapped with the wrong child, we might violate the heap property:

```
Wrong approach:              Correct approach:
        10                          10
       /  \                        /  \
      3    9  → Swap with left    3    9  → Swap with smallest (3)
         
        3                           3
       / \                         / \
      10  9  ✗ WRONG!             9  10  ✓ CORRECT!
```

**Time Complexity**: O(log n) - worst case sinks from root to bottom

---

### 3. Change Priority (Decrease-Key / Increase-Key)

**Strategy**: "Find it, update it, then route it (up or down)"

This is the most interesting operation! Imagine a hospital patient who came in with a mild stomach ache (Priority 4) but suddenly faints. Their priority needs to change to Critical (Priority 1).

**The Routing Decision** (most important part):

```
If newPriority < oldPriority:
    → Item became MORE URGENT
    → Move UP the tree (closer to root)
    → Use HeapifyUp

If newPriority > oldPriority:
    → Item became LESS URGENT
    → Move DOWN the tree (away from root)
    → Use HeapifyDown

If newPriority == oldPriority:
    → No change needed
    → Early return
```

**Algorithm**:

1. **Find** the item (linear search by value) - O(n)
2. Record the `oldPriority`
3. **Update** to `newPriority`
4. **Route appropriately**:
   - Decreased? Call `heapifyUp()`
   - Increased? Call `heapifyDown()`

**Time Complexity**: O(n) total - dominated by linear search

**Optimization Idea**: Maintain a hash map `value → index` to make search O(1), reducing total to O(log n).

---

## 💡 The Memorization Trick

To recall heap operations quickly (perfect for exams), remember these **mental triggers**:

### Trigger 1: The Math
- **Parent**: `(i - 1) / 2` → Think: "Parent is half"
- **Children**: `2*i + 1`, `2*i + 2` → Think: "Children double"

### Trigger 2: Direction
- **Up**: Compare with **PARENT only**
- **Down**: Find **SMALLEST CHILD first**, then compare

### Trigger 3: The Pattern
```
heapifyUp:
  while (not at root AND current < parent)
      swap with parent
      move up

heapifyDown:
  while (has left child)
      find smallest child
      if (current > smallest child)
          swap with smallest child
          move down
      else break
```

---

## 🎓 Real-World Applications

### 1. Hospital Emergency Room
```c
// Patients prioritized by severity
Item critical   = {1, 101};  // Heart attack
Item urgent     = {2, 102};  // Broken bone
Item minor      = {5, 103};  // Paper cut

insert(&er_queue, critical);
insert(&er_queue, urgent);
insert(&er_queue, minor);

Item next_patient = extractMin(&er_queue);  // Gets critical patient
```

### 2. Operating System Scheduler
```c
// Processes prioritized by importance
Item kernel     = {1, 5001};   // System process
Item user_app   = {30, 6002};  // User application
Item background = {50, 7003};  // Background task

// Kernel processes always run first
```

### 3. Event-Driven Simulation
```c
// Events ordered by timestamp
Item event1 = {100, 501};  // Event at time 100
Item event2 = {250, 502};  // Event at time 250
Item event3 = {50, 503};   // Event at time 50

// Events processed in chronological order
```

### 4. Dijkstra's Shortest Path Algorithm
```c
// Nodes prioritized by distance from source
Item node1 = {0, 'A'};     // Source (distance 0)
Item node2 = {5, 'B'};     // Distance 5
Item node3 = {12, 'C'};    // Distance 12

// Always explore nearest unvisited node
```

---

## 📖 API Reference

### Heap Creation & Management

```c
MinHeap createMinHeap(int max_capacity);
```
Create a new heap with specified capacity.

```c
void freeMinHeap(MinHeap* heap);
```
Free the dynamically allocated heap memory.

```c
int isEmpty(MinHeap* heap);
```
Check if heap is empty.

```c
int getSize(MinHeap* heap);
```
Get current number of elements.

### Core Operations

```c
void insert(MinHeap* heap, Item newItem);
```
Insert a new item. **O(log n)**

```c
Item extractMin(MinHeap* heap);
```
Remove and return minimum item. **O(log n)**

```c
Item peekMin(MinHeap* heap);
```
View minimum without removing. **O(1)**

```c
void changePriority(MinHeap* heap, int targetValue, int newPriority);
```
Update an item's priority. **O(n)**

### Display Functions

```c
void printHeap(MinHeap* heap);
```
Print heap in array format.

```c
void printTree(MinHeap* heap);
```
Print heap in tree visualization.

---

## 🧪 Testing

The comprehensive test suite includes:

- ✅ Basic operations (insert, extract, peek)
- ✅ Heap property validation after every operation
- ✅ Edge cases (empty, single element, duplicates)
- ✅ Change priority operations (increase/decrease)
- ✅ Stress tests (1000+ elements, random operations)

Run tests with:
```bash
make test
```

---

## 📊 Performance Characteristics

| Operation | Average Case | Worst Case | Space |
|-----------|-------------|------------|-------|
| Create | O(1) | O(1) | O(n) |
| Insert | O(log n) | O(log n) | - |
| Extract Min | O(log n) | O(log n) | - |
| Peek Min | O(1) | O(1) | - |
| Change Priority | O(n) | O(n) | - |
| Build Heap | O(n) | O(n) | - |

**Space Complexity**: O(n) for array storage

---

## 🎯 Key Takeaways

1. **Min-Heap Property**: Parent ≤ Children (for all nodes)
2. **Array Storage**: No pointers needed, just math!
3. **Two Core Operations**: 
   - HeapifyUp (bubble up) when item becomes more urgent
   - HeapifyDown (sink down) when item becomes less urgent
4. **Perfect for Priority Queues**: Always O(1) access to most important item
5. **Real-World Essential**: Used in schedulers, simulations, graph algorithms

---

## 📝 Usage Example

```c
#include "min_heap.h"

int main() {
    // Create a priority queue for tasks
    MinHeap todo = createMinHeap(10);
    
    // Add tasks with priorities
    Item report    = {1, 100};  // Critical
    Item groceries = {3, 101};  // Medium
    Item email     = {5, 102};  // Low
    
    insert(&todo, report);
    insert(&todo, groceries);
    insert(&todo, email);
    
    // Process in priority order
    while (!isEmpty(&todo)) {
        Item task = extractMin(&todo);
        printf("Doing task %d (priority %d)\n", 
               task.value, task.priority);
    }
    
    freeMinHeap(&todo);
    return 0;
}
```

Output:
```
Doing task 100 (priority 1)
Doing task 101 (priority 3)
Doing task 102 (priority 5)
```

---

## 🔗 Additional Resources

- [Heap Data Structure - Wikipedia](https://en.wikipedia.org/wiki/Heap_(data_structure))
- [Priority Queue - Wikipedia](https://en.wikipedia.org/wiki/Priority_queue)
- [Heapsort Algorithm](https://en.wikipedia.org/wiki/Heapsort)
- [Dijkstra's Algorithm using Heaps](https://en.wikipedia.org/wiki/Dijkstra%27s_algorithm)

---

## 📜 License

This project is released under the MIT License. Feel free to use it for educational purposes.

---

## 👨‍💻 Author

Created as part of Advanced Algorithmics coursework - GL3, 2nd Term.

**Happy Coding!** 🚀

If you find this implementation helpful, consider starring the repository!
