//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2022-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef RECOVERYACTION_COMMON_H_INCLUDED
#define RECOVERYACTION_COMMON_H_INCLUDED

#include <ara/core/array.h>
#include <ara/core/string.h>

namespace ara
{
namespace com
{

enum class MethodCallProcessingMode : std::uint8_t
{
    kPoll,
    kEvent,
    kEventSingleThread
};

class InstanceIdentifier
{
public:
    InstanceIdentifier(const ara::core::StringView value) : m_value(value)
    {
        static_cast<void>(value);
    }

    ara::core::StringView ToString() const
    {
        return m_value;
    }

private:
    ara::core::StringView m_value;
};

}  // namespace com
}  // namespace ara

namespace xaap
{
namespace vrte
{
namespace saf
{
namespace recovery
{
namespace supervision
{

using OutputRecoveryHandlerWrapper = struct OutputRecoveryHandlerWrapper
{
    bool isSuccess;
};

using SupervisionErrorInfo = struct SupervisionErrorInfo
{
    uint32_t failedProcessExecutionError;
    uint32_t failedSupervisionType;
    ara::core::Array<uint8_t, 1024> failedfunctionGroupMetaModelIdentifier;
};

}  // namespace supervision
}  // namespace recovery
}  // namespace saf
}  // namespace vrte
}  // namespace xaap

#endif