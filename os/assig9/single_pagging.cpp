
#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long physicalMemory, logicalMemory, pageSize, base;

    cout << "Enter physical memory size (bytes): ";
    cin >> physicalMemory;

    cout << "Enter logical memory size (bytes): ";
    cin >> logicalMemory;

    cout << "Enter page size (bytes): ";
    cin >> pageSize;

    cout << "Enter physical memory base address: ";
    cin >> base;

    if (physicalMemory <= 0 || logicalMemory <= 0 ||
        pageSize <= 0 || physicalMemory % pageSize != 0 ||
        logicalMemory % pageSize != 0 || base < 0) {
        cout << "Invalid memory configuration.\n";
        return 0;
    }

    long long frames = physicalMemory / pageSize;
    long long pages = logicalMemory / pageSize;

    cout << "\nNumber of Frames = " << frames;
    cout << "\nNumber of Pages = " << pages << "\n";

    vector<long long> pageTable(pages, -1);
    vector<long long> frameTable(frames, -1);

    cout << "\nEnter frame number for each page (-1 if absent):\n";

    for (long long i = 0; i < pages; i++) {
        long long frame;

        cout << "Page " << i << ": ";
        cin >> frame;

        if (frame == -1) {
            continue;
        }

        if (frame < 0 || frame >= frames) {
            cout << "Invalid frame number. Enter again.\n";
            i--;
            continue;
        }

        if (frameTable[frame] != -1) {
            cout << "Frame already occupied. Enter another frame.\n";
            i--;
            continue;
        }

        pageTable[i] = frame;
        frameTable[frame] = i;
    }

    cout << "\n========== PAGE TABLE ==========\n";
    cout << "Page Address\tFrame Number\tPresence Bit\n";

    for (long long i = 0; i < pages; i++) {
        cout << i * pageSize << "\t\t";

        if (pageTable[i] == -1) {
            cout << "-\t\t0\n";
        } else {
            cout << pageTable[i] << "\t\t1\n";
        }
    }

    cout << "\n========== FRAME TABLE ==========\n";
    cout << "Frame Address\tPage Number\n";

    for (long long i = 0; i < frames; i++) {
        cout << base + i * pageSize << "\t";

        if (frameTable[i] == -1)
            cout << "Free\n";
        else
            cout << frameTable[i] << "\n";
    }

    long long logicalAddress;

    cout << "\nEnter logical address: ";
    cin >> logicalAddress;

    if (logicalAddress < 0 || logicalAddress >= logicalMemory) {
        cout << "Invalid logical address.\n";
        return 0;
    }

    long long pageNumber = logicalAddress / pageSize;
    long long offset = logicalAddress % pageSize;

    cout << "\nPage Number = " << pageNumber;
    cout << "\nOffset = " << offset << "\n";

    if (pageTable[pageNumber] == -1) {
        cout << "Page Fault: Page is not present in memory.\n";
    } else {
        long long frameNumber = pageTable[pageNumber];

        long long physicalAddress =
            base + frameNumber * pageSize + offset;

        cout << "Frame Number = " << frameNumber << "\n";
        cout << "Physical Address = " << physicalAddress << "\n";
    }

    return 0;
}
