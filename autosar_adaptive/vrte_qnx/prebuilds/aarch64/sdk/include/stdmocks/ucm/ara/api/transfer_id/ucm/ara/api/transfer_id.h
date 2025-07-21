// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ara/api/transfer_id/ucm/ara/api/transfer_id.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_ARA_API__TRANSFER_ID_H_
#define UCMS_PLATFORM__UCM_ARA_API__TRANSFER_ID_H_

#include <array>
#include <cstdint>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/string.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/ara/api/aracom_includes.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace api {

class TransferId final : virtual protected ucm::mock::Sequence
{

public:
    using UCMIdType = ucm::lib::ara::ARATypes::TransferIdType;
    using ARAIdType = ::ara::ucm::TransferIdType;


    static TransferId& get() noexcept
    {
        static TransferId id{};
        return id;
    }

    explicit TransferId() noexcept = default;

    TransferId(      TransferId&&) = delete;
    TransferId(const TransferId& ) = delete;

    TransferId& operator=(      TransferId&&) = delete;
    TransferId& operator=(const TransferId& ) = delete;

    ~TransferId() = default;

    static bool parse(const ARAIdType&, UCMIdType&) noexcept
    { return pop<bool>(); }

    static void merge(ARAIdType&, UCMIdType) noexcept {}
};


}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_ARA_API__TRANSFER_ID_H_
