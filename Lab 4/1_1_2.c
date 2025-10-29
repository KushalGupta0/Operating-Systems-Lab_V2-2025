#include <stdio.h>
#include <string.h>

struct Process {
    char name[20];
    int at, bt, wt, tat, ft;
};

void sortByArrivalAndBurst(struct Process p[], int n) {
    struct Process temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (p[i].at > p[j].at || (p[i].at == p[j].at && p[i].bt > p[j].bt)) {
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }
}

int main() {
    int n;
    printf("Enter the number of process:");
    scanf("%d", &n);

    struct Process p[n];
    float total_wt = 0, total_tat = 0;

    for (int i = 0; i < n; i++) {
        printf("Enter process name, arrival time & execution time:");
        scanf("%s %d %d", p[i].name, &p[i].at, &p[i].bt);
    }

    // Sort by arrival and then burst time
    sortByArrivalAndBurst(p, n);

    int current_time = 0;
    int completed = 0;
    int is_completed[n];
    memset(is_completed, 0, sizeof(is_completed));

    while (completed < n) {
        int idx = -1;
        int min_bt = 1e9;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= current_time && !is_completed[i]) {
                if (p[i].bt < min_bt) {
                    min_bt = p[i].bt;
                    idx = i;
                } else if (p[i].bt == min_bt && p[i].at < p[idx].at) {
                    idx = i;
                }
            }
        }

        if (idx != -1) {
            p[idx].wt = current_time - p[idx].at;
            if (p[idx].wt < 0) p[idx].wt = 0;
            p[idx].tat = p[idx].wt + p[idx].bt;
            p[idx].ft = current_time + p[idx].bt;

            current_time = p[idx].ft;
            is_completed[idx] = 1;
            completed++;

            total_wt += p[idx].wt;
            total_tat += p[idx].tat;
        } else {
            current_time++;
        }
    }

    // Print the header
    printf("Pname\tarrivaltime\texecutiontime\twaitingtime\ttatime\n");

    // Print process details
    for (int i = 0; i < n; i++) {
        printf("%s\t   %2d\t\t   %2d\t\t   %2d\t\t   %2d\n", p[i].name, p[i].at, p[i].bt, p[i].wt, p[i].tat);
    }

    // Print averages
    printf("Average waiting time is:%.6f\n", total_wt / n);
    printf("Average turnaroundtime is:%.6f\n", total_tat / n);

    return 0;
}