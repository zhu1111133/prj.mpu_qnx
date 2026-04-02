#ifndef UCMM_VSM_PROVIDER_ARA_UCM_VSM_INCLUDES_H
#define UCMM_VSM_PROVIDER_ARA_UCM_VSM_INCLUDES_H

#include "typesdefine.hpp"

namespace ara
{
namespace core
{
template <typename T>
using Vector = std::vector<T>;

template <typename K, typename V>
using Map = std::map<K, V>;

using ErrorCode = ::bosch::bsw::ara::core::ErrorCode;
using String = ::bosch::bsw::ara::core::String;

template <typename T, typename E = ErrorCode>
using Future = ::bosch::bsw::ara::core::Future<T, E>;

template <typename T, typename E = ErrorCode>
using Promise = ::bosch::bsw::ara::core::Promise<T, E>;

template <typename... Ts>
using Variant = ::bosch::bsw::ara::core::Variant<Ts...>;

using ::bosch::bsw::ara::core::get;
}  // namespace core

namespace com
{
using InstanceIdentifier = ::bosch::bsw::ara::com::InstanceIdentifier;
using MethodCallProcessingMode = ::bosch::bsw::ara::com::MethodCallProcessingMode;
}  // namespace com

namespace ucm
{
namespace pkgmgr
{
using SafetyStatesVectorType = ::bosch::bsw::ucmm::SafetyStatesVectorType;
using SafetyConditionsVectorType = ::bosch::bsw::ucmm::SafetyConditionsVectorType;
using ApplicationErrorType = ::bosch::bsw::ucmm::ApplicationErrorType;

struct OutputSafetyState
{
    ApplicationErrorType error_code{ApplicationErrorType::Ok};
};

struct OutputVehicleCheck
{
    ApplicationErrorType error_code{ApplicationErrorType::Ok};
};

class VehicleStateManager
{
};

namespace skeleton
{
class VehicleStateManagerSkeleton
{
public:
    template <typename T>
    struct Field
    {
        bool Update(const T&)
        {
            return true;
        }
    };

    VehicleStateManagerSkeleton(const ::ara::com::InstanceIdentifier&, ::ara::com::MethodCallProcessingMode)
    {
    }

    virtual ~VehicleStateManagerSkeleton() = default;

    virtual ::ara::core::Future<OutputSafetyState> SafetyState(const SafetyStatesVectorType) = 0;
    virtual ::ara::core::Future<OutputVehicleCheck> VehicleCheck(const bool) = 0;

    bool OfferService()
    {
        return true;
    }

    void StopOfferService()
    {
    }

    Field<SafetyConditionsVectorType> SafetyConditions{};
};
}  // namespace skeleton

}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

namespace bosch
{
namespace bsw
{
namespace ara
{
namespace ucm
{
namespace pkgmgr
{
using OutputSafetyState = ::ara::ucm::pkgmgr::OutputSafetyState;
using OutputVehicleCheck = ::ara::ucm::pkgmgr::OutputVehicleCheck;
using VehicleStateManager = ::ara::ucm::pkgmgr::VehicleStateManager;

namespace skeleton
{
using VehicleStateManagerSkeleton = ::ara::ucm::pkgmgr::skeleton::VehicleStateManagerSkeleton;
}

}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara
}  // namespace bsw
}  // namespace bosch

#endif
