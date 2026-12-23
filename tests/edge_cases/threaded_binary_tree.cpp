#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/2nd-Year/Advanced-DSA/06_threaded_binary_tree.cpp"
#undef main

int main()
{
    // empty tree
    inorder(nullptr);
    free_tree(nullptr);

    // single element: the thread goes to nothing
    Node *root = insert(nullptr, 5);
    CHECK(root->is_thread && root->right == nullptr);

    // duplicates are allowed here and go to the right
    root = insert(root, 5);
    CHECK(!root->is_thread && root->right->data == 5 && root->right->is_thread);
    root = insert(root, 3);
    CHECK(root->left->is_thread && root->left->right == root);
    free_tree(root);
    return RESULT;
}
