#include "scheduler.h"
#include "context_switch.h"
#define DEFAULT_TIME_SLICE 5
static task_t *runqueue_head = 0;
static task_t *runqueue_tail = 0;
static task_t *current_task = 0;


void scheduler_add(task_t *task) {
task->state = TASK_READY;
task->time_slice = DEFAULT_TIME_SLICE;
task->next = 0;
// !runqueue_head is the same as runqueue_head == NULL
if (!runqueue_head) {
    // this checks if the list of tasks is empty 
    
    runqueue_head =  runqueue_tail = task; 

}else {
    //if the list of tasks is not empty, the last task points to a new one

    runqueue_tail->next = task;
    runqueue_tail = task;
}
}
task_t *scheduler_pick_next(void) {
    //this takes the first task from the runqueue and stores it in var next
     task_t *next = runqueue_head;
     //this just checks if the queue is empty
     if (!next)
     //quits 
        return 0;
    //if it is not empty it takes the first task and sets it for executing first
    runqueue_head = next->next;
    // This sets the last task to not point to another task
    if (!runqueue_head)
        runqueue_tail = 0;
    
    next->next = 0;
    next->state = TASK_RUNNING;
    //return the selected task and makes it current_task
    return next;
    //it functions as shown below
    //before scheduler_pick_next
    //runqueue_head -> Task1 -> Task2 -> Task3 -> NULL
    //runqueue_tail -> Task3
    //current_task -> whatever
    //after 
    //runqueue_head -> Task2 -> Task3 -> NULL
    //runqueue_tail -> Task3
    //current_task -> Task1 (RUNNING)

}
void scheduler_tick(void) {
    //if there is not any current tasks it calls scheduler_pick_next()
    if (!current_task) {
        // it stores the task in the  current_task var
        current_task = scheduler_pick_next();
        return;
    }
    //this adds cpu_time of executing 
    current_task->cpu_time++;
    //this lowers dedicated time
    current_task->time_slice--;
    // when it turns 0 it puts it on the end of the queue
    if (current_task->time_slice == 0) {
    
        current_task->state = TASK_READY;
        scheduler_add(current_task);
        task_t *next_task = scheduler_pick_next();
        if (next_task) {
            // Calls the ASM context switch
            context_switch(&current_task->ctx, &next_task->ctx );

            //this picks a new current task 
        current_task = scheduler_pick_next();
    }
    }

}
