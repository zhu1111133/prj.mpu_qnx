//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/checksum.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__SEC_PROXY_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__SEC_PROXY_H_

#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/err/ucm_error_codes.h"
#include "ucm/lib/rte/sec/hash_proxy.h"
#include "ucm/lib/rte/sec/hash_ident.h"
#include "ucm/lib/fun/result.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class SecProxy final
{
    using sec_err_type = int;

#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db__SecProxy, CheksumInit);
    FRIEND_TEST(Test_ucm_lib_swc_db__SecProxy, CheksumStart);
    FRIEND_TEST(Test_ucm_lib_swc_db__SecProxy, CheksumUpdate);
    FRIEND_TEST(Test_ucm_lib_swc_db__SecProxy, CheksumFinish);
    FRIEND_TEST(Test_ucm_lib_swc_db__SecProxy, CheksumEnd);
    FRIEND_TEST(Test_ucm_lib_swc_db__SecProxy, GetCheksum);
    FRIEND_TEST(Test_ucm_lib_swc_db__SecProxy, CheksumCompare);
#endif

public:
    template <typename T>
    using UCMSResult     = lib::fun::Result<T, lib::err::Error>;
    using ChecksumResult = UCMSResult<uint32_t>;

    explicit SecProxy(rte::sec::Service& secsrv) noexcept : secsrv_{secsrv} {}

    SecProxy(SecProxy&&)      = delete;
    SecProxy(const SecProxy&) = delete;

    SecProxy& operator=(SecProxy&&)      = delete;
    SecProxy& operator=(const SecProxy&) = delete;

    ~SecProxy() = default;

    lib::err::Error checksum_init(lib::rte::sec::HashIdent& h_ident) noexcept;

    lib::err::Error checksum_start() noexcept;

    lib::err::Error checksum_update(const void* buff, usize_type size) noexcept;

    lib::err::Error checksum_finish() noexcept;

    lib::err::Error checksum_end() noexcept;

    lib::err::Error checksum_compare(const uint32_t chks) noexcept;

    ChecksumResult get_checksum() noexcept;

private:
    lib::err::UCMCode secerr_{lib::err::UCMCode::kSuccess};
    uint32_t checksum_{0U};
    std::unique_ptr<lib::rte::sec::HashProxy> hash_proxy_{};
    lib::rte::sec::Service& secsrv_;
};

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_DB__SEC_PROXY_H_
