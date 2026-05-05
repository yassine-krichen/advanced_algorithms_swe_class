/*******************************************************************************
 * MIN-HEAP PRIORITY QUEUE - COMPREHENSIVE TEST SUITE
 * 
 * This file contains extensive tests to verify correctness of all operations.
 * 
 * TEST CATEGORIES:
 * 1. Basic Operations (insert, extract, peek)
 * 2. Heap Property Validation
 * 3. Edge Cases (empty heap, single element, duplicates)
 * 4. Change Priority Operations
 * 5. Stress Tests (large datasets, random operations)
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <time.h>
#include "../src/min_heap.h"

// Test statistics
int tests_passed = 0;
int tests_failed = 0;

// Colors for output (optional, works on most terminals)
#define COLOR_RESET   "\033[0m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_RED     "\033[31m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"

/*******************************************************************************
 * TEST UTILITIES
 ******************************************************************************/

void test_header(const char* category) {
    printf("\n");
    printf("════════════════════════════════════════════════════════════════\n");
    printf("  %s\n", category);
    printf("════════════════════════════════════════════════════════════════\n");
}

void test_assert(int condition, const char* test_name) {
    if (condition) {
        printf("  " COLOR_GREEN "✓" COLOR_RESET " %s\n", test_name);
        tests_passed++;
    } else {
        printf("  " COLOR_RED "✗" COLOR_RESET " %s\n", test_name);
        tests_failed++;
    }
}

int verify_heap_property(MinHeap* heap) {
    for (int i = 0; i < heap->size; i++) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        
        // Check left child
        if (left < heap->size) {
            if (heap->array[i].priority > heap->array[left].priority) {
                return 0;  // Heap property violated
            }
        }
        
        // Check right child
        if (right < heap->size) {
            if (heap->array[i].priority > heap->array[right].priority) {
                return 0;  // Heap property violated
            }
        }
    }
    return 1;  // All checks passed
}


/*******************************************************************************
 * TEST CATEGORY 1: Basic Operations
 ******************************************************************************/

void test_create_heap() {
    test_header("TEST CATEGORY 1: BASIC OPERATIONS");
    
    MinHeap heap = createMinHeap(10);
    test_assert(heap.array != NULL, "Heap creation - array allocated");
    test_assert(heap.size == 0, "Heap creation - size initialized to 0");
    test_assert(isEmpty(&heap) == 1, "Heap creation - isEmpty returns true");
    freeMinHeap(&heap);
}

void test_single_insert() {
    MinHeap heap = createMinHeap(10);
    Item item = {5, 100};
    
    insert(&heap, item);
    
    test_assert(heap.size == 1, "Single insert - size is 1");
    test_assert(heap.array[0].priority == 5, "Single insert - priority correct");
    test_assert(heap.array[0].value == 100, "Single insert - value correct");
    test_assert(isEmpty(&heap) == 0, "Single insert - isEmpty returns false");
    test_assert(verify_heap_property(&heap), "Single insert - heap property maintained");
    
    freeMinHeap(&heap);
}

void test_multiple_inserts() {
    MinHeap heap = createMinHeap(10);
    
    int priorities[] = {15, 10, 20, 8, 25, 5, 30};
    int values[] = {101, 102, 103, 104, 105, 106, 107};
    int n = 7;
    
    for (int i = 0; i < n; i++) {
        Item item = {priorities[i], values[i]};
        insert(&heap, item);
    }
    
    test_assert(heap.size == n, "Multiple inserts - correct size");
    test_assert(heap.array[0].priority == 5, "Multiple inserts - minimum at root");
    test_assert(verify_heap_property(&heap), "Multiple inserts - heap property maintained");
    
    freeMinHeap(&heap);
}

void test_peek_min() {
    MinHeap heap = createMinHeap(10);
    
    Item item1 = {10, 100};
    Item item2 = {5, 200};
    Item item3 = {15, 300};
    
    insert(&heap, item1);
    insert(&heap, item2);
    insert(&heap, item3);
    
    Item min = peekMin(&heap);
    
    test_assert(min.priority == 5, "Peek minimum - returns correct priority");
    test_assert(min.value == 200, "Peek minimum - returns correct value");
    test_assert(heap.size == 3, "Peek minimum - size unchanged");
    test_assert(verify_heap_property(&heap), "Peek minimum - heap property maintained");
    
    freeMinHeap(&heap);
}

