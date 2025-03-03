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
#ifndef TEST_CONTROLLER_SKELETON_IMPL_HPP
#define TEST_CONTROLLER_SKELETON_IMPL_HPP

// #define STDOUT_MAX_LOG_LEVEL 6
#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "com/testing/bt/service_versioning/blacklistng_skeleton.h"
#include "com/testing/bt/service_versioning/emptyfindserviceconfig_skeleton.h"
#include "com/testing/bt/service_versioning/findbehaviorexactng_skeleton.h"
#include "com/testing/bt/service_versioning/findbehaviorexactok_skeleton.h"
#include "com/testing/bt/service_versioning/findbehaviorminng_skeleton.h"
#include "com/testing/bt/service_versioning/findbehaviorminok_skeleton.h"
#include "com/testing/bt/service_versioning/instanceallok_skeleton.h"
#include "com/testing/bt/service_versioning/majordiffng_skeleton.h"
#include "com/testing/bt/service_versioning/minorallok_skeleton.h"
#include "com/testing/testcontroller_skeleton.h"
#include "utils_new.h"

using namespace com::testing::bt::service_versioning::skeleton;
using namespace com::testing::bt::service_versioning;
using namespace TestControllerMsgs;

ara::core::Future<NestStructData> GetHandlerStructData(void)
{
    INFO_PRINTF("Field GetHandlerStructData function called");
    ara::core::Promise<NestStructData> promise;
    NestStructData nestStructData{1111, {4444, 5555}, 2222, 3333};
    promise.set_value(nestStructData);
    INFO_PRINTF("Field GetHandlerStructData function finished");
    return promise.get_future();
}

ara::core::Future<NestStructData> SetHandlerStructData(const NestStructData& data)
{
    INFO_PRINTF("Field SetHandlerStructData function called");
    ara::core::Promise<NestStructData> promise;
    promise.set_value(data);
    INFO_PRINTF("Field SetHandlerStructData function finished");
    return promise.get_future();
}

ara::core::Future<uint32_t> GetHandlerUint32Data(void)
{
    INFO_PRINTF("Field GetHandlerUint32Data function called");
    ara::core::Promise<uint32_t> promise;
    uint32_t notifyData{1111};
    promise.set_value(notifyData);
    INFO_PRINTF("Field GetHandlerUint32Data function finished");
    return promise.get_future();
}

ara::core::Future<uint32_t> SetHandlerUint32Data(const uint32_t& data)
{
    INFO_PRINTF("Field SetHandlerUint32Data function called");
    ara::core::Promise<uint32_t> promise;
    promise.set_value(data);
    INFO_PRINTF("Field SetHandlerUint32Data function finished");
    return promise.get_future();
}

class TestControllerSkeletonImpl : public com::testing::skeleton::TestControllerSkeleton
{
public:
    using BaseClass          = com::testing::skeleton::TestControllerSkeleton;
    using InstanceIdentifier = ara::com::InstanceIdentifier;

    TestControllerSkeletonImpl(const InstanceIdentifier& instanceID) : BaseClass(instanceID)
    {
    }

