#include <stdio.h>
#include <stdlib.h>

#define SIZE 10

struct Node {
    int data;
    struct Node* next;
};

struct Node* hashTable[SIZE];

// Insert element using chaining
void insert(int key) {
    int index = key % SIZE;

    struct Node* newNode =
        (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->data = key;
    newNode->next = hashTable[index];
    hashTable[index] = newNode;

    printf("%d inserted at index %d\n", key, index);
}

// Display hash table
void display() {
    printf("\nHash Table Using Chaining:\n");

    for (int i = 0; i < SIZE; i++) {
        struct Node* temp = hashTable[i];

        printf("Index %d: ", i);

        while (temp != NULL) {
            printf("%d -> ", temp->data);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

// Free allocated memory
void freeTable() {
    for (int i = 0; i < SIZE; i++) {
        struct Node* temp = hashTable[i];

        while (temp != NULL) {
            struct Node* next = temp->next;
            free(temp);
            temp = next;
        }
    }
}

int main() {
    int n, key;

    for (int i = 0; i < SIZE; i++)
        hashTable[i] = NULL;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 0) {
        printf("Invalid number of elements!\n");
        return 0;
    }

    printf("Enter elements:\n");

    for (int i = 0; i < n; i++) {
        scanf("%d", &key);

        if (key < 0) {
            printf("Enter non-negative keys only.\n");
            i--;
            continue;
        }

        insert(key);
    }

    display();
    freeTable();

    return 0;
}