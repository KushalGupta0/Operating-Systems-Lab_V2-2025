#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    int n, i, head, direction;
    int requests[100];
    int totalSeek = 0;

    printf("Enter the number of disk requests: ");
    scanf("%d", &n);

    printf("Enter the disk requests (in track numbers):\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &requests[i]);
    }

    printf("Enter the initial head position: ");
    scanf("%d", &head);

    printf("Enter the direction (1 for right, 0 for left): ");
    scanf("%d", &direction);

    // Sort the requests
    qsort(requests, n, sizeof(int), compare);

    // Find the index where head would fit
    int pos = 0;
    while (pos < n && requests[pos] < head) {
        pos++;
    }

    printf("Seek sequence:\n");
    printf("%d ", head);
    int current = head;

    if (direction == 1) { // moving right
        // First service right side
        for (i = pos; i < n; i++) {
            totalSeek += abs(current - requests[i]);
            current = requests[i];
            printf("-> %d ", current);
        }
        // Then reverse to left side
        for (i = pos - 1; i >= 0; i--) {
            totalSeek += abs(current - requests[i]);
            current = requests[i];
            printf("-> %d ", current);
        }
    } else { // moving left
        // First service left side
        for (i = pos - 1; i >= 0; i--) {
            totalSeek += abs(current - requests[i]);
            current = requests[i];
            printf("-> %d ", current);
        }
        // Then reverse to right side
        for (i = pos; i < n; i++) {
            totalSeek += abs(current - requests[i]);
            current = requests[i];
            printf("-> %d ", current);
        }
    }

    printf("-> End\n");
    printf("Total seek time: %d\n", totalSeek);

    return 0;
}