#include "bakery.h"
#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>

// Queue helpers
void enqueue(Customer **head, Customer **tail, Customer *c) {
    c->next = NULL;
    if (*tail == NULL)
        *head = *tail = c;
    else {
        (*tail)->next = c;
        *tail = c;
    }
}

Customer *dequeue(Customer **head, Customer **tail) {
    if (*head == NULL) return NULL;
    Customer *c = *head;
    *head = c->next;
    if (*head == NULL) *tail = NULL;
    return c;
}

// Logging (thread-safe)
pthread_mutex_t print_lock = PTHREAD_MUTEX_INITIALIZER;
void safe_print(const char *format, ...) {
    pthread_mutex_lock(&print_lock);
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    fflush(stdout);
    pthread_mutex_unlock(&print_lock);
}

// Time helper
pthread_mutex_t time_lock = PTHREAD_MUTEX_INITIALIZER;
int simulation_time = 0;
int get_time() {
    pthread_mutex_lock(&time_lock);
    int t = simulation_time;
    pthread_mutex_unlock(&time_lock);
    return t;
}
