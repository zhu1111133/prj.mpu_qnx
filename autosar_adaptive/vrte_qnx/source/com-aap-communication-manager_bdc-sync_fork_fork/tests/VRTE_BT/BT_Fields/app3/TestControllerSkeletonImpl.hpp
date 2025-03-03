//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/field/notification/ifieldtestdefault_skeleton.h"
#include "com/testing/bt/field/notification/ifieldtestpoll_proxy.h"
#include "com/testing/bt/field/notification/ifieldtestsinglethread_proxy.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

#include <chrono>
#include <thread>

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass              = com::testing::skeleton::TestControllerSkeleton;
    using FieldSkeleton          = com::testing::bt::field::notification::skeleton::IFieldTestDefaultSkeleton;
    using FieldProxyPoll         = com::testing::bt::field::notification::proxy::IFieldTestPollProxy;
    using FieldProxySingleThread = com::testing::bt::field::notification::proxy::IFieldTestSingleThreadProxy;
    using FieldStructSkeleton    = IFieldTestEmptyStructSkeletonImpl;
    using InstanceIdentifier     = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID, const InstanceIdentifier& testInstance)
        : BaseClass(instanceID), skeleton_(testInstance), skeletonStruct_(fieldTest_4_Instance)
    {
        skeleton_.FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
            ara::core::Promise<TestFieldData> promise;
            if (isResponseDelay)
            {
                responseDelaySem.waitFor(std::chrono::seconds(100));
            }
            promise.set_value(dataToBeSet);

            return promise.get_future();
        });

        skeletonStruct_.OfferService();
    }

    ~TestControllerSkeletonImpl()
    {
        if (isResponseDelay)
        {
            responseDelaySem.post();
            isResponseDelay = false;
        }
    }

    template<typename TProxy>
    void setDefaultReceiveHandler(TProxy& proxy, pipc::utils::Semaphore& sem)
    {
        proxy.FieldTest.SetReceiveHandler([&]() {
            auto result = proxy.FieldTest.GetNewSamples([&](ara::com::SamplePtr<TestFieldData> sample) {
                std::lock_guard<std::mutex> lock(mutex_);
                proxySamples_.emplace_back(std::move(*sample));
                sem.post();
            });
        });
    }

    template<typename TProxy>
    std::unique_ptr<TProxy> findAndSubscribe(const ara::com::InstanceIdentifier& instanceIdentifier,
                                             pipc::utils::Semaphore& sem)
    {
        std::unique_ptr<TProxy> proxy = GetProxy<TProxy>(instanceIdentifier);
        if (proxy != nullptr)
        {
            // register the standard receive handler. If another receive handler is used in a test, it is set in the
            // respective function.
            setDefaultReceiveHandler(*proxy, sem);

            proxy->FieldTest.Subscribe(10);
            WaitForEventSubscription(proxy->FieldTest);
        }
        return proxy;
    }

    template<typename TProxy>
    bool callFieldSet(TProxy& proxy, uint16_t count)
    {
        pipc::utils::Semaphore localSem{0, false};

        std::vector<TestFieldData> testData_;
        std::vector<ara::core::Future<TestFieldData>> futures(count);
        std::vector<ara::core::Result<TestFieldData>> returnedData;

        // Unregister the previous receive handler
        proxy.FieldTest.UnsetReceiveHandler();

        // Drain all old messages
        while (true)
        {
            auto result = proxy.FieldTest.GetNewSamples([&](ara::com::SamplePtr<TestFieldData>){});
            if (!result.HasValue() || result.Value() == 0)
            {
                break;
            }
        }
        // Clear the proxySamples
        {
            std::unique_lock<std::mutex> lock(mutex_);
            proxySamples_.clear();
        }

        proxy.FieldTest.SetReceiveHandler([&]() {
            auto result = proxy.FieldTest.GetNewSamples([&](ara::com::SamplePtr<TestFieldData> sample) {
                std::lock_guard<std::mutex> lock(mutex_);
                proxySamples_.emplace_back(std::move(*sample));
                if (proxySamples_.size() >= count)
                {
                    localSem.post();
                }
            });
        });

        for (uint16_t cnt = 0; cnt < count; cnt++)
        {
            TestFieldData testFieldData;
            testFieldData.Data.resize(NUMBER_OF_ELEMENTS_TEST3, TESTDATA_TEST3);
            testFieldData.Data[0] = static_cast<uint16_t>(cnt + 100);
            testData_.push_back(testFieldData);
        }
        std::for_each(std::begin(futures), std::end(futures), [&](ara::core::Future<TestFieldData>& f) {
            f = proxy.FieldTest.Set(std::move(testData_.back()));
            testData_.pop_back();
        });

        std::for_each(std::begin(futures), std::end(futures), [&](ara::core::Future<TestFieldData>& f) {
            f.wait_for(timeout_);
            returnedData.emplace_back(f.GetResult());
        });

        // Reception Barrier until all Notification received.
        localSem.waitFor(timeout_);
        // Check Test Result.
        // It is allowed that futures are received in random order. Thus the cnt checks are not possible.
        bool success = false;
        std::unique_lock<std::mutex> lock(mutex_);
        if (returnedData.size() == count && proxySamples_.size() == count)
        {
            success = true;
        }

        lock.unlock();

        // Reset the receive handler, because it accesses variables in local scope
        proxy.FieldTest.UnsetReceiveHandler();

        return success;
    }

    template<typename TProxy>
    bool callFieldGet(const TProxy& proxy, uint16_t count)
    {
        {
            std::unique_lock<std::mutex> lock(mutex_);
            proxySamples_.clear();
        }
        bool success = false;

        for (uint16_t cnt = 0; cnt < count; cnt++)
        {
            auto future = proxy->FieldTest.Get();
            if (future.wait_for(timeout_) == ara::core::future_status::kReady)
            {
                auto result = future.GetResult();
                TestFieldData testFieldData;
                testFieldData.Data.resize(10, 321);
                if (std::equal(testFieldData.Data.begin(), testFieldData.Data.end(), result->Data.begin()))
                {
                    success = true;
                }
                else
                {
                    return false;
                }
            }
            else
            {
                return false;
            }
        }

        return success;
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);

        switch (requestMsg->index())
        {
        case TestControllerMsgs::kOfferService:
        {
            TestFieldData testFieldData;
            // this Update is important and shall be changed, once the COM Limitation about Notification upon Subscription
            // is implemented. Then NO Initialize Field in test App1::NotificationUponSubscription is necessary anymore!
            testFieldData.Data.resize(NUMBER_OF_ELEMENTS_TEST4, TESTDATA_TEST4_1);
            skeleton_.FieldTest.Update(testFieldData);
            skeleton_.OfferService();
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kStopOfferService:
        {
            skeleton_.StopOfferService();
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kFindAndSubscribe:
        {
            SERVICETYPE service = requestMsg->get<TestControllerMsgs::FindAndSubscribe>().service;

            switch (service)
            {
            case SERVICETYPE::POLLING:
                proxyPoll_ = findAndSubscribe<FieldProxyPoll>(fieldTest_2_Instance, semProxyPoll_);
                responseMsgContainer.emplace(proxyPoll_ != nullptr ? TestControllerMsgs::MsgReply{0}
                                                                   : TestControllerMsgs::MsgReply{1});
                break;

            case SERVICETYPE::SINGLETHREAD:
                proxySingleThread_ = findAndSubscribe<FieldProxySingleThread>(fieldTest_3_Instance,
                                                                              semProxySingleThread_);
                responseMsgContainer.emplace(proxySingleThread_ != nullptr ? TestControllerMsgs::MsgReply{0}
                                                                           : TestControllerMsgs::MsgReply{1});
                break;
            default:
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                break;
            }
        }
        break;

        case TestControllerMsgs::kCallUpdateForField:
        {
            uint16_t count = requestMsg->get<TestControllerMsgs::CallUpdateForField>().count;

            for (uint16_t cnt = 0; cnt < count; cnt++)
            {
                TestFieldData testFieldData;
                testFieldData.Data.resize(NUMBER_OF_ELEMENTS_TEST2, TESTDATA_TEST2);
                testFieldData.Data[0] = 2;
                testFieldData.Data[1] = cnt;
                skeleton_.FieldTest.Update(testFieldData);
            }
        }
        break;

        case TestControllerMsgs::kCallFieldSet:
        {
            uint16_t count      = requestMsg->get<TestControllerMsgs::CallFieldSet>().count;
            SERVICETYPE service = requestMsg->get<TestControllerMsgs::CallFieldSet>().service;

            bool result = false;

            switch (service)
            {
            case SERVICETYPE::POLLING:
                result = callFieldSet(*proxyPoll_, count);
                // Reset the Receive Handler set by callFieldSet().
                setDefaultReceiveHandler(*proxyPoll_, semProxyPoll_);
                break;

            case SERVICETYPE::SINGLETHREAD:
                result = callFieldSet(*proxySingleThread_, count);
                // Reset the Receive Handler set by callFieldSet().
                setDefaultReceiveHandler(*proxySingleThread_, semProxySingleThread_);
                break;
            }

            result ? responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0})
                   : responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
        }
        break;

        case TestControllerMsgs::kResetNotificationSemaphores:
        {
            while (semProxyPoll_.getValue() > 0)
            {
                semProxyPoll_.waitFor(std::chrono::milliseconds{1});
            }
            while (semProxySingleThread_.getValue() > 0)
            {
                semProxySingleThread_.waitFor(std::chrono::milliseconds{1});
            }

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kWaitForNotification:
        {
            SERVICETYPE service = requestMsg->get<TestControllerMsgs::WaitForNotification>().service;

            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});

            switch (service)
            {
            case SERVICETYPE::POLLING:
                if (semProxyPoll_.waitFor(timeout_))
                {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                }
                break;

            case SERVICETYPE::SINGLETHREAD:
                if (semProxySingleThread_.waitFor(timeout_))
                {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
                }
                break;
            }
        }
        break;

        case TestControllerMsgs::kExpectNoNotification:
        {
            SERVICETYPE service    = requestMsg->get<TestControllerMsgs::ExpectNoNotification>().service;
            uint16_t secondsToWait = requestMsg->get<TestControllerMsgs::ExpectNoNotification>().secondsToWait;
            std::chrono::seconds waitTime{secondsToWait};

            // success if nothing received
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});

            switch (service)
            {
            case SERVICETYPE::POLLING:
                if (semProxyPoll_.waitFor(waitTime))
                {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                }
                break;

            case SERVICETYPE::SINGLETHREAD:
                if (semProxySingleThread_.waitFor(waitTime))
                {
                    responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
                }
                break;
            }
        }
        break;

        case TestControllerMsgs::kWaitForSubscriptionState:
        {
            auto msg            = requestMsg->get<TestControllerMsgs::WaitForSubscriptionState>();
            SERVICETYPE service = msg.service;
            uint16_t seconds    = msg.seconds;
            ::ara::com::SubscriptionState expectedSubscriptionState = msg.state;

            auto timeStart                                         = std::chrono::system_clock::now();
            auto timeEnd                                           = timeStart + std::chrono::seconds{seconds};
            ::ara::com::SubscriptionState currentSubscriptionState = expectedSubscriptionState;
            do
            {
                switch (service)
                {
                case SERVICETYPE::POLLING:
                    currentSubscriptionState = proxyPoll_->FieldTest.GetSubscriptionState();
                    break;
                case SERVICETYPE::SINGLETHREAD:
                    currentSubscriptionState = proxySingleThread_->FieldTest.GetSubscriptionState();
                    break;
                }
                if (currentSubscriptionState != expectedSubscriptionState)
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds{10});
                }
            } while ((std::chrono::system_clock::now() < timeEnd)
                     && (currentSubscriptionState != expectedSubscriptionState));

            responseMsgContainer.emplace((currentSubscriptionState == expectedSubscriptionState)
                                             ? TestControllerMsgs::MsgReply{0}
                                             : TestControllerMsgs::MsgReply{1});
        }
        break;

        case TestControllerMsgs::kCallFieldGet:
        {
            uint16_t count      = requestMsg->get<TestControllerMsgs::CallFieldGet>().count;
            SERVICETYPE service = requestMsg->get<TestControllerMsgs::CallFieldGet>().service;

            bool result = false;

            switch (service)
            {
            case SERVICETYPE::POLLING:
                result = callFieldGet(proxyPoll_, count);
                break;

            case SERVICETYPE::SINGLETHREAD:
                result = callFieldGet(proxySingleThread_, count);
                break;
            }

            if (result)
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
            }
            else
            {
                responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            }
        }
        break;

        case TestControllerMsgs::kInitializeField:
        {
            TestFieldData testFieldData;
            testFieldData.Data.resize(NUMBER_OF_ELEMENTS_TEST4, TESTDATA_TEST4_1);
            skeleton_.FieldTest.Update(testFieldData);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kTriggerFieldStructUpdate:
        {
            EmptyStruct fieldTestStructData;
            skeletonStruct_.FieldTestStruct.Update(fieldTestStructData);
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        case TestControllerMsgs::kResponseDelay:
        {
            bool isDelay = requestMsg->get<TestControllerMsgs::ResponseDelay>().isDelay;
            if (!isDelay && isResponseDelay)
            {
                responseDelaySem.post();
            }
            isResponseDelay = isDelay;
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{0});
        }
        break;

        default:
            responseMsgContainer.emplace(TestControllerMsgs::MsgReply{1});
            break;
        }

        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

private:
    FieldSkeleton skeleton_;
    FieldStructSkeleton skeletonStruct_;
    std::unique_ptr<FieldProxyPoll> proxyPoll_;
    std::unique_ptr<FieldProxySingleThread> proxySingleThread_;
    std::vector<TestFieldData> proxySamples_;
    std::mutex mutex_;

    pipc::utils::Semaphore semProxyPoll_{0, false};
    pipc::utils::Semaphore semProxySingleThread_{0, false};

    std::chrono::seconds timeout_ = 5s;

    bool isResponseDelay = false;
    pipc::utils::Semaphore responseDelaySem{0, false};
};

#endif
