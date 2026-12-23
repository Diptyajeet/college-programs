/*
 * Program : Threaded binary tree
 * Idea    : An empty right link is used as a thread to the inorder successor, so no stack or recursion is needed.
 * Time    : traversal O(n), extra space O(1)
 */

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left = nullptr, *right = nullptr;
    bool is_thread = true;          // true = right is a thread, not a child
    Node(int d) : data(d) {}
};

Node *insert(Node *root, int data)
{
    Node *node = new Node(data);
    if (!root)
        return node;

    Node *p = root;
    while (true)
    {
        if (data < p->data)
        {
            if (!p->left)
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
                p->is_thread = false;       // now it is a real child
                break;
            }
            p = p->right;
        }
    }
    return root;
}

Node *leftmost(Node *p)
{
    while (p->left)
        p = p->left;
    return p;
}

// No recursion and no stack
void inorder(Node *root)
{
    Node *p = leftmost(root);
    while (p)
    {
        cout << p->data << " ";
        // a thread goes directly to the next node
        p = p->is_thread ? p->right : leftmost(p->right);
    }
    cout << endl;
}

int main()
{
    Node *root = nullptr;
    for (int x : {20, 10, 30, 5, 15, 25})
        root = insert(root, x);
    cout << "Inorder using threads: ";
    inorder(root);
    return 0;
}

/*
OUTPUT
------
Inorder using threads: 5 10 15 20 25 30
*/
