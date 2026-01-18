#ifndef TASK_H
#define TASK_H
#include <stdint.h>
#define MAX_TASKS 64
typedef enum {
    TASK_RUNNING,
    TASK_READY,
    TASK_BLOCKED
} task_state_t;
typedef struct context {
    uint32_t esp; //stack pointer (show to the top of the current stack)
} context_t;
//just a basic linked list with a pointer to a different task
// tasks are linked togheter via '*next'
typedef struct task {

    int pid;
    task_state_t state;
    context_t ctx;
    unsigned long cpu_time;
    unsigned long time_slice;
    struct task *next;
} task_t;
#endif