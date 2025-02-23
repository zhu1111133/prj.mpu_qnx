#include <stdint.h>
#include "osal.h"
#include "pinctrl.h"
#include "pinctrl-hobot.h"
#include "core.h"
#include "osal_log_ctx.h"

int main(int argc, char *argv[])
{
    pinctrl_init();

   pthread_create(NULL, NULL, j6e_pinctrl_init, NULL);
    while(1) {
        osal_msleep(10000);
    }
    return 0;
}
