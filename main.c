#include "bakery.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Globals
int customers_in_shop = 0;
int customers_on_sofa = 0;
int all_arrived = 0;
int active_customers = 0;

// Locks
pthread_mutex_t shop_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t sofa_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t register_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t active_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t queue_lock = PTHREAD_MUTEX_INITIALIZER;

// Semaphores
sem_t ovens_available;
sem_t chefs_available;

// Queues
Customer *standing_queue_head = NULL, *standing_queue_tail = NULL;
Customer *sofa_queue_head = NULL, *sofa_queue_tail = NULL;
Customer *baking_queue_head = NULL, *baking_queue_tail = NULL;
Customer *payment_queue_head = NULL, *payment_queue_tail = NULL;

void *time_keeper(void *arg) {
    (void)arg;
    while (1) {
        sleep(1);
        extern int simulation_time;
        pthread_mutex_lock(&time_lock);
        simulation_time++;
        pthread_mutex_unlock(&time_lock);

        pthread_mutex_lock(&active_lock);
        if (all_arrived && active_customers == 0) {
            pthread_mutex_unlock(&active_lock);
            break;
        }
        pthread_mutex_unlock(&active_lock);
    }
    return NULL;
}

int main() {
    sem_init(&ovens_available, 0, NUM_OVENS);
    sem_init(&chefs_available, 0, NUM_CHEFS);

    pthread_t chefs[NUM_CHEFS], timer;
    int chef_ids[NUM_CHEFS];

    for (int i = 0; i < NUM_CHEFS; i++) {
        chef_ids[i] = i + 1;
        pthread_create(&chefs[i], NULL, chef_routine, &chef_ids[i]);
    }

    pthread_create(&timer, NULL, time_keeper, NULL);

    char line[256];
    pthread_t cust_threads[MAX_CAPACITY * 10];
    Customer *customers[MAX_CAPACITY * 10];
    int count = 0;

    while (fgets(line, sizeof(line), stdin)) {
        if (strstr(line, "EOF") || strstr(line, "<EOF>")) break;

        int time, id;
        char type[20];
        if (sscanf(line, "%d %s %d", &time, type, &id) == 3) {
            Customer *c = malloc(sizeof(Customer));
            c->id = id;
            c->arrival_time = time;
            sem_init(&c->cake_ready, 0, 0);
            sem_init(&c->payment_done, 0, 0);
            customers[count] = c;
            pthread_create(&cust_threads[count], NULL, customer_routine, c);
            count++;
        }
    }

    all_arrived = 1;
    for (int i = 0; i < count; i++) pthread_join(cust_threads[i], NULL);
    pthread_join(timer, NULL);
    for (int i = 0; i < NUM_CHEFS; i++) pthread_cancel(chefs[i]);
    for (int i = 0; i < count; i++) free(customers[i]);
    return 0;
}
