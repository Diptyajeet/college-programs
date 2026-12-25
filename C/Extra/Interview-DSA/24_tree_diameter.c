/*
 * Program : Height and diameter of a binary tree
 * Idea    : The longest path that turns at a node = height of its left side + height of its right side.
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

// Returns the height in nodes. *best keeps the longest path in edges
int height(struct Node *root, int *best)
{
    if (root == NULL)
        return 0;
    int left = height(root->left, best);
    int right = height(root->right, best);
    if (left + right > *best)
        *best = left + right;               // the path that turns at this node
    return 1 + (left > right ? left : right);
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
    /*        1
             / \
            2   3
           / \
          4   5
         /     \
        6       7    */
    struct Node *root = new_node(1,
        new_node(2, new_node(4, new_node(6, NULL, NULL), NULL),
                    new_node(5, NULL, new_node(7, NULL, NULL))),
        new_node(3, NULL, NULL));
    int best = 0;
    printf("Height: %d\n", height(root, &best));
    printf("Diameter: %d edges\n", best);       // 6 4 2 5 7, it does not use the root
    free_tree(root);
    return 0;
}

/*
OUTPUT
------
Height: 4
Diameter: 4 edges
*/