void test_extract_min_basic() {
    MinHeap heap = createMinHeap(10);
    
    int priorities[] = {15, 10, 20, 8, 25, 5, 30};
    int values[] = {101, 102, 103, 104, 105, 106, 107};
    
    for (int i = 0; i < 7; i++) {
        Item item = {priorities[i], values[i]};
        insert(&heap, item);
    }
    
    Item min = extractMin(&heap);
    
    test_assert(min.priority == 5, "Extract min - returns minimum priority");
    test_assert(min.value == 106, "Extract min - returns correct value");
    test_assert(heap.size == 6, "Extract min - size decreased");
    test_assert(verify_heap_property(&heap), "Extract min - heap property maintained");
    
    freeMinHeap(&heap);
}

void test_extract_all_sorted() {
    MinHeap heap = createMinHeap(10);
    
    int priorities[] = {15, 10, 20, 8, 25, 5, 30, 3, 12};
    
    for (int i = 0; i < 9; i++) {
        Item item = {priorities[i], i};
        insert(&heap, item);
    }
    
    int prev = -1;
    int sorted = 1;
    
    while (!isEmpty(&heap)) {
        Item current = extractMin(&heap);
        if (current.priority < prev) {
            sorted = 0;
            break;
        }
        prev = current.priority;
    }
    
    test_assert(sorted, "Extract all - items extracted in sorted order");
    test_assert(isEmpty(&heap), "Extract all - heap becomes empty");
    
    freeMinHeap(&heap);
}


/*******************************************************************************
 * TEST CATEGORY 2: Heap Property Validation
 ******************************************************************************/

void test_heap_property_after_operations() {
    test_header("TEST CATEGORY 2: HEAP PROPERTY VALIDATION");
    
    MinHeap heap = createMinHeap(20);
    
    // Insert random values
    int values[] = {50, 30, 70, 10, 40, 60, 80, 5, 15, 25, 35, 55, 65, 75, 85};
    
    for (int i = 0; i < 15; i++) {
        Item item = {values[i], i};
        insert(&heap, item);
        test_assert(verify_heap_property(&heap), 
                   "Heap property maintained after each insert");
    }
    
    for (int i = 0; i < 7; i++) {
        extractMin(&heap);
        if (!isEmpty(&heap)) {
            test_assert(verify_heap_property(&heap), 
                       "Heap property maintained after each extract");
        }
    }
    
    freeMinHeap(&heap);
}


/*******************************************************************************
 * TEST CATEGORY 3: Edge Cases
 ******************************************************************************/

void test_edge_cases() {
    test_header("TEST CATEGORY 3: EDGE CASES");
    
    // Test 1: Empty heap
    MinHeap heap1 = createMinHeap(10);
    test_assert(isEmpty(&heap1), "Edge case - empty heap detected");
    test_assert(heap1.size == 0, "Edge case - empty heap size is 0");
    freeMinHeap(&heap1);
    
    // Test 2: Single element
    MinHeap heap2 = createMinHeap(10);
    Item item = {42, 999};
    insert(&heap2, item);
    test_assert(verify_heap_property(&heap2), "Edge case - single element valid");
    Item extracted = extractMin(&heap2);
    test_assert(extracted.priority == 42, "Edge case - single element extracted correctly");
    test_assert(isEmpty(&heap2), "Edge case - heap empty after single extraction");
    freeMinHeap(&heap2);
    
    // Test 3: Duplicate priorities
    MinHeap heap3 = createMinHeap(10);
    for (int i = 0; i < 5; i++) {
        Item dup = {10, i};  // All same priority
        insert(&heap3, dup);
    }
    test_assert(heap3.size == 5, "Edge case - duplicates all inserted");
    test_assert(verify_heap_property(&heap3), "Edge case - heap property with duplicates");
    freeMinHeap(&heap3);
    
    // Test 4: Already sorted (ascending)
    MinHeap heap4 = createMinHeap(10);
    for (int i = 1; i <= 10; i++) {
        Item sorted = {i, i};
        insert(&heap4, sorted);
    }
    test_assert(verify_heap_property(&heap4), "Edge case - ascending sequence valid");
    freeMinHeap(&heap4);
    
    // Test 5: Already sorted (descending)
    MinHeap heap5 = createMinHeap(10);
    for (int i = 10; i >= 1; i--) {
        Item sorted = {i, i};
        insert(&heap5, sorted);
    }
    test_assert(verify_heap_property(&heap5), "Edge case - descending sequence valid");
    test_assert(heap5.array[0].priority == 1, "Edge case - minimum found in descending");
    freeMinHeap(&heap5);
}


