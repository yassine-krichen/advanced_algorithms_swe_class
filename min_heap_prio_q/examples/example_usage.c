/*******************************************************************************
 * MIN-HEAP PRIORITY QUEUE - USAGE EXAMPLES
 * 
 * This file demonstrates practical applications of the Min-Heap Priority Queue
 * through multiple real-world scenarios.
 * 
 * EXAMPLES COVERED:
 * 1. Hospital Emergency Room Triage System
 * 2. Operating System Process Scheduler
 * 3. Event-Driven Simulation
 * 4. Task Priority Management
 * 5. Basic Operations Showcase
 ******************************************************************************/

#include <stdio.h>
#include "../src/min_heap.h"

/*******************************************************************************
 * HELPER FUNCTIONS FOR EXAMPLES
 ******************************************************************************/

void printSeparator() {
    printf("\n");
    printf("════════════════════════════════════════════════════════════════════\n");
    printf("\n");
}

void printExampleHeader(int num, const char* title) {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║  EXAMPLE %d: %-53s ║\n", num, title);
    printf("╚══════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
}


/*******************************************************************************
 * EXAMPLE 1: Hospital Emergency Room Triage System
 ******************************************************************************/
void example1_hospital_er() {
    printExampleHeader(1, "Hospital Emergency Room Triage");
    
    printf("Simulating a hospital ER where patients are prioritized by severity.\n");
    printf("Priority levels: 1=Critical, 2=Urgent, 3=Semi-urgent, 4=Less-urgent, 5=Non-urgent\n\n");
    
    // Create heap for up to 10 patients
    MinHeap er_queue = createMinHeap(10);
    
    printf("→ Patients arriving:\n");
    
    // Patient arrivals
    Item patient1 = {4, 101};  // Patient ID 101, minor issue
    printf("  Patient #101 arrives with minor cut (priority 4)\n");
    insert(&er_queue, patient1);
    
    Item patient2 = {5, 102};  // Patient ID 102, routine checkup
    printf("  Patient #102 arrives for routine visit (priority 5)\n");
    insert(&er_queue, patient2);
    
    Item patient3 = {1, 103};  // Patient ID 103, critical!
    printf("  Patient #103 arrives with heart attack! (priority 1)\n");
    insert(&er_queue, patient3);
    
    Item patient4 = {2, 104};  // Patient ID 104, broken bone
    printf("  Patient #104 arrives with broken leg (priority 2)\n");
    insert(&er_queue, patient4);
    
    Item patient5 = {3, 105};  // Patient ID 105, moderate injury
    printf("  Patient #105 arrives with severe sprain (priority 3)\n");
    insert(&er_queue, patient5);
    
    printf("\n→ Current ER Queue (Tree View):\n");
    printTree(&er_queue);
    
    printf("→ Emergency! Patient #101 suddenly faints! Upgrading to priority 1.\n");
    changePriority(&er_queue, 101, 1);
    
    printf("\n→ Updated ER Queue:\n");
    printTree(&er_queue);
    
    printf("→ Treating patients in priority order:\n");
    int count = 1;
    while (!isEmpty(&er_queue)) {
        Item patient = extractMin(&er_queue);
        printf("  %d. Treating Patient #%d (priority %d)\n", 
               count++, patient.value, patient.priority);
    }
    
    freeMinHeap(&er_queue);
    printSeparator();
}


/*******************************************************************************
 * EXAMPLE 2: Operating System Process Scheduler
 ******************************************************************************/
void example2_os_scheduler() {
    printExampleHeader(2, "Operating System Process Scheduler");
    
    printf("Simulating an OS scheduler managing processes by priority.\n");
    printf("Lower priority number = higher importance (system processes first)\n\n");
    
    MinHeap scheduler = createMinHeap(15);
    
    printf("→ Processes being scheduled:\n");
    
    // System processes (high priority 1-10)
    Item proc1 = {5, 1001};
    printf("  Process 1001: System Update (priority 5)\n");
    insert(&scheduler, proc1);
    
    Item proc2 = {1, 1002};
    printf("  Process 1002: Kernel Thread (priority 1)\n");
    insert(&scheduler, proc2);
    
    // User processes (lower priority 11-100)
    Item proc3 = {30, 2001};
    printf("  Process 2001: Web Browser (priority 30)\n");
    insert(&scheduler, proc3);
    
    Item proc4 = {50, 2002};
    printf("  Process 2002: Background Download (priority 50)\n");
    insert(&scheduler, proc4);
    
    Item proc5 = {10, 1003};
    printf("  Process 1003: Driver Update (priority 10)\n");
    insert(&scheduler, proc5);
    
    Item proc6 = {20, 2003};
    printf("  Process 2003: Text Editor (priority 20)\n");
    insert(&scheduler, proc6);
    
    printf("\n→ Process Ready Queue:\n");
    printHeap(&scheduler);
    
    printf("→ Executing processes in priority order:\n");
    int count = 1;
    while (!isEmpty(&scheduler)) {
        Item process = extractMin(&scheduler);
        printf("  %d. Executing Process %d (priority %d)\n", 
               count++, process.value, process.priority);
    }
    
    freeMinHeap(&scheduler);
    printSeparator();
}


/*******************************************************************************
 * EXAMPLE 3: Event-Driven Simulation
 ******************************************************************************/
void example3_event_simulation() {
    printExampleHeader(3, "Event-Driven Simulation");
    
    printf("Simulating events that happen at different times.\n");
    printf("Priority = timestamp (earlier events processed first)\n\n");
    
    MinHeap event_queue = createMinHeap(10);
    
    printf("→ Scheduling events:\n");
    
    Item event1 = {100, 501};  // Event 501 at time 100
    printf("  Event #501 scheduled at time 100 (Customer arrives)\n");
    insert(&event_queue, event1);
    
    Item event2 = {250, 502};
    printf("  Event #502 scheduled at time 250 (Order completed)\n");
    insert(&event_queue, event2);
    
    Item event3 = {50, 503};
    printf("  Event #503 scheduled at time 50 (Store opens)\n");
    insert(&event_queue, event3);
    
    Item event4 = {150, 504};
    printf("  Event #504 scheduled at time 150 (Lunch break starts)\n");
    insert(&event_queue, event4);
    
    Item event5 = {200, 505};
    printf("  Event #505 scheduled at time 200 (Lunch break ends)\n");
    insert(&event_queue, event5);
    
    printf("\n→ Event Queue:\n");
    printHeap(&event_queue);
    
    printf("→ Processing events in chronological order:\n");
    while (!isEmpty(&event_queue)) {
        Item event = extractMin(&event_queue);
        printf("  Time %d: Processing Event #%d\n", 
               event.priority, event.value);
    }
    
    freeMinHeap(&event_queue);
    printSeparator();
}


/*******************************************************************************
 * EXAMPLE 4: Task Priority Management System
 ******************************************************************************/
void example4_task_manager() {
    printExampleHeader(4, "Task Priority Management");
    
    printf("Personal task manager: organizing daily tasks by importance.\n\n");
    
    MinHeap tasks = createMinHeap(10);
    
    printf("→ Adding tasks for the day:\n");
    
    Item task1 = {3, 701};
    printf("  Task #701: Buy groceries (priority 3)\n");
    insert(&tasks, task1);
    
    Item task2 = {1, 702};
    printf("  Task #702: Submit project report (priority 1) ← Due today!\n");
    insert(&tasks, task2);
    
    Item task3 = {5, 703};
    printf("  Task #703: Water plants (priority 5)\n");
    insert(&tasks, task3);
    
    Item task4 = {2, 704};
    printf("  Task #704: Call dentist (priority 2)\n");
    insert(&tasks, task4);
    
    Item task5 = {4, 705};
    printf("  Task #705: Reply to emails (priority 4)\n");
    insert(&tasks, task5);
    
    printf("\n→ Task Queue (organized by priority):\n");
    printTree(&tasks);
    
    printf("→ Oops! Realized groceries need to be bought urgently for dinner!\n");
    printf("  Changing Task #701 priority: 3 → 1\n");
    changePriority(&tasks, 701, 1);
    
    printf("\n→ Updated Task Queue:\n");
    printTree(&tasks);
    
    printf("→ Completing tasks in priority order:\n");
    int count = 1;
    while (!isEmpty(&tasks)) {
        Item task = extractMin(&tasks);
        printf("  %d. ✓ Completed Task #%d (priority %d)\n", 
               count++, task.value, task.priority);
    }
    
    freeMinHeap(&tasks);
    printSeparator();
}


/*******************************************************************************
 * EXAMPLE 5: Basic Operations Showcase
 ******************************************************************************/
void example5_basic_operations() {
    printExampleHeader(5, "Basic Operations Showcase");
    
    printf("Demonstrating all core Min-Heap operations.\n\n");
    
    MinHeap heap = createMinHeap(20);
    
    // Test 1: Insert multiple items
    printf("→ TEST 1: Inserting items\n");
    int priorities[] = {15, 10, 20, 8, 25, 5, 30};
    int values[] = {101, 102, 103, 104, 105, 106, 107};
    
    for (int i = 0; i < 7; i++) {
        Item item = {priorities[i], values[i]};
        printf("  Inserting: priority=%d, value=%d\n", priorities[i], values[i]);
        insert(&heap, item);
    }
    
    printf("\n→ Heap after insertions:\n");
    printHeap(&heap);
    printTree(&heap);
    
    // Test 2: Peek at minimum
    printf("→ TEST 2: Peek at minimum (without removing)\n");
    Item min = peekMin(&heap);
    printf("  Minimum item: priority=%d, value=%d\n", min.priority, min.value);
    printf("  Heap size after peek: %d (unchanged)\n\n", getSize(&heap));
    
    // Test 3: Extract minimum
    printf("→ TEST 3: Extract minimum\n");
    Item extracted = extractMin(&heap);
    printf("  Extracted: priority=%d, value=%d\n", extracted.priority, extracted.value);
    printf("  Heap size after extraction: %d\n\n", getSize(&heap));
    printHeap(&heap);
    
    // Test 4: Change priority (decrease)
    printf("→ TEST 4: Change priority (decrease)\n");
    printf("  Changing value=105 priority: 25 → 3\n");
    changePriority(&heap, 105, 3);
    printHeap(&heap);
    printTree(&heap);
    
    // Test 5: Change priority (increase)
    printf("→ TEST 5: Change priority (increase)\n");
    printf("  Changing value=104 priority: 8 → 50\n");
    changePriority(&heap, 104, 50);
    printHeap(&heap);
    printTree(&heap);
    
    // Test 6: Extract all remaining items
    printf("→ TEST 6: Extracting all items in priority order\n");
    int count = 1;
    while (!isEmpty(&heap)) {
        Item item = extractMin(&heap);
        printf("  %d. priority=%d, value=%d\n", count++, item.priority, item.value);
    }
    
    printf("\n→ Final check:\n");
    printf("  Heap is empty: %s\n", isEmpty(&heap) ? "YES" : "NO");
    printf("  Heap size: %d\n", getSize(&heap));
    
    freeMinHeap(&heap);
    printSeparator();
}


/*******************************************************************************
 * MAIN FUNCTION
 ******************************************************************************/
int main() {
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                  ║\n");
    printf("║         MIN-HEAP PRIORITY QUEUE - USAGE EXAMPLES                ║\n");
    printf("║                                                                  ║\n");
    printf("║  This program demonstrates various applications of Min-Heaps    ║\n");
    printf("║  through real-world scenarios and comprehensive testing.        ║\n");
    printf("║                                                                  ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n");
    
    // Run all examples
    example1_hospital_er();
    example2_os_scheduler();
    example3_event_simulation();
    example4_task_manager();
    example5_basic_operations();
    
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════╗\n");
    printf("║                                                                  ║\n");
    printf("║                  ✓ ALL EXAMPLES COMPLETED!                       ║\n");
    printf("║                                                                  ║\n");
    printf("╚══════════════════════════════════════════════════════════════════╝\n");
    printf("\n");
    
    return 0;
}
