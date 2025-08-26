// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================
#ifndef ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEWRITER_H_
#define ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEWRITER_H_

#include <functional>
#include <cstring>

#include "ITimeBaseWriter.h"
#include "TsyncReadWriteLock.h"
#include "ITimeBaseAccessor.h"
#include "internal/SharedMemLayout.h"

namespace ara {
namespace tsync {

class SharedMemTimeBaseWriter final : public ITimeBaseAccessor, public ITimeBaseWriter {
   public:
    SharedMemTimeBaseWriter(ara::core::StringView name, std::size_t max_size, bool is_owner = false) noexcept;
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
    bool Write(const ara::core::String& data)  /* noexcept */ override;
    bool Write(ara::core::StringView data)  /* noexcept */ override;
    bool Write(const TSync_TimeStampType& data) /* noexcept */ override;
    bool Write(const TSync_VirtualLocalTimeType& data) /* noexcept */ override;
    bool Write(const TSync_UserDataType& data) /* noexcept */ override;
    bool WriteDefaults() /* noexcept */ override;

    bool Write(const TsyncTimeDomainConfig& data) /* noexcept */ override;
    bool Write(const TsyncConsumerConfig& data) /* noexcept */ override;
    bool Write(const TsyncProviderConfig& data) /* noexcept */ override;

    bool Skip(std::size_t num_bytes) /* noexcept */ override;
    bool SetPosition(std::size_t pos) /* noexcept */ override;
    std::size_t GetPosition() const /* noexcept */ override;
    std::size_t GetMaxSize() const /* noexcept */ override;

    void lock(void) /* noexcept */ override;
    void unlock(void) /* noexcept */ override;

    // ITimeBaseAccessor
    void Open() /* noexcept */ override;
    void Close(void) /* noexcept */ override;
    ara::core::StringView GetName(void) const /* noexcept */ override;
    State GetState(void) const /* noexcept */ override;

   private:
    template <typename FIELDTYPE>
    std::size_t WriteField(const FIELDTYPE& data) /* noexcept */ {
        if (state_ == State::Open) { 
            std::size_t remaining_space = max_size_ - current_write_offset_;
            void *p_unaligned = static_cast<std::uint8_t*>(addr_) + current_write_offset_;
            void *p_aligned = std::align(std::alignment_of<FIELDTYPE>(), 
                                            sizeof(FIELDTYPE), 
                                            p_unaligned, 
                                            remaining_space);

            if(p_aligned != nullptr) {
                current_write_offset_ = static_cast<std::size_t>(static_cast<uint8_t*>(p_aligned) - static_cast<uint8_t*>(addr_));
                *reinterpret_cast<FIELDTYPE*>(static_cast<std::uint8_t*>(p_aligned)) = data;
                current_write_offset_ += sizeof(FIELDTYPE);
                return sizeof(FIELDTYPE);
            }
        }

        return 0;
    }

    template <typename FIELDTYPE>
    std::size_t WriteFields(const FIELDTYPE* pData, std::size_t numFields) /* noexcept */ {
        std::size_t sz = sizeof(FIELDTYPE) * numFields;
        if(state_ == State::Open && sz > 0) {
            std::size_t remaining_space = max_size_ - current_write_offset_;
            void *p_unaligned = static_cast<std::uint8_t*>(addr_) + current_write_offset_;
            void *p_aligned = std::align(std::alignment_of<FIELDTYPE>(), 
                                            sz, 
                                            p_unaligned, 
                                            remaining_space);
            if(p_aligned != nullptr) {
                current_write_offset_ = static_cast<std::size_t>(static_cast<uint8_t*>(p_aligned) - static_cast<uint8_t*>(addr_));
                std::memcpy(p_aligned, pData, sz);
                current_write_offset_ += sz;
                return sz;
            }
        }
        return 0;
    }

    void Unlink();

   private:
    const ara::core::String time_base_name_;
    ara::core::String shm_name_;
    TsyncReadWriteLock rw_lock_;
    const std::size_t max_size_;
    void* addr_ = nullptr;
    std::size_t current_write_offset_ = 0;
    State state_ = State::Closed;
    bool is_owner_;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_SHAREDMEMTIMEBASEWRITER_H_
