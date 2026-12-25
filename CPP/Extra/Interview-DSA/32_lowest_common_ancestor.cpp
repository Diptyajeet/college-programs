/*
 * Program : Lowest common ancestor in a binary tree
 * Idea    : If the two nodes are on different sides of a node, that node is the answer.
 * Time    : O(n)
 */

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
    Node(int d, Node *l = nullptr, Node *r = nullptr) : data(d), left(l), right(r) {}
};

// Both numbers must be in the tree
Node *lca(Node *root, int a, int b)
{
    if (root == nullptr || root->data == a || root->data == b)
        return root;
    Node *left = lca(root->left, a, b);
    Node *right = lca(root->right, a, b);
    if (left != nullptr && right != nullptr)
        return root;                        // one on each side: they meet here
    return left != nullptr ? left : right;
}

void free_tree(Node *root)
{
    if (root == nullptr)
        return;
    free_tree(root->left);
    free_tree(root->right);
    delete root;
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
    Node *root = new Node(3,
        new Node(5, new Node(6), new Node(2, new Node(7), new Node(4))),
        new Node(1, new Node(0), new Node(8)));
    cout << "LCA of 6 and 4 = " << lca(root, 6, 4)->data << endl;
    cout << "LCA of 7 and 8 = " << lca(root, 7, 8)->data << endl;
    cout << "LCA of 5 and 4 = " << lca(root, 5, 4)->data << endl;      // 5 is above 4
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
