// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEWRITER_H_
#define ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEWRITER_H_

#include <functional>

#include "ITimeBaseWriter.h"
#include "TsyncReadWriteLock.h"
#include "internal/ITimeBaseAccessor.h"

namespace ara {
namespace tsync {

class SharedMemTimeBaseWriter final : public ITimeBaseAccessor, public ITimeBaseWriter {
   public:
    explicit SharedMemTimeBaseWriter(ara::core::StringView name, bool is_owner = false) noexcept;
    ~SharedMemTimeBaseWriter() /* noexcept */;
    SharedMemTimeBaseWriter() = delete;
    SharedMemTimeBaseWriter(const SharedMemTimeBaseWriter&) = delete;
    SharedMemTimeBaseWriter& operator=(const SharedMemTimeBaseWriter&) = delete;

    // ITimeBaseWriter
    ITimeBaseAccessor& GetAccessor() /* noexcept */ override;

    bool Write(std::uint8_t data) /* noexcept */ override;
    bool Write(std::uint16_t data) /* noexcept */ override;
    bool Write(std::uint32_t data) /* noexcept */ override;
    bool Write(std::uint64_t data) /* noexcept */ override;
    bool Write(std::int8_t data) /* noexcept */ override;
    bool Write(std::int16_t data) /* noexcept */ override;
    bool Write(std::int32_t data) /* noexcept */ override;
    bool Write(std::int64_t data) /* noexcept */ override;
    bool Write(float data) /* noexcept */ override;
    bool Write(double data) /* noexcept */ override;
    bool Write(const ara::core::Span<const ara::core::Byte>& data) /* noexcept */ override;
    bool Write(const TSync_TimeStampType& data) /* noexcept */ override;
    bool Write(const TSync_VirtualLocalTimeType& data) /* noexcept */ override;
    bool Write(const TSync_UserDataType& data) /* noexcept */ override;
    bool WriteDefaults() /* noexcept */ override;

    bool Write(const TsyncConsumerConfig& data) /* noexcept */ override;
    bool Write(const TsyncProviderConfig& data) /* noexcept */ override;

    bool Skip(std::size_t num_bytes) /* noexcept */ override;
    bool SetPosition(std::size_t pos) /* noexcept */ override;

    void lock(void) /* noexcept */ override;
    void unlock(void) /* noexcept */ override;

    // ITimeBaseAccessor
    void Open() /* noexcept */ override;
    void Close(void) /* noexcept */ override;
    ara::core::StringView GetName(void) const /* noexcept */ override;
    State GetState(void) const /* noexcept */ override;

   private:
    template <typename FIELDTYPE>
    std::size_t WriteField(const FIELDTYPE& data) /* noexcept */;
    template <typename FIELDTYPE>
    std::size_t WriteFields(const FIELDTYPE* pData, std::size_t numFields) /* noexcept */;

    void Unlink();

   private:
    ara::core::String time_base_name_;
    ara::core::String shm_name_;
    TsyncReadWriteLock rw_lock_;
    void* addr_ = nullptr;
    std::size_t current_write_offset_ = 0;
    State state_ = State::Closed;
    bool is_owner_;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEWRITER_H_
