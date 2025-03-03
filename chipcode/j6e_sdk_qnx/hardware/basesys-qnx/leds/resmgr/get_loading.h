#include"osal.h"
#include<stdint.h>


typedef struct cur_load{
    osal_spinlock_t  lock;
    uint64_t load;
} cur_load_t;

extern cur_load_t cur_load;

void top();