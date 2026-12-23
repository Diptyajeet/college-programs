#include "tests/edge_cases/check.h"

// The program has its own main, so we rename it
#define main program_main
#include "CPP/2nd-Year/Advanced-DSA/05_avl_tree.cpp"
#undef main

// Returns the real height, or -100 if the tree is not balanced or not sorted
int real_height(Node *root, int low, int high)
{
    if (root == nullptr)
        return 0;
    if (root->data <= low || root->data >= high)
        return -100;
    int l = real_height(root->left, low, root->data);
    int r = real_height(root->right, root->data, high);
    if (l < 0 || r < 0 || l - r > 1 || r - l > 1)
        return -100;
    return 1 + (l > r ? l : r);
}

Node *build(const int values[], int n)
{
    Node *root = nullptr;
    for (int i = 0; i < n; i++)
        root = insert(root, values[i]);
    return root;
}

int main()
{
    // empty tree
    preorder(nullptr);
    free_tree(nullptr);
    CHECK(height(nullptr) == 0);

    // single element and duplicates
    int same[] = {5, 5, 5};
    Node *root = build(same, 3);
    CHECK(root->height == 1 && root->left == nullptr && root->right == nullptr);
    free_tree(root);

    // the four rotations: LL, RR, LR, RL. The middle value must be the root
    int cases[4][3] = {{3, 2, 1}, {1, 2, 3}, {3, 1, 2}, {1, 3, 2}};
    for (int i = 0; i < 4; i++)
    {
        root = build(cases[i], 3);
        CHECK(root->data == 2 && root->height == 2);
        free_tree(root);
    }

    // 100 sorted values: the tree must stay balanced
    root = nullptr;
    for (int i = 1; i <= 100; i++)
        root = insert(root, i);
    CHECK(real_height(root, 0, 101) == root->height && root->height == 7);
    free_tree(root);
    return RESULT;
}