/*******************************************************************************
 * TEST CATEGORY 4: Change Priority Operations
 ******************************************************************************/

void test_change_priority() {
    test_header("TEST CATEGORY 4: CHANGE PRIORITY OPERATIONS");
    
    MinHeap heap = createMinHeap(10);
    
    // Setup initial heap
    int priorities[] = {10, 20, 30, 40, 50};
    int values[] = {101, 102, 103, 104, 105};
    
    for (int i = 0; i < 5; i++) {
        Item item = {priorities[i], values[i]};
        insert(&heap, item);
    }
    
    // Test 1: Decrease priority (should heapify up)
    changePriority(&heap, 105, 5);  // Change 50 -> 5
    test_assert(heap.array[0].priority == 5, "Change priority - decrease moves to root");
    test_assert(heap.array[0].value == 105, "Change priority - correct item at root");
    test_assert(verify_heap_property(&heap), "Change priority - heap property after decrease");
    
    // Test 2: Increase priority (should heapify down)
    changePriority(&heap, 101, 45);  // Change 10 -> 45
    test_assert(verify_heap_property(&heap), "Change priority - heap property after increase");
    int found_45 = 0;
    for (int i = 0; i < heap.size; i++) {
        if (heap.array[i].value == 101 && heap.array[i].priority == 45) {
            found_45 = 1;
            break;
        }
    }
    test_assert(found_45, "Change priority - increased priority applied");
    
    // Test 3: Change to same priority (no operation)
    int size_before = heap.size;
    changePriority(&heap, 102, 20);  // Already 20
    test_assert(heap.size == size_before, "Change priority - no change when same");
    test_assert(verify_heap_property(&heap), "Change priority - heap valid after no-op");
    
    // Test 4: Change non-existent value
    changePriority(&heap, 999, 1);  // Doesn't exist
    test_assert(heap.size == size_before, "Change priority - no crash on non-existent");
    test_assert(verify_heap_property(&heap), "Change priority - heap valid after failed search");
    
    freeMinHeap(&heap);
}

void test_change_priority_extreme() {
    MinHeap heap = createMinHeap(20);
    
    // Build a larger heap
    for (int i = 1; i <= 15; i++) {
        Item item = {i * 10, i};
        insert(&heap, item);
    }
    
    // Extreme decrease: move last to first
    changePriority(&heap, 15, 1);  // 150 -> 1
    test_assert(heap.array[0].priority == 1, "Extreme decrease - moved to root");
    test_assert(verify_heap_property(&heap), "Extreme decrease - heap property maintained");
    
    // Extreme increase: move near top to bottom
    changePriority(&heap, 15, 999);  // 1 -> 999
    test_assert(verify_heap_property(&heap), "Extreme increase - heap property maintained");
    
    freeMinHeap(&heap);
}


/*******************************************************************************
 * TEST CATEGORY 5: Stress Tests
 ******************************************************************************/

void test_large_dataset() {
    test_header("TEST CATEGORY 5: STRESS TESTS");
    
    MinHeap heap = createMinHeap(1000);
    
    // Insert 500 items
    for (int i = 0; i < 500; i++) {
        Item item = {rand() % 1000, i};
        insert(&heap, item);
    }
    
    test_assert(heap.size == 500, "Large dataset - all items inserted");
    test_assert(verify_heap_property(&heap), "Large dataset - heap property maintained");
    
    // Extract 250 items
    for (int i = 0; i < 250; i++) {
        extractMin(&heap);
    }
    
    test_assert(heap.size == 250, "Large dataset - correct size after extractions");
    test_assert(verify_heap_property(&heap), "Large dataset - heap property after extractions");
    
    freeMinHeap(&heap);
}

