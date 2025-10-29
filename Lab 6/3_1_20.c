#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

int disk[SIZE] = {0}; // 0 = free, 1 = allocated

void displayMenu() {
    printf("File Allocation Strategies Simulation\n");
    printf("1. Sequential Allocation\n");
    printf("2. Indexed Allocation\n");
    printf("3. Linked Allocation\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

void sequentialAllocation() {
    int file_size;
    printf("Enter file size (in blocks): ");
    scanf("%d", &file_size);

    if (file_size <= 0 || file_size > SIZE) {
        printf("Invalid file size\n");
        return;
    }

    int found = 0;
    for (int i = 0; i <= SIZE - file_size; i++) {
        int j;
        for (j = 0; j < file_size; j++) {
            if (disk[i + j] == 1) break;
        }
        if (j == file_size) {
            found = 1;
            printf("Sequential Allocation:\nFile blocks: ");
            for (j = 0; j < file_size; j++) {
                disk[i + j] = 1;
                printf("%d ", i + j);
            }
            printf("\n");
            break;
        }
    }

    if (!found) {
        printf("Sequential Allocation Failed: Not enough contiguous space\n");
    }
}

void indexedAllocation() {
    int file_size, index_block;
    printf("Enter file size (in blocks): ");
    scanf("%d", &file_size);

    if (file_size <= 0 || file_size > SIZE) {
        printf("Invalid file size\n");
        return;
    }

    printf("Enter index block (0-99): ");
    scanf("%d", &index_block);

    if (index_block < 0 || index_block >= SIZE) {
        printf("Invalid index block\n");
        return;
    }

    if (disk[index_block] == 1) {
        printf("Indexed Allocation Failed: Index block already in use\n");
        return;
    }

    int blocks[file_size];
    int count = 0;
    for (int i = 0; i < SIZE && count < file_size; i++) {
        if (disk[i] == 0 && i != index_block) {
            blocks[count++] = i;
        }
    }

    if (count < file_size) {
        printf("Indexed Allocation Failed: Not enough space\n");
        return;
    }

    disk[index_block] = 1;
    for (int i = 0; i < file_size; i++) {
        disk[blocks[i]] = 1;
    }

    printf("Indexed Allocation:\nIndex Block: %d\nFile Blocks: ", index_block);
    for (int i = 0; i < file_size; i++) {
        printf("%d ", blocks[i]);
    }
    printf("\n");
}

void linkedAllocation() {
    int file_size;
    printf("Enter file size (in blocks): ");
    scanf("%d", &file_size);

    if (file_size <= 0 || file_size > SIZE) {
        printf("Invalid file size\n");
        return;
    }

    int blocks[file_size];
    int count = 0;
    for (int i = 0; i < SIZE && count < file_size; i++) {
        if (disk[i] == 0) {
            blocks[count++] = i;
        }
    }

    if (count < file_size) {
        printf("Linked Allocation Failed: Not enough space\n");
        return;
    }

    for (int i = 0; i < file_size; i++) {
        disk[blocks[i]] = 1;
    }

    printf("Linked Allocation:\nFile blocks (linked list): ");
    for (int i = 0; i < file_size; i++) {
        printf("%d -> ", blocks[i]);
    }
    printf("NULL\n");
}

int main() {
    int choice;
    while (1) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // clear input buffer
            printf("Invalid input\n");
            continue;
        }

        switch (choice) {
            case 1: sequentialAllocation(); break;
            case 2: indexedAllocation(); break;
            case 3: linkedAllocation(); break;
            case 4: return 0;
            default: printf("Invalid input\n");
        }
    }
}