#ifndef UCMM_VDA_PROVIDER_TYPESDEFINE_STUB_HPP
#define UCMM_VDA_PROVIDER_TYPESDEFINE_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class DataMgr
{
public:
    using Ptr = std::shared_ptr<DataMgr>;
};

struct ComponentParameterRef
{
    explicit ComponentParameterRef(swupdate::log::Logger::Ptr& logRef)
        : log(logRef)
    {
    }

    swupdate::log::Logger::Ptr& log;
};

enum class ApplicationErrorType : Int32
{
    Ok = 0,
};

enum class SafetyStatesType : UInt8
{
    Safe = 0U,
    NotSafe,
    NotSupported,
};

enum class CampaignStateType : UInt8
{
    kIdle = 0U,
    kTransferApproving,
    kProcessApproving,
    kActivateApproving,
    kVehicleChecking,
};

using SafetyConditionsVectorType = Vector<String>;
using SafetyStatesVectorType = Vector<SafetyStatesType>;
using SwDescVectorType = Vector<Int32>;

struct CampaignHistoryType
{
    Vector<Int32> history{};
};

namespace ARATypes
{
using SafetyConditionsVectorType = ::bosch::bsw::ucmm::SafetyConditionsVectorType;
using SafetyStatesType = ::bosch::bsw::ucmm::SafetyStatesType;
using SafetyStatesVectorType = ::bosch::bsw::ucmm::SafetyStatesVectorType;
using CampaignStateType = ::bosch::bsw::ucmm::CampaignStateType;
using SwDescVectorType = ::bosch::bsw::ucmm::SwDescVectorType;
using CampaignHistoryType = ::bosch::bsw::ucmm::CampaignHistoryType;
}  // namespace ARATypes

template <typename T>
using Future = ara::core::Future<T, ara::core::ErrorCode>;

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

using SafetyConditionsVectorType = ::bosch::bsw::ucmm::SafetyConditionsVectorType;
using SafetyStatesVectorType = ::bosch::bsw::ucmm::SafetyStatesVectorType;
using SafetyStatesType = ::bosch::bsw::ucmm::SafetyStatesType;
using CampaignStateType = ::bosch::bsw::ucmm::CampaignStateType;
using SwDescVectorType = ::bosch::bsw::ucmm::SwDescVectorType;

#endif
