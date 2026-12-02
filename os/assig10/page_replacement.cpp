
#include <stdio.h>

#define MAX 100

// FIFO Page Replacement
void FIFO(int pages[], int n, int capacity) {
    int frames[MAX];
    int count = 0, pointer = 0;
    int faults = 0, hits = 0;

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    printf("\n========== FIFO ==========\n");

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < count; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        printf("\nPage %d: ", pages[i]);

        if (found) {
            hits++;
            printf("HIT");
            printf(" | Replaced: None");
        }
        else {
            faults++;

            if (count < capacity) {
                frames[count++] = pages[i];
                printf("FAULT");
                printf(" | Replaced: None");
            }
            else {
                printf("FAULT");
                printf(" | Replaced: %d", frames[pointer]);

                frames[pointer] = pages[i];
                pointer = (pointer + 1) % capacity;
            }
        }

        printf(" | Frames: ");
        for (int j = 0; j < capacity; j++) {
            if (frames[j] == -1)
                printf("- ");
            else
                printf("%d ", frames[j]);
        }
    }

    printf("\n\nFIFO Page Faults = %d", faults);
    printf("\nFIFO Page Hits = %d\n", hits);
}


// LRU Page Replacement
void LRU(int pages[], int n, int capacity) {
    int frames[MAX];
    int lastUsed[MAX];
    int count = 0;
    int faults = 0, hits = 0;

    for (int i = 0; i < capacity; i++) {
        frames[i] = -1;
        lastUsed[i] = -1;
    }

    printf("\n========== LRU ==========\n");

    for (int i = 0; i < n; i++) {
        int found = -1;

        for (int j = 0; j < count; j++) {
            if (frames[j] == pages[i]) {
                found = j;
                break;
            }
        }

        printf("\nPage %d: ", pages[i]);

        if (found != -1) {
            hits++;
            lastUsed[found] = i;
            printf("HIT");
            printf(" | Replaced: None");
        }
        else {
            faults++;

            if (count < capacity) {
                frames[count] = pages[i];
                lastUsed[count] = i;
                count++;

                printf("FAULT");
                printf(" | Replaced: None");
            }
            else {
                int lruIndex = 0;

                for (int j = 1; j < capacity; j++) {
                    if (lastUsed[j] < lastUsed[lruIndex])
                        lruIndex = j;
                }

                printf("FAULT");
                printf(" | Replaced: %d", frames[lruIndex]);

                frames[lruIndex] = pages[i];
                lastUsed[lruIndex] = i;
            }
        }

        printf(" | Frames: ");
        for (int j = 0; j < capacity; j++) {
            if (frames[j] == -1)
                printf("- ");
            else
                printf("%d ", frames[j]);
        }
    }

    printf("\n\nLRU Page Faults = %d", faults);
    printf("\nLRU Page Hits = %d\n", hits);
}


// Optimal Page Replacement
void Optimal(int pages[], int n, int capacity) {
    int frames[MAX];
    int count = 0;
    int faults = 0, hits = 0;

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    printf("\n========== OPTIMAL ==========\n");

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < count; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        printf("\nPage %d: ", pages[i]);

        if (found) {
            hits++;
            printf("HIT");
            printf(" | Replaced: None");
        }
        else {
            faults++;

            if (count < capacity) {
                frames[count++] = pages[i];

                printf("FAULT");
                printf(" | Replaced: None");
            }
            else {
                int replaceIndex = -1;
                int farthest = -1;

                for (int j = 0; j < capacity; j++) {
                    int nextUse = n;

                    for (int k = i + 1; k < n; k++) {
                        if (frames[j] == pages[k]) {
                            nextUse = k;
                            break;
                        }
                    }

                    if (nextUse > farthest) {
                        farthest = nextUse;
                        replaceIndex = j;
                    }
                }

                printf("FAULT");
                printf(" | Replaced: %d", frames[replaceIndex]);

                frames[replaceIndex] = pages[i];
            }
        }

        printf(" | Frames: ");
        for (int j = 0; j < capacity; j++) {
            if (frames[j] == -1)
                printf("- ");
            else
                printf("%d ", frames[j]);
        }
    }

    printf("\n\nOptimal Page Faults = %d", faults);
    printf("\nOptimal Page Hits = %d\n", hits);
}


// Main Function
int main() {
    int pages[MAX];
    int n, capacity;

    printf("Enter number of page references: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX) {
        printf("Invalid number of page references.\n");
        return 1;
    }

    printf("Enter page reference sequence:\n");
    for (int i = 0; i < n; i++) {
        scanf("%d", &pages[i]);

        if (pages[i] < 0) {
            printf("Page numbers must be non-negative.\n");
            return 1;
        }
    }

    printf("Enter number of frames: ");
    scanf("%d", &capacity);

    if (capacity <= 0 || capacity > MAX) {
        printf("Invalid number of frames.\n");
        return 1;
    }

    FIFO(pages, n, capacity);
    LRU(pages, n, capacity);
    Optimal(pages, n, capacity);

    printf("\n========== PERFORMANCE COMPARISON ==========\n");

    return 0;
}
