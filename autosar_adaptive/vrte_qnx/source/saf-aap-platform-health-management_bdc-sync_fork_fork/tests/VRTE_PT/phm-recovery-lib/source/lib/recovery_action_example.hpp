//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2017-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ara/core/future.h"
#include "ara/phm/recovery_action.h"

namespace example
{

class RecoveryActionExample : protected ara::phm::RecoveryAction
{
public:
    explicit RecoveryActionExample(const ara::core::InstanceSpecifier& instance);

    RecoveryActionExample(const ara::core::InstanceSpecifier& instance, std::size_t memory_resource_size);

    virtual ~RecoveryActionExample();

    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision supervision) override;

#ifdef __ASYNC_BEHAVIOR__
    ara::phm::PmrFuture<bool> RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                   ara::phm::TypeOfSupervision supervision) override;
#endif
};

}  // namespace example