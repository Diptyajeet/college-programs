/*
 * Program : Binary search tree: insert, search, delete
 * Idea    : Smaller values go left, bigger values go right. Inorder gives sorted order.
 * Time    : average O(log n), worst O(n)
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
};

struct Node *insert(struct Node *root, int data)
{
    if (root == NULL)               // empty place found
    {
        struct Node *node = malloc(sizeof(struct Node));
        node->data = data;
        node->left = node->right = NULL;
        return node;
    }
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    return root;
}

int search(struct Node *root, int key)
{
    while (root != NULL && root->data != key)
        root = key < root->data ? root->left : root->right;
    return root != NULL;            // 1 = found, 0 = not found
}

struct Node *delete_node(struct Node *root, int key)
{
    if (root == NULL)
        return NULL;
    if (key < root->data)
        root->left = delete_node(root->left, key);
    else if (key > root->data)
        root->right = delete_node(root->right, key);
    else if (root->left == NULL || root->right == NULL)
    {
        // no child or one child: the child takes its place
        struct Node *child = root->left ? root->left : root->right;
        free(root);
        return child;
    }
    else
    {
        // two children: copy the smallest value of the right side
        struct Node *next = root->right;
        while (next->left != NULL)
            next = next->left;
        root->data = next->data;
        root->right = delete_node(root->right, next->data);
    }
    return root;
}

void inorder(struct Node *root)
{
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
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
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    struct Node *root = NULL;
    for (int i = 0; i < 7; i++)
        root = insert(root, values[i]);

    printf("Inorder (sorted): ");
    inorder(root);
    printf("\nSearch 40: %s", search(root, 40) ? "Found" : "Not found");
    printf("\nSearch 45: %s", search(root, 45) ? "Found" : "Not found");
    root = delete_node(root, 50);
    printf("\nAfter deleting 50: ");
    inorder(root);
    printf("\n");
    free_tree(root);                // give the memory back
    return 0;
}

/*
OUTPUT
------
Inorder (sorted): 20 30 40 50 60 70 80
Search 40: Found
Search 45: Not found
After deleting 50: 20 30 40 60 70 80
*/
