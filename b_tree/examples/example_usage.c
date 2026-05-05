#include <stdio.h>
#include "../src/b_tree.h"

int main() {
    printf("B-Tree Mastery - Examples\n");
    printf("==========================\n\n");
    
    // min_degree (t) = 3 means maximum 5 keys per node
    BTree* tree = createBTree(3); 
    
    printf("1. Inserting sequence: 10, 20, 5, 6, 12, 30, 7, 17...\n");
    int inserts[] = {10, 20, 5, 6, 12, 30, 7, 17};
    for (int i = 0; i < 8; i++) {
        insertKey(tree, inserts[i]);
    }
    
    printf("   Traversal Output: ");
    traverseBTree(tree->root);
    printf("\n\n");
    
    printf("2. Searching for keys:\n");
    int key1 = 12;
    BTreeNode* found1 = searchKey(tree->root, key1);
    printf("   Search %d: %s\n", key1, found1 ? "Found" : "Not Found");
    
    int key2 = 100;
    BTreeNode* found2 = searchKey(tree->root, key2);
    printf("   Search %d: %s\n", key2, found2 ? "Found" : "Not Found");
    printf("\n");
    
    printf("3. Testing Complex Deletion (Proactive Mode):\n");
    printf("   Trying to delete 6...\n");
    deleteKey(tree, 6);
    
    printf("   Traversal Output after Deleting 6: ");
    traverseBTree(tree->root);
    printf("\n\n");
    
    freeBTree(tree);
    printf("Memory freed. Done!\n");
    return 0;
}
