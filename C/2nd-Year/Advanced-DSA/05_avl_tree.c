/*
 * Program : AVL tree (self-balancing BST)
 * Idea    : If the left and right heights differ by more than 1, rotate to balance again.
 * Time    : O(log n)
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data, height;
    struct Node *left, *right;
};

int height(struct Node *n)
{
    return n ? n->height : 0;
}

void update(struct Node *n)
{
    int l = height(n->left), r = height(n->right);
    n->height = 1 + (l > r ? l : r);
}

struct Node *rotate_right(struct Node *y)
{
    struct Node *x = y->left;       // x moves up, y moves down to the right
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

struct Node *rotate_left(struct Node *x)
{
    struct Node *y = x->right;      // y moves up, x moves down to the left
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}

struct Node *insert(struct Node *root, int data)
{
    if (root == NULL)
    {
        struct Node *node = malloc(sizeof(struct Node));
        node->data = data;
        node->height = 1;
        node->left = node->right = NULL;
        return node;
    }
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    else
        return root;

    update(root);
    int balance = height(root->left) - height(root->right);

    if (balance > 1)                            // left side is too tall
    {
        if (data > root->left->data)            // LR case: extra rotation
            root->left = rotate_left(root->left);
        return rotate_right(root);              // LL case
    }
    if (balance < -1)                           // right side is too tall
    {
        if (data < root->right->data)           // RL case: extra rotation
            root->right = rotate_right(root->right);
        return rotate_left(root);               // RR case
    }
    return root;
}

void preorder(struct Node *root)
{
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

// Children first, then the node itself (postorder)
void free_tree(struct Node *root)
{
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int main()
{
    int values[] = {10, 20, 30, 40, 50, 25};
    struct Node *root = NULL;
    for (int i = 0; i < 6; i++)
        root = insert(root, values[i]);

    printf("Preorder: ");
    preorder(root);
    printf("\nRoot = %d, Height = %d\n", root->data, root->height);
    printf("(A normal BST would have height 5)\n");
    free_tree(root);                // give the memory back
    return 0;
}

/*
OUTPUT
------
Preorder: 30 20 10 25 40 50
Root = 30, Height = 3
(A normal BST would have height 5)
*/
