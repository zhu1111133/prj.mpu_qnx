//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/task_file_save/ucm/lib/ppl/task_file_save.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__task_file_save_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__task_file_save_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/task_file_io.h"
#include "ucm/lib/utl/update_counter.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class TaskFileSave
    : public TaskFileIO
    , virtual protected ucm::mock::Sequence
{
    using Base = TaskFileIO;

public:
    explicit TaskFileSave(CTorArgs&& args, utl::UpdateCounter& pcount) noexcept
        : Base{std::move(args)}
        , pcount_(pcount)
    {}

    TaskFileSave(TaskFileSave&&)      = delete;
    TaskFileSave(const TaskFileSave&) = delete;

    TaskFileSave& operator=(TaskFileSave&&)      = delete;
    TaskFileSave& operator=(const TaskFileSave&) = delete;

    ~TaskFileSave() = default;

protected:
    bool consumer(Bucket::token_ptr&&) noexcept { return pop<bool>(); }
    utl::UpdateCounter& pcount_;
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__task_file_save_H_
