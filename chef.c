#include "bakery.h"
#include <stdio.h>
#include <unistd.h>

extern int all_arrived, active_customers;
extern pthread_mutex_t queue_lock, active_lock, register_lock;
extern sem_t ovens_available, chefs_available;
extern Customer *baking_queue_head, *baking_queue_tail;
extern Customer *payment_queue_head, *payment_queue_tail;

void *chef_routine(void *arg) {
    int chef_id = *(int *)arg;

    while (1) {
        pthread_mutex_lock(&active_lock);
        int active = active_customers;
        pthread_mutex_unlock(&active_lock);
        if (all_arrived && active == 0) break;

        // Priority 1: Payment
        Customer *paying = NULL;
        pthread_mutex_lock(&queue_lock);
        if (payment_queue_head != NULL)
            paying = dequeue(&payment_queue_head, &payment_queue_tail);
        pthread_mutex_unlock(&queue_lock);

        if (paying) {
            pthread_mutex_lock(&register_lock);
            safe_print("%d Chef %d accepts payment for Customer %d\n", get_time(), chef_id, paying->id);
            sleep(2);
            sem_post(&paying->payment_done);
            pthread_mutex_unlock(&register_lock);
            continue;
        }

        // Priority 2: Baking
        Customer *to_bake = NULL;
        pthread_mutex_lock(&queue_lock);
        if (baking_queue_head != NULL)
            to_bake = baking_queue_head;
        pthread_mutex_unlock(&queue_lock);

        if (to_bake) {
            if (sem_trywait(&chefs_available) == 0) {
                if (sem_trywait(&ovens_available) == 0) {
                    pthread_mutex_lock(&queue_lock);
                    if (baking_queue_head == to_bake) {
                        dequeue(&baking_queue_head, &baking_queue_tail);
                        pthread_mutex_unlock(&queue_lock);

                        safe_print("%d Chef %d bakes for Customer %d\n", get_time(), chef_id, to_bake->id);
                        sleep(2);
                        sem_post(&to_bake->cake_ready);

                        sem_post(&ovens_available);
                        sem_post(&chefs_available);
                    } else {
                        pthread_mutex_unlock(&queue_lock);
                        sem_post(&ovens_available);
                        sem_post(&chefs_available);
                    }
                } else sem_post(&chefs_available);
            }
        } else usleep(50000);
    }
    return NULL;
}
