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
 * \\file  svi_shadowmodedatatransfer_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for Svi_ShadowModeDataTransfer
 *
 */
#ifndef SHADOW_MODE_DATA_SVI_SHADOWMODEDATATRANSFER_SKELETON_H_INCLUDED
#define SHADOW_MODE_DATA_SVI_SHADOWMODEDATATRANSFER_SKELETON_H_INCLUDED


#include <string>
#include <vector>

#include "ara/com/types.h"

#include "gmock/gmock.h"


enum class MethodCallProcessingMode : std::uint8_t
{
    kPoll,
    kEvent,
    kEventSingleThread
};

namespace shadow
{
namespace mode
{
namespace data
{
namespace skeleton {

// /**
//  * @brief To separate all the events they are encapsulated in a namespace called Events.
//  */
// namespace events {

//      using DtcDataTransfer = ara::com::SkeletonEvent<string>;
//      using ItcDataTransfer = ara::com::SkeletonEvent<string>;

// } // namespace events

template <typename SampleType_T>
class Mock_Event
{
public:
    // MOCK_METHOD1_T(Subscribe, void(std::size_t));
    // MOCK_METHOD1_T(GetNewSamples,
    //                ara::core::Result<std::size_t>(std::function<void(ara::com::SamplePtr<SampleType_T const>)>));
    // MOCK_METHOD1_T(SetReceiveHandler, void(std::function<void(void)>));
    // MOCK_METHOD0_T(Allocate, ara::core::Result<ara::com::SamplePtr<SampleType_T>>());
    ara::core::Result<ara::com::SamplePtr<SampleType_T>> Allocate()
    {
        std::string dt = "123";
        ara::com::SamplePtr<std::string> pdt = ara::com::SamplePtr<std::string>(new std::string);
        if(pdt)
        {
            pdt->assign(dt.begin(), dt.end());
        }
        using Sample_T = std::string;
        return ara::core::Result<ara::com::SamplePtr<Sample_T>>::FromValue(std::move(pdt));
    };
    MOCK_METHOD1_T(Send, uint8_t(ara::com::SamplePtr<SampleType_T>));
};




class Svi_ShadowModeDataTransferSkeleton{
public:


    /**
     * @brief Ctor taking instance identifier as parameter.
     */
    Svi_ShadowModeDataTransferSkeleton(const ara::com::InstanceIdentifier& instanceID, MethodCallProcessingMode mode = MethodCallProcessingMode::kEvent){};
    /**
     * @brief Destructor.
     */
    virtual ~Svi_ShadowModeDataTransferSkeleton(){};

    /**
     * @brief Offer the service instance.
     *
     * Method is idempotent - could be called repeatedly.
     */
    void OfferService(){};

    /**
      * @brief Stop Offering the service instance.
      *
      * Method is idempotent - could be called repeatedly.
      */
    void StopOfferService(){};

    /* Events */
    using string = std::string;
    ::testing::NiceMock<Mock_Event<string>> DtcDataTransfer{};
    ::testing::NiceMock<Mock_Event<string>> ItcDataTransfer{};
    // events::DtcDataTransfer DtcDataTransfer{};
    // events::ItcDataTransfer ItcDataTransfer{};
        /**
     * @brief Method functions.
     *
     * @remark
     * @ID{[SWS_CM_00191]}
     */
      virtual void checkItcMsgStatus(void) = 0;



private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();

};

} // namespace skeleton
} // namespace data
} // namespace mode
} // namespace shadow
#endif
