#include <cstdlib>
#include <stdlib.h>
#include <time.h>
#include <dlt/dlt.h>
#include <dlt/dlt_user_macros.h>

#define MAX_CTX 5

int main(int argc, char *argv[])
{
    int i = 0;
    int c = 0;
    int max_msg = 200;
    char ctxid[MAX_CTX][DLT_ID_SIZE + 1] =
    {
        "MSG", "EXIT", "FLSZ", "SPSZ", "DMND"
    };

    while ((c = getopt(argc, argv, "n:")) != -1) {
        switch (c) {
            case 'n':
            {
                max_msg = atoi(optarg);
                break;
            }
            default:
            {
                break;
            }
        }
    }
    DLT_DECLARE_CONTEXT(ctx[MAX_CTX]);

    DLT_REGISTER_APP("ECUC", "Logstorage flatcfg");
    for(i = 0; i < MAX_CTX; i++) {
        char ctdesc[255];
        snprintf(ctdesc, 255, "%s Test Context", ctxid[i]);
        DLT_REGISTER_CONTEXT(ctx[i], ctxid[i], ctdesc);
    }

    for (i = 0; i <= max_msg; i++) {
        for (int j = 0; j < MAX_CTX; j++) {
            DLT_LOG(ctx[j], DLT_LOG_INFO, DLT_STRING("Log message"), DLT_UINT32(j + 1), DLT_STRING("#"), DLT_UINT32(i));
        }
        struct timespec tv = {0, 1000000};
        nanosleep(&tv, NULL);
    }

    for (i = 0; i < MAX_CTX; i++) {
        DLT_UNREGISTER_CONTEXT(ctx[i]);
    }
    DLT_UNREGISTER_APP_FLUSH_BUFFERED_LOGS();

    return EXIT_SUCCESS;
}
