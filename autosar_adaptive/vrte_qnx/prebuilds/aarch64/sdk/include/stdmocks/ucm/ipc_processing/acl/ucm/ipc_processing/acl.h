//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc/acl/ucm/ipc/acl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__ACL__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__ACL__H_

#include "ucm/ipc_processing/ipc_error_priv.h"
#include "ucm/ipc_processing/ipc_error.h"
#include "ucm/ipc_processing/lib/fun/span.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#include "gmock/gmock.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
class Acl_Mock
{
public:
    MOCK_METHOD(pipc_sa::ReturnCode, pipc_set_acl, (uid_t uid, int fd),
                (noexcept));

    Acl_Mock()
    {
        using ::testing::Return;
        using ::testing::ReturnRef;  // Add this line
        ON_CALL(*this, pipc_set_acl)
            .WillByDefault(Return(pipc_sa::ReturnCode::kOk));
    }
};

#pragma GCC diagnostic pop

using Acl_NiceMock = ::testing::NiceMock<Acl_Mock>;
using Acl_MockPtr  = std::unique_ptr<Acl_NiceMock>;
extern Acl_MockPtr Acl_mock;

class Acl
{
public:
    static Acl_MockPtr make_mock() { return std::make_unique<Acl_NiceMock>(); }

    static Acl_Mock& mock() { return *Acl_mock; }

    static pipc_sa::ReturnCode pipc_set_acl(uid_t uid, int fd) noexcept
    {
        return mock().pipc_set_acl(uid, fd);
    }
};

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__ACL__H_
