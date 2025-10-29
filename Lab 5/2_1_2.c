#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int process_id;
    int burst_time;
    int queue_type; // 0 for system, 1 for user
    int waiting_time;
    int turnaround_time;
} Process;

void multiLevelQueueScheduling(Process processes[], int n) {
    int current_time = 0;
    
    // Sort processes by queue type (system processes first)
    // Using simple bubble sort to maintain order within same queue type
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (processes[j].queue_type > processes[j + 1].queue_type) {
                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }
    
    // Calculate waiting time and turnaround time
    for (int i = 0; i < n; i++) {
        if (i == 0) {
            processes[i].waiting_time = 0;
        } else {
            processes[i].waiting_time = current_time;
        }
        
        current_time += processes[i].burst_time;
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
    }
}

int main() {
    int n;
    
    printf("Enter the number of processes:");
    scanf("%d", &n);
    
    Process *processes = (Process*)malloc(n * sizeof(Process));
    
    // Input process details
    for (int i = 0; i < n; i++) {
        processes[i].process_id = i;
        printf("Enter the Burst Time of Process %d:", i);
        scanf("%d", &processes[i].burst_time);
        printf("System/User Process (0/1) ?");
        scanf("%d", &processes[i].queue_type);
    }
    
    // Perform Multi Level Queue Scheduling
    multiLevelQueueScheduling(processes, n);
    
    // Display results
    printf("PROCESS\t\t SYSTEM/USER PROCESS \tBURST TIME\tWAITING TIME\tTURNAROUND TIME\n");
    
    float total_waiting_time = 0, total_turnaround_time = 0;
    
    for (int i = 0; i < n; i++) {
        printf("%d \t\t %d \t\t %d \t\t %d \t\t %d \n", 
               processes[i].process_id,
               processes[i].queue_type,
               processes[i].burst_time,
               processes[i].waiting_time,
               processes[i].turnaround_time);
        
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }
    
    printf("Average Waiting Time is --- %f\n", total_waiting_time / n);
    printf("Average Turnaround Time is --- %f\n", total_turnaround_time / n);
    
    free(processes);
    return 0;
}