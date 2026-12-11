#ifndef TASKTABLE_H
#define TASKTABLE_H 

#include "util/pt.h"
#include "util/components.h"

typedef void (*TaskPointer)(void*);
typedef struct Task {
    struct pt pt;
    TaskPointer task;
    char *thread;
};



class taskTable
{
private:
    Task _tasks[10];
    
public:
    void addTask(){
        
    }

    taskTable();
    ~taskTable();
};

taskTable::taskTable()
{
}

taskTable::~taskTable()
{
}


#endif