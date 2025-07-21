//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/fsm/dbs/record/ucm/lib/fsm/dbs/record.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fsm

#ifndef UCMS_PLATFORM__UCM_LIB_FSM_DBS__RECORD_H_
#define UCMS_PLATFORM__UCM_LIB_FSM_DBS__RECORD_H_

#include <memory>

#include "ucm/mock/sequence.h"

#include "ucm/lib/dbs/file_pair.h"
#include "ucm/lib/fsm/dbs/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {
namespace dbs {

class Record : virtual protected ucm::mock::Sequence
{
protected:
    explicit Record(std::unique_ptr<lib::dbs::FilePair>&&) noexcept {}

public:
    Record(Record&&)      = delete;
    Record(Record const&) = delete;

    Record& operator=(Record&&)      = delete;
    Record& operator=(Record const&) = delete;

    virtual ~Record() = default;

    void autodel() noexcept {}

protected:
    lib::err::Error write() noexcept
    { return pop<lib::err::Error>(); }

    lib::err::Error verify() noexcept
    { return pop<lib::err::Error>(); }

    uint32_t get_curitems() const noexcept
    { return pop<uint32_t>(); }

    uint32_t get_rpointer() const noexcept
    { return pop<uint32_t>(); }

    uint32_t get_rpointer(uint32_t) const noexcept
    { return pop<uint32_t>(); }

    uint32_t get_wpointer() noexcept
    { return pop<uint32_t>(); }

    uint32_t get_upointer() const noexcept
    { return pop<uint32_t>(); }

protected:
    virtual lib::err::Error reset() noexcept
    { return pop<lib::err::Error>(); }

    virtual lib::err::Error fetch() noexcept
    { return pop<lib::err::Error>(); }

    virtual lib::err::Error check() const noexcept
    { return pop<lib::err::Error>(); }

    virtual Header& header() & noexcept = 0;

    virtual const Header& header() const & noexcept = 0;

    virtual void* record_buff() & noexcept = 0;

    virtual const void* record_buff() const & noexcept = 0;

    virtual std::uint32_t record_size() const noexcept = 0;

    virtual std::uint32_t record_items() const noexcept = 0;
};

/// @}

}  // namespace dbs
}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM_DBS__RECORD_H_
