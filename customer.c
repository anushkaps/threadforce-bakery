#include "bakery.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

extern pthread_mutex_t shop_lock, sofa_lock, register_lock, active_lock, queue_lock;
extern int customers_in_shop, customers_on_sofa, active_customers, all_arrived;

// Queues
extern Customer *standing_queue_head, *standing_queue_tail;
extern Customer *sofa_queue_head, *sofa_queue_tail;
extern Customer *baking_queue_head, *baking_queue_tail;
extern Customer *payment_queue_head, *payment_queue_tail;

void *customer_routine(void *arg) {
    Customer *me = (Customer *)arg;

    pthread_mutex_lock(&active_lock);
    active_customers++;
    pthread_mutex_unlock(&active_lock);

    // Wait until arrival
    while (get_time() < me->arrival_time)
        usleep(50000);

    // Enter shop
    pthread_mutex_lock(&shop_lock);
    if (customers_in_shop >= MAX_CAPACITY) {
        pthread_mutex_unlock(&shop_lock);
        pthread_mutex_lock(&active_lock);
        active_customers--;
        pthread_mutex_unlock(&active_lock);
        return NULL;
    }
    customers_in_shop++;
    pthread_mutex_unlock(&shop_lock);

    safe_print("%d Customer %d enters\n", get_time(), me->id);
    sleep(1);

    // Try to sit on sofa or wait
    pthread_mutex_lock(&sofa_lock);
    if (customers_on_sofa < SOFA_CAPACITY) {
        customers_on_sofa++;
        pthread_mutex_lock(&queue_lock);
        enqueue(&sofa_queue_head, &sofa_queue_tail, me);
        pthread_mutex_unlock(&queue_lock);
        pthread_mutex_unlock(&sofa_lock);
        safe_print("%d Customer %d sits\n", get_time(), me->id);
    } else {
        pthread_mutex_lock(&queue_lock);
        enqueue(&standing_queue_head, &standing_queue_tail, me);
        pthread_mutex_unlock(&queue_lock);
        pthread_mutex_unlock(&sofa_lock);

        while (1) {
            usleep(50000);
            pthread_mutex_lock(&sofa_lock);
            if (customers_on_sofa < SOFA_CAPACITY) {
                pthread_mutex_lock(&queue_lock);
                if (standing_queue_head == me) {
                    dequeue(&standing_queue_head, &standing_queue_tail);
                    customers_on_sofa++;
                    enqueue(&sofa_queue_head, &sofa_queue_tail, me);
                    pthread_mutex_unlock(&queue_lock);
                    pthread_mutex_unlock(&sofa_lock);
                    safe_print("%d Customer %d sits\n", get_time(), me->id);
                    break;
                }
                pthread_mutex_unlock(&queue_lock);
            }
            pthread_mutex_unlock(&sofa_lock);
        }
    }

    sleep(1);

    // Request cake
    pthread_mutex_lock(&queue_lock);
    Customer *prev = NULL, *curr = sofa_queue_head;
    while (curr && curr != me) { prev = curr; curr = curr->next; }
    if (curr == me) {
        if (prev) prev->next = me->next;
        else sofa_queue_head = me->next;
        if (sofa_queue_tail == me) sofa_queue_tail = prev;
    }
    enqueue(&baking_queue_head, &baking_queue_tail, me);
    pthread_mutex_unlock(&queue_lock);

    safe_print("%d Customer %d requests cake\n", get_time(), me->id);
    sem_wait(&me->cake_ready);

    sleep(1);

    // Pay
    safe_print("%d Customer %d pays\n", get_time(), me->id);
    pthread_mutex_lock(&queue_lock);
    enqueue(&payment_queue_head, &payment_queue_tail, me);
    pthread_mutex_unlock(&queue_lock);

    sem_wait(&me->payment_done);
    sleep(1);

    pthread_mutex_lock(&sofa_lock);
    customers_on_sofa--;
    pthread_mutex_unlock(&sofa_lock);
    safe_print("%d Customer %d leaves\n", get_time(), me->id);

    pthread_mutex_lock(&shop_lock);
    customers_in_shop--;
    pthread_mutex_unlock(&shop_lock);

    pthread_mutex_lock(&active_lock);
    active_customers--;
    pthread_mutex_unlock(&active_lock);

    return NULL;
}
