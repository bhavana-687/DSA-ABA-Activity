#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

// Create a binary tree
struct Node* createTree() {
    int value;

    printf("Enter data (-1 for no node): ");
    scanf("%d", &value);

    if (value == -1)
        return NULL;

    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    newNode->data = value;

    printf("Enter left child of %d:\n", value);
    newNode->left = createTree();

    printf("Enter right child of %d:\n", value);
    newNode->right = createTree();

    return newNode;
}
//Counts the total number of leaf nodes in the binary tree.
// Count leaf nodes
int countLeaf(struct Node* root) {
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaf(root->left) +
           countLeaf(root->right);
}

// Count non-leaf nodes
int countNonLeaf(struct Node* root) {
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 0;

    return 1 + countNonLeaf(root->left) +
               countNonLeaf(root->right);
}

int main() {
    struct Node* root;

    printf("Create Binary Tree:\n");
    root = createTree();

    printf("\nNumber of Leaf Nodes: %d",
           countLeaf(root));

    printf("\nNumber of Non-Leaf Nodes: %d\n",
           countNonLeaf(root));

    return 0;
}
