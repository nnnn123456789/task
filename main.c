#include <stdio.h>
#include <time.h>
#include <stdint.h>
#include <stdlib.h>

#include "task.h"

typedef struct test_data_t
{
    int index;
    int time_interval;
    struct timespec time_start;
    char status;
} test_data_t;

test_data_t *create_testdata(int index, int total_time)
{
    test_data_t *ret = malloc(sizeof(test_data_t));
    ret->index = index;
    ret->time_interval = total_time;
    clock_gettime(CLOCK_REALTIME, &ret->time_start);
    ret->status = -1;
    return ret;
}
void destroy_testdata(test_data_t *ptestdata)
{
    free(ptestdata);
}

char func(void *pdata)
{
    test_data_t *ptestdata = (test_data_t *)pdata;
    struct timespec curr;
    clock_gettime(CLOCK_REALTIME, &curr);
    if (curr.tv_sec - ptestdata->time_start.tv_sec - (curr.tv_nsec < ptestdata->time_start.tv_nsec) >= ptestdata->time_interval)
    {
        printf("finished #%d, total time %d\n", ptestdata->index, ptestdata->time_interval);
        return ptestdata->status = 0;
    }
    else
    {
        return ptestdata->status = 1;
    }
}

int main()
{
    test_data_t *data[10];
    YZM_TASK task[10];
    struct timespec w_time;
    w_time.tv_sec = 0;
    w_time.tv_nsec = 10000000;
    for (int i = 0; i < 10; i++)
    {
        data[i] = create_testdata(i, (i * 3 % 10 + 1) * 3);
        yzm_task_create(task+i, &func, data[i]);
    }
    yzm_task_wait_all(task, 10, &w_time);
    for (int i = 0; i < 10; i++)
    {
        destroy_testdata(data[i]);
    }
    return 0;
}