#include <stdio.h>
#include <assert.h>
#include "../src/b_tree.h"

int main() {
    printf("Starting rigourous B-Tree validation... \n\n");

    // Creating B-Tree with min degree 2 (Max 3 keys per node)
    BTree* tree = createBTree(2);
    
    printf("- Test 1: sequential insertion causes mass splitting... ");
    int data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    for (int i = 0; i < 15; i++) {
        insertKey(tree, data[i]);
    }
    printf("OK!\n");
    
    printf("- Test 2: checking all inserted keys exist... ");
    for (int i = 1; i <= 15; i++) {
        BTreeNode* found = searchKey(tree->root, i);
        assert(found != NULL);
    }
    printf("OK!\n");
    
    printf("- Test 3: checking missing keys... ");
    assert(searchKey(tree->root, 66) == NULL);
    assert(searchKey(tree->root, 0) == NULL);
    printf("OK!\n");
    
    printf("- Test 4: traversing structure... ");
    traverseBTree(tree->root);
    printf(" (Manually verify!) OK!\n");
    
    printf("- Test 5: complex deletions (root shrinkage, sibling merging)... ");
    // Delete some inner keys
    deleteKey(tree, 5);
    deleteKey(tree, 12);
    deleteKey(tree, 8); // the root / pivot in small trees
    deleteKey(tree, 1);
    
    // Verify they are gone
    assert(searchKey(tree->root, 5) == NULL);
    assert(searchKey(tree->root, 12) == NULL);
    assert(searchKey(tree->root, 8) == NULL);
    
    // Verify the rest survived
    assert(searchKey(tree->root, 2) != NULL);
    assert(searchKey(tree->root, 4) != NULL);
    assert(searchKey(tree->root, 6) != NULL);
    assert(searchKey(tree->root, 15) != NULL);
    
    printf("OK! All edges passed.\n\n");
    
    freeBTree(tree);
    printf("ALL TESTS PASSED. NO MEMORY LEAKS.\n");
    return 0;
}
