/*
 * Program : Threaded binary tree
 * Idea    : An empty right link is used as a thread to the inorder successor, so no stack or recursion is needed.
 * Time    : traversal O(n), extra space O(1)
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
    int is_thread;                  // 1 = right is a thread, not a real child
};

struct Node *insert(struct Node *root, int data)
{
    struct Node *node = malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    node->is_thread = 1;
    if (root == NULL)
        return node;

    struct Node *p = root;
    while (1)
    {
        if (data < p->data)
        {
            if (p->left == NULL)
            {
                p->left = node;
                node->right = p;            // the parent comes next in inorder
                break;
            }
            p = p->left;
        }
        else
        {
            if (p->is_thread)
            {
                node->right = p->right;     // take over the parent's thread
                p->right = node;
                p->is_thread = 0;           // now it is a real child
                break;
            }
            p = p->right;
        }
    }
    return root;
}

// No recursion and no stack
void inorder(struct Node *root)
{
    struct Node *p = root;
    if (p == NULL)
        return;                     // empty tree
    while (p->left != NULL)         // start at the smallest node
        p = p->left;

    while (p != NULL)
    {
        printf("%d ", p->data);
        if (p->is_thread)
            p = p->right;           // the thread goes directly to the next node
        else
        {
            p = p->right;
            while (p->left != NULL)
                p = p->left;
        }
    }
    printf("\n");
}

// Children first, then the node itself (postorder)
void free_tree(struct Node *root)
{
    if (root == NULL) return;
    free_tree(root->left);
    if (!root->is_thread)           // a thread is not a child: do not follow it
        free_tree(root->right);
    free(root);
}

int main()
{
    int values[] = {20, 10, 30, 5, 15, 25};
    struct Node *root = NULL;
    for (int i = 0; i < 6; i++)
        root = insert(root, values[i]);
    printf("Inorder using threads: ");
    inorder(root);
    free_tree(root);                // give the memory back
    return 0;
}

/*
OUTPUT
------
Inorder using threads: 5 10 15 20 25 30
*/
