#ifndef TASK_H
#define TASK_H

#include "util/pt.h"

//typedef char (*pt_task_fn)(struct pt *pt);
typedef PT_THREAD((*pt_task_func)(struct pt *pt));

struct thread_task {
    pt _pt;
    pt_task_func task_func;
    bool is_active = false;
};


#endif