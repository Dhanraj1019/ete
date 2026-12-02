
#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long physicalMemory, base;
    int pdiBits, ptiBits, offsetBits;

    cout << "Enter physical memory size (bytes): ";
    cin >> physicalMemory;

    cout << "Enter physical memory base address: ";
    cin >> base;

    cout << "Enter number of PDI bits: ";
    cin >> pdiBits;

    cout << "Enter number of PTI bits: ";
    cin >> ptiBits;

    cout << "Enter number of Offset bits: ";
    cin >> offsetBits;

    if (physicalMemory <= 0 || base < 0 ||
        pdiBits <= 0 || ptiBits <= 0 || offsetBits <= 0 ||
        pdiBits + ptiBits + offsetBits > 30) {
        cout << "Invalid input configuration.\n";
        return 0;
    }

    long long pageSize = 1LL << offsetBits;

    if (physicalMemory % pageSize != 0) {
        cout << "Physical memory must be a multiple of page size.\n";
        return 0;
    }

    long long frames = physicalMemory / pageSize;

    long long directoryEntries = 1LL << pdiBits;
    long long tableEntries = 1LL << ptiBits;

    long long virtualPages = directoryEntries * tableEntries;

    const int ENTRY_SIZE = 4;

    long long directorySize = directoryEntries * ENTRY_SIZE;
    long long pageTableSize = tableEntries * ENTRY_SIZE;
    long long totalPageTableSize =
        directoryEntries * pageTableSize;

    cout << "\n========== CALCULATIONS ==========\n";

    cout << "Page Size = " << pageSize << " bytes\n";
    cout << "Number of Frames = " << frames << "\n";
    cout << "Number of Virtual Pages = " << virtualPages << "\n";

    cout << "Page Directory Entries = "
         << directoryEntries << "\n";

    cout << "Entries in Each Page Table = "
         << tableEntries << "\n";

    cout << "Page Directory Size = "
         << directorySize << " bytes\n";

    cout << "Size of Each Page Table = "
         << pageTableSize << " bytes\n";

    cout << "Total Size of All Page Tables = "
         << totalPageTableSize << " bytes\n";

    // -1 means that the virtual page is not present.
    vector<vector<long long>> pageTables(
        directoryEntries,
        vector<long long>(tableEntries, -1)
    );

    // Page directory presence bits.
    vector<int> directoryPresence(directoryEntries, 0);

    // Frame table prevents assigning the same frame twice.
    vector<long long> frameTable(frames, -1);

    cout << "\nEnter frame number for each virtual page.\n";
    cout << "Enter -1 if the page is not present.\n";

    for (long long pdi = 0; pdi < directoryEntries; pdi++) {
        for (long long pti = 0; pti < tableEntries; pti++) {

            long long frame;

            cout << "PDI " << pdi << ", PTI " << pti << ": ";
            cin >> frame;

            if (frame == -1) {
                continue;
            }

            if (frame < 0 || frame >= frames) {
                cout << "Invalid frame number. Enter again.\n";
                pti--;
                continue;
            }

            if (frameTable[frame] != -1) {
                cout << "Frame already occupied. Enter again.\n";
                pti--;
                continue;
            }

            pageTables[pdi][pti] = frame;
            frameTable[frame] = pdi * tableEntries + pti;

            directoryPresence[pdi] = 1;
        }
    }

    // Display Page Directory.
    cout << "\n========== PAGE DIRECTORY ==========\n";
    cout << "PDI\tPage Table Present Bit\n";

    for (long long i = 0; i < directoryEntries; i++) {
        cout << i << "\t"
             << directoryPresence[i] << "\n";
    }

    // Display Page Tables.
    cout << "\n========== PAGE TABLES ==========\n";

    for (long long pdi = 0; pdi < directoryEntries; pdi++) {

        cout << "\nPage Table for PDI " << pdi << "\n";
        cout << "PTI\tFrame Number\tPresence Bit\n";

        for (long long pti = 0; pti < tableEntries; pti++) {

            cout << pti << "\t";

            if (pageTables[pdi][pti] == -1) {
                cout << "-\t\t0\n";
            } else {
                cout << pageTables[pdi][pti] << "\t\t1\n";
            }
        }
    }

    // Address translation.
    unsigned long long logicalAddress;

    cout << "\nEnter logical address: ";
    cin >> logicalAddress;

    unsigned long long virtualAddressLimit =
        1ULL << (pdiBits + ptiBits + offsetBits);

    if (logicalAddress >= virtualAddressLimit) {
        cout << "Invalid logical address.\n";
        return 0;
    }

    unsigned long long offsetMask =
        (1ULL << offsetBits) - 1;

    unsigned long long ptiMask =
        (1ULL << ptiBits) - 1;

    unsigned long long offset =
        logicalAddress & offsetMask;

    unsigned long long pti =
        (logicalAddress >> offsetBits) & ptiMask;

    unsigned long long pdi =
        logicalAddress >> (offsetBits + ptiBits);

    cout << "\n========== ADDRESS TRANSLATION ==========\n";

    cout << "Logical Address = " << logicalAddress << "\n";
    cout << "PDI = " << pdi << "\n";
    cout << "PTI = " << pti << "\n";
    cout << "Offset = " << offset << "\n";

    if (directoryPresence[pdi] == 0 ||
        pageTables[pdi][pti] == -1) {

        cout << "Page Fault\n";

    } else {

        long long frameNumber = pageTables[pdi][pti];

        long long physicalAddress =
            base + frameNumber * pageSize + offset;

        cout << "Frame Number = " << frameNumber << "\n";
        cout << "Physical Address = "
             << physicalAddress << "\n";
    }

    return 0;
}
