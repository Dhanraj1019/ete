
#include <iostream>
using namespace std;

#define MAX 100

// FIFO Page Replacement
void FIFO(int pages[], int n, int capacity) {
    int frames[MAX];
    int count = 0, pointer = 0;
    int faults = 0, hits = 0;

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    cout << "\n========== FIFO ==========\n";

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < count; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        cout << "\nPage " << pages[i] << ": ";

        if (found) {
            hits++;
            cout << "HIT";
            cout << " | Replaced: None";
        }
        else {
            faults++;

            if (count < capacity) {
                frames[count++] = pages[i];
                cout << "FAULT";
                cout << " | Replaced: None";
            }
            else {
                cout << "FAULT";
                cout << " | Replaced: " << frames[pointer];

                frames[pointer] = pages[i];
                pointer = (pointer + 1) % capacity;
            }
        }

        cout << " | Frames: ";
        for (int j = 0; j < capacity; j++) {
            if (frames[j] == -1)
                cout << "- ";
            else
                cout << frames[j] << " ";
        }
    }

    cout << "\n\nFIFO Page Faults = " << faults;
    cout << "\nFIFO Page Hits = " << hits << "\n";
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

    cout << "\n========== LRU ==========\n";

    for (int i = 0; i < n; i++) {
        int found = -1;

        for (int j = 0; j < count; j++) {
            if (frames[j] == pages[i]) {
                found = j;
                break;
            }
        }

        cout << "\nPage " << pages[i] << ": ";

        if (found != -1) {
            hits++;
            lastUsed[found] = i;
            cout << "HIT";
            cout << " | Replaced: None";
        }
        else {
            faults++;

            if (count < capacity) {
                frames[count] = pages[i];
                lastUsed[count] = i;
                count++;

                cout << "FAULT";
                cout << " | Replaced: None";
            }
            else {
                int lruIndex = 0;

                for (int j = 1; j < capacity; j++) {
                    if (lastUsed[j] < lastUsed[lruIndex])
                        lruIndex = j;
                }

                cout << "FAULT";
                cout << " | Replaced: " << frames[lruIndex];

                frames[lruIndex] = pages[i];
                lastUsed[lruIndex] = i;
            }
        }

        cout << " | Frames: ";
        for (int j = 0; j < capacity; j++) {
            if (frames[j] == -1)
                cout << "- ";
            else
                cout << frames[j] << " ";
        }
    }

    cout << "\n\nLRU Page Faults = " << faults;
    cout << "\nLRU Page Hits = " << hits << "\n";
}


// Optimal Page Replacement
void Optimal(int pages[], int n, int capacity) {
    int frames[MAX];
    int count = 0;
    int faults = 0, hits = 0;

    for (int i = 0; i < capacity; i++)
        frames[i] = -1;

    cout << "\n========== OPTIMAL ==========\n";

    for (int i = 0; i < n; i++) {
        int found = 0;

        for (int j = 0; j < count; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        cout << "\nPage " << pages[i] << ": ";

        if (found) {
            hits++;
            cout << "HIT";
            cout << " | Replaced: None";
        }
        else {
            faults++;

            if (count < capacity) {
                frames[count++] = pages[i];

                cout << "FAULT";
                cout << " | Replaced: None";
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

                cout << "FAULT";
                cout << " | Replaced: " << frames[replaceIndex];

                frames[replaceIndex] = pages[i];
            }
        }

        cout << " | Frames: ";
        for (int j = 0; j < capacity; j++) {
            if (frames[j] == -1)
                cout << "- ";
            else
                cout << frames[j] << " ";
        }
    }

    cout << "\n\nOptimal Page Faults = " << faults;
    cout << "\nOptimal Page Hits = " << hits << "\n";
}


// Main Function
int main() {
    int pages[MAX];
    int n, capacity;

    cout << "Enter number of page references: ";
    cin >> n;

    if (n <= 0 || n > MAX) {
        cout << "Invalid number of page references.\n";
        return 1;
    }

    cout << "Enter page reference sequence:\n";

    for (int i = 0; i < n; i++) {
        cin >> pages[i];

        if (pages[i] < 0) {
            cout << "Page numbers must be non-negative.\n";
            return 1;
        }
    }

    cout << "Enter number of frames: ";
    cin >> capacity;

    if (capacity <= 0 || capacity > MAX) {
        cout << "Invalid number of frames.\n";
        return 1;
    }

    FIFO(pages, n, capacity);
    LRU(pages, n, capacity);
    Optimal(pages, n, capacity);

    cout << "\n========== PERFORMANCE COMPARISON ==========\n";

    return 0;
}
