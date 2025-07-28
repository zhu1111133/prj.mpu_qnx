//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

// #define STDOUT_MAX_LOG_LEVEL 6

#include "ac3log/simplelogger.hpp"
#include "ara/core/exception.h"
#include "ara/core/initialization.h"
#include "com/bosch/vrte/com/it/e2e_method_void_input/ie2emethodvoidinput_skeleton.h"
#include "com/bosch/vrte/com/it/e2emethod/ie2emethod_skeleton.h"
#include "utils.h"

uint32_t g_rx_killswitch = 0;

namespace it_method = com::bosch::vrte::com::it::e2emethod;
using namespace com::bosch::vrte::com::it::e2e_method_void_input;

#define MQ_APP_NAME "/app1" // unique identifier

class E2EMethodPublisher : public it_method::skeleton::IE2EMethodSkeleton
{
    using BaseClass = it_method::skeleton::IE2EMethodSkeleton;

public:
    using BaseClass::BaseClass;

    // IE2EMethodSkeleton interface
    ara::core::Future<it_method::OutputCalculateStringSize> CalculateStringSize(const string StringInput) override
    {
        ara::core::Promise<it_method::OutputCalculateStringSize> mPromise;
        it_method::OutputCalculateStringSize retValue;
        retValue.StringSize = static_cast<uint32_t>(StringInput.size());
        mPromise.set_value(retValue);

        INFO_PRINTF("Method called with value %s --- Returning size: %d", StringInput.c_str(), retValue.StringSize);
        return mPromise.get_future();
    }

    void E2EErrorHandler(ara::com::e2e::E2EErrorCode errorCode,
                         ara::com::e2e::DataID dataID,
                         ara::com::e2e::MessageCounter messageCounter) override
    {
        // No log msg kNoNewData, called frequently in polling mode
        if (errorCode != ara::com::e2e::E2EErrorCode::kNoNewData)
        {
            INFO_PRINTF("E2EErrorHandler called with E2EErrorCode:%d DataID:%d MessageCounter:%d",
                        errorCode,
                        dataID,
                        messageCounter);
        }
        m_handlerData      = E2EErrorHandlerData{static_cast<uint8_t>(errorCode),
                                            static_cast<uint32_t>(dataID),
                                            static_cast<uint32_t>(messageCounter)};
        m_errorHandlerFlag = true;
    }
    bool m_errorHandlerFlag{false};
    E2EErrorHandlerData m_handlerData{0, 0, 0};
};

class E2EMethodVoidInputPublisher : public skeleton::IE2EMethodVoidInputSkeleton
{
    using BaseClass = skeleton::IE2EMethodVoidInputSkeleton;

public:
    using BaseClass::BaseClass;

    // IE2EMethodVoidInputSkeleton interface
    ara::core::Future<OutputCheckTankFullness> CheckTankFullness(void) override
    {
        ara::core::Promise<OutputCheckTankFullness> mPromise;
        OutputCheckTankFullness retValue;
        retValue.LiquidPercentage = 88u;
        mPromise.set_value(retValue);

        INFO_PRINTF("CheckTankFullness Method called --- Returning LiquidPercentage: %d", retValue.LiquidPercentage);
        return mPromise.get_future();
    }
};

static void sigHandler(int f_sig)
{
    std::ignore = f_sig;
    // caught SIGINT or SIGTERM, now exit gracefully
    g_rx_killswitch = 1;
}

int main(int, char*[])
{
    // register sigHandler for SIGINT and SIGTERM
    struct sigaction act;
    sigemptyset(&act.sa_mask);
    act.sa_handler = sigHandler;
    act.sa_flags   = 0;

    if (-1 == sigaction(SIGINT, &act, NULL))
    {
        LOG_ERR("Calling sigaction() failed");
        exit(EXIT_FAILURE);
    }

    if (-1 == sigaction(SIGTERM, &act, NULL))
    {
        LOG_ERR("Calling sigaction() failed");
        exit(EXIT_FAILURE);
    }
    log_init();
    ara::core::Initialize();

    // initialize runtime and connect to RouDi
    ara::Runtime::GetInstance(MQ_APP_NAME);
    E2EMethodPublisher methodPublisherPoll(ara::com::InstanceIdentifier("SOMEIP:1111"),
                                           ara::com::MethodCallProcessingMode::kPoll);
    E2EMethodPublisher methodPublisherEventSingleThread(ara::com::InstanceIdentifier("SOMEIP:1112"),
                                                        ara::com::MethodCallProcessingMode::kEventSingleThread);
    E2EMethodVoidInputPublisher tankSkeleton(ara::com::InstanceIdentifier("SOMEIP:1113"),
                                             ara::com::MethodCallProcessingMode::kPoll);

    methodPublisherPoll.OfferService();
    methodPublisherEventSingleThread.OfferService();
    tankSkeleton.OfferService();

    bool noSleep = false;
    while (0 == g_rx_killswitch)
    {
        if (methodPublisherPoll.m_errorHandlerFlag)
        {
            auto data       = methodPublisherPoll.NotifyE2EErrorHandlerCalled.Allocate();
            *(data.Value()) = methodPublisherPoll.m_handlerData;
            methodPublisherPoll.NotifyE2EErrorHandlerCalled.Send(std::move(data).Value());
            methodPublisherPoll.m_errorHandlerFlag = false;
        }

        ara::core::Future<bool> future = methodPublisherPoll.ProcessNextMethodCall();
        if (future.get())
        {
            // there is at least one pending request
            noSleep = true;
        }

        ara::core::Future<bool> liquidFuture = tankSkeleton.ProcessNextMethodCall();
        if (liquidFuture.get())
        {
            // there is at least one pending request
            noSleep = true;
        }

        if (noSleep)
        {
            noSleep = false;
            continue;
        }
        usleep(250000);
    }
}
