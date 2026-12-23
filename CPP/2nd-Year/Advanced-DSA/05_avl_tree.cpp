/*
 * Program : AVL tree (self-balancing BST)
 * Idea    : If the left and right heights differ by more than 1, rotate to balance again.
 * Time    : O(log n)
 */

#include <iostream>
#include <algorithm>
using namespace std;

struct Node
{
    int data, height;
    Node *left, *right;
    Node(int d) : data(d), height(1), left(nullptr), right(nullptr) {}
};

int height(Node *n) { return n ? n->height : 0; }

void update(Node *n)
{
    n->height = 1 + max(height(n->left), height(n->right));
}

Node *rotate_right(Node *y)
{
    Node *x = y->left;              // x moves up, y moves down to the right
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}

Node *rotate_left(Node *x)
{
    Node *y = x->right;             // y moves up, x moves down to the left
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}

Node *insert(Node *root, int data)
{
    if (!root)
        return new Node(data);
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

void preorder(Node *root)
{
    if (!root) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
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
    for (int x : {10, 20, 30, 40, 50, 25})
        root = insert(root, x);

    cout << "Preorder: ";
    preorder(root);
    cout << "\nRoot = " << root->data << ", Height = " << root->height << endl;
    cout << "(A normal BST would have height 5)" << endl;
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
