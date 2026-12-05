#include <stdio.h>
#include <stdlib.h>

struct Node {
    int key;
    int npl;
    struct Node *left, *right;
};

struct Node* merge(struct Node* h1, struct Node* h2) {
    if (h1 == NULL)
        return h2;

    if (h2 == NULL)
        return h1;

    if (h1->key > h2->key) {
        struct Node* temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (h1->left == NULL ||
        (h1->right != NULL &&
         h1->left->npl < h1->right->npl)) {
        struct Node* temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    if (h1->right == NULL)
        h1->npl = 0;
    else
        h1->npl = h1->right->npl + 1;

    return h1;
}

struct Node* insert(struct Node* root, int key) {
    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return root;
    }

    newNode->key = key;
    newNode->npl = 0;
    newNode->left = NULL;
    newNode->right = NULL;

    return merge(root, newNode);
}

void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

void freeHeap(struct Node* root) {
    if (root != NULL) {
        freeHeap(root->left);
        freeHeap(root->right);
        free(root);
    }
}

int main() {
    struct Node *heap1 = NULL, *heap2 = NULL;
    int n, m, key;

    printf("Enter number of elements in Heap 1: ");
    scanf("%d", &n);

    printf("Enter elements of Heap 1:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &key);
        heap1 = insert(heap1, key);
    }

    printf("Enter number of elements in Heap 2: ");
    scanf("%d", &m);

    printf("Enter elements of Heap 2:\n");
    for (int i = 0; i < m; i++) {
        scanf("%d", &key);
        heap2 = insert(heap2, key);
    }

    struct Node* mergedHeap = merge(heap1, heap2);

    printf("\nMerged Leftist Heap (Inorder):\n");
    inorder(mergedHeap);

    if (mergedHeap != NULL)
        printf("\nMinimum element: %d\n", mergedHeap->key);

    freeHeap(mergedHeap);

    return 0;
}