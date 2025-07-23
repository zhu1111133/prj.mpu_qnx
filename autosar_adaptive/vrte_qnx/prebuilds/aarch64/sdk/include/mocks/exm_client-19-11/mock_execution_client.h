// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------

///
/// @file
///

#ifndef _EXECUTION_CLIENT_R1911_H_INCLUDED
#define _EXECUTION_CLIENT_R1911_H_INCLUDED

#include <cinttypes>

//#include "mock_result.h"
#include "ara/core/result.h"
#include "ara/core/core_error_domain.h"
#include "ucm/mock/sequence.h"

namespace ara {
namespace exec {

enum class ExecutionState : std::uint8_t
{
    kRunning     = 0,  ///< Application in Running state
    kTerminating = 1   ///< Application in Terminating state
};

class ExecutionClient final : virtual protected bosch::vrte::ucm::mock::Sequence
{
public:
    ExecutionClient() noexcept                               = default;

    ~ExecutionClient() noexcept                              = default;

    ExecutionClient(const ExecutionClient& other)            = default;
    ExecutionClient& operator=(const ExecutionClient& other) = default;

    core::Result<void> ReportExecutionState(ExecutionState) noexcept
    {
       return core::Result<void>{ara::core::ErrorCode
                   (ara::core::CoreErrc::kInvalidArgument)};
    }
};

}  // namespace exec
}  // namespace ara

#endif  // _EXECUTION_CLIENT_R1911_H_INCLUDED
