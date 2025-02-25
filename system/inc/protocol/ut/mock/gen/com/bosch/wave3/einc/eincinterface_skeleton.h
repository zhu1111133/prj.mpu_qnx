/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  eincinterface_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for EincInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_EINC_EINCINTERFACE_SKELETON_H_INCLUDED
#define COM_BOSCH_WAVE3_EINC_EINCINTERFACE_SKELETON_H_INCLUDED

#include "gmock/gmock.h"

#include "ara/core/future.h"
#include "ara/com/types.h"
#include "eincinterface_common.h"

namespace com 
{
namespace bosch 
{
namespace wave3 
{
namespace einc 
{

namespace skeleton {

/// @brief: Mock implementation of ara::com::EventSenderDecorator
template <typename SampleType_T> class CMockEventSenderDecorator
{
public:
    ara::core::Result<ara::com::SamplePtr<SampleType_T>> Allocate()
    {
        ara::com::SamplePtr<SampleType_T> pdt = ara::com::SamplePtr<SampleType_T>(new SampleType_T());
        return ara::core::Result<ara::com::SamplePtr<SampleType_T>>::FromValue(std::move(pdt));
    };
    MOCK_METHOD1_T(Send, void(ara::com::SamplePtr<SampleType_T>));
};

namespace events {
     
     using EventIncData = CMockEventSenderDecorator<IncData>;
     using EventIncStatus = CMockEventSenderDecorator<IncStatus>;
     using EventCyclicMsgTimeoutInd = CMockEventSenderDecorator<CyclicMsgTimeoutInd>;
     using EventIncStatusMasterMcuInd = CMockEventSenderDecorator<IncStatusMasterMcuInd>;
     using EventIncStatusSlaveMcuInd = CMockEventSenderDecorator<IncStatusSlaveMcuInd>;
     
} // namespace events


class EincInterfaceSkeleton {
public:

    using MethodSendIncDataSyncOutput = OutputMethodSendIncDataSync;

    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    EincInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID);
    EincInterfaceSkeleton(const ara::com::InstanceIdentifier& instanceID, const ara::com::MethodCallProcessingMode& mode);

    /**
     * @brief Destructor.
     */
    virtual ~EincInterfaceSkeleton();
            
    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    MOCK_METHOD0(OfferService, ara::core::Result<void>());
    //ara::core::Result<void> OfferService();
            
     /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    MOCK_METHOD0(StopOfferService, void());
 
    /* Events */
    testing::NiceMock<events::EventIncData> EventIncData{};
    testing::NiceMock<events::EventIncStatus> EventIncStatus{};
    testing::NiceMock<events::EventIncStatusMasterMcuInd> EventIncStatusMasterMcuInd{};
    testing::NiceMock<events::EventIncStatusSlaveMcuInd> EventIncStatusSlaveMcuInd{};
    testing::NiceMock<events::EventCyclicMsgTimeoutInd> EventCyclicMsgTimeoutInd{};

    /**
     * @brief Method functions.
     */
    virtual void MethodSendIncDataAsync(const uint8_t input0, const string input1, const uint8_t input2, const vector_uint8_t input3) = 0;
    virtual ara::core::Future<OutputMethodSendIncDataSync> MethodSendIncDataSync(const uint8_t input0, const string input1, const uint8_t input2, const vector_uint8_t input3) = 0;


private:
};

} // namespace skeleton
} // namespace einc
} // namespace wave3
} // namespace bosch
} // namespace com
#endif
