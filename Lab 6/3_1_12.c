#include <stdio.h>
#include <stdlib.h> // For the exit() function, not strictly needed but good practice for clean exits.

int main() {
    int process1_increments;
    int process2_increments;
    int shared_counter = 0;

    // Input for Process 1
    printf("Enter how many times Process 1 should increment the counter: ");
    scanf("%d", &process1_increments);

    // Input for Process 2
    printf("Enter how many times Process 2 should increment the counter: ");
    scanf("%d", &process2_increments);

    // Expected value calculation
    int expected_value = process1_increments + process2_increments;

    // Simulating Process 1 increments
    for (int i = 0; i < process1_increments; i++) {
        shared_counter++;
    }

    // Simulating Process 2 increments
    for (int i = 0; i < process2_increments; i++) {
        shared_counter++;
    }

    // Display the final output
    printf("Final counter value (expected: %d): %d\n", expected_value, shared_counter);

    return 0;
}