#ifndef UCMM_VSM_PROVIDER_TYPESDEFINE_STUB_HPP
#define UCMM_VSM_PROVIDER_TYPESDEFINE_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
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

using SafetyConditionsVectorType = Vector<String>;
using SafetyStatesVectorType = Vector<SafetyStatesType>;

namespace ARATypes
{
using SafetyStatesType = ::bosch::bsw::ucmm::SafetyStatesType;
using SafetyStatesVectorType = ::bosch::bsw::ucmm::SafetyStatesVectorType;
using SafetyConditionsVectorType = ::bosch::bsw::ucmm::SafetyConditionsVectorType;
}  // namespace ARATypes

template <typename T>
using Future = ara::core::Future<T, ara::core::ErrorCode>;

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

using SafetyConditionsVectorType = ::bosch::bsw::ucmm::SafetyConditionsVectorType;
using SafetyStatesVectorType = ::bosch::bsw::ucmm::SafetyStatesVectorType;
using SafetyStatesType = ::bosch::bsw::ucmm::SafetyStatesType;

#endif
