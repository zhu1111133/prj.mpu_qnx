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

/// @file         ucm/lib/upd/update_pipeline.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__UPDATE_PIPELINE_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__UPDATE_PIPELINE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ppl/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class UpdatePipeline final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, ctor);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, acquire1);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, acquire2);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, acquire3);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, release1);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, release2);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, wait_result);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, create_task1);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, create_task2);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, create_task3);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, quit_1);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, quit_2);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, quit_3);
    FRIEND_TEST(TestUT_ucm_lib_upd__UpdatePipeline, quit_4);
#endif

public:
    explicit UpdatePipeline() noexcept = default;

    UpdatePipeline(UpdatePipeline&&)      = delete;
    UpdatePipeline(UpdatePipeline const&) = delete;

    UpdatePipeline& operator=(UpdatePipeline&&)      = delete;
    UpdatePipeline& operator=(UpdatePipeline const&) = delete;

    ~UpdatePipeline() = default;

    bool wait_result() noexcept;

    lib::err::Error acquire() noexcept;
    lib::err::Error release() noexcept;
    lib::err::Error quit() noexcept;

    ppl::Pipeline* pipeline() noexcept;

    template <class T, class... Args>
    std::shared_ptr<T> create_task(fun::string&& name, Args&&... args) noexcept
    {
        if (taskcount_ >= tasks_.size()) {
            return nullptr;
        }
        auto task{pipeline()->create_task<T>(std::move(name),
                                             std::forward<Args>(args)...)};
        tasks_[taskcount_] = task;
        if (task) {
            taskcount_++;
        }
        return task;
    }

    bool acquired() const noexcept;

private:
    bool acquired_{false};
    std::size_t taskcount_{0U};
    std::array<std::shared_ptr<lib::ppl::Task>, 4> tasks_{};
    ppl::Service::ppl_pointer instance_{ppl::Service::ppl_nullptr()};
};

inline ppl::Pipeline* UpdatePipeline::pipeline() noexcept
{
    return instance_.get();
}

inline bool UpdatePipeline::acquired() const noexcept
{
    return acquired_;
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__UPDATE_PIPELINE_H_
