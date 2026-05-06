#include <stdlib.h>
#include <time.h>
#include "task.h"

void yzm_task_create(YZM_TASK* ptask, YZM_TASK_CONTENT* content, void* data)
{
    ptask->content = content;
    ptask->status = 0x80;
    ptask-> data = data;
}

char yzm_task_next(YZM_TASK* ptask)
{
    if(ptask->status)
        return ptask->status = (*ptask->content)(ptask->data);
    return ptask->status;
}

void yzm_task_wait_one(YZM_TASK* ptask, struct timespec* w_time)
{
    while(ptask->status){
        ptask->status = (*ptask->content)(ptask->data);
        nanosleep(w_time, w_time);
    }
}

void yzm_task_wait_all(YZM_TASK* ptasks, unsigned int N, struct timespec* w_time)
{
    int tag;
    do{
        tag = 0;
        for(unsigned int i = 0; i < N; i++)
        // if ptasks[i]->status is 0, && is shortened and tag will not change
            tag |= (ptasks[i].status && (ptasks[i].status = (*(ptasks[i].content))(ptasks[i].data)));
    } while (tag || nanosleep(w_time, w_time));
}