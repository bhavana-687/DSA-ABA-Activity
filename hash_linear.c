#include <stdio.h>

#define SIZE 10

int hashTable[SIZE];

// Initialize hash table
void initialize() {
    for (int i = 0; i < SIZE; i++) {
        hashTable[i] = -1;
    }
}

// Insert element using linear probing
void insert(int key) {
    int index = key % SIZE;
    int start = index;

    while (hashTable[index] != -1) {
        index = (index + 1) % SIZE;

        if (index == start) {
            printf("Hash table is full!\n");
            return;
        }
    }

    hashTable[index] = key;
    printf("%d inserted at index %d\n", key, index);
}

// Display hash table
void display() {
    printf("\nHash Table:\n");

    for (int i = 0; i < SIZE; i++) {
        printf("Index %d : ", i);

        if (hashTable[i] == -1)
            printf("Empty\n");
        else
            printf("%d\n", hashTable[i]);
    }
}

int main() {
    int n, key;

    initialize();

    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 0 || n > SIZE) {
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

    return 0;
}