#ifndef SCHEDULER_H
#define SCHEDULER_H
#include "task.h"

void scheduler_add(task_t *task);
void scheduler_init(void);
task_t *scheduler_pick_next(void);
void scheduler_tick(void);
#endif