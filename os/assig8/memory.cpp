
#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Process {
    int id, arrival, size, duration;
    bool allocated = false;
};

struct Block {
    int start, size, pid, finish;
};

enum Strategy {
    FIRST, BEST, WORST
};

// Merge adjacent free partitions
void mergeMemory(vector<Block>& mem) {

    for (int i = 0; i < (int)mem.size() - 1;) {

        if (mem[i].pid == -1 &&
            mem[i + 1].pid == -1) {

            mem[i].size += mem[i + 1].size;
            mem.erase(mem.begin() + i + 1);

        } else {
            i++;
        }
    }
}

// Release completed processes
void releaseMemory(vector<Block>& mem, int time) {

    for (auto& b : mem) {

        if (b.pid != -1 && b.finish <= time) {

            cout << "Time " << time
                 << ": P" << b.pid
                 << " released memory\n";

            b.pid = -1;
            b.finish = 0;
        }
    }

    mergeMemory(mem);
}

// Check whether any process is still using memory
bool hasActive(const vector<Block>& mem) {

    for (auto b : mem) {
        if (b.pid != -1)
            return true;
    }

    return false;
}

// Find suitable free partition
int findBlock(vector<Block>& mem, int size, Strategy s) {

    int index = -1;

    for (int i = 0; i < (int)mem.size(); i++) {

        if (mem[i].pid == -1 && mem[i].size >= size) {

            if (s == FIRST)
                return i;

            if (index == -1)
                index = i;

            else if (s == BEST &&
                     mem[i].size < mem[index].size)
                index = i;

            else if (s == WORST &&
                     mem[i].size > mem[index].size)
                index = i;
        }
    }

    return index;
}

// Allocate memory to process
bool allocate(vector<Block>& mem, Process& p,
              int time, Strategy s) {

    int i = findBlock(mem, p.size, s);

    if (i == -1)
        return false;

    Block old = mem[i];

    // Allocate requested memory
    mem[i] = {
        old.start,
        p.size,
        p.id,
        time + p.duration
    };

    // Split remaining free partition
    if (old.size > p.size) {

        Block remaining = {
            old.start + p.size,
            old.size - p.size,
            -1,
            0
        };

        mem.insert(mem.begin() + i + 1, remaining);
    }

    p.allocated = true;

    cout << "Time " << time
         << ": P" << p.id
         << " allocated " << p.size
         << " KB, release at "
         << time + p.duration << "\n";

    return true;
}

// Allocate waiting processes in FIFO order
void processQueue(vector<Block>& mem,
                  vector<Process>& p,
                  queue<int>& waiting,
                  int time, Strategy s) {

    while (!waiting.empty()) {

        int i = waiting.front();

        if (!allocate(mem, p[i], time, s))
            break;

        waiting.pop();
    }
}

// Display memory partitions
void displayMemory(vector<Block>& mem) {

    cout << "\nMemory Status:\n";

    for (auto b : mem) {

        cout << "[" << b.start
             << "-" << b.start + b.size - 1
             << "] ";

        if (b.pid == -1)
            cout << "FREE";
        else
            cout << "P" << b.pid;

        cout << " (" << b.size << " KB)\n";
    }
}

// Calculate statistics
void statistics(vector<Block>& mem,
                vector<Process>& p,
                int considered, int total) {

    int success = 0;
    int freeMemory = 0;
    int largestFree = 0;

    for (int i = 0; i < considered; i++) {

        if (p[i].allocated)
            success++;
    }

    for (auto b : mem) {

        if (b.pid == -1) {

            freeMemory += b.size;

            largestFree = max(largestFree, b.size);
        }
    }

    double successPercent =
        100.0 * success / considered;

    double external =
        100.0 * (freeMemory - largestFree) / total;

    // Exact-size allocation gives zero internal fragmentation
    double internal = 0.0;

    cout << fixed << setprecision(2);

    cout << "\n========== STATISTICS ==========\n";

    cout << "Requests considered: "
         << considered << "\n";

    cout << "Successful requests: "
         << success << "\n";

    cout << "Success Percentage: "
         << successPercent << "%\n";

    cout << "External Fragmentation: "
         << external << "%\n";

    cout << "Internal Fragmentation: "
         << internal << "%\n";

    cout << "================================\n";

    displayMemory(mem);
}

// Run one allocation strategy
void simulate(vector<Process> p, int total, Strategy s) {

    string name =
        (s == FIRST) ? "FIRST FIT" :
        (s == BEST) ? "BEST FIT" : "WORST FIT";

    cout << "\n\n========== " << name
         << " ==========\n";

    // Initially all memory is free
    vector<Block> mem = {
        {0, total, -1, 0}
    };

    queue<int> waiting;

    int n = p.size();
    int next = 0;
    int time = 0;

    while (next < n || !waiting.empty() ||
           hasActive(mem)) {

        int nextTime = -1;

        // Find next arrival
        if (next < n)
            nextTime = p[next].arrival;

        // Find next memory release
        for (auto b : mem) {

            if (b.pid != -1 &&
                (nextTime == -1 || b.finish < nextTime)) {

                nextTime = b.finish;
            }
        }

        if (nextTime == -1)
            break;

        time = nextTime;

        // Release completed memory first
        releaseMemory(mem, time);

        // Add all arrived requests to FIFO queue
        while (next < n && p[next].arrival <= time) {

            int index = next;
            next++;

            cout << "Time " << time
                 << ": P" << p[index].id
                 << " arrived\n";

            if (p[index].size > total) {

                cout << "P" << p[index].id
                     << " rejected: request exceeds total memory\n";

            } else {

                waiting.push(index);
            }
        }

        // Try allocating waiting requests
        processQueue(mem, p, waiting, time, s);

        // Statistics after every 10 arrivals
        if (next > 0 && next % 10 == 0) {

            statistics(mem, p, next, total);

            // Prevent duplicate reports at same time
            // when the next event is a release
            // (handled by checkpoint below)
        }
    }

    // Final statistics
    cout << "\nFINAL STATISTICS\n";

    statistics(mem, p, n, total);

    int success = 0;

    for (auto x : p) {
        if (x.allocated)
            success++;
    }

    cout << "\nFinal successful allocations: "
         << success << "/" << n << "\n";
}

int main() {

    ifstream fin("alloc.dat");

    if (!fin) {
        cout << "Cannot open alloc.dat\n";
        return 1;
    }

    int total;

    fin >> total;

    if (!fin || total <= 0) {
        cout << "Invalid memory size\n";
        return 1;
    }

    vector<Process> p;

    int id, arrival, size, duration;

    while (fin >> id >> arrival >> size) {

        if (id == -1)
            break;

        if (!(fin >> duration) ||
            arrival < 0 || size <= 0 || duration <= 0) {

            cout << "Invalid process data\n";
            return 1;
        }

        p.push_back({
            id, arrival, size, duration, false
        });
    }

    fin.close();

    if (p.empty()) {
        cout << "No process requests found\n";
        return 1;
    }

    // Sort according to arrival time
    // Preserve original order for equal arrival times
    stable_sort(p.begin(), p.end(),
        [](const Process& a, const Process& b) {
            return a.arrival < b.arrival;
        });

    cout << "Memory Size: " << total << " KB\n";
    cout << "Total Requests: " << p.size() << "\n";

    // Run all strategies independently
    simulate(p, total, FIRST);
    simulate(p, total, BEST);
    simulate(p, total, WORST);

    return 0;
}
