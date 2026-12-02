
#include <iostream>
using namespace std;

const int P = 3;
const int R = 4;

// Function to check whether system is safe
bool isSafe(int available[], int allocation[P][R],
            int need[P][R]) {

    int work[R];
    bool finish[P] = {false};
    int safeSeq[P];
    int count = 0;

    for (int i = 0; i < R; i++)
        work[i] = available[i];

    while (count < P) {

        bool found = false;

        for (int i = 0; i < P; i++) {

            if (!finish[i]) {

                int j;

                for (j = 0; j < R; j++) {
                    if (need[i][j] > work[j])
                        break;
                }

                if (j == R) {

                    for (int k = 0; k < R; k++)
                        work[k] += allocation[i][k];

                    safeSeq[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }

        if (!found)
            break;
    }

    if (count == P) {

        cout << "System is in SAFE state.\n";
        cout << "Safe sequence: ";

        for (int i = 0; i < P; i++)
            cout << "P" << safeSeq[i] << " ";

        cout << endl;
        return true;
    }

    cout << "System is in UNSAFE state.\n";
    cout << "No safe sequence exists.\n";

    return false;
}

// Function to handle resource request
void requestResources(int process, int request[],
                      int available[],
                      int allocation[P][R],
                      int need[P][R]) {

    cout << "\nResource request from P"
         << process << endl;

    // Check request <= Need
    for (int i = 0; i < R; i++) {

        if (request[i] > need[process][i]) {
            cout << "Request exceeds maximum claim.\n";
            return;
        }
    }

    // Check request <= Available
    for (int i = 0; i < R; i++) {

        if (request[i] > available[i]) {
            cout << "Resources unavailable. Process must wait.\n";
            return;
        }
    }

    // Temporarily allocate resources
    for (int i = 0; i < R; i++) {
        available[i] -= request[i];
        allocation[process][i] += request[i];
        need[process][i] -= request[i];
    }

    // Check safety
    if (isSafe(available, allocation, need)) {

        cout << "Request GRANTED.\n";

    } else {

        // Rollback if unsafe
        for (int i = 0; i < R; i++) {
            available[i] += request[i];
            allocation[process][i] -= request[i];
            need[process][i] += request[i];
        }

        cout << "Request DENIED. System becomes unsafe.\n";
    }
}

int main() {

    // CASE 1: SAFE STATE

    int available[R] = {3, 3, 2, 2};

    int allocation[P][R] = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {1, 1, 1, 0}
    };

    int maxNeed[P][R] = {
        {2, 1, 1, 1},
        {1, 2, 1, 1},
        {3, 2, 2, 1}
    };

    int need[P][R];

    // Calculate Need = MAX - Allocation
    for (int i = 0; i < P; i++) {
        for (int j = 0; j < R; j++) {
            need[i][j] =
                maxNeed[i][j] - allocation[i][j];
        }
    }

    cout << "BANKER'S ALGORITHM\n";

    cout << "\nCASE 1: SAFE STATE\n";
    isSafe(available, allocation, need);

    // CASE 2: UNSAFE STATE

    cout << "\nCASE 2: UNSAFE STATE\n";

    int unsafeAvailable[R] = {0, 0, 0, 0};

    int unsafeAllocation[P][R] = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0}
    };

    int unsafeNeed[P][R] = {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 1}
    };

    isSafe(unsafeAvailable, unsafeAllocation, unsafeNeed);

    // CASE 3: RESOURCE REQUEST

    cout << "\nCASE 3: RESOURCE REQUEST\n";

    int request[R] = {1, 0, 0, 0};

    requestResources(1, request, available,
                     allocation, need);

    return 0;
}
