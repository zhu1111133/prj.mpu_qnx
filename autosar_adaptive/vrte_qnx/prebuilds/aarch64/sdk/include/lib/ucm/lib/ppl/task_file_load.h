// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/ppl/task_file_load.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_LOAD_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_LOAD_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ppl/task_file_io.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class TaskFileLoad task_file_load.h ucm/lib/ppl/task_file_load.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief PPL Task for reading data from a file and passing it on.
/// The class implements functionality that reads data from a file and passing
/// it on to the next task in the PPL chain. The workflow is:
/// -# Create and register the task with the pipeline instance.
/// -# task->set_fileio(filename, O_RDONLY);
/// -# task->file_open();
/// -# task->set_limits (depending on what we need to do)
class TaskFileLoad : public TaskFileIO
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileLoad, producer1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileLoad, producer1_dev);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileLoad, producer2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileLoad, producer3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileLoad, producer4);
#endif

public:
    using TaskFileIO::TaskFileIO;
    using limits_type = utl::SafeValue<off_t>;

    TaskFileLoad(TaskFileLoad&&)      = delete;
    TaskFileLoad(const TaskFileLoad&) = delete;

    TaskFileLoad& operator=(TaskFileLoad&&)      = delete;
    TaskFileLoad& operator=(const TaskFileLoad&) = delete;

    ~TaskFileLoad() = default;

protected:
    bool producer() noexcept override;
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_LOAD_H_
