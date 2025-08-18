//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/upd/write_verify.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_H_

#include <tuple>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/utl/fs/path.h"
#include "ucm/lib/swc/fs/file_tree.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/upd/info_artefact.h"
#include "ucm/lib/upd/write_verify_hash.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @class WriteVerify write_verify.h ucm/lib/upd/write_verify.h
/// @ingroup bosch_vrte_ucm_lib_upd
/// @brief Base class providing functionality for write verification.
///
class WriteVerify : public WriteVerifyHash
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, ctor);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, hash_blocks1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, hash_blocks2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, hash_blocks3);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify1_1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify1_2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify1_3);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify1_4);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify1_5);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify1_6);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify1_7);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify2_1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify2_2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify2_3);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify_file_1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify_file_2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify_file_3);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify_file_4);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify3_1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify3_2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify3_3);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, count_lines);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify4_1);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify4_2);
    FRIEND_TEST(Test__ucm_lib_upd__WriteVerify, verify4_3);
#endif

public:
    /// @brief Construct the object without an info file.
    using WriteVerifyHash::WriteVerifyHash;
    using CancelCallback = std::function<bool()>;

    WriteVerify(WriteVerify&&)      = delete;
    WriteVerify(const WriteVerify&) = delete;

    WriteVerify& operator=(WriteVerify&&)      = delete;
    WriteVerify& operator=(const WriteVerify&) = delete;

    ~WriteVerify() = default;

    err::Error verify(const InfoArtefact& info) noexcept;

    err::Error verify(const InfoArtefact::Line& line) noexcept;

    err::Error
    verify(utl::PosixFIO& fio, const InfoArtefact::Line& line) noexcept;

    static err::Error verify(const swc::fs::PathList& arinfolist,
                             const fun::vector<swc::fs::FileTree>& ftreearg,
                             CancelCallback&& ccb) noexcept;

    static err::Error verify(const swc::fs::PathList& arinfolist,
                             const fun::vector<swc::fs::FileTree>& ftree,
                             const char* art_root_path) noexcept;

private:
    static err::Error
    verify_file(const swc::fs::PathList& plist, const swc::fs::Path& file,
                const swc::fs::Path& abspath) noexcept;

    static std::size_t count_lines(const swc::fs::PathList& list) noexcept;
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__WRITE_VERIFY_H_
