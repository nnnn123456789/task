#include <time.h>

typedef char (YZM_TASK_CONTENT)(void*); // return 0 for end, otherwise the task will ongoing

typedef struct YZM_TASK {
    YZM_TASK_CONTENT* content;
    char status;
    void* data;  
} YZM_TASK;

void yzm_task_create(YZM_TASK* ptask, YZM_TASK_CONTENT* content, void* data);
void yzm_task_wait_one(YZM_TASK* ptask, struct timespec* w_time);
void yzm_task_wait_all(YZM_TASK* ptasks, unsigned int N, struct timespec* w_time);