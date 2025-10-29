#include <stdio.h>
#include <string.h>

struct Process {
    char name[20];
    int at, bt, priority;
    int wt, tat, ft;
};

int main() {
    int n;
    printf("Enter the number of process:");
    scanf("%d", &n);

    struct Process p[n];
    float total_wt = 0, total_tat = 0;

    for (int i = 0; i < n; i++) {
        printf("Enter process name,arrivaltime,execution time & priority:");
        scanf("%s %d %d %d", p[i].name, &p[i].at, &p[i].bt, &p[i].priority);
    }

    int completed = 0, current_time = 0;
    int is_completed[n];
    memset(is_completed, 0, sizeof(is_completed));

    while (completed < n) {
        int idx = -1;
        int max_priority = -1;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= current_time && !is_completed[i]) {
                if (p[i].priority > max_priority) {
                    max_priority = p[i].priority;
                    idx = i;
                } else if (p[i].priority == max_priority) {
                    // Tie-breaker: earlier arrival
                    if (p[i].at < p[idx].at)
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

    // Header
    printf("Pname\tarrivaltime\texecutiontime\tpriority\twaitingtime\ttatime\n");

    // Results
    for (int i = 0; i < n; i++) {
        printf("%s\t   %2d\t\t   %2d\t\t   %2d\t\t   %2d\t\t   %2d\n", p[i].name, p[i].at, p[i].bt, p[i].priority, p[i].wt, p[i].tat);
    }

    // Averages
    printf("Average waiting time is:%.6f\n", total_wt / n);
    printf("Average turnaroundtime is:%.6f\n", total_tat / n);

    return 0;
}