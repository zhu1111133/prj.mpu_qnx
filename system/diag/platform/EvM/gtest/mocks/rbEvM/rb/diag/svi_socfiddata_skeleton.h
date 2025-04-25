
#ifndef RB_DIAG_SVI_SOCFIDDATA_SKELETON_H_INCLUDED
#define RB_DIAG_SVI_SOCFIDDATA_SKELETON_H_INCLUDED



#include <memory>
#include <vector>
#include "ara/com/types.h"
#include "ara/core/result.h"
#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "gmock/gmock.h"
#include "rb/diag/svi_socfiddata_common.h"
#include "ara/core/vector.h"

enum class MethodCallProcessingMode : std::uint8_t
{
    kPoll,
    kEvent,
    kEventSingleThread
};

enum class EReactionIdComStatus:int32_t {
                                EFIDREACTIONID_STATUS_OK = 0, 
                                EFIDREACTIONID_STATUS_E2E_COUNTER_ERROR = -1, 
                                EFIDREACTIONID_STATUS_E2E_CRC_ERROR = -2, 
                                EFIDREACTIONID_STATUS_EINC_LINK_ERROR = -3, 
                                EFIDREACTIONID_STATUS_EINC_REV_ERROR = -4, 
                                EFIDREACTIONID_STATUS_SYSTEM_ERROR = -5
                              };

enum class EReactionIdEnableCondition:uint8_t {
                                      EFIDREACTIONID_ENABLE = 0x55U, 
                                      EFIDREACTIONID_DISABLE = 0xAAU
                                    };

using ReactionIdListItem = struct ReactionIdListItem {
                              ara::core::Vector<uint8_t> REACTION_ID_STATUS;
                              EReactionIdComStatus REACTION_ID_COM_STATUS;
                              EReactionIdEnableCondition REACTION_ID_ENABLE_CONDITON;
                            };

namespace rb
{

namespace diag
{

namespace skeleton
{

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
        std::vector<uint8_t> data{1,2,3};

        ara::com::SamplePtr<ReactionIdListItem> pdt = ara::com::SamplePtr<ReactionIdListItem>(new ReactionIdListItem);
        if(pdt)
        {
            pdt->REACTION_ID_STATUS.assign(data.begin(),data.end());
            pdt->REACTION_ID_COM_STATUS = EReactionIdComStatus::EFIDREACTIONID_STATUS_OK;
            pdt->REACTION_ID_ENABLE_CONDITON = EReactionIdEnableCondition::EFIDREACTIONID_ENABLE;
        }
        using Sample_T = ReactionIdListItem;
        return ara::core::Result<ara::com::SamplePtr<Sample_T>>::FromValue(std::move(pdt));
    };
    MOCK_METHOD1_T(Send, ara::core::Result<void>(ara::com::SamplePtr<SampleType_T>));
};

class Svi_SocFidDataSkeleton{
public:
    Svi_SocFidDataSkeleton(const ara::com::InstanceIdentifier& instanceID, MethodCallProcessingMode mode = MethodCallProcessingMode::kEvent){};
    void OfferService(){};
    void StopOfferService(){};

    /* Events */
    testing::NiceMock<Mock_Event<ReactionIdListItem>> ReactionIdList_Data{};

    virtual ara::core::Future<OutputsetEplStatus> setEplStatus(const eplStatus_type input0) = 0;

private:
    /**
     * @brief Function that handles the members intialization after InstanceIdentifierContainer and MethodCallProcessingMode are set.
     */
    void init();

};

} // namespace skeleton
} // namespace diag
} // namespace rb
#endif
