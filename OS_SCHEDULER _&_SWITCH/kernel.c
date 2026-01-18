#include "scheduler.h"
//creates the tasks (3)
static task_t tasks[3];
void kernel_main(void) {
    //i will work on this later
    scheduler_init();
    
    tasks[0].pid = 1;
    tasks[1].pid = 2;
    tasks[2].pid = 3; 
    scheduler_add(&tasks[0]);
    scheduler_add(&tasks[1]);
    scheduler_add(&tasks[2]);
 
    while (1) {
        //it runs the tasks
        scheduler_tick();
    }
}