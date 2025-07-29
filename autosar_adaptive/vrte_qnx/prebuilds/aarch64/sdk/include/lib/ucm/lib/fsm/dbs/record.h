//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmBH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmBH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fsm/dbs/record.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fsm

#ifndef UCMS_PLATFORM__UCM_LIB_FSM_DBS__RECORD_H_
#define UCMS_PLATFORM__UCM_LIB_FSM_DBS__RECORD_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dbs/file_pair.h"
#include "ucm/lib/fsm/dbs/types.h"

/// @addtogroup bosch_vrte_ucm_lib_fsm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {
namespace dbs {

/// @struct DRecord xrecord.h ucm/lib/fsm/xrecord.h
/// @ingroup bosch_vrte_ucm_lib_fsm
/// @brief DBS representation of the eXtended UCMS state.
///
/// The class provides base functionality for DBS operations for FSM records.
class Record
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, ctor);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, autodel);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, write);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, verify);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, get_curitems);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, get_rpointer1);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, get_rpointer2);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, get_wpointer);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, get_upointer);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, reset);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, fetch);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, fields);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, header);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, record_buffer);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, set);
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Record, check);
#endif

protected:
    explicit Record(std::unique_ptr<lib::dbs::FilePair>&& filepair) noexcept;

public:
    Record(Record&&)      = delete;
    Record(Record const&) = delete;

    Record& operator=(Record&&)      = delete;
    Record& operator=(Record const&) = delete;

    virtual ~Record() = default;

    void autodel() noexcept;

protected:
    lib::err::Error write() noexcept;

    lib::err::Error verify() noexcept;

    uint32_t get_curitems() const noexcept;

    uint32_t get_rpointer() const noexcept;

    uint32_t get_rpointer(uint32_t pointer) const noexcept;

    uint32_t get_wpointer() noexcept;

    uint32_t get_upointer() const noexcept;

protected:
    virtual lib::err::Error reset() noexcept;

    virtual lib::err::Error fetch() noexcept;

    virtual lib::err::Error check() const noexcept;

    /// @brief Return a pointer to the record Header.
    virtual Header& header() & noexcept = 0;

    /// @brief Return a pointer to the record Header.
    virtual const Header& header() const & noexcept = 0;

    /// @brief Return pointer to the record structure.
    virtual void* record_buff() & noexcept = 0;

    /// @brief Return pointer to the record structure.
    virtual const void* record_buff() const & noexcept = 0;

    /// @brief Return the size of the record structure.
    virtual std::uint32_t record_size() const noexcept = 0;

    /// @brief Return the size of the record structure.
    virtual std::uint32_t record_items() const noexcept = 0;

private:
    std::unique_ptr<lib::dbs::FilePair> filepair_{};
};

/// @}

}  // namespace dbs
}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM_DBS__RECORD_H_
