// **************************************************************************************************
// COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of
// its contents to others without explicit authorization is prohibited. Offenders will be held liable
// for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
// **************************************************************************************************

#include <assert.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "bosch/vrte/tsync/tsync_ptp_lib.h"

std::map<TSync_SynchronizedTimeBaseType, std::string> timeBaseMappings;

#pragma pack(push, 1)
typedef struct {
    pthread_rwlock_t rwLock;
    TSync_TimeStampType timeStamp;
    TSync_VirtualLocalTimeType virtualLocalTime;
} TSync_Spoofed_Timebase_Data;
#pragma pack(pop)

using TimeBaseHandles = std::map<TSync_SynchronizedTimeBaseType, TSync_TimeBaseHandleType>;
using TimeBasePointers = std::map<std::string, TSync_Spoofed_Timebase_Data*>;

void parseArguments(int argc, char** argv);
void initSignals(void);
void signalHandler(int signal);
void createTimebaseMappings(void);
void openTimebaseIdMappings(void);
void fillTimebaseIdMappings(void);
void closeTimebaseIdMappings(void);
TSync_Spoofed_Timebase_Data* getTimebasePointer(const std::string& timeBaseInstanceSpecifier);
void unmapTimebasePointer(TSync_Spoofed_Timebase_Data* p);
void providerThreadFunc(void);
void consumerThreadFunc(void);
void printTimebase(char colorCode, const TSync_TimeStampType* ts, const TSync_VirtualLocalTimeType* vt);

void* _timebaseIdMappings = nullptr;
// set by signal handler, checked by workers
volatile sig_atomic_t _exitFlag = 0;
volatile sig_atomic_t _signalInProgress = 0;
// will be set to true if the app is started with the '--standalone' parameter,
// in which case the app will spawn a 'provider' as well as a 'consumer' thread and
// create the time base mappings
bool _runStandalone = false;

int main(int argc, char** argv) {
    std::cout << "tsync-ptp-lib-demo: main start\n";
    parseArguments(argc, argv);
    std::cout << "tsync-ptp-lib-demo: running in " << (_runStandalone ? "standalone" : "provider-only") << " mode\n";
    initSignals();
    std::cout << "tsync-ptp-lib-demo: signal handler installed\n";
    createTimebaseMappings();
    if (_runStandalone) {
        openTimebaseIdMappings();
        fillTimebaseIdMappings();
    }
    std::cout << "tsync-ptp-lib-demo: TSync_Open() called\n";

    TSync_ReturnType rt;
    do {
        rt = TSync_Open();
        if (rt != E_OK) {
            std::cerr << "\ntsync-ptp-lib-demo: TSync_Open() call failed\n";
            if (!_runStandalone) {
                std::cerr << "tsync-ptp-lib-demo: Did you start the ara-tsync-ptp-demo ?\n";
                std::cerr << "tsync-ptp-lib-demo: Sleeping for a bit before retrying ...\n\n";
                std::this_thread::sleep_for(std::chrono::seconds(3));
            } else {
                std::cerr << "tsync-ptp-lib-demo: This should never happen in standalone mode. Exiting ...\n";
                if (_runStandalone) {
                    closeTimebaseIdMappings();
                }

                return -1;
            }
        }
    } while ((rt != E_OK) && !_exitFlag);
    if (_exitFlag) {
        std::cerr << "tsync-ptp-lib-demo: Exit signal received, terminating ...\n";
        if (_runStandalone) {
            closeTimebaseIdMappings();
        }

        return -1;
    }

    std::thread providerThread(providerThreadFunc);
    std::thread consumerThread(consumerThreadFunc);
    providerThread.join();
    consumerThread.join();
    TSync_Close();
    std::cout << "tsync-ptp-lib-demo: TSync_Close() called\n";
    if (_runStandalone) {
        closeTimebaseIdMappings();
    }
    std::cout << "tsync-ptp-lib-demo: main done\n";
    return 0;
}

