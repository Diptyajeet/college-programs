/*
 * Program : Binary search tree: insert, search, delete
 * Idea    : Smaller values go left, bigger values go right. Inorder gives sorted order.
 * Time    : average O(log n), worst O(n)
 */

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
};

Node *insert(Node *root, int data)
{
    if (!root)
        return new Node{data, nullptr, nullptr};    // empty place found
    if (data < root->data)
        root->left = insert(root->left, data);
    else if (data > root->data)
        root->right = insert(root->right, data);
    return root;
}

bool search(Node *root, int key)
{
    while (root && root->data != key)
        root = key < root->data ? root->left : root->right;
    return root != nullptr;
}

Node *delete_node(Node *root, int key)
{
    if (!root)
        return nullptr;
    if (key < root->data)
        root->left = delete_node(root->left, key);
    else if (key > root->data)
        root->right = delete_node(root->right, key);
    else if (!root->left || !root->right)
    {
        // no child or one child: the child takes its place
        Node *child = root->left ? root->left : root->right;
        delete root;
        return child;
    }
    else
    {
        // two children: copy the smallest value of the right side
        Node *next = root->right;
        while (next->left)
            next = next->left;
        root->data = next->data;
        root->right = delete_node(root->right, next->data);
    }
    return root;
}

void inorder(Node *root)
{
    if (!root) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Children first, then the node itself (postorder)
void free_tree(Node *root)
{
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    delete root;
}

int main()
{
    Node *root = nullptr;
    for (int x : {50, 30, 70, 20, 40, 60, 80})
        root = insert(root, x);

    cout << "Inorder (sorted): ";
    inorder(root);
    cout << "\nSearch 40: " << (search(root, 40) ? "Found" : "Not found");
    cout << "\nSearch 45: " << (search(root, 45) ? "Found" : "Not found");
    root = delete_node(root, 50);
    cout << "\nAfter deleting 50: ";
    inorder(root);
    cout << endl;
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
