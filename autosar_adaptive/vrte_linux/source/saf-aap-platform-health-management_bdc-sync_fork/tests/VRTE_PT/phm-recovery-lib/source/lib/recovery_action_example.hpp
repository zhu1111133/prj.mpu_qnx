//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/phm/recovery_action.h"

namespace example
{

class RecoveryActionExample : protected ara::phm::RecoveryAction
{
public:
    RecoveryActionExample(const ara::core::InstanceSpecifier& instance);

    virtual ~RecoveryActionExample();

    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision supervision) override;

    void printGlobalSupervisionStatus(void);
};

}  // namespace example