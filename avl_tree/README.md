# AVL Tree Library - C Implementation

[![Language](https://img.shields.io/badge/language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Standard](https://img.shields.io/badge/std-C99-brightgreen.svg)](https://en.wikipedia.org/wiki/C99)
[![License](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE)

A production-ready, educational AVL tree implementation in C featuring both simple (educational) and optimized (O(log n)) versions of all operations.

---

## 📂 Project Structure

```
avl_tree/
├── README.md                    # This file - complete documentation
├── Makefile                     # Build automation
├── .gitignore                   # Ignore build artifacts
├── src/                         # Source code
│   ├── avl_tree.h              # Public API (declarations)
│   └── avl_tree.c              # Implementation (~1,315 lines)
├── tests/                       # Test suite
│   ├── comprehensive_test.c    # Full test suite (72 tests)
│   ├── simple_test.c           # Quick sanity check
│   └── performance_test.c      # Benchmark simple vs optimized
└── examples/                    # Usage examples
    └── example_usage.c         # 10 visual demonstrations
```

---

## 🚀 Quick Start

### Prerequisites
- GCC compiler (MinGW on Windows, standard on Linux/Mac)
- Make (optional, for automated builds)

### Compile & Run

#### Option 1: Using Makefile (Linux/Mac or Windows with Make)
```bash
make all        # Build all programs
make test       # Run comprehensive test suite
make example    # Run usage examples
make perf       # Run performance comparison
```

#### Option 2: Manual Compilation (Works everywhere)
```bash
# Comprehensive test suite (RECOMMENDED)
gcc -Wall -Wextra -std=c99 src/avl_tree.c tests/comprehensive_test.c -o build/comp_test

# Usage examples
gcc -Wall -Wextra -std=c99 src/avl_tree.c examples/example_usage.c -o build/example

# Simple test
gcc -Wall -Wextra -std=c99 src/avl_tree.c tests/simple_test.c -o build/simple_test

# Performance benchmark
gcc -Wall -Wextra -std=c99 src/avl_tree.c tests/performance_test.c -o build/perf
```

#### Run Tests
```bash
# Windows
.\build\comp_test.exe

# Linux/Mac
./build/comp_test
```

**Expected Output:**
```
╔════════════════════════════════════════╗
║   AVL TREE COMPREHENSIVE TEST SUITE   ║
╚════════════════════════════════════════╝

Tests Passed: 72
Tests Failed: 0

✓ ALL TESTS PASSED! 🎉
```

---

## 📚 What is an AVL Tree?

An **AVL tree** is a self-balancing binary search tree where the heights of left and right subtrees differ by at most 1.

### Key Properties
- **Balance Factor**: `height(left) - height(right)` ∈ {-1, 0, 1}
- **Time Complexity**: O(log n) for search, insert, delete
- **Self-Balancing**: Automatic rotations maintain balance

### Implementation Details
- Stores **balance factor** directly in each node (not height)
- Four rotation types: LL, RR, LR, RL
- Two versions: Simple (educational) and Optimized (O(1) balance updates)

---

## ⚡ Two Implementation Versions

### 🎓 Simple Version (Educational)
**Purpose:** Easy to understand, great for learning

```c
AVLNode* root = NULL;
root = avl_insert(root, 50);          // Simple insert
root = avl_delete(root, 30);          // Simple delete
```

- Uses `update_balance()` to recalculate balance factors
- Clear, readable logic flow
- **Time Complexity:** O(log² n) worst-case

### 🚄 Optimized Version (Production)
**Purpose:** Maximum performance using mathematical formulas

```c
AVLNode* root = NULL;
root = avl_insert_optimized(root, 50);    // Optimized insert
root = avl_delete_optimized(root, 30);    // Optimized delete
```

- Updates balance factors in O(1) using formulas
- **Time Complexity:** O(log n) - OPTIMAL!
- 2-3x faster for large datasets

### When to Use Which?

| Scenario | Use | Reason |
|----------|-----|--------|
| Learning AVL trees | Simple | Easier to debug and understand |
| Small datasets (<1000) | Simple | Performance difference negligible |
| Large datasets (>10,000) | Optimized | Significant performance gain |
| Production systems | Optimized | Optimal complexity guaranteed |

---

## 🔧 API Reference

### Data Structure
```c
typedef struct AVLNode {
    int key;                    // Node value
    int balance;                // Balance factor (-1, 0, or 1)
    struct AVLNode* left;       // Left child
    struct AVLNode* right;      // Right child
} AVLNode;
```

### Core Operations

#### Insert
```c
AVLNode* avl_insert(AVLNode* root, int key);
AVLNode* avl_insert_optimized(AVLNode* root, int key);
```
Inserts a new node with the given key. Automatically rebalances if needed.

#### Delete
```c
AVLNode* avl_delete(AVLNode* root, int key);
AVLNode* avl_delete_optimized(AVLNode* root, int key);
```
Removes node with the given key. Maintains AVL property.

#### Search
```c
AVLNode* avl_search(AVLNode* root, int key);
```
Returns pointer to node with given key, or NULL if not found.

#### Utility Functions
```c
int get_height(AVLNode* node);                    // Calculate height
int get_balance_factor(AVLNode* node);            // Get balance factor
int is_valid_avl(AVLNode* root);                  // Validate AVL property
void print_tree(AVLNode* root, int space);        // ASCII visualization
void free_tree(AVLNode* root);                    // Deallocate memory
```

#### Traversals
```c
void inorder_traversal(AVLNode* root);            // Left-Root-Right
void preorder_traversal(AVLNode* root);           // Root-Left-Right
void postorder_traversal(AVLNode* root);          // Left-Right-Root
```

---

## 💡 Usage Example

```c
#include "src/avl_tree.h"

int main() {
    // Initialize empty tree
    AVLNode* root = NULL;
    
    // Insert elements
    root = avl_insert(root, 50);
    root = avl_insert(root, 30);
    root = avl_insert(root, 70);
    root = avl_insert(root, 20);
    root = avl_insert(root, 40);
    
    // Visualize tree
    printf("Tree structure:\n");
    print_tree(root, 0);
    
    // Search for element
    AVLNode* found = avl_search(root, 40);
    if (found) {
        printf("Found: %d\n", found->key);
    }
    
    // Delete element
    root = avl_delete(root, 30);
    
    // Validate AVL property
    if (is_valid_avl(root)) {
        printf("Tree is valid AVL!\n");
    }
    
    // Cleanup
    free_tree(root);
    return 0;
}
```

**Compile:**
```bash
gcc -Wall -Wextra -std=c99 src/avl_tree.c my_program.c -o my_program
```

---

## 🧪 Testing

### Comprehensive Test Suite
The test suite validates all functionality with 72 automated tests:

1. ✅ Basic insertions and structure
2. ✅ All rotation types (LL, RR, LR, RL)
3. ✅ Sequential insertions (worst-case for BST)
4. ✅ Deletion (leaf, one child, two children, root)
5. ✅ Search operations
6. ✅ Edge cases (empty tree, single node, duplicates)
7. ✅ Simple vs Optimized equivalence
8. ✅ Balance factor correctness
9. ✅ Stress test (1000 operations)

**Run tests:**
```bash
# Comprehensive test
./build/comp_test

# Quick test
./build/simple_test

# Performance benchmark
./build/perf
```

---

## 📐 Mathematical Optimization

The optimized version uses O(1) formulas to update balance factors after rotations:

### Right Rotation
```
Before:          After:
  y (by)           x (bx')
 / \              / \
x   C            A   y (by')
/ \                 / \
A   B              B   C
```

**Formulas:**
```c
x->balance = bx - 1 - max(by, 0);
y->balance = by - 1 + min(x->balance, 0);
```

### Left Rotation
```
Before:          After:
  x (bx)           y (by')
 / \              / \
A   y            x'  C
   / \          / \
  B   C        A   B
```

**Formulas:**
```c
y->balance = by + 1 + max(bx, 0);
x->balance = bx + 1 - min(y->balance, 0);
```

These formulas eliminate the need for recursive height calculation, achieving O(1) balance updates.

---

## 🎯 Features

- ✅ **Two versions:** Educational (simple) and Production (optimized)
- ✅ **Extensive documentation:** ~1,315 lines with detailed comments
- ✅ **ASCII diagrams:** Visual tree representations
- ✅ **Comprehensive tests:** 72 automated test cases
- ✅ **Balance-based:** Stores balance factor (not height)
- ✅ **All operations:** Insert, delete, search, traversals
- ✅ **Validation:** Built-in AVL property checking
- ✅ **Production-ready:** O(log n) guaranteed performance
- ✅ **Well-structured:** Clean separation of concerns

---

## 📊 Performance Comparison

| Operation | Simple Version | Optimized Version |
|-----------|---------------|-------------------|
| Insert (1000 items) | ~2.5 ms | ~0.9 ms |
| Delete (500 items) | ~1.8 ms | ~0.6 ms |
| Single rotation | O(log n) | O(1) |
| Overall complexity | O(log² n) | O(log n) |

*Results may vary based on hardware and dataset*

---

## 🔍 How It Works

### Insertion Process
1. Perform standard BST insertion
2. Walk back up the tree, updating balances
3. If balance factor becomes ±2, identify rotation type:
   - **LL case** → Right rotation
   - **RR case** → Left rotation
   - **LR case** → Left-Right double rotation
   - **RL case** → Right-Left double rotation
4. Apply rotation and update balance factors

### Deletion Process
1. Perform standard BST deletion
2. Walk back up, updating balances
3. Rebalance if needed (may require multiple rotations)

---

## 🛠️ Build System

The Makefile provides convenient targets:

```bash
make all         # Build all programs
make test        # Run comprehensive test suite
make example     # Run usage examples
make perf        # Run performance comparison
make clean       # Remove all build artifacts
make help        # Show available commands
```

**Directory structure after build:**
```
build/
├── comp_test(.exe)      # Comprehensive test suite
├── example(.exe)        # Usage examples
├── simple_test(.exe)    # Quick test
└── perf(.exe)           # Performance benchmark
```

---

## 📖 For Students

This implementation is specifically designed for **algorithm course students**:

- **Clear explanations:** Every function has detailed comments
- **Visual diagrams:** ASCII art showing tree transformations
- **Two versions:** Compare simple vs optimized approaches
- **Educational examples:** Step-by-step demonstrations
- **Well-tested:** 72 test cases ensure correctness

### Learning Path
1. Run `./build/example` to see AVL trees in action
2. Study `src/avl_tree.h` to understand the API
3. Read simple version functions in `src/avl_tree.c`
4. Compare with optimized versions
5. Run tests to verify your understanding

---

## 🤝 Contributing

This is an educational project. Feel free to:
- Report bugs or issues
- Suggest improvements
- Add more test cases
- Extend functionality (e.g., range queries, multi-key support)

---

## 📄 License

MIT License - Free to use for educational and commercial purposes.

---

## 👨‍💻 Author

Created for Advanced Algorithmics course (GL3, 2nd Term, 2026)

---

## 📞 Support

If you encounter issues:

1. **Compilation errors:** Ensure GCC is installed and accessible
2. **Test failures:** Check that all files are in correct directories
3. **Segmentation faults:** Initialize trees to NULL before use
4. **Performance issues:** Use optimized version for large datasets

---

## 🎓 Academic Integrity

This project is provided as a **learning resource**. If using for coursework:
- Understand the code thoroughly
- Follow your institution's academic integrity policies
- Cite this implementation if required
- Use as reference, not as a copy-paste solution

---

## 🌐 Additional Resources

For interactive visualization of AVL tree operations, check out:
- [AVL Tree Visualization Tool](https://www.cs.usfca.edu/~galles/visualization/AVLtree.html) - Interactive step-by-step demonstrations of insertions, deletions, and rotations

---

**Happy Learning! 🌳**

For questions or feedback, refer to the course materials or instructor.



