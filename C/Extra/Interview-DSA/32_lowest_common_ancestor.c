/*
 * Program : Lowest common ancestor in a binary tree
 * Idea    : If the two nodes are on different sides of a node, that node is the answer.
 * Time    : O(n)
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
};

struct Node *new_node(int data, struct Node *left, struct Node *right)
{
    struct Node *p = malloc(sizeof(struct Node));
    p->data = data;
    p->left = left;
    p->right = right;
    return p;
}

// Both numbers must be in the tree
struct Node *lca(struct Node *root, int a, int b)
{
    if (root == NULL || root->data == a || root->data == b)
        return root;
    struct Node *left = lca(root->left, a, b);
    struct Node *right = lca(root->right, a, b);
    if (left != NULL && right != NULL)
        return root;                        // one on each side: they meet here
    return left != NULL ? left : right;
}

void free_tree(struct Node *root)
{
    if (root == NULL)
        return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main()
{
    /*        3
            /   \
           5     1
          / \   / \
         6   2 0   8
            / \
           7   4     */
    struct Node *root = new_node(3,
        new_node(5, new_node(6, NULL, NULL),
                    new_node(2, new_node(7, NULL, NULL), new_node(4, NULL, NULL))),
        new_node(1, new_node(0, NULL, NULL), new_node(8, NULL, NULL)));
    printf("LCA of 6 and 4 = %d\n", lca(root, 6, 4)->data);
    printf("LCA of 7 and 8 = %d\n", lca(root, 7, 8)->data);
    printf("LCA of 5 and 4 = %d\n", lca(root, 5, 4)->data);    // 5 is above 4
    free_tree(root);
    return 0;
}

/*
OUTPUT
------
LCA of 6 and 4 = 5
LCA of 7 and 8 = 3
LCA of 5 and 4 = 5
*/
