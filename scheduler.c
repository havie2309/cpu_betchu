#include "scheduler.h"
#include <pthread.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <stdio.h>

#define NUM_WORKER 4
#define MAX_SIMULATIONS 100

static atomic_bool stop = false;
static pthread_t threads[NUM_WORKER];


void start_simulation() {
    atomic_store(&stop, false);
    for (int i=0; i<NUM_WORKER; i++) {
        pthread_t id;
        // NEED TO ADD ARGUMENTS FOR WORKER
        if (pthread_create(&id, NULL, worker, NULL) != 0) {
            perror("pthread_create");
            return;
        }
        threads[i] = id;
    }
}


void end_simulation() {
    atomic_store(&stop, true);
    for (int i = 0; i < NUM_WORKER; i++) {
        pthread_join(threads[i], NULL);     
    }

}