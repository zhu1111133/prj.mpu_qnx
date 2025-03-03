// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_SYNCHRONIZEDTIMEBASECOMMON_H_
#define ARA_TSYNC_SYNCHRONIZEDTIMEBASECOMMON_H_

#include <chrono>
#include <memory>

#include "ara/core/span.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"
#include "ara/tsync/timestamp.h"
#include "bosch/vrte/tsync/tsync_ptp_lib_types.h"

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
    static TSync_UserDataType GetUserDataFromByteSpan(const ara::core::Span<const ara::core::Byte>& byteSpan);
    static ara::core::Span<const ara::core::Byte> SanitizeUserData(const ara::core::Span<const ara::core::Byte>& ud);

   private:
    SynchronizedTimeBaseCommon();
    static Timestamp GetInterpolatedTimestamp(TSync_TimeBaseHandleType h, const TSync_TimeStampType& ts,
                                              const TSync_VirtualLocalTimeType& vlt);
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_SYNCHRONIZEDTIMEBASECOMMON_H_
