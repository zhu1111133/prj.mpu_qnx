// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#ifndef ARA_TSYNC_TSYNCWORKER_H_
#define ARA_TSYNC_TSYNCWORKER_H_

#include <memory>
#include <mutex>
#include <tuple>

#include "IDaemon.h"
#include "daemon/TimeBaseConfiguration.h"
#include "ara/core/array.h"
#include "ara/core/string.h"
#include "tsync-utility-lib/ITimeBaseAccessor.h"
#include "tsync-utility-lib/ITimeBaseWriter.h"
#include "tsync-utility-lib/ITimeBaseReader.h"
#include "tsync-utility-lib/TimeBaseReaderFactory.h"
#include "tsync-utility-lib/TimeBaseWriterFactory.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"


namespace ara {
namespace tsync {

// Going for compile time injection of dependencies for TsyncWorker.
// note: this class is currently not implemented in a thread-safe fashion
template <typename TAraHelper>
class TsyncWorker final {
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
    void InitTimeBaseAccessors(void);
    void CloseTimeBaseAccessors(void);
    void CheckTimeouts(void);
    std::chrono::nanoseconds GetTimestampLastUpdateTime(TimeBaseReaderFactory::PointerType& tb_reader);
    std::chrono::nanoseconds GetTimestampCurrentVlt(std::uint16_t tb_id);
    TSync_TimeBaseStatusType GetTimestampStatus(TimeBaseReaderFactory::PointerType& tb_reader);


    using TimePoint = std::chrono::time_point<std::chrono::system_clock, std::chrono::system_clock::duration>;

   private:
    std::unique_ptr<TsyncIdMappingsHandler> id_mappings_handler_;
    TAraHelper ara_helper_;
    ara::core::Array<TimeBaseWriterFactory::PointerType, 8> time_base_writers_;
    ara::core::Array<TimeBaseReaderFactory::PointerType, 8> time_base_readers_;
    bool is_initialized_ = false;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_TSYNCWORKER_H_

#include "TsyncWorker.cpp"
