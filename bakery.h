#ifndef BAKERY_H
#define BAKERY_H

#include <pthread.h>
#include <semaphore.h>

// Constants
#define MAX_CAPACITY 25
#define SOFA_CAPACITY 4
#define NUM_CHEFS 4
#define NUM_OVENS 4

// Global state
extern int customers_in_shop;
extern int customers_on_sofa;
extern int simulation_time;
extern int all_arrived;
extern int active_customers;

// Mutexes
extern pthread_mutex_t shop_lock;
extern pthread_mutex_t sofa_lock;
extern pthread_mutex_t register_lock;
extern pthread_mutex_t time_lock;
extern pthread_mutex_t print_lock;
extern pthread_mutex_t active_lock;
extern pthread_mutex_t queue_lock;

// Semaphores
extern sem_t ovens_available;
extern sem_t chefs_available;

// Customer struct
typedef struct Customer {
    int id;
    int arrival_time;
    sem_t cake_ready;
    sem_t payment_done;
    int chef_id;
    struct Customer *next;
} Customer;

// Queues
extern Customer *standing_queue_head, *standing_queue_tail;
extern Customer *sofa_queue_head, *sofa_queue_tail;
extern Customer *baking_queue_head, *baking_queue_tail;
extern Customer *payment_queue_head, *payment_queue_tail;

// Common functions
void enqueue(Customer **head, Customer **tail, Customer *c);
Customer *dequeue(Customer **head, Customer **tail);
void safe_print(const char *format, ...);
int get_time(void);

// Threads
void *customer_routine(void *arg);
void *chef_routine(void *arg);
void *time_keeper(void *arg);

#endif
