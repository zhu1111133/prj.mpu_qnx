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

/// @file         ucm/lib/ppl/task_file_save.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_SAVE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_SAVE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ppl/task_file_io.h"
#include "ucm/lib/utl/update_counter.h"
/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class TaskFileSave task_file_save.h ucm/lib/ppl/task_file_save.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief PPL Task for writing data to a file.
/// The class implements functionality for writing data to a file.
/// The received token is release back to the bucket. The workflow is:
/// -# Create and register the task with the pipeline instance.
/// -# task->set_fileio(filename, O_WRONLY);
/// -# task->file_open();
/// -# task->set_limits (depending on what we need to do)
class TaskFileSave : public TaskFileIO
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer1_dev);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer2);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer3);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer4);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer4_1);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer5);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer6);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer7);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer8);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer9);
    FRIEND_TEST(TestUT__ucm_lib_ppl__TaskFileSave, consumer10);
#endif

    using Base = TaskFileIO;

public:
    using ProcessingCounter = utl::UpdateCounter;
    explicit TaskFileSave(CTorArgs&& args, ProcessingCounter& pcount,
                          bool feedback = false) noexcept;
    explicit TaskFileSave(CTorArgs&& args,
                          std::unique_ptr<lib::dev::Posix>&& dev,
                          ProcessingCounter& pcount,
                          bool feedback = false) noexcept;

    TaskFileSave(TaskFileSave&&)      = delete;
    TaskFileSave(const TaskFileSave&) = delete;

    TaskFileSave& operator=(TaskFileSave&&)      = delete;
    TaskFileSave& operator=(const TaskFileSave&) = delete;

    ~TaskFileSave() = default;

protected:
    /// @brief Consume a token.
    /// @note The default behaviour is to do nothing.
    bool consumer(Bucket::token_ptr&& token) noexcept;
    ProcessingCounter& pcount_;
    bool feedback_;
};

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__TASK_FILE_SAVE_H_
