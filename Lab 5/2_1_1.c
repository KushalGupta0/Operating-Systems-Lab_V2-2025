#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int process_id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
} Process;

void roundRobinScheduling(Process processes[], int n, int quantum) {
    int current_time = 0;
    int completed = 0;
    int queue[100], front = 0, rear = 0;
    int in_queue[100] = {0}; // To track if process is in queue
    
    // Add processes that arrive at time 0 to the queue
    for (int i = 0; i < n; i++) {
        if (processes[i].arrival_time <= current_time) {
            queue[rear++] = i;
            in_queue[i] = 1;
        }
    }
    
    while (completed < n) {
        if (front == rear) {
            // No process in queue, advance time to next arrival
            current_time++;
            // Add processes that have arrived
            for (int i = 0; i < n; i++) {
                if (processes[i].arrival_time <= current_time && !in_queue[i] && 
                    processes[i].remaining_time > 0) {
                    queue[rear++] = i;
                    in_queue[i] = 1;
                }
            }
            continue;
        }
        
        int current_process = queue[front++];
        in_queue[current_process] = 0; // Process is now being executed
        
        // Execute process for quantum time or until completion
        int execution_time = (processes[current_process].remaining_time < quantum) ? 
                           processes[current_process].remaining_time : quantum;
        
        processes[current_process].remaining_time -= execution_time;
        current_time += execution_time;
        
        // Add newly arrived processes to queue
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= current_time && !in_queue[i] && 
                processes[i].remaining_time > 0) {
                queue[rear++] = i;
                in_queue[i] = 1;
            }
        }
        
        if (processes[current_process].remaining_time > 0) {
            // Process not completed, add back to queue
            queue[rear++] = current_process;
            in_queue[current_process] = 1;
        } else {
            // Process completed
            processes[current_process].completion_time = current_time;
            processes[current_process].turnaround_time = 
                processes[current_process].completion_time - processes[current_process].arrival_time;
            processes[current_process].waiting_time = 
                processes[current_process].turnaround_time - processes[current_process].burst_time;
            completed++;
        }
    }
}

int main() {
    int n, quantum;
    
    printf("Enter Total Number of Processes: ");
    scanf("%d", &n);
    
    Process *processes = (Process*)malloc(n * sizeof(Process));
    
    // Input process details
    for (int i = 0; i < n; i++) {
        processes[i].process_id = i + 1;
        printf("Enter Details of Process[%d]: Arrival Time:\t", i + 1);
        scanf("%d", &processes[i].arrival_time);
        printf("Burst Time:\t");
        scanf("%d", &processes[i].burst_time);
        processes[i].remaining_time = processes[i].burst_time;
    }
    
    printf("Enter Time Quantum:\t");
    scanf("%d", &quantum);
    
    // Perform Round Robin Scheduling
    roundRobinScheduling(processes, n, quantum);
    
    // Display results
    printf("Process ID\t\tBurst Time\t Turnaround Time\t Waiting Time\n");
    
    float total_waiting_time = 0, total_turnaround_time = 0;
    
    for (int i = 0; i < n; i++) {
        printf("Process[%d]\t\t%d\t\t %d\t\t\t %d\n", 
               processes[i].process_id, 
               processes[i].burst_time,
               processes[i].turnaround_time, 
               processes[i].waiting_time);
        
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }
    
    printf("Average Waiting Time:\t%f\n", total_waiting_time / n);
    printf("Avg Turnaround Time:\t%f\n", total_turnaround_time / n);
    
    free(processes);
    return 0;
}