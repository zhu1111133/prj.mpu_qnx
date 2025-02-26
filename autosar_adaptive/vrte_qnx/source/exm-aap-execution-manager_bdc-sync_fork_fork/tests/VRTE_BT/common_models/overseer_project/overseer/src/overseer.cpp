// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      overseer.cpp
/// @brief     overseer implementation
/// @copyright DENSO Corporation 2024
/// @author    Iulian Roman
//=============================================================================
#include <iostream>
#include <cstring>
#include "ara/core/string.h"
#include "pipc_sa/pimp/Socket.hpp"
#include "payload/LogPayload.hpp"
#include "payload/ClientPayload.hpp"
#include "payload/common.hpp"
#include "ara/core/initialization.h"
#include <csignal>
#include <ara/log/logger.h>
#include "ara/exec/execution_client.h"
#include <fstream>
#include "ara/core/map.h"
#include <thread>
#include <mutex>
#include <string>
#include <condition_variable>

std::mutex mutex;
std::condition_variable cv;
std::condition_variable cv2;
std::atomic<bool> ready{false};
std::atomic<bool> terminate{false};

struct Step
{
    ara::core::String process;
    int sleep_time;
    ara::core::String log;
};

ara::core::Vector<ara::core::String> split(const std::string& str, const char* delimiter)
{
    ara::core::Vector<ara::core::String> result;
    ara::core::String::size_type start = 0;
    ara::core::String::size_type end = str.find(delimiter);

    while (end != std::string::npos)
    {
        result.push_back(str.substr(start, end - start));
        start = end + 1;
        end = str.find(delimiter, start);
    }

    // Add the last segment
    result.push_back(str.substr(start));

    return result;
}

ara::core::String removeNumbers(ara::core::String& str)
{
    ara::core::String result;
    for (char ch : str)
    {
        if (!std::isdigit(ch))
        {
            result.push_back(ch);
        }
    }
    return result;
}

bool compareStringsIgnoringNumbers(ara::core::String& str1, ara::core::String& str2)
{
    ara::core::String str1WithoutNumbers = removeNumbers(str1);
    ara::core::String str2WithoutNumbers = removeNumbers(str2);
    return str1WithoutNumbers == str2WithoutNumbers;
}

ara::core::Vector<ara::core::String> logs;
pipc_sa::pimp::Socket<overseer::payload::PIPC_MAXPAYLOAD, overseer::payload::PIPC_QUEUE_SIZE, true> logReceiver;
void threadListener(ara::log::Logger& logger)
{
    auto result = logReceiver.create("OverseerLog", 660);
    if (result != pipc_sa::ReturnCode::kOk)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> Fail to create OverseerLog socket with pipc error: " << pipc_sa::ToString(result);
    }

    overseer::payload::LogPayload payload;
    overseer::payload::LogPayload* peek;
    // waiting until EXM request termination
    while (terminate.load() == false)
    {
        while (logReceiver.tryPeek(peek) == pipc_sa::ReturnCode::kOk)
        {
            result = logReceiver.tryReceive(payload);
            if (result == pipc_sa::ReturnCode::kOk)
            {
                mutex.lock();
                ara::core::String log({payload.log.data()});
                logs.push_back(log);
                mutex.unlock();
            }
            else
            {
                logger.LogError() << "Failed to pull log from socket with pipc error: " << pipc_sa::ToString(result);
            }
        }
        ready.store(true);
        cv.notify_one();
        logReceiver.wait();
    }
}

void signal_handler(int signal)
{
    static_cast<void>(signal);
    terminate.store(true);
    logReceiver.notifySelf();
    cv2.notify_one();
}