    ara::core::Future<com::testing::OutputcallCommand> callCommand(TestControllerMsgContainer myMsg) override
    {
        const uint8_t numOfClient = 2;
        std::unique_lock<std::mutex> guard(mtx);

        ara::core::Promise<com::testing::OutputcallCommand> promise;
        com::testing::OutputcallCommand returnValue;
        TestControllerMsg responseMsgContainer;
        uint8_t errorCode = 0;

        TestControllerMsg* requestMsg = reinterpret_cast<TestControllerMsg*>(&myMsg);
        uint8_t msgIndex              = requestMsg->index();
        if (msgIndex == TestControllerMsgs::kMsgRequest)
        {
            uint8_t reqType     = requestMsg->get<TestControllerMsgs::MsgRequest>().reqType;
            uint8_t serviceType = requestMsg->get<TestControllerMsgs::MsgRequest>().serviceType;

            uint8_t& count = reqCount[std::make_tuple(reqType, serviceType)];
            count++;
            DEBUG_PRINTF("callCommand (reqType:%d serviceType:%d reqCount:%d)", reqType, serviceType, count);
            if (count == numOfClient)
            {
                switch (reqType)
                {
                case TestControllerMsgs::kOfferService:
                {
                    switch (serviceType)
                    {
                    case kFindBehaviorExactOK:
                        findBehaviorExactOKSkeleton.reset(new FindBehaviorExactOKSkeleton(FindBehaviorExactOKInstance));
                        findBehaviorExactOKSkeleton->FindBehaviorExactOKField.RegisterGetHandler(GetHandlerUint32Data);
                        findBehaviorExactOKSkeleton->FindBehaviorExactOKField.RegisterSetHandler(SetHandlerUint32Data);
                        findBehaviorExactOKSkeleton->FindBehaviorExactOKField.Update(notifyData);
                        findBehaviorExactOKSkeleton->OfferService();
                        break;
                    case kFindBehaviorMinOK:
                        findBehaviorMinOKSkeleton.reset(new FindBehaviorMinOKSkeleton(FindBehaviorMinOKInstance));
                        findBehaviorMinOKSkeleton->FindBehaviorMinOKField.RegisterGetHandler(GetHandlerStructData);
                        findBehaviorMinOKSkeleton->FindBehaviorMinOKField.RegisterSetHandler(SetHandlerStructData);
                        findBehaviorMinOKSkeleton->FindBehaviorMinOKField.Update(nestStructData);
                        findBehaviorMinOKSkeleton->OfferService();
                        break;
                    case kMinorAllOK:
                        minorAllOKSkeleton.reset(new MinorAllOKSkeleton(MinorAllOKInstance));
                        minorAllOKSkeleton->MinorAllOKField.RegisterGetHandler(GetHandlerUint32Data);
                        minorAllOKSkeleton->MinorAllOKField.RegisterSetHandler(SetHandlerUint32Data);
                        minorAllOKSkeleton->MinorAllOKField.Update(notifyData);
                        minorAllOKSkeleton->OfferService();
                        break;
                    case kInstanceAllOK:
                        instanceAllOKSkeleton.reset(new InstanceAllOKSkeleton(InstanceAllOKInstance));
                        instanceAllOKSkeleton->InstanceAllOKField.RegisterGetHandler(GetHandlerUint32Data);
                        instanceAllOKSkeleton->InstanceAllOKField.RegisterSetHandler(SetHandlerUint32Data);
                        instanceAllOKSkeleton->InstanceAllOKField.Update(notifyData);
                        instanceAllOKSkeleton->OfferService();
                        break;
                    case kMajorDiffNG:
                        majorDiffNGSkeleton.reset(new MajorDiffNGSkeleton(MajorDiffNGInstance));
                        majorDiffNGSkeleton->MajorDiffNGField.RegisterGetHandler(GetHandlerUint32Data);
                        majorDiffNGSkeleton->MajorDiffNGField.RegisterSetHandler(SetHandlerUint32Data);
                        majorDiffNGSkeleton->MajorDiffNGField.Update(notifyData);
                        majorDiffNGSkeleton->OfferService();
                        break;
                    case kFindBehaviorExactNG:
                        findBehaviorExactNGSkeleton.reset(new FindBehaviorExactNGSkeleton(FindBehaviorExactNGInstance));
                        findBehaviorExactNGSkeleton->FindBehaviorExactNGField.RegisterGetHandler(GetHandlerUint32Data);
                        findBehaviorExactNGSkeleton->FindBehaviorExactNGField.RegisterSetHandler(SetHandlerUint32Data);
                        findBehaviorExactNGSkeleton->FindBehaviorExactNGField.Update(notifyData);
                        findBehaviorExactNGSkeleton->OfferService();
                        break;
                    case kFindBehaviorMinNG:
                        findBehaviorMinNGSkeleton.reset(new FindBehaviorMinNGSkeleton(FindBehaviorMinNGInstance));
                        findBehaviorMinNGSkeleton->FindBehaviorMinNGField.RegisterGetHandler(GetHandlerUint32Data);
                        findBehaviorMinNGSkeleton->FindBehaviorMinNGField.RegisterSetHandler(SetHandlerUint32Data);
                        findBehaviorMinNGSkeleton->FindBehaviorMinNGField.Update(notifyData);
                        findBehaviorMinNGSkeleton->OfferService();
                        break;
                    case kBlacklistNG:
                        blacklistNGSkeleton.reset(new BlacklistNGSkeleton(BlacklistNGInstance));
                        blacklistNGSkeleton->BlacklistNGField.RegisterGetHandler(GetHandlerUint32Data);
                        blacklistNGSkeleton->BlacklistNGField.RegisterSetHandler(SetHandlerUint32Data);
                        blacklistNGSkeleton->BlacklistNGField.Update(notifyData);
                        blacklistNGSkeleton->OfferService();
                        break;
                    case kEmptyFindServiceBehaviorConfig:
                        emptyFindServiceConfigSkeleton.reset(
                            new EmptyFindServiceConfigSkeleton(EmptyFindServiceConfigInstance));
                        emptyFindServiceConfigSkeleton->EmptyFindServiceConfigField.RegisterGetHandler(
                            GetHandlerUint32Data);
                        emptyFindServiceConfigSkeleton->EmptyFindServiceConfigField.RegisterSetHandler(
                            SetHandlerUint32Data);
                        emptyFindServiceConfigSkeleton->EmptyFindServiceConfigField.Update(notifyData);
                        emptyFindServiceConfigSkeleton->OfferService();
                        break;
                    default:
                        WARN_PRINTF("Unknown ServiceType! (reqType:%d serviceType:%d)", reqType, serviceType);
                        errorCode = 1;
                        break;
                    }
                    break;
                }
                case TestControllerMsgs::kStopOfferService:
                {
                    switch (serviceType)
                    {
                    case kFindBehaviorExactOK:
                        findBehaviorExactOKSkeleton->StopOfferService();
                        findBehaviorExactOKSkeleton.reset();
                        break;
                    case kFindBehaviorMinOK:
                        findBehaviorMinOKSkeleton->StopOfferService();
                        findBehaviorMinOKSkeleton.reset();
                        break;
                    case kMinorAllOK:
                        minorAllOKSkeleton->StopOfferService();
                        minorAllOKSkeleton.reset();
                        break;
                    case kInstanceAllOK:
                        instanceAllOKSkeleton->StopOfferService();
                        instanceAllOKSkeleton.reset();
                        break;
                    case kMajorDiffNG:
                        majorDiffNGSkeleton->StopOfferService();
                        majorDiffNGSkeleton.reset();
                        break;
                    case kFindBehaviorExactNG:
                        findBehaviorExactNGSkeleton->StopOfferService();
                        findBehaviorExactNGSkeleton.reset();
                        break;
                    case kFindBehaviorMinNG:
                        findBehaviorMinNGSkeleton->StopOfferService();
                        findBehaviorMinNGSkeleton.reset();
                        break;
                    case kBlacklistNG:
                        blacklistNGSkeleton->StopOfferService();
                        blacklistNGSkeleton.reset();
                        break;
                    default:
                        WARN_PRINTF("Unknown ServiceType! (reqType:%d serviceType:%d)", reqType, serviceType);
                        errorCode = 1;
                        break;
                    }
                    break;
                }
                case TestControllerMsgs::kSendData:
                {
                    switch (serviceType)
                    {
                    case kFindBehaviorExactOK:
                        sendData(findBehaviorExactOKSkeleton->FindBehaviorExactOKField,
                                 notifyData,
                                 findBehaviorExactOKSkeleton->S2SEvent,
                                 s2sData);
                        break;
                    case kFindBehaviorMinOK:
                        sendData(findBehaviorMinOKSkeleton->FindBehaviorMinOKField,
                                 nestStructData,
                                 findBehaviorMinOKSkeleton->S2SEvent,
                                 s2sData);
                        break;
                    case kMinorAllOK:
                        sendData(minorAllOKSkeleton->MinorAllOKField, notifyData, minorAllOKSkeleton->S2SEvent, s2sData);
                        break;
                    case kInstanceAllOK:
                        sendData(instanceAllOKSkeleton->InstanceAllOKField,
                                 notifyData,
                                 instanceAllOKSkeleton->S2SEvent,
                                 s2sData);
                        break;
                    default:
                        WARN_PRINTF("Unknown ServiceType! (reqType:%d serviceType:%d)", reqType, serviceType);
                        errorCode = 1;
                        break;
                    }
                    break;
                }
                default:
                    WARN_PRINTF("Unknown MessageType! (reqType:%d serviceType:%d)", reqType, serviceType);
                    errorCode = 1;
                    break;
                }
            }
        }
        else
        {
            WARN_PRINTF("Unknown Command! (%d)", msgIndex);
            errorCode = 1;
        }

        responseMsgContainer.emplace(TestControllerMsgs::MsgReply{errorCode});
        ara::core::Array<uint8_t, 64>* responseMsg = reinterpret_cast<ara::core::Array<uint8_t, 64>*>(
            &responseMsgContainer);
        returnValue.response = *responseMsg;
        promise.set_value(returnValue);
        return promise.get_future();
    }

private:
    template<typename fieldType, typename dataType, typename s2sEventType, typename s2sDataType>
    void sendData(fieldType& field, dataType& data, s2sEventType& s2sEvent, s2sDataType& s2sData)
    {
        for (uint32_t i = 0; i < 2; i++)
        {
            field.Update(data);
        }

        for (uint32_t i = 0; i < 2; i++)
        {
            s2sEvent.Send(s2sData);
        }
    }

    std::mutex mtx;
    std::map<std::tuple<uint8_t, uint8_t>, uint8_t> reqCount{};
    NestStructData nestStructData{1111, {4444, 5555}, 2222, 3333};
    uint32_t notifyData{1111};
    uint32_t s2sData{12345678};

    std::unique_ptr<FindBehaviorExactOKSkeleton> findBehaviorExactOKSkeleton{};
    std::unique_ptr<FindBehaviorMinOKSkeleton> findBehaviorMinOKSkeleton{};
    std::unique_ptr<MinorAllOKSkeleton> minorAllOKSkeleton{};
    std::unique_ptr<InstanceAllOKSkeleton> instanceAllOKSkeleton{};
    std::unique_ptr<MajorDiffNGSkeleton> majorDiffNGSkeleton{};
    std::unique_ptr<FindBehaviorExactNGSkeleton> findBehaviorExactNGSkeleton{};
    std::unique_ptr<FindBehaviorMinNGSkeleton> findBehaviorMinNGSkeleton{};
    std::unique_ptr<BlacklistNGSkeleton> blacklistNGSkeleton{};
    std::unique_ptr<EmptyFindServiceConfigSkeleton> emptyFindServiceConfigSkeleton{};
};

#endif
