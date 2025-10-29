#include <stdio.h>
#include <string.h>

#define MAX 20
#define DISK_SIZE 200

// Utility function to sort array
void sort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n, i, j;
    int request[MAX], seekSequence[MAX + 2]; // may include 0 or 199 boundary
    int head, totalSeek = 0;
    char direction[10];

    printf("Enter number of disk requests (max 20): ");
    scanf("%d", &n);

    printf("Enter the disk requests (space separated): ");
    for (i = 0; i < n; i++) {
        scanf("%d", &request[i]);
    }

    printf("Enter initial head position (0-199): ");
    scanf("%d", &head);

    printf("Enter direction (left/right): ");
    scanf("%s", direction);

    // Add head and boundaries for SCAN movement
    int left[MAX], right[MAX];
    int lCount = 0, rCount = 0;

    // If moving left, include 0 as boundary
    // If moving right, include DISK_SIZE-1 as boundary
    if (strcmp(direction, "left") == 0) {
        left[lCount++] = 0;
    } else {
        right[rCount++] = DISK_SIZE - 1;
    }

    for (i = 0; i < n; i++) {
        if (request[i] < head) {
            left[lCount++] = request[i];
        } else {
            right[rCount++] = request[i];
        }
    }

    sort(left, lCount);
    sort(right, rCount);

    int seekIndex = 0;
    int currentHead = head;

    // Service in SCAN order
    if (strcmp(direction, "left") == 0) {
        for (i = lCount - 1; i >= 0; i--) {
            seekSequence[seekIndex++] = left[i];
            totalSeek += (currentHead > left[i]) ? currentHead - left[i] : left[i] - currentHead;
            currentHead = left[i];
        }
        for (i = 0; i < rCount; i++) {
            seekSequence[seekIndex++] = right[i];
            totalSeek += (currentHead > right[i]) ? currentHead - right[i] : right[i] - currentHead;
            currentHead = right[i];
        }
    } else {
        for (i = 0; i < rCount; i++) {
            seekSequence[seekIndex++] = right[i];
            totalSeek += (currentHead > right[i]) ? currentHead - right[i] : right[i] - currentHead;
            currentHead = right[i];
        }
        for (i = lCount - 1; i >= 0; i--) {
            seekSequence[seekIndex++] = left[i];
            totalSeek += (currentHead > left[i]) ? currentHead - left[i] : left[i] - currentHead;
            currentHead = left[i];
        }
    }

    printf("Total Seek Operations: %d\n", totalSeek);
    printf("Seek Sequence: ");
    for (i = 0; i < seekIndex; i++) {
        printf("%d ", seekSequence[i]);
    }
    printf("\n");

    return 0;
}