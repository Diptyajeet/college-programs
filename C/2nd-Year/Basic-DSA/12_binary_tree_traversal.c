/*
 * Program : Tree traversal: recursive and non-recursive
 * Idea    : Inorder = Left Root Right, Preorder = Root Left Right, Postorder = Left Right Root.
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
    struct Node *node = malloc(sizeof(struct Node));
    node->data = data;
    node->left = left;
    node->right = right;
    return node;
}

void inorder(struct Node *root)
{
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(struct Node *root)
{
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(struct Node *root)
{
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

// Our own stack does the job that recursion did for us
void inorder_stack(struct Node *root)
{
    struct Node *stack[50];
    int top = -1;
    while (root != NULL || top >= 0)
    {
        while (root != NULL)        // go left as far as possible
        {
            stack[++top] = root;
            root = root->left;
        }
        root = stack[top--];
        printf("%d ", root->data);
        root = root->right;
    }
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
    /*       1
            / \
           2   3
          / \
         4   5     */
    struct Node *root = new_node(1,
        new_node(2, new_node(4, NULL, NULL), new_node(5, NULL, NULL)),
        new_node(3, NULL, NULL));

    printf("Inorder:   ");
    inorder(root);
    printf("\nPreorder:  ");
    preorder(root);
    printf("\nPostorder: ");
    postorder(root);
    printf("\nInorder without recursion: ");
    inorder_stack(root);
    printf("\n");
    free_tree(root);                // give the memory back
    return 0;
}

/*
OUTPUT
------
Inorder:   4 2 5 1 3
Preorder:  1 2 4 5 3
Postorder: 4 5 2 3 1
Inorder without recursion: 4 2 5 1 3
*/
