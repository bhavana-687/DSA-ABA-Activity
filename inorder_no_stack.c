#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

// Insert a node into the threaded binary tree
struct Node* insert(struct Node* root, int key) {
    struct Node *ptr = root;
    struct Node *parent = NULL;

    while (ptr != NULL) {
        if (key == ptr->data) {
            printf("Duplicate values are not allowed.\n");
            return root;
        }

        parent = ptr;

        if (key < ptr->data) {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        } else {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    struct Node* temp =
        (struct Node*)malloc(sizeof(struct Node));

    temp->data = key;
    temp->lthread = 1;
    temp->rthread = 1;

    if (parent == NULL) {
        temp->left = NULL;
        temp->right = NULL;
        root = temp;
    }
    else if (key < parent->data) {
        temp->left = parent->left;
        temp->right = parent;
        parent->lthread = 0;
        parent->left = temp;
    }
    else {
        temp->left = parent;
        temp->right = parent->right;
        parent->rthread = 0;
        parent->right = temp;
    }

    return root;
}

// Find the leftmost node
struct Node* leftMost(struct Node* node) {
    if (node == NULL)
        return NULL;

    while (node->lthread == 0)
        node = node->left;

    return node;
}

// Inorder traversal without recursion or stack
void inorder(struct Node* root) {
    struct Node* current = leftMost(root);

    while (current != NULL) {
        printf("%d ", current->data);

        if (current->rthread == 1)
            current = current->right;
        else
            current = leftMost(current->right);
    }
}

int main() {
    struct Node* root = NULL;
    int n, value, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter node values:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &value);
        root = insert(root, value);
    }

    printf("\nInorder Traversal Without Recursion or Stack:\n");
    inorder(root);

    printf("\n");

    return 0;
}