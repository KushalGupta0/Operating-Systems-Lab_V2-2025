#include <stdio.h>

int findLRU(int time[], int n) {
    int i, minimum = time[0], pos = 0;
    for (i = 1; i < n; i++) {
        if (time[i] < minimum) {
            minimum = time[i];
            pos = i;
        }
    }
    return pos;
}

int main() {
    int n, frames;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    int pages[n];
    printf("Enter the page reference string: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &frames);

    int frame[frames], time[frames];
    int count = 0, faults = 0, pos;

    for (int i = 0; i < frames; i++) {
        frame[i] = -1;
    }

    for (int i = 0; i < n; i++) {
        int flag = 0;

        // Check if page already in frame
        for (int j = 0; j < frames; j++) {
            if (frame[j] == pages[i]) {
                count++;
                time[j] = count;
                flag = 1;
                break;
            }
        }

        // If page fault occurs
        if (flag == 0) {
            if (i < frames) {
                frame[i] = pages[i];
                count++;
                time[i] = count;
            } else {
                pos = findLRU(time, frames);
                frame[pos] = pages[i];
                count++;
                time[pos] = count;
            }
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);

    return 0;
}