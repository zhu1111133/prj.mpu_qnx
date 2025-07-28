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

/// @file         VRTE_UT/stdmocks/ucm/lib/ppl/task_file_load/ucm/lib/ppl/task_file_load.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_LOAD_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_LOAD_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/task_file_io.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

class TaskFileLoad : public TaskFileIO, virtual protected ucm::mock::Sequence
{
    //using Base = TaskFileIO;

public:
    using limits_type = utl::SafeValue<off_t>;

    explicit TaskFileLoad(CTorArgs&& args) noexcept : TaskFileIO{std::move(args)} {}
    explicit TaskFileLoad(CTorArgs&& args,std::unique_ptr<lib::dev::Posix>&& dev)
        : TaskFileIO{std::move(args), std::move(dev)}
    {}
    TaskFileLoad(TaskFileLoad&&)      = delete;
    TaskFileLoad(const TaskFileLoad&) = delete;

    TaskFileLoad& operator=(TaskFileLoad&&)      = delete;
    TaskFileLoad& operator=(const TaskFileLoad&) = delete;

    ~TaskFileLoad() = default;

protected:
    bool producer() noexcept override { return pop<bool>(); }
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_LOAD_H_
