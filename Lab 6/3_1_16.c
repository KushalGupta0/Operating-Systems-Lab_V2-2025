#include <stdio.h>

int predict(int pages[], int frame[], int n, int frames, int index) {
    int farthest = index, pos = -1;

    for (int i = 0; i < frames; i++) {
        int j;
        for (j = index; j < n; j++) {
            if (frame[i] == pages[j]) {
                if (j > farthest) {
                    farthest = j;
                    pos = i;
                }
                break;
            }
        }
        if (j == n)  // page not found in future
            return i;
    }

    return (pos == -1) ? 0 : pos;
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

    int frame[frames];
    for (int i = 0; i < frames; i++) {
        frame[i] = -1;
    }

    int faults = 0, filled = 0;

    for (int i = 0; i < n; i++) {
        int flag = 0;

        // Check if page already exists
        for (int j = 0; j < frames; j++) {
            if (frame[j] == pages[i]) {
                flag = 1;
                break;
            }
        }

        // If not found → page fault
        if (flag == 0) {
            if (filled < frames) {
                frame[filled++] = pages[i];
            } else {
                int pos = predict(pages, frame, n, frames, i + 1);
                frame[pos] = pages[i];
            }
            faults++;
        }
    }

    printf("Total Page Faults = %d\n", faults);

    return 0;
}