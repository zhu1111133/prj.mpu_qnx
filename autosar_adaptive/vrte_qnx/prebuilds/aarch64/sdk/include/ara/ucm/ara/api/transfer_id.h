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

/// @file         ucm/ara/api/transfer_id.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_ARA_API__TRANSFER_ID_H_
#define UCMS_PLATFORM__UCM_ARA_API__TRANSFER_ID_H_

#include <array>
#include <cstdint>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif


#include "ucm/lib/fun/string.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/ara/api/aracom_includes.h"

/// @addtogroup bosch_vrte_ucm_ara_api
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ara {
namespace api {

/// @class FilePair transfer_id.h ucm/ara/api/transfer_id.h
/// @ingroup bosch_vrte_ucm_ara_api
/// @brief Creating and parsing of UCMS::TransferId<->ARA::TransferId
///
class TransferId final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_ara_api__TransferId, ctor1);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, ctor2);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, ctor3);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc1);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc2);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc3);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc4);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc5);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc6);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc7);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc8);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc9);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc10);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc11);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, crc12);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, create);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, parse1);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, parse2);
    FRIEND_TEST(Test__ucm_ara_api__TransferId, merge);
#endif

private:
    using Digest = ucm::lib::rte::sec::HashProxy::Digest;
    using CRC32Result = ucm::lib::fun::Result<Digest, ucm::lib::err::Error>;

    explicit TransferId() noexcept;

public:
    using UCMIdType = ucm::lib::ara::ARATypes::TransferIdType;
    using ARAIdType = ::ara::ucm::TransferIdType;

    static TransferId& get() noexcept;

    TransferId(      TransferId&&) = delete;
    TransferId(const TransferId& ) = delete;

    TransferId& operator=(      TransferId&&) = delete;
    TransferId& operator=(const TransferId& ) = delete;

    ~TransferId() = default;

    static bool parse(const ARAIdType& ara_tid, UCMIdType& ucm_tid) noexcept;

    static void merge(ARAIdType& ara_tid, UCMIdType ucm_tid) noexcept;

private:
    std::array<std::uint8_t, 12U> templ_{};

private:
    static CRC32Result crc32(ucm::lib::fun::string_view cstring) noexcept;

    static CRC32Result crc32(ucm::lib::rte::sec::HashProxy& hproxy,
                               ucm::lib::fun::string_view cstring) noexcept;

    static CRC32Result crc32(ucm::lib::rte::sec::HashProxy& hproxy) noexcept;

    static CRC32Result ara_identifier() noexcept;

    static CRC32Result com_identifier() noexcept;
};


}  // namespace api
}  // namespace ara
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_ARA_API__TRANSFER_ID_H_
