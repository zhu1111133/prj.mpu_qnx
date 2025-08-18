//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/zip/worker.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_ZIP__WORKER_H_
#define UCMS_PLATFORM__UCM_LIB_ZIP__WORKER_H_

#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/zip/info.h"
#include "ucm/lib/zip/sink.h"

/// @addtogroup bosch_vrte_ucm_lib_zip
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace zip {

/// @class Worker worker.h ucm/lib/zip/worker.h
/// @ingroup bosch_vrte_ucm_lib_zip
/// @brief API class for a Comressor/Decompressor
///
class Worker
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_zip__Worker, CTor);
#endif

    using Mutex = std::mutex;

protected:
    explicit Worker() noexcept = default;

public:
    Worker(Worker&&)                 = delete;
    Worker(const Worker&)            = delete;

    Worker& operator=(Worker&&)      = delete;
    Worker& operator=(Worker const&) = delete;

    virtual ~Worker()                = default;

    /// @brief Configure the worker for operation.
    /// The method performs sanity checks on the \ref Info structure,
    /// moves its content to the private variable info_ and invokes
    /// \ref config_impl.
    /// The method is invoked in a locked context.
    bool config(Info&& info) noexcept;

    /// @brief Pass to the worker input and output buffers.
    /// The buffers passed are used by the worker to produce the result of
    /// its work. The Worker implementation has the responsibility to preserve
    /// its state and any possible temporary overruns.
    /// The method first performs sanity checks and then invokes
    /// \ref feeder_impl in a locked context.
    bool feeder(Sink& sink, const void* src, std::size_t s_size) noexcept;

    /// @brief Finalise the processing and return the result.
    /// The method is invoked in a locked context.
    bool finish() noexcept;

    Info get_info() noexcept;

protected:
    Info& info() & noexcept;

    const Info& info() const& noexcept;

    /// @brief Perform implementation specific configuration.
    virtual bool config_impl() noexcept                   = 0;

    /// @brief Feed the data to the implementation of the algorithm.
    virtual bool feeder_impl(Sink& sink, const void* src,
                             std::size_t s_size) noexcept = 0;

    /// @brief Finalize the work for the implementation.
    virtual bool finish_impl() noexcept                   = 0;

private:
    Info info_{};
    mutable Mutex mutex_{};
};

inline Info& Worker::info() & noexcept
{
    return info_;
}

inline const Info& Worker::info() const& noexcept
{
    return info_;
}

/// @}

}  // namespace zip
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_ZIP__WORKER_H_
