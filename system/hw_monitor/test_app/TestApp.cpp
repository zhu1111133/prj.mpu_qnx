
#include <stdio.h>  /*PRQA S 0-9999 EOF*/
#include <stdlib.h>
#include <unistd.h>
#include <mutex>
#include <condition_variable>
#include <signal.h>

static bool stop = false;
static std::mutex mtxMain;
static std::condition_variable cvMain;

void print_usage()
{
    printf("Usage:\n");
    printf(
            "hwmonitor_test_app [-h] \n"
            "\n"
            "\n"
            "  -b <block-size>       Allocate <block-size> bytes at a time.\n"
            "  -c <count>            Run <count> times.\n"
            "  -h                    Print this message\n"
            "\n"
        );
}

static void signalHandler(int sigNo)
{
    (void)sigNo;
    stop = true;
    cvMain.notify_all();
}

int main(int argc, char *argv[])/* PRQA S 1509, 1510 ++ #RB_DEVIATION_rcma Project has more than 1 precess, so has many main functions. ignore this warning */
{
    int32_t ret = 0;
    uint64_t blockSize = 512 * 1024; //512 kB
    uint64_t count = 100; // 100 times

    while ((ret = getopt(argc, argv, ":b:c:h")) != -1)
    {
        switch (ret)
        {
        case 'b':
        {
            try
            {
                blockSize = std::stoull(optarg, nullptr, 10);
            }
            catch(const std::exception& e)
            {
                fprintf(stderr, "Invalid Argument: [E] %s\n", e.what());
                print_usage();
                return 0;
            }
        }
            break;
        case 'c':
        {
            try
            {
                count = std::stoull(optarg, nullptr, 10);
            }
            catch(const std::exception& e)
            {
                fprintf(stderr, "Invalid Argument: [E] %s\n", e.what());
                print_usage();
                return 0;
            }
        }
            break;
        case '?':
            printf("[Line%d]%s encountered a unrecognized option: %c, argv: %s \n", __LINE__, __func__, optopt, argv[optind - 1]);
            return 0;
        case ':':
            printf("[Line%d]%s option: %c missing argument \n", __LINE__, __func__, ret);
            return 0;
        case 'h':
        default:
            print_usage();
            return 0;
        }
    }

    if (blockSize == 0) {
        fprintf(stderr, "<block-size> is invalid\n");
        print_usage();
        return 0;
    }

    uint64_t b = blockSize;
    int n = 0;
    while (b / 1024 > 0) {
        b = b / 1024;
        n++;
    }

    static char units[6][3] = { " B", "KB", "MB", "GB", "TB", "PB" };

    printf("Block-szie: %lu -> %lu %s Count: %lu\n", blockSize, b, units[n], count);

    //
    signal(SIGINT, signalHandler);
    signal(SIGTSTP, signalHandler);
    signal(SIGTERM, signalHandler);

    char ** buffers = new char*[count];
    do
    {
        if (!buffers) {
            break;
        }

        for (uint64_t i = 0; i < count; i++)
        {
            char *p = nullptr;
            try
            {
                p = new char[blockSize];
            }
            catch(const std::exception& e)
            {
                fprintf(stderr, "Failed to allocate memory block[%lu]: %s\n", i, e.what());
                break;
            }

            if (p) {
				for(uint64_t i = 0; i < blockSize; i++)
				{
					*(p+i)= 0;
				}

                buffers[i] = p;
            }
        }

        // wait
        while (!stop)
        {
            /* code */
            std::unique_lock<std::mutex> lck(mtxMain);
            cvMain.wait(lck);
        }

    } while (false);


    for (uint64_t i = 0; i < count; ++i) {
        delete[] buffers[i];
        buffers[i] = nullptr;
    }

    delete[] buffers;
    buffers = nullptr;

    return 0;
}
