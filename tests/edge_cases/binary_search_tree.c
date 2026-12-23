#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "C/2nd-Year/Basic-DSA/13_binary_search_tree.c"
#undef main

int main()
{
    struct Node *root = NULL;

    // empty tree
    CHECK(search(root, 5) == 0);
    CHECK(delete_node(root, 5) == NULL);
    inorder(root);
    free_tree(root);

    // single element
    root = insert(root, 5);
    CHECK(search(root, 5) == 1);
    root = delete_node(root, 5);
    CHECK(root == NULL);

    // duplicates are stored only once
    root = insert(root, 5);
    root = insert(root, 5);
    CHECK(root->left == NULL && root->right == NULL);

    // delete the root: with one child, then with two children
    root = insert(root, 8);
    root = delete_node(root, 5);
    CHECK(root->data == 8);
    root = insert(root, 3);
    root = insert(root, 9);
    root = delete_node(root, 8);
    CHECK(root->data == 9 && root->left->data == 3 && root->right == NULL);
    root = delete_node(root, 100);      // not in the tree
    CHECK(search(root, 3) && search(root, 9) && !search(root, 8));
    free_tree(root);
    return RESULT;
}
