//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/mem/mem_backend.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__MEM_BACKEND_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__MEM_BACKEND_H_

#include "ucm/lib/fun/string.h"
#include <atomic>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db/backend.h"
#include "ucm/lib/rte/sec/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {
namespace mem {

class MEM_Backend final : public Backend
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_db_mem__MEM_Backend, CTor);
#endif

    constexpr static const char* backend_name{"SwC_MEM"};
    constexpr static const char* backend_specs{"memory"};
    constexpr static const bool irecord_enable{true};
    constexpr static const bool hrecord_enable{true};
    constexpr static const bool frecord_enable{true};
    constexpr static const bool srecord_enable{true};

public:
    explicit MEM_Backend(rte::sec::Service& sec_service_) noexcept;

    MEM_Backend(MEM_Backend&&)      = delete;
    MEM_Backend(MEM_Backend const&) = delete;

    MEM_Backend& operator=(MEM_Backend&&)      = delete;
    MEM_Backend& operator=(MEM_Backend const&) = delete;

    virtual ~MEM_Backend() noexcept;

    lib::err::Error startoff() noexcept override;
    lib::err::Error shutdown() noexcept override;

    std::unique_ptr<Handle> select_handle() noexcept override;
    std::unique_ptr<Handle> update_handle() noexcept override;

private:
    unique_type iunique_{0U};
    unique_type hunique_{0U};
    unique_type funique_{0U};
    unique_type sunique_{0U};
    fun::vector<IRecord> irecords_{};
    fun::vector<HRecord> hrecords_{};
    fun::vector<FRecord> frecords_{};
    fun::vector<SRecord> srecords_{};
};

}  // namespace mem
}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB_MEM__MEM_BACKEND_H_