void test_alternating_operations() {
    MinHeap heap = createMinHeap(100);
    
    // Alternate between insert and extract
    for (int i = 0; i < 50; i++) {
        // Insert 3 items
        for (int j = 0; j < 3; j++) {
            Item item = {rand() % 100, i * 10 + j};
            insert(&heap, item);
        }
        
        // Extract 1 item (if not empty)
        if (!isEmpty(&heap)) {
            extractMin(&heap);
        }
        
        // Verify after each cycle
        if (!verify_heap_property(&heap)) {
            test_assert(0, "Alternating ops - heap property violated");
            freeMinHeap(&heap);
            return;
        }
    }
    
    test_assert(verify_heap_property(&heap), "Alternating ops - heap property maintained");
    test_assert(heap.size > 0, "Alternating ops - heap not empty");
    
    freeMinHeap(&heap);
}

void test_all_same_priority() {
    MinHeap heap = createMinHeap(100);
    
    // Insert 50 items with same priority
    for (int i = 0; i < 50; i++) {
        Item item = {42, i};
        insert(&heap, item);
    }
    
    test_assert(heap.size == 50, "Same priority - all inserted");
    test_assert(verify_heap_property(&heap), "Same priority - heap property valid");
    test_assert(heap.array[0].priority == 42, "Same priority - minimum is 42");
    
    // Extract all and verify they're all 42
    int all_same = 1;
    while (!isEmpty(&heap)) {
        Item item = extractMin(&heap);
        if (item.priority != 42) {
            all_same = 0;
            break;
        }
    }
    
    test_assert(all_same, "Same priority - all extractions returned 42");
    
    freeMinHeap(&heap);
}

void test_sequential_priorities() {
    MinHeap heap = createMinHeap(100);
    
    // Insert sequential priorities in random order
    int order[] = {5, 1, 9, 3, 7, 2, 8, 4, 6, 10};
    
    for (int i = 0; i < 10; i++) {
        Item item = {order[i], i};
        insert(&heap, item);
    }
    
    test_assert(verify_heap_property(&heap), "Sequential - heap property valid");
    
    // Extract and verify they come out sorted
    int prev = 0;
    int sorted = 1;
    
    while (!isEmpty(&heap)) {
        Item item = extractMin(&heap);
        if (item.priority <= prev) {
            sorted = 0;
            break;
        }
        prev = item.priority;
    }
    
    test_assert(sorted, "Sequential - extracted in order");
    
    freeMinHeap(&heap);
}


/*******************************************************************************
 * MAIN TEST RUNNER
 ******************************************************************************/

int main() {
    // Seed random number generator
    srand(time(NULL));
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                ║\n");
    printf("║     MIN-HEAP PRIORITY QUEUE - COMPREHENSIVE TEST SUITE        ║\n");
    printf("║                                                                ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    // Run all tests
    test_create_heap();
    test_single_insert();
    test_multiple_inserts();
    test_peek_min();
    test_extract_min_basic();
    test_extract_all_sorted();
    
    test_heap_property_after_operations();
    
    test_edge_cases();
    
    test_change_priority();
    test_change_priority_extreme();
    
    test_large_dataset();
    test_alternating_operations();
    test_all_same_priority();
    test_sequential_priorities();
    
    // Print results
    printf("\n");
    printf("════════════════════════════════════════════════════════════════\n");
    printf("                         TEST RESULTS                           \n");
    printf("════════════════════════════════════════════════════════════════\n");
    printf("\n");
    printf("  Tests Passed: " COLOR_GREEN "%d" COLOR_RESET "\n", tests_passed);
    printf("  Tests Failed: " COLOR_RED "%d" COLOR_RESET "\n", tests_failed);
    printf("\n");
    
    if (tests_failed == 0) {
        printf("  " COLOR_GREEN "✓ ALL TESTS PASSED! 🎉" COLOR_RESET "\n");
        printf("\n");
        printf("╔════════════════════════════════════════════════════════════════╗\n");
        printf("║                                                                ║\n");
        printf("║              🎯 IMPLEMENTATION IS CORRECT! 🎯                  ║\n");
        printf("║                                                                ║\n");
        printf("╚════════════════════════════════════════════════════════════════╝\n");
        printf("\n");
        return 0;
    } else {
        printf("  " COLOR_RED "✗ SOME TESTS FAILED" COLOR_RESET "\n");
        printf("\n");
        return 1;
    }
}