void printHelp(void) {
    static const char* help =
        "\ntsync-ptp-lib-demo options:\n"
        "----------------------------------------------------------------------------------------------------\n\n"
        "--standalone : [optional] run in standalone mode (will spawn a provider- and a consumerthread)\n\n"
        "----------------------------------------------------------------------------------------------------\n\n";

    std::cout << help;
}

void parseArguments(int argc, char** argv) {
    switch (argc) {
        case 1:
            _runStandalone = false;
            break;
        case 2:
            if (strcmp(argv[1], "--standalone") == 0) {
                _runStandalone = true;
                return;
            } else {
                std::cerr << "tsync-ptp-lib-demo: parseArguments() -- invalid Parameter: " << argv[1] << "\n";
            }
            printHelp();
            std::exit(EXIT_FAILURE);
            break;
        default:
            printHelp();
            std::exit(EXIT_FAILURE);
            break;
    }
}

void initSignals(void) {
    struct sigaction act;
    sigemptyset(&act.sa_mask);
    act.sa_handler = signalHandler;
    act.sa_flags = 0;

    if (sigaction(SIGINT, &act, nullptr)) {
        std::cerr << "tsync-ptp-lib-demo: initSignals - Cannot register SIGINT\n";
    }
    if (sigaction(SIGTERM, &act, nullptr)) {
        std::cerr << "tsync-ptp-lib-demo: initSignals - Cannot register SIGTERM\n";
    }
}

void signalHandler(int signal) {
    if ((signal == SIGINT) || (signal == SIGTERM)) {
        if (_signalInProgress) {
            raise(signal);
        }
        _signalInProgress = 1;
        // This will end the run-loop in the worker instance
        _exitFlag = 1;
    } else {
        // should never end up here
    }
}

void createTimebaseMappings(void) {
    if (_runStandalone) {
        timeBaseMappings = {{1172, "/fakeIS1172"}, {78, "/fakeIS78"}, {42, "/fakeIS42"}, {948, "/fakeIS948"}};
    } else {
        timeBaseMappings = {
            {42, "/ptp-demo"},
        };
    }
}

void openTimebaseIdMappings(void) {
    int fileDescriptor = shm_open(TSYNC_ID_MAPPING_SHMEM_FILENAME, O_RDWR | O_CREAT, S_IROTH | S_IRWXG | S_IRWXU);
    if (fileDescriptor < 0) {
        std::cerr << "tsync-ptp-lib-demo: prepareTimebaseIdMappings() - shm_open failed\n";
        return;
    }

    if (ftruncate(fileDescriptor, TSYNC_ID_MAPPING_SHMEM_SIZE) != 0) {
        std::cerr << "tsync-ptp-lib-demo: prepareTimebaseIdMappings - Unable to set shared memory block size\n";
        std::exit(EXIT_FAILURE);
    }

    _timebaseIdMappings = mmap(nullptr, TSYNC_ID_MAPPING_SHMEM_SIZE, PROT_WRITE, MAP_SHARED, fileDescriptor, 0);
    close(fileDescriptor);
    if (!_timebaseIdMappings) {
        std::cerr << "tsync-ptp-lib-demo: prepareTimebaseIdMappings() - mmap failed\n";
        return;
    }

    return;
}

void fillTimebaseIdMappings(void) {
    TSync_TimeBaseIdentifierMappingLayoutType* m = (TSync_TimeBaseIdentifierMappingLayoutType*)_timebaseIdMappings;
    m->numMappings = static_cast<uint16_t>(timeBaseMappings.size());
    TSync_TimeBaseIdentifierMappingType* mappings = &m->mappings[0];

    for (auto const& v : timeBaseMappings) {
        mappings->timeBaseId = v.first;
        strcpy(mappings->instanceSpecifier, v.second.c_str());
        mappings++;
    }
}

void closeTimebaseIdMappings(void) {
    if (_timebaseIdMappings) {
        munmap(_timebaseIdMappings, TSYNC_TIMEBASE_SHMEM_SIZE);
        _timebaseIdMappings = nullptr;
    }
    int result = shm_unlink(TSYNC_ID_MAPPING_SHMEM_FILENAME);
    if (result) {
        std::cerr << "tsync-ptp-lib-demo: closeTimebaseIdMappings() - shm_unlink failed (" << errno << ")\n";
    }
}

void providerThreadFunc(void) {
    TimeBaseHandles openTimeBases;

    for (auto const& v : timeBaseMappings) {
        std::cout << "tsync-ptp-lib-demo: providerThreadFunc() - opening timebase" << v.second << "\n";

        TSync_TimeBaseHandleType h = TSync_OpenTimebase(v.first);
        if (h == TSYNC_INVALID_HANDLE) {
            std::cerr << "tsync-ptp-lib-demo: providerThreadFunc() - failed to open timebase " << v.second << "\n"
                      << "exiting.\n";
            _exitFlag = 1;
            break;
        }
        openTimeBases.insert(TimeBaseHandles::value_type(v.first, h));
    }

    while (!_exitFlag) {
        TSync_TimeStampType timeStamp;
        TSync_VirtualLocalTimeType localTime;
        std::cout << "tsync-ptp-lib-demo: providerThreadFunc() - updating timebases\n";
        for (auto const& v : openTimeBases) {
            auto tp = std::chrono::high_resolution_clock::now();
            timeStamp.timeBaseStatus = TIMEBASE_STATUS_BIT_GLOBAL_SYNC;
            uint64_t ns = std::chrono::duration_cast<std::chrono::nanoseconds>(tp.time_since_epoch()).count();
            timeStamp.nanoseconds = static_cast<uint32_t>(ns);
            uint64_t seconds =
                std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count() & 0x0000ffffffffffff;
            timeStamp.seconds = static_cast<uint32_t>(seconds);
            timeStamp.secondsHi = static_cast<uint16_t>(seconds >> 32);
            TSync_ReturnType res = TSync_GetCurrentVirtualLocalTime(v.second, &localTime);
            if (res == E_NOT_OK) {
                std::cerr << "tsync-ptp-lib-demo: providerThreadFunc() - TSync_GetCurrentVirtualLocalTime failed for "
                          << v.second << "\n"
                          << "exiting.\n";
                _exitFlag = 1;
                break;
            }
            res = TSync_BusSetGlobalTime(v.second, &timeStamp, nullptr, nullptr, &localTime);
            if (res == E_NOT_OK) {
                std::cerr << "tsync-ptp-lib-demo: providerThreadFunc() - TSync_BusSetGlobalTime failed for " << v.second
                          << "\n"
                          << "exiting.\n";
                _exitFlag = 1;
                break;
            }

            std::cout << "tsync-ptp-lib-demo: providerThreadFunc() - Updated timebase " << timeBaseMappings[v.first]
                      << " to:\n";
            printTimebase(0x32, &timeStamp, &localTime);
            std::cout << "\n";
        }

        if (!_exitFlag) {
            std::cout << "tsync-ptp-lib-demo: providerThreadFunc() - Sleeping for a bit ...\n";
            std::this_thread::sleep_for(std::chrono::seconds(13));
        }
    }

    for (auto const& v : openTimeBases) {
        TSync_CloseTimebase(v.second);
    }

    std::cout << "tsync-ptp-lib-demo: providerThreadFunc() - exit signal received, terminating\n";
}

