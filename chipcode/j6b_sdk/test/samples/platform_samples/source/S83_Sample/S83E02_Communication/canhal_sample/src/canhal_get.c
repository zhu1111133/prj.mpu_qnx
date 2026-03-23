#include "canhal/hobot_can_hal.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

#define MAX_RX_BUF_SIZE 4000

static void help_info(const char *proc)
{
    printf(
        "Usage: %s target\n"
        "    example target: chassis\n",
        proc ? proc : "canhal_sample");
}

int main(int argc, char *argv[])
{
    int ret = 0;
    char target[16] = {0};
    struct pack_info pack;
    struct canframe *frame = NULL;

    const int frame_capacity =
        (int)(MAX_RX_BUF_SIZE / sizeof(struct canframe));

    if (argc < 2 || argv[1] == NULL) {
        help_info((argc > 0) ? argv[0] : "canhal_sample");
        return 0;
    }

    (void)snprintf(target, sizeof(target), "%s", argv[1]);

    memset(&pack, 0, sizeof(pack));
    pack.length = frame_capacity;

    ret = canInit();
    if (ret < 0) {
        printf("INIT ERROR!\n");
        return ret;
    }

    frame = (struct canframe *)malloc(MAX_RX_BUF_SIZE);
    if (frame == NULL) {
        printf("malloc memory fail!\n");
        canDeInit();
        return -1;
    }

    while (1) {
        memset(frame, 0, MAX_RX_BUF_SIZE);

        memset(&pack, 0, sizeof(pack));
        pack.length = frame_capacity;

        canRecvMsgFrame(target, frame, &pack);

        int n = pack.data_num;
        if (n < 0) {
            n = 0;
        } else if (n > pack.length) {
            n = pack.length;
        }

        printf("*********************************************\n");
        printf("[%s] [pack]length: %d soc_ts: %ld mcu_ts: %ld\n",
               target, n, pack.soc_ts, pack.mcu_ts);

        for (int i = 0; i < n; i++) {
            struct canframe *cur = &frame[i];

            if (cur->len == 0)
                continue;

            size_t dlen = (size_t)cur->len;
            if (dlen > sizeof(cur->data)) {
                dlen = sizeof(cur->data);
            }

            printf("[canhal_get] [%s] [canframe] canid is 0x%08" PRIx32
                   " timestamp is %" PRIu64 " ms data is:\n",
                   target, cur->canid, cur->time_stamp);

            for (size_t j = 0; j < dlen; j++) {
                printf(" 0x%x ", cur->data[j]);
            }
            printf("\n");
        }
    }

    free(frame);
    canDeInit();
    return 0;
}
