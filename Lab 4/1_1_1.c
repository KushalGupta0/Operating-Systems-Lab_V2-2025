#include <stdio.h>

int main() {
    int n;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    int pr[n], at[n], bt[n], wt[n], tat[n], ft[n], start[n];
    float avg_wt = 0, avg_tat = 0;

    for (int i = 0; i < n; i++) {
        printf("Enter the Process Name, Arrival Time & Burst Time:");
        scanf("%d %d %d", &pr[i], &at[i], &bt[i]);
    }

    // First process calculations
    start[0] = at[0];
    ft[0] = start[0] + bt[0];
    tat[0] = ft[0] - at[0];
    wt[0] = tat[0] - bt[0];

    // Remaining processes
    for (int i = 1; i < n; i++) {
        start[i] = (ft[i - 1] > at[i]) ? ft[i - 1] : at[i];
        ft[i] = start[i] + bt[i];
        tat[i] = ft[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    // Print the process list
    printf("Process Name\tArrival Time\tBurst Time\n");
    for (int i = 0; i < n; i++) {
        printf("    %d\t        %d\t        %d\n", pr[i], at[i], bt[i]);
    }

    // Print the detailed table
    printf("PName     Arrtime     Bursttime    Start     WT   TAT   Finish\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t  %d\t\t  %d\t  %d\t  %2d\t  %d\t  %d\n",
               pr[i], at[i], bt[i], start[i], wt[i], tat[i], ft[i]);
    }

    // Average calculations
    for (int i = 0; i < n; i++) {
        avg_wt += wt[i];
        avg_tat += tat[i];
    }

    avg_wt /= n;
    avg_tat /= n;

    printf("Average Waiting time:%.6f\n", avg_wt);
    printf("Average Turn Around Time:%.6f\n", avg_tat);

    return 0;
}