void consumerThreadFunc(void) {
    if (!_runStandalone) {
        return;
    }

    TimeBasePointers timeBasePointers;

    for (auto const& v : timeBaseMappings) {
        std::cout << "tsync-ptp-lib-demo: consumerThreadFunc() - opening timebase" << v.second << "\n";

        TSync_Spoofed_Timebase_Data* p = getTimebasePointer(v.second);
        if (p == nullptr) {
            std::cerr << "tsync-ptp-lib-demo: consumerThreadFunc() - failed to open timebase" << v.second << "\n"
                      << "exiting.\n";
            _exitFlag = 1;
            break;
        }
        timeBasePointers.insert(TimeBasePointers::value_type(v.second, p));
    }

    while (!_exitFlag) {
        std::cout << "tsync-ptp-lib-demo: consumerThreadFunc() - reading timebases\n";
        for (auto const& v : timeBasePointers) {
            int res = pthread_rwlock_rdlock(&v.second->rwLock);
            assert((res == 0) && "consumerThreadFunc() - pthread_rwlock_rdlock failed.");

            std::cout << "tsync-ptp-lib-demo: consumerThreadFunc() - Read timebase " << v.first << ":\n";
            printTimebase(0x33, &v.second->timeStamp, &v.second->virtualLocalTime);
            res = pthread_rwlock_unlock(&v.second->rwLock);
            assert((res == 0) && "consumerThreadFunc() - pthread_rwlock_unlock failed.");
        }
        if (!_exitFlag) {
            std::cout << "tsync-ptp-lib-demo: consumerThreadFunc() - Sleeping for a bit ...\n";
            std::this_thread::sleep_for(std::chrono::seconds(9));
        }
    }

    for (auto const& v : timeBasePointers) {
        unmapTimebasePointer(v.second);
    }

    std::cout << "tsync-ptp-lib-demo: consumerThreadFunc() - exit signal received, terminating\n";
}

void printTimebase(char colorCode, const TSync_TimeStampType* ts, const TSync_VirtualLocalTimeType* vt) {
    std::stringstream stream;
    stream << "\033[3;40;" << std::hex << static_cast<int>(colorCode) << "m";
    std::string colorPrefix(stream.str());

    std::cout << colorPrefix;
    if (ts) {
        std::cout << "TSync_TimeStampType::timeBaseStatus       -> " << static_cast<int>(ts->timeBaseStatus) << "\n";
        std::cout << "TSync_TimeStampType::nanoseconds          -> " << ts->nanoseconds << "\n";
        std::cout << "TSync_TimeStampType::seconds              -> " << ts->seconds << "\n";
        std::cout << "TSync_TimeStampType::secondsHi            -> " << ts->secondsHi << "\n";
    }
    std::cout << "TSync_VirtualLocalTimeType::nanosecondsLo -> " << vt->nanosecondsLo << "\n";
    std::cout << "TSync_VirtualLocalTimeType::nanosecondsHi -> " << vt->nanosecondsHi << "\n";

    std::cout << "\033[0m\n";
}

TSync_Spoofed_Timebase_Data* getTimebasePointer(const std::string& timeBaseInstanceSpecifier) {
    void* shmemAddr = nullptr;

    int fileDescriptor = shm_open(timeBaseInstanceSpecifier.c_str(), O_RDWR | O_CREAT, S_IROTH | S_IRWXG | S_IRWXU);
    if (fileDescriptor > 0) {
        if (ftruncate(fileDescriptor, TSYNC_TIMEBASE_SHMEM_SIZE) != 0) {
            return nullptr;
        }

        shmemAddr = mmap(NULL, TSYNC_TIMEBASE_SHMEM_SIZE, PROT_WRITE, MAP_SHARED, fileDescriptor, 0);
        close(fileDescriptor);
        if (!shmemAddr) {
            return nullptr;
        }
    } else {
        return nullptr;
    }

    TSync_Spoofed_Timebase_Data* tbData = reinterpret_cast<TSync_Spoofed_Timebase_Data*>(shmemAddr);

    /* create/init rw lock for timebase data */
    pthread_rwlockattr_t attr;
    int res = pthread_rwlockattr_init(&attr);
    assert((res == 0) && "tsync-ptp-lib-demo: getTimebasePointer() - pthread_rwlockattr_init failed.");
    res = pthread_rwlockattr_setpshared(&attr, PTHREAD_PROCESS_SHARED);
    assert((res == 0) && "tsync-ptp-lib-demo: getTimebasePointer() - pthread_rwlockattr_setpshared failed.");
    res = pthread_rwlock_init(&tbData->rwLock, &attr);
    assert((res == 0) && "tsync-ptp-lib-demo: getTimebasePointer() - pthread_rwlock_init failed.");

    return tbData;
}

void unmapTimebasePointer(TSync_Spoofed_Timebase_Data* p) {
    if (p) {
        pthread_rwlock_destroy(&p->rwLock);
        munmap(p, TSYNC_TIMEBASE_SHMEM_SIZE);
    }
}
