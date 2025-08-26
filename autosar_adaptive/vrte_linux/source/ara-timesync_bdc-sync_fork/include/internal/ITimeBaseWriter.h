// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_ITIMEBASEWRITER_H_
#define ARA_TSYNC_INTERNAL_ITIMEBASEWRITER_H_

#include <ara/core/span.h>
#include <ara/core/string_view.h>

#include <chrono>
#include <cstdint>

#include "bosch/vrte/tsync/tsync_ptp_lib_types.h"

namespace ara {
namespace tsync {

class ITimeBaseAccessor;
struct TsyncConsumerConfig;
struct TsyncProviderConfig;
class ITimeBaseWriter {
   public:
    ITimeBaseWriter() noexcept = default;
    virtual ~ITimeBaseWriter() noexcept = default;
    ITimeBaseWriter(const ITimeBaseWriter&) = delete;
    ITimeBaseWriter& operator=(const ITimeBaseWriter&) = delete;

    virtual ITimeBaseAccessor& GetAccessor() /* noexcept */ = 0;

    virtual bool Write(std::uint8_t data) /* noexcept */ = 0;
    virtual bool Write(std::uint16_t data) /* noexcept */ = 0;
    virtual bool Write(std::uint32_t data) /* noexcept */ = 0;
    virtual bool Write(std::uint64_t data) /* noexcept */ = 0;
    virtual bool Write(std::int8_t data) /* noexcept */ = 0;
    virtual bool Write(std::int16_t data) /* noexcept */ = 0;
    virtual bool Write(std::int32_t data) /* noexcept */ = 0;
    virtual bool Write(std::int64_t data) /* noexcept */ = 0;
    virtual bool Write(const ara::core::Span<const ara::core::Byte>& data) /* noexcept */ = 0;
    virtual bool Write(const TSync_TimeStampType& data) /* noexcept */ = 0;
    virtual bool Write(const TSync_VirtualLocalTimeType& data) /* noexcept */ = 0;
    virtual bool Write(const TSync_UserDataType& data) /* noexcept */ = 0;
    // these may not be portable
    virtual bool Write(float data) /* noexcept */ = 0;
    virtual bool Write(double data) /* noexcept */ = 0;

    virtual bool Write(const TsyncConsumerConfig& data) /* noexcept */ = 0;
    virtual bool Write(const TsyncProviderConfig& data) /* noexcept */ = 0;

    virtual bool WriteDefaults() /* noexcept */ = 0;
    virtual bool Skip(std::size_t num_bytes) /* noexcept */ = 0;
    virtual bool SetPosition(std::size_t pos) /* noexcept */ = 0;

    // std::BasicLockable requirements
    virtual void lock(void) /* noexcept */ = 0;
    virtual void unlock(void) /* noexcept */ = 0;
};

}  // namespace tsync
}  // namespace ara
#endif  // ARA_TSYNC_INTERNAL_ITIMEBASEWRITER_H_
