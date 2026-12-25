/*
 * Program : Height and diameter of a binary tree
 * Idea    : The longest path that turns at a node = height of its left side + height of its right side.
 * Time    : O(n)
 */

#include <algorithm>
#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
    Node(int d, Node *l = nullptr, Node *r = nullptr) : data(d), left(l), right(r) {}
};

// Returns the height in nodes. best keeps the longest path in edges
int height(Node *root, int &best)
{
    if (root == nullptr)
        return 0;
    int left = height(root->left, best);
    int right = height(root->right, best);
    best = max(best, left + right);         // the path that turns at this node
    return 1 + max(left, right);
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
    /*        1
             / \
            2   3
           / \
          4   5
         /     \
        6       7    */
    Node *root = new Node(1,
        new Node(2, new Node(4, new Node(6)), new Node(5, nullptr, new Node(7))),
        new Node(3));
    int best = 0;
    cout << "Height: " << height(root, best) << endl;
    cout << "Diameter: " << best << " edges" << endl;       // 6 4 2 5 7, it does not use the root
    free_tree(root);
    return 0;
}

/*
OUTPUT
------
Height: 4
Diameter: 4 edges
*/
