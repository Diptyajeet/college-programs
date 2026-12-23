/*
 * Program : Trie (prefix tree)
 * Idea    : Each node is one letter, so words with the same start share the same path.
 * Time    : O(length of the word)
 */

#include <stdio.h>
#include <stdlib.h>

struct Node
{
    struct Node *child[26];         // one place for each letter a-z
    int is_word;                    // 1 = a word ends here
};

struct Node *new_node()
{
    return calloc(1, sizeof(struct Node));      // calloc fills with 0
}

void insert(struct Node *root, const char *word)
{
    for (int i = 0; word[i] != '\0'; i++)
    {
        int c = word[i] - 'a';      // 'a' -> 0, 'b' -> 1 ...
        if (root->child[c] == NULL)
            root->child[c] = new_node();
        root = root->child[c];
    }
    root->is_word = 1;
}

// Follows the letters. NULL means the path does not exist.
struct Node *walk(struct Node *root, const char *text)
{
    for (int i = 0; text[i] != '\0' && root != NULL; i++)
        root = root->child[text[i] - 'a'];
    return root;
}

// Free all children first, then the node itself
void free_trie(struct Node *root)
{
    if (root == NULL)
        return;
    for (int i = 0; i < 26; i++)
        free_trie(root->child[i]);
    free(root);
}

int main()
{
    struct Node *root = new_node();
    insert(root, "car");
    insert(root, "card");
    insert(root, "care");
    printf("Words: car card care\n");

    const char *tests[] = {"car", "ca", "dog"};
    for (int i = 0; i < 3; i++)
    {
        struct Node *p = walk(root, tests[i]);
        printf("%s: word = %s, prefix = %s\n", tests[i],
               p != NULL && p->is_word ? "Yes" : "No", p != NULL ? "Yes" : "No");
    }
    free_trie(root);                // give the memory back
    return 0;
}

/*
OUTPUT
------
Words: car card care
car: word = Yes, prefix = Yes
ca: word = No, prefix = Yes
dog: word = No, prefix = No
*/
