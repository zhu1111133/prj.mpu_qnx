

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         linux/test_mplog.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include <iostream>
#include <unistd.h>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannel.hpp"
#include "mpfilechannel.hpp"
#include "asynclogwriter.hpp"
#include "commonpath.hpp"
#include <sys/param.h>
#include <libgen.h>
#include <chrono>

using namespace std;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

const String LOCK_FILE = ota_paths::ERROR_LOG_LOCK_FILE;
//const String LOCK_FILE = "/cache/update/errorlockfile";
int errorNum = 0;
int timeoutNum = 0;
char* progname;

Double getCurrentSeconds()
{
    std::chrono::system_clock::time_point end = std::chrono::system_clock::now();
    std::chrono::duration<double> end_seconds = std::chrono::duration_cast<std::chrono::duration<double>>(end.time_since_epoch());
    double end_seconds_count = end_seconds.count();
    return end_seconds_count;
}

void stopTrace()
{
    system("slay -15 tracelogger");
}

void threadFunction(const String& name)
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName(name);
    while (1) {
        UInt64 round = 1000000000000;
        for (UInt64 k = 0; k < round; k++) {
            Double start = getCurrentSeconds();
            //std::cout << "he " << k << std::endl;
            InfoL << "info log " << k;
            Double end = getCurrentSeconds();
            Double elapse0 = end - start;
            if (elapse0 > timeoutNum) {
                //stopTrace();
                ErrorL << "timeout " << elapse0 << " seconds";
                std::cerr << "timeout " << elapse0 << " seconds" << std::endl;
                exit(-1);
            }
            if (errorNum != 0 && k % errorNum == 0) {
                Double error_start = getCurrentSeconds();
                ErrorL << "error log " << k;
                Double error_end = getCurrentSeconds();
                Double elapse1 = error_end - error_start;
                if (elapse1 > timeoutNum) {
                    // stopTrace();
                    ErrorL << "error timeout " << elapse1 << " seconds";
                    std::cerr << "error timeout " << elapse1 << " seconds" << std::endl;
                    exit(-1);
                }
            }
            std::ignore = usleep(100 * 1000);
        }
    }
}

void usage()
{
    printf("Usage: %s [-p childrenNum] [-t threadNum] [-e errorNum]\n",
           progname);
    printf("-p: fork children process number.\n");
    printf("-t: create thread number.\n");
    printf("-e: print error log after how many info log print.\n");
    printf("-l: test hours.\n");
    printf("-o: print log timeout seconds.\n");
    printf("-m: enable mp channel(0, 1).\n");
    printf("-f: enable file channel(0, 1).\n");
    printf("-c: enable console channel(0, 1).\n");
    exit(-1);
}

int main(int argc, char* argv[])
{
    int c;
    int threadNum = 0;
    int childrenNum = 0;
    int hours = 0;
    int enableFileChannel = 0;
    int enableMPFileChannel = 0;
    int enableConsoleChannel = 0;
    progname = basename(argv[0]);
    while ((c = getopt(argc, argv, "t:p:e:l:o:m:f:c:")) != -1) {
        switch (c) {
        case 'p':
            childrenNum = std::stoi(optarg);
            break;
        case 't':
            threadNum = std::stoi(optarg);
            break;
        case 'e':
            errorNum = std::stoi(optarg);
            break;
        case 'l':
            hours = std::stoi(optarg);
            break;
        case 'o':
            timeoutNum = std::stoi(optarg);
            break;
        case 'f':
            enableFileChannel = std::stoi(optarg);
            break;
        case 'm':
            enableMPFileChannel = std::stoi(optarg);
            break;
        case 'c':
            enableConsoleChannel = std::stoi(optarg);
            break;
        default:
            usage();
            break;
        }
    }
    if (childrenNum == 0) {
        childrenNum = 4;
    }
    if (threadNum == 0) {
        threadNum = 5;
    }
    if (hours == 0) {
        hours = 10;
    }
    if (timeoutNum == 0) {
        timeoutNum = 5;  // seconds
    }

    for (int i = 0; i < childrenNum; ++i) {
        pid_t childPid = fork();

        if (childPid == -1) {
            std::cerr << "Failed to create child process." << std::endl;
            return 1;
        }
        else if (childPid == 0) {
            std::cout << "Child process: PID = " << getpid() << std::endl;
            LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
            FileChannel::Ptr filechannel = make_shared<FileChannel>("filechannel", String("./test_child_") + std::to_string(i) + ".log", LogLevel::LTrace);
            MPFileChannel::Ptr mpfileChannel = std::make_shared<MPFileChannel>(LOCK_FILE, String("Child_") + std::to_string(i), String("MPFileChannel"), /*ota_paths::ERROR_LOG_FILE*/ "./error.log");
            Logger::get()->setWriter(std::make_shared<AsyncLogWriter>());
            if (enableConsoleChannel) {
                std::cout << "enable console channel" << std::endl;
                Logger::get()->add(logChannel);
            }
            if (enableFileChannel) {
                std::cout << "enable file channcle" << std::endl;
                Logger::get()->add(filechannel);
            }
            if (enableMPFileChannel) {
                std::cout << "enable mp file channel" << std::endl;
                Logger::get()->add(mpfileChannel);
            }
            Logger::get()->setLevel(LogLevel::LDebug);

            for (int j = 0; j < threadNum; ++j) {
                std::thread t(threadFunction, "test_mplog_child_" + std::to_string(i) + "_" + std::to_string(j));
                t.detach();
            }
            sleep(60 * 60 * hours);

            return 0;
        }
    }

    std::cout << "Parent process: PID = " << getpid() << std::endl;
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    FileChannel::Ptr filechannel = make_shared<FileChannel>("filechannel", String("./test_parent.log"), LogLevel::LTrace);
    MPFileChannel::Ptr mpfileChannel = std::make_shared<MPFileChannel>(LOCK_FILE, String("Parent_") + std::to_string(getpid()), String("MPFileChannel"), /*ota_paths::ERROR_LOG_FILE*/ "./error.log");

    if (enableConsoleChannel) {
        std::cout << "enable console channel" << std::endl;
        Logger::get()->add(logChannel);
    }
    if (enableFileChannel) {
        std::cout << "enable file channcle" << std::endl;
        Logger::get()->add(filechannel);
    }
    if (enableMPFileChannel) {
        std::cout << "enable mp file channel" << std::endl;
        Logger::get()->add(mpfileChannel);
    }
    Logger::get()->setLevel(LogLevel::LDebug);
    Logger::get()->setWriter(std::make_shared<AsyncLogWriter>());

    for (int j = 0; j < threadNum; ++j) {
        std::thread t(threadFunction, "test_mplog_parent_" + std::to_string(j));
        t.detach();
    }

    sleep(60 * 60 * hours);

    return 0;
}
