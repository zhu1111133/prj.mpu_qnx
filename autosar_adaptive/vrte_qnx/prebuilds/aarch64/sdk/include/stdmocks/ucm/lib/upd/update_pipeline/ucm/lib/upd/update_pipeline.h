//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/upd/update_pipeline/ucm/lib/upd/update_pipeline.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__UPDATE_PIPELINE_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__UPDATE_PIPELINE_H_

#include "ucm/mock/sequence.h"
#include "ucm/lib/ppl/service.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class UpdatePipeline final : virtual protected ucm::mock::Sequence
{
public:
    explicit UpdatePipeline() noexcept = default;

    UpdatePipeline(UpdatePipeline&&)      = delete;
    UpdatePipeline(UpdatePipeline const&) = delete;

    UpdatePipeline& operator=(UpdatePipeline&&)      = delete;
    UpdatePipeline& operator=(UpdatePipeline const&) = delete;

    ~UpdatePipeline() = default;

    bool wait_result() noexcept { return pop<bool>(); }

    lib::err::Error acquire() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error release() noexcept { return pop<lib::err::Error>(); }

    lib::err::Error quit() noexcept { return pop<lib::err::Error>(); }

    ppl::Pipeline* pipeline() noexcept { return pop<ppl::Pipeline*>(); }

    template <class T, class... Args>
    std::shared_ptr<T> create_task(fun::string&&, Args&&...) noexcept
    {
        return pop<std::shared_ptr<T>>();
    }

    bool acquired() const noexcept { return pop<bool>(); }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__UPDATE_PIPELINE_H_
