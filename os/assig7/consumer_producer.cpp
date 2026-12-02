
#include <iostream>
#include <thread>
#include <semaphore.h>
#include <vector>
#include <cstdlib>
#include <algorithm>

using namespace std;

vector<int> buffer;
int size;
int in = 0, out = 0;

sem_t emptySlots, fullSlots, mutexSem;

void producer() {
    for (int item = 1; item <= 10; item++) {

        sem_wait(&emptySlots);
        sem_wait(&mutexSem);

        buffer[in] = item;
        cout << "Producer: " << item << " produced" << endl;

        in = (in + 1) % size;

        sem_post(&mutexSem);
        sem_post(&fullSlots);
    }
}

void consumer() {
    for (int i = 1; i <= 10; i++) {

        sem_wait(&fullSlots);
        sem_wait(&mutexSem);

        int item = buffer[out];

        cout << "Consumer: " << item << " consumed" << endl;

        out = (out + 1) % size;

        sem_post(&mutexSem);
        sem_post(&emptySlots);
    }
}

int main(int argc, char* argv[]) {

    if (argc != 2) {
        cout << "Usage: " << argv[0] << " <buffer_size>" << endl;
        return 1;
    }

    size = atoi(argv[1]);

    if (size <= 0) {
        cout << "Buffer size must be positive." << endl;
        return 1;
    }

    buffer.resize(size);

    sem_init(&emptySlots, 0, size);
    sem_init(&fullSlots, 0, 0);
    sem_init(&mutexSem, 0, 1);

    thread p(producer);
    thread c(consumer);

    p.join();
    c.join();

    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    sem_destroy(&mutexSem);

    return 0;
}


// for run -> g++ pc_threads.cpp -o pc_threads -pthread