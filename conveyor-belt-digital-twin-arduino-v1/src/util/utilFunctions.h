#ifndef UTILFUNCTIONS_H
#define UTILFUNCTIONS_H

//typedef void (*EventHandler)(void*);

struct utilFunctions
{
    static void fireOnce(char (*function)(), bool& flag){
        if(flag){
            function();
            flag = false;
        }else{
            return;
        }
    }

    static void fireOnce(void (*function)(), bool& flag){
        if(flag){
            function();
            flag = false;
        }else{
            return;
        }
        
    }

    static void pop(bool &flag){
        flag = !flag;
    }
} util;


#endif