int main(int argc, char* argv[])
{
    static_cast<void>(argc);
    static_cast<void>(argv);

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    // initialize ara::core
    auto rez = ara::core::Initialize();

    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        /**
         * An error in Initialize is according to specification not
         * recoverable, we are in an undefined state and ARA APIs SHALL not be
         * called.
         **/
        std::cout << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    // create an ara::log::Logger
    ara::log::Logger& logger = ara::log::CreateLogger("OVS", "overseer");

    const char* env_var = std::getenv("QT_NAME");
    if (env_var == nullptr)
    {
        logger.LogError() << "TEST_RESULT=FAILED --> QT_NAME env var is not set";
    }

    ara::core::Vector<Step> steps;
    ara::core::String path{"/opt/vrte/tests/VRTE_BT/" + ara::core::String(env_var) + "/overseer.config"};
    logger.LogInfo() << "Path to config: " + path;
    std::ifstream config(path.c_str());

    // Check if the file is successfully opened
    if (!config.is_open())
    {
        logger.LogError() << "Error opening the config file!";
    }
    std::string lineOfProcesses;
    std::getline(config, lineOfProcesses);

    ara::core::Vector<ara::core::String> processes{split(lineOfProcesses, " ")};
    ara::core::Array<pipc_sa::pimp::Socket<overseer::payload::PIPC_MAXPAYLOAD, overseer::payload::PIPC_QUEUE_SIZE, true>, 200> sockets;

    ara::core::Map<ara::core::String, pipc_sa::pimp::Socket<overseer::payload::PIPC_MAXPAYLOAD, overseer::payload::PIPC_QUEUE_SIZE, true>*>
            processToSocket;
    for (size_t i = 0; i < processes.size(); i++)
    {
        logger.LogInfo() << "Create Overseer socket for process:\"" + processes[i] + "\"";
        auto result = sockets[i].create(processes[i].c_str(), 0660);
        if (result != pipc_sa::ReturnCode::kOk)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> Fail to create Overseer socket with pipc error: " << pipc_sa::ToString(result);
        }

        std::pair<ara::core::String, pipc_sa::pimp::Socket<overseer::payload::PIPC_MAXPAYLOAD, overseer::payload::PIPC_QUEUE_SIZE, true>*>
                pair = std::make_pair(processes[i], &sockets[i]);
        processToSocket.insert(pair);
    }

    std::string process;
    std::string sleep_time;
    std::string log;
    while (std::getline(config, process))
    {
        std::getline(config, sleep_time);
        int converted_sleep_time = atoi(sleep_time.c_str());
        if (converted_sleep_time < 0)
        {
            std::getline(config, log);
            steps.push_back({process : process, sleep_time : converted_sleep_time, log : log});
        }
        else
        {
            steps.push_back({process : process, sleep_time : converted_sleep_time, log : {}});
        }
    }
    logger.LogInfo() << "Starting log getter thread!";

    std::thread thread(threadListener, std::ref(logger));

    ara::exec::ExecutionClient client;
    if (!client.ReportExecutionState(ara::exec::ExecutionState::kRunning).HasValue())
    {
        logger.LogError() << "TEST_RESULT=FAILED --> client.ReportExecutionState() failed";
    }
    int counter = 1;
    logger.LogInfo() << "Nr. of steps: " << steps.size();
    for (Step step : steps)
    {
        logger.LogInfo() << "step.process=\"" + step.process + "\""
                         << "step: " << counter;
        overseer::payload::ClientPayload* peek;

        while (processToSocket[step.process]->tryPeek(peek) != pipc_sa::ReturnCode::kOk)
        {
            sleep(1);
        }

        overseer::payload::ClientPayload payload;
        if (processToSocket[step.process]->tryReceive(payload) == pipc_sa::ReturnCode::kOk)
        {

            if (payload == overseer::payload::ClientPayload::kReady)
            {
                if (step.sleep_time > 1)
                {
                    logger.LogInfo() << "Sleeping for " << step.sleep_time;
                    sleep(step.sleep_time);
                    logger.LogInfo() << "Process " + step.process + " can continue";
                    processToSocket[step.process]->trySend(overseer::payload::ClientPayload::kContinue);
                }
                else if (step.sleep_time == 0)
                {
                    logger.LogInfo() << "Process " + step.process + " can continue";
                    processToSocket[step.process]->trySend(overseer::payload::ClientPayload::kContinue);
                }
                else
                {
                    ara::core::Vector<ara::core::String>::iterator log;
                    bool logFound = false;
                    while (true)
                    {
                        std::unique_lock<std::mutex> lock(mutex);
                        cv.wait(lock, [] { return ready.load(); });
                        if (step.log.find("state RUNNING in") != std::string::npos)
                        {
                            for (log = logs.begin(); log < logs.end(); log++)
                            {
                                if (compareStringsIgnoringNumbers(step.log, *log) == true)
                                {
                                    logger.LogInfo() << "Log found!";
                                    logFound = true;
                                    break;
                                }
                            }
                        }
                        else
                        {
                            for (log = logs.begin(); log < logs.end(); log++)
                            {
                                if (log->find(step.log) != std::string::npos)
                                {
                                    logger.LogInfo() << "Log found!";
                                    logFound = true;
                                    break;
                                }
                            }
                        }

                        ready.store(false);
                        if (logFound == true)
                        {
                            break;
                        }
                    }
                    logs.erase(log);
                    logger.LogInfo() << "Process " + step.process + " can continue";
                    processToSocket[step.process]->trySend(overseer::payload::ClientPayload::kContinue);
                }
            }
            else
            {
                logger.LogError() << "TEST_RESULT=FAILED --> Pulled something else instead of kReady for " + step.process;
            }
        }
        else
        {
            logger.LogError() << "TEST_RESULT=FAILED --> Fail to pull from Overseer socket for " + step.process;
        }

        auto result = processToSocket[step.process]->tryPeek(peek);
        while (result != pipc_sa::ReturnCode::kOk)
        {

            logger.LogInfo() << "Not yet done!";
            sleep(1);
            result = processToSocket[step.process]->tryPeek(peek);
        }

        if (processToSocket[step.process]->tryReceive(payload) != pipc_sa::ReturnCode::kOk)
        {
            logger.LogError() << "TEST_RESULT=FAILED --> Failed to pull kDone for process " + step.process + " with pipc error: "
                              << pipc_sa::ToString(result);
        }
        else
        {
            if (payload != overseer::payload::ClientPayload::kDone)
            {
                logger.LogError() << "TEST_RESULT=FAILED --> Pulled something else instead of kDone";
            }
            else
            {
                logger.LogInfo() << "Pulled kDone for process: " + step.process;
            }
        }
        counter++;
    }

    // wait until we got a signal
    std::unique_lock<std::mutex> lk(mutex);
    cv2.wait(lk, [] { return terminate.load(); });

    thread.join();
    // deinitialize ara::core
    rez = ara::core::Deinitialize();
    if (rez.HasValue() == false)
    {
        ara::core::ErrorCode ec = rez.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return EXIT_FAILURE;
    }

    return 0;
}