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
#include "SharedMemTimeBaseWriter.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>

#include "ara/core/abort.h"
#include "SysCalls.h"
#include "internal/TsyncConfigTypes.h"

namespace ara {
namespace tsync {

SharedMemTimeBaseWriter::SharedMemTimeBaseWriter(ara::core::StringView name, std::size_t max_size, bool is_owner) noexcept
    : time_base_name_(name), max_size_(max_size), is_owner_(is_owner) {
    shm_name_ = time_base_name_.front() != '/' ? ara::core::String("/") + time_base_name_ : time_base_name_;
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

    auto fileDescriptor = OsShmOpen(shm_name_.c_str(), O_RDWR | (is_owner_ ? O_CREAT : 0),
                                    static_cast<unsigned>(S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP));
    if (fileDescriptor > 0) {
        if (is_owner_) {
            if (OsFtruncate(fileDescriptor, static_cast<off_t>(max_size_)) != 0) {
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
        if (addr_ == MAP_FAILED) {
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
    rw_lock_.Open(static_cast<pthread_rwlock_t*>(addr_), TsyncReadWriteLock::LockMode::Write, is_owner_);
    current_write_offset_ = sizeof(TsyncReadWriteLock) + kSharedMemTimebaseDataOffset;
    state_ = State::Open;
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
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(std::uint16_t data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(std::uint32_t data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(std::uint64_t data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(std::int8_t data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(std::int16_t data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(std::int32_t data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(std::int64_t data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(float data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(double data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(const ara::core::Span<const ara::core::Byte>& data) /* noexcept */ {
    // We're restricting byte spans to a size of max 255, so the length can be serialized
    // to a single byte. byte spans are currently only used for user data, but this may
    // change in the future.
    std::uint8_t span_size = static_cast<std::uint8_t>(data.size() > 255 ? 255 : data.size());

    if (WriteField(span_size) > 0u) {
        if (span_size > 0) {
            return (WriteFields(data.data(), data.size()) > 0u);
        }

        return true;
    }

    return false;
}

bool SharedMemTimeBaseWriter::Write(const TSync_TimeStampType& data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(const TSync_VirtualLocalTimeType& data) /* noexcept */ {
    return (WriteField(data) > 0u);
}

bool SharedMemTimeBaseWriter::Write(const TSync_UserDataType& data) /* noexcept */ {
    auto res = ((WriteField(data.userDataLength) > 0u) && (WriteField(data.userByte0) > 0u) &&
            (WriteField(data.userByte1) > 0u) && (WriteField(data.userByte2) > 0u));
    if(!res) {
        std::cerr << "SharedMemTimeBaseWriter::Write(): Writing of user data failed!" << std::endl;
    }

    return res;
}

bool SharedMemTimeBaseWriter::WriteDefaults() /* noexcept */ {
    TSync_TimeStampType ts = {0, 0, 0, 0};
    TSync_VirtualLocalTimeType vt = {0, 0};
    TSync_UserDataType ud = {0, 0, 0, 0};

    return (Write(ts) && Write(vt) && Write(ud));
}

bool SharedMemTimeBaseWriter::Write(const TsyncTimeDomainConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_write_offset_;
        res = (SetPosition(kSharedMemTimebaseDomainConfigOffset) &&
            (WriteField<TsyncEthTimeDomain>(data.eth_time_domain) != 0) &&
            Write(data.consumer_config) && 
            Write(data.provider_config) &&
            WriteField<std::chrono::milliseconds>(data.sync_loss_timeout) &&
            WriteField<std::chrono::milliseconds>(data.debounce_time) && 
            Write(data.domain_id));
        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseWriter::Write(const TsyncConsumerConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_write_offset_;
        res = (SetPosition(kSharedMemTimebaseConsumerConfigOffset) && 
            Write(data.name) &&
            (WriteField<TsyncTimeSlave>(data.time_slave_config) != 0u));
        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseWriter::Write(const TsyncProviderConfig& data) /* noexcept */ {
    bool res = false;

    if (state_ == State::Open) {
        std::size_t pos = current_write_offset_;
        res = (SetPosition(kSharedMemTimebaseProviderConfigOffset) && 
                Write(data.name) &&
                (WriteField<TsyncTimeMaster>(data.time_master_config) != 0) &&
                (WriteField<TsyncTimeSyncCorrection>(data.time_sync_correction_config) != 0));
        static_cast<void>(SetPosition(pos));
    }

    return res;
}

bool SharedMemTimeBaseWriter::Write(const ara::core::String& data) {
    bool res = false;

    if (state_ == State::Open) {
        uint32_t sz = static_cast<uint32_t>(data.length());
        res = Write(sz);
        if(res && sz > 0) {
            res = (WriteFields<char>(data.c_str(), sz + 1) != 0);
        }
    }
 
    return res;
}

bool SharedMemTimeBaseWriter::Write(ara::core::StringView data) {
    bool res = false;

    if (state_ == State::Open) {
        uint32_t sz = static_cast<uint32_t>(data.length());
        res = Write(sz);
        if(res && sz > 0) {
            res = (WriteFields<char>(data.data(), sz) != 0);
        }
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
    if (state_ == State::Open && pos < max_size_) {
        current_write_offset_ = pos;
        return true;
    }

    return false;
}

std::size_t SharedMemTimeBaseWriter::GetPosition() const /* noexcept */ {
    return current_write_offset_;
}

std::size_t SharedMemTimeBaseWriter::GetMaxSize() const /* noexcept */ {
    return max_size_;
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

        std::cout << "SharedMemTimeBaseWriter::Unlink(): unlinking " << time_base_name_ << std::endl;

        if(OsShmUnlink(time_base_name_.substr(0, s_len).c_str()) != 0) {
            std::perror("SharedMemTimeBaseWriter::Unlink(): unlinking failed!");
        }
    }
}

}  // namespace tsync
}  // namespace ara
