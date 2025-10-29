#include <stdio.h>
#include <stdlib.h>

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
    int n, i, head, size;

    printf("Enter number of disk requests: ");
    scanf("%d", &n);

    int request[n];
    printf("Enter the disk requests (space separated): ");
    for (i = 0; i < n; i++) {
        scanf("%d", &request[i]);
    }

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size (max cylinder number): ");
    scanf("%d", &size);

    // Add head into requests for sorting
    int all[n + 1];
    for (i = 0; i < n; i++) all[i] = request[i];
    all[n] = head;
    sort(all, n + 1);

    // Find position of head in sorted array
    int pos = 0;
    for (i = 0; i < n + 1; i++) {
        if (all[i] == head) {
            pos = i;
            break;
        }
    }

    printf("Seek Sequence: %d", head);

    int totalSeek = 0, current = head;

    // Move rightwards (towards higher values first)
    for (i = pos + 1; i < n + 1; i++) {
        printf(" -> %d", all[i]);
        totalSeek += abs(current - all[i]);
        current = all[i];
    }

    // Go to end of disk
    if (current != size) {
        printf(" -> %d (Jump to end)", size);
        totalSeek += abs(current - size);
        current = size;
    }

    // Jump to start (0)
    printf(" -> 0 (Jump to start)");
    totalSeek += current; // distance from end to 0
    current = 0;

    // Then service remaining left side requests
    for (i = 0; i < pos; i++) {
        printf(" -> %d", all[i]);
        totalSeek += abs(current - all[i]);
        current = all[i];
    }

    printf("\nTotal Seek Operations: %d\n", totalSeek);

    return 0;
}