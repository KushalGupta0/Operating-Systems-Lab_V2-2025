#include <stdio.h>

// Function to check if the system is in a safe state
int isSafe(int processes, int resources, int max[processes][resources], int allocation[processes][resources], int available[resources], int safeSeq[processes]) {
    int need[processes][resources];
    for (int i = 0; i < processes; i++) {
        for (int j = 0; j < resources; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    int finish[processes];
    for (int i = 0; i < processes; i++) {
        finish[i] = 0;
    }

    int work[resources];
    for (int i = 0; i < resources; i++) {
        work[i] = available[i];
    }

    int count = 0;
    while (count < processes) {
        int found = 0;
        for (int p = 0; p < processes; p++) {
            if (finish[p] == 0) {
                int j;
                for (j = 0; j < resources; j++) {
                    if (need[p][j] > work[j]) {
                        break;
                    }
                }

                if (j == resources) {
                    for (int k = 0; k < resources; k++) {
                        work[k] += allocation[p][k];
                    }
                    safeSeq[count++] = p;
                    finish[p] = 1;
                    found = 1;
                }
            }
        }
        if (found == 0) {
            return 0; // System is not in a safe state
        }
    }
    return 1; // System is in a safe state
}

int main() {
    int p, r;
    printf("Enter processes and resources: ");
    scanf("%d %d", &p, &r);

    int allocation[p][r], available[r];

    printf("Enter Allocation matrix:\n");
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < r; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    int max[p][r];
    printf("Enter Max matrix:\n");
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < r; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("Enter Available vector:\n");
    for (int i = 0; i < r; i++) {
        scanf("%d", &available[i]);
    }

    int safeSeq[p];
    if (isSafe(p, r, max, allocation, available, safeSeq)) {
        printf("No deadlock\n");
        printf("Safe sequence: ");
        for (int i = 0; i < p; i++) {
            printf("P%d ", safeSeq[i]);
        }
        printf("\n");
    } else {
        // find processes in a deadlock state
        int need[p][r];
        for (int i = 0; i < p; i++) {
            for (int j = 0; j < r; j++) {
                need[i][j] = max[i][j] - allocation[i][j];
            }
        }

        int finish[p];
        for (int i = 0; i < p; i++) {
            finish[i] = 0;
        }

        int work[r];
        for (int i = 0; i < r; i++) {
            work[i] = available[i];
        }

        // Simulate the safety algorithm again to find unfinished processes
        int found;
        do {
            found = 0;
            for (int i = 0; i < p; i++) {
                if (finish[i] == 0) {
                    int can_finish = 1;
                    for (int j = 0; j < r; j++) {
                        if (need[i][j] > work[j]) {
                            can_finish = 0;
                            break;
                        }
                    }

                    if (can_finish) {
                        for (int j = 0; j < r; j++) {
                            work[j] += allocation[i][j];
                        }
                        finish[i] = 1;
                        found = 1;
                    }
                }
            }
        } while (found);

        printf("Deadlock: ");
        for (int i = 0; i < p; i++) {
            if (finish[i] == 0) {
                printf("P%d ", i);
            }
        }
        printf("\n");

    }
    return 0;
}