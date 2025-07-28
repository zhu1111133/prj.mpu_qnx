//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <unistd.h>

#include <csignal>

#include "ara/core/initialization.h"
#include "recovery_action_example.hpp"

namespace example
{

volatile std::sig_atomic_t s_signal;

void signal_handler(int signal)
{
    s_signal = signal;
}

}  // namespace example

int main()
{
    ara::core::Result<void> rt{ara::core::Initialize()};

    std::signal(SIGTERM, example::signal_handler);
    std::signal(SIGINT, example::signal_handler);

    ara::core::StringView instancePath("ExampleProcess/RootSwCompPrototype/PortRecoveryHandler");
    ara::core::InstanceSpecifier instance{ara::core::InstanceSpecifier::Create(instancePath).Value()};

    example::RecoveryActionExample recoveryAction(instance);

    while (example::s_signal != SIGTERM)
    {
        sleep(5);
    }

    rt = ara::core::Deinitialize();

    return 0;
}
