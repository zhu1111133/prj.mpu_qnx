// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_TSYNCWORKER_H_
#define ARA_TSYNC_TSYNCWORKER_H_

#include <memory>
#include <mutex>
#include <tuple>

#include "IDaemon.h"
#include "TimeBaseConfiguration.h"
#include "ara/core/array.h"
#include "ara/core/string.h"
#include "internal/ITimeBaseAccessor.h"
#include "internal/ITimeBaseWriter.h"

namespace ara {
namespace tsync {

// Going for compile time injection of dependencies for TsyncWorker.
// note: this class is currently not implemented in a thread-safe fashion
template <typename TAraHelper, typename TTimeBaseWriterImpl>
class TsyncWorker final {
    static_assert(std::is_base_of<ITimeBaseAccessor, TTimeBaseWriterImpl>::value, "ITimeBaseWriter interface required");
    static_assert(std::is_base_of<ITimeBaseWriter, TTimeBaseWriterImpl>::value, "ITimeBaseWriter interface required");

   public:
    TsyncWorker() noexcept;
    ~TsyncWorker() noexcept = default;
    TsyncWorker(const TsyncWorker&) = delete;
    TsyncWorker& operator=(const TsyncWorker&) = delete;
    void Init(void) noexcept;
    void Run(void) noexcept;
    void ShutDown(void) noexcept;

   private:
    void InitDaemon(void);
    void InitIdMappings(void);
    void InitTimeBaseWriters(void);
    void CloseTimeBaseWriters(void);

    using TimePoint = std::chrono::time_point<std::chrono::system_clock, std::chrono::system_clock::duration>;

   private:
    TAraHelper ara_helper_;
    ara::core::Array<std::unique_ptr<TTimeBaseWriterImpl>, 8> time_base_writers_;
    bool is_initialized_ = false;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_TSYNCWORKER_H_

#include "TsyncWorker.cpp"
