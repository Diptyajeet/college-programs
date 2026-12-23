/*
 * Program : Tree traversal: recursive and non-recursive
 * Idea    : Inorder = Left Root Right, Preorder = Root Left Right, Postorder = Left Right Root.
 * Time    : O(n)
 */

#include <iostream>
#include <stack>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
    Node(int d, Node *l = nullptr, Node *r = nullptr) : data(d), left(l), right(r) {}
};

void inorder(Node *root)
{
    if (!root) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void preorder(Node *root)
{
    if (!root) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node *root)
{
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}

// Our own stack does the job that recursion did for us
void inorder_stack(Node *root)
{
    stack<Node *> s;
    while (root || !s.empty())
    {
        while (root)                // go left as far as possible
        {
            s.push(root);
            root = root->left;
        }
        root = s.top();
        s.pop();
        cout << root->data << " ";
        root = root->right;
    }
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
    /*       1
            / \
           2   3
          / \
         4   5     */
    Node *root = new Node(1, new Node(2, new Node(4), new Node(5)), new Node(3));

    cout << "Inorder:   ";
    inorder(root);
    cout << "\nPreorder:  ";
    preorder(root);
    cout << "\nPostorder: ";
    postorder(root);
    cout << "\nInorder without recursion: ";
    inorder_stack(root);
    cout << endl;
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
