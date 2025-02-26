// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "internal/SharedMemTimeBaseWriter.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include <cstring>
#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>

#include "ara/core/abort.h"
#include "internal/SharedMemLayout.h"
#include "internal/SysCalls.h"
#include "internal/TsyncConfigTypes.h"

namespace ara {
namespace tsync {

SharedMemTimeBaseWriter::SharedMemTimeBaseWriter(ara::core::StringView name, bool is_owner) noexcept
    : time_base_name_(name), is_owner_(is_owner) {
    if (time_base_name_.front() != '/') {
        shm_name_ = ara::core::String("/") + time_base_name_.data();
    } else if (time_base_name_.front() == '/') {
        shm_name_ = time_base_name_;
    }
}

SharedMemTimeBaseWriter::~SharedMemTimeBaseWriter() /* noexcept */ {
    Close();
    Unlink();
}

void SharedMemTimeBaseWriter::Open() /* noexcept */ {
    if (state_ == State::Open) {
        // allow Open() to be called repeatedly with (almost) no runtime
        // penalty
        return;
    }

    auto fileDescriptor = OsShmOpen(shm_name_.c_str(), O_RDWR | (is_owner_ ? O_CREAT : 0), S_IROTH | S_IRWXG | S_IRWXU);
    if (fileDescriptor > 0) {
        if (is_owner_) {
            if (OsFtruncate(fileDescriptor, static_cast<off_t>(kSharedMemPageSize)) != 0) {
                // TODO: log stuff (errno)
                std::stringstream ss;
                ss << "SharedMemTimeBaseWriter::Open() - "
                   << "Unable to set shared memory block size"
                   << " for " << shm_name_.c_str();
                ara::core::Abort(ss.str().c_str());
            }
        }

        addr_ = OsMmap(nullptr, kSharedMemPageSize, PROT_WRITE, MAP_SHARED, fileDescriptor, 0);
        OsClose(fileDescriptor);
        if (!addr_) {
            // TODO: log stuff (errno)
            std::stringstream ss;
            ss << "SharedMemTimeBaseWriter::Open() - OsMmap failed"
               << " for " << shm_name_.c_str();
            ara::core::Abort(ss.str().c_str());
        }
    } else {
        // TODO: log stuff
        std::stringstream ss;
        ss << "SharedMemTimeBaseWriter::Open() - "
           << "Unable to open shared memory file"
           << " for " << shm_name_.c_str();
        ara::core::Abort(ss.str().c_str());
    }
    rw_lock_.Open(static_cast<pthread_rwlock_t*>(addr_), TsyncReadWriteLock::LockMode::Write);
    current_write_offset_ = sizeof(TsyncReadWriteLock) + kSharedMemTimebaseDataOffset;
    state_ = State::Open;
    // TODO: log stuff
    std::cout << "tsyncd: SharedMemTimeBaseWriter::Open - Successfully opened "
                 "shared memory file for timebase "
              << time_base_name_ << "\n";
}

void SharedMemTimeBaseWriter::Close(void) /* noexcept */ {
    if (state_ == ITimeBaseAccessor::State::Open) {
        state_ = ITimeBaseAccessor::State::Closed;
        rw_lock_.Close();
        if (addr_) {
            if (OsMunmap(addr_, kSharedMemPageSize) < 0) {
                std::cerr << "SharedMemTimeBase::Close - munmap failed with " << errno << "\n";
            } else {
                addr_ = nullptr;
            }
        }
    }
}

ara::core::StringView SharedMemTimeBaseWriter::GetName(void) const /* noexcept */ {
    return time_base_name_;
}

ITimeBaseAccessor::State SharedMemTimeBaseWriter::GetState(void) const /* noexcept */ {
    return state_;
}

ITimeBaseAccessor& SharedMemTimeBaseWriter::GetAccessor() /* noexcept */ {
    return *this;
}

bool SharedMemTimeBaseWriter::Write(std::uint8_t data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(std::uint16_t data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(std::uint32_t data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(std::uint64_t data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(std::int8_t data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(std::int16_t data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(std::int32_t data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(std::int64_t data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(float data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(double data) /* noexcept */ {
    return (WriteField(data) > 0);
}

bool SharedMemTimeBaseWriter::Write(const ara::core::Span<const ara::core::Byte>& data) /* noexcept */ {
    // We're restricting byte spans to a size of max 255, so the length can be serialized
    // to a single byte. byte spans are currently only used for user data, but this may
    // change in the future.
    uint8_t spanSize = static_cast<uint8_t>(data.size() > 255 ? 255 : data.size());
    if (WriteField(spanSize) > 0) {
        if (spanSize > 0) {
            return (WriteFields(data.data(), data.size()) > 0);
        }

        return true;
    }

    return false;
}

bool SharedMemTimeBaseWriter::Write(const TSync_TimeStampType& data) /* noexcept */ {
    auto res = true;

    const int NUM_TIMESTAMP_FIELDS = 4;

    // kinda weird implementation that goes for a single return statement.
    // looping here may not yield the best performance ;-)
    for (int i = 0; i < NUM_TIMESTAMP_FIELDS && res; ++i) {
        switch (i) {
            case 0:
                res = (WriteField(data.timeBaseStatus) > 0);
                break;
            case 1:
                res = (WriteField(data.nanoseconds) > 0);
                break;
            case 2:
                res = (WriteField(data.seconds) > 0);
                break;
            case 3:
                res = (WriteField(data.secondsHi) > 0);
                break;
            default:
                std::cerr << "tsyncd: SharedMemTimeBaseWriter::Write - "
                             "NUM_TIMESTAMP_FIELDS mismatch\n";
                std::exit(EXIT_FAILURE);
                break;
        }
    }

    return res;
}

bool SharedMemTimeBaseWriter::Write(const TSync_VirtualLocalTimeType& data) /* noexcept */ {
    return ((WriteField(data.nanosecondsLo) > 0) && (WriteField(data.nanosecondsHi) > 0));
}

bool SharedMemTimeBaseWriter::Write(const TSync_UserDataType& data) /* noexcept */ {
    return ((WriteField(data.userDataLength) > 0) && (WriteField(data.userByte0) > 0) &&
            (WriteField(data.userByte1) > 0) && (WriteField(data.userByte2) > 0));
}

bool SharedMemTimeBaseWriter::WriteDefaults() /* noexcept */ {
    TSync_TimeStampType ts = {0, 0, 0, 0};
    TSync_VirtualLocalTimeType vt = {0, 0};
    TSync_UserDataType ud = {0, 0, 0, 0};

    return ((Write(ts) > 0) && (Write(vt) > 0) && (Write(ud) > 0));
}

bool SharedMemTimeBaseWriter::Write(const TsyncConsumerConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_write_offset_;
        res = (SetPosition(kSharedMemTimebaseConsumerConfigOffset) && (WriteField<TsyncConsumerConfig>(data) != 0));
        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseWriter::Write(const TsyncProviderConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_write_offset_;
        res = (SetPosition(kSharedMemTimebaseProviderConfigOffset) && (WriteField<TsyncProviderConfig>(data) != 0));
        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseWriter::Skip(std::size_t num_bytes) /* noexcept */ {
    if (state_ == State::Open) {
        current_write_offset_ += num_bytes;
        return true;
    }

    return false;
}

bool SharedMemTimeBaseWriter::SetPosition(std::size_t pos) /* noexcept */ {
    if (state_ == State::Open && pos < kSharedMemPageSize) {
        current_write_offset_ = pos;
        return true;
    }

    return false;
}

template <typename FIELDTYPE>
std::size_t SharedMemTimeBaseWriter::WriteField(const FIELDTYPE& data) /* noexcept */ {
    if (state_ == State::Open && (current_write_offset_ + sizeof(FIELDTYPE) <= kSharedMemPageSize)) {
        *reinterpret_cast<FIELDTYPE*>(static_cast<uint8_t*>(addr_) + current_write_offset_) = data;
        current_write_offset_ += sizeof(FIELDTYPE);

        return sizeof(FIELDTYPE);
    }

    return 0;
}

template <typename FIELDTYPE>
std::size_t SharedMemTimeBaseWriter::WriteFields(const FIELDTYPE* pData, std::size_t numFields) {
    std::size_t sz = sizeof(FIELDTYPE) * numFields;
    if (state_ == State::Open && (current_write_offset_ + sz <= kSharedMemPageSize)) {
        std::memcpy(static_cast<std::uint8_t*>(addr_) + current_write_offset_, pData, sz);
        current_write_offset_ += sz;

        return sz;
    }
    return 0;
}

void SharedMemTimeBaseWriter::lock(void) /* noexcept */ {
    rw_lock_.lock();
    current_write_offset_ = sizeof(pthread_rwlock_t) + kSharedMemTimebaseDataOffset;
}

void SharedMemTimeBaseWriter::unlock(void) /* noexcept */ {
    rw_lock_.unlock();
}

void SharedMemTimeBaseWriter::Unlink() {
    if (is_owner_) {
        auto s_len = time_base_name_.size();

        if (time_base_name_.back() == '/') {
            s_len--;
        }

        OsShmUnlink(time_base_name_.substr(0, s_len).c_str());
    }
}

}  // namespace tsync
}  // namespace ara
