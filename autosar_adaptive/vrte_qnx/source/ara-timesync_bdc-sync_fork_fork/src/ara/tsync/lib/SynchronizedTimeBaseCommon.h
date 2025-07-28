// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#ifndef ARA_TSYNC_SYNCHRONIZEDTIMEBASECOMMON_H_
#define ARA_TSYNC_SYNCHRONIZEDTIMEBASECOMMON_H_

#include <chrono>
#include <memory>

#include "ara/core/span.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"
#include "ara/tsync/timestamp.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib_types.h"
#include "ara/tsync/synchronized_time_base_status.h"

namespace ara {
namespace tsync {

class ITimeBaseReader;

class SynchronizedTimeBaseCommon final {
   public:
    // static helpers for provider and consumer
    static TSync_TimeBaseHandleType GetTimeBaseHandle(ara::core::StringView timebase_name);
    static Timestamp GetCurrentTime(TSync_TimeBaseHandleType timebase_handle,
                                    const std::unique_ptr<ITimeBaseReader>& reader);
    static ara::core::Span<const ara::core::Byte> GetUserData(const std::unique_ptr<ITimeBaseReader>& reader);
    static std::chrono::nanoseconds GetNsFromVlt(const TSync_VirtualLocalTimeType& v);
    static std::chrono::nanoseconds GetNsFromTimeStamp(const TSync_TimeStampType& v);
    static std::chrono::seconds GetSecondsPartFromTimeStamp(const TSync_TimeStampType& v);
    static TSync_VirtualLocalTimeType GetVltFromNs(const std::chrono::nanoseconds& ns);
    static TSync_TimeStampType GetTimestampFromNs(const std::chrono::nanoseconds& v);
    static std::chrono::nanoseconds GetNsPartFromTimeStamp(const TSync_TimeStampType& v);
    static ara::core::Span<const ara::core::Byte> SanitizeUserData(const ara::core::Span<const ara::core::Byte>& ud);
    static SynchronizationStatus GetSynchronizationStatus(const std::unique_ptr<ITimeBaseReader>& reader);

   private:
    SynchronizedTimeBaseCommon();
    static Timestamp GetInterpolatedTimestamp(TSync_TimeBaseHandleType h, const TSync_TimeStampType& ts,
                                              const TSync_VirtualLocalTimeType& vlt);

};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SYNCHRONIZEDTIMEBASECOMMON_H_
