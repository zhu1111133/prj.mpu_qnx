/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_STREAM_BUFFER_H
#define PIPELINE_STREAM_BUFFER_H

#include "pipeline/ipipe_mediator.h"
#include "pipeline/pipe.h"
#include "utils/global_constants.h"

#include <ara/core/vector.h>

#include <ios>
#include <streambuf>

namespace pipeline
{

class cstreambuffer : public std::streambuf
{
public:
    cstreambuffer() = delete;
    cstreambuffer(IPipeMediator* pipeMediator, std::size_t block_size = utils::GlobalConstants::DRIVER_BLOCK_SIZE);
    // RULECHECKER_comment(1, 1, check_dynamic_exception_specification, "base class implementation is also empty and exception handling is irrelevant.", false)
    ~cstreambuffer() override = default;
    cstreambuffer(const cstreambuffer&) = delete;
    cstreambuffer&
    operator=(const cstreambuffer&) = delete;
    cstreambuffer(cstreambuffer&&) = delete;
    cstreambuffer&
    operator=(cstreambuffer&&) = delete;

    /// @brief Resets the buffer to initial state
    void
    reset();

    /// @brief Returns whether there is unwritten data in the buffer
    /// @returns Result of true if writeDataInBuffer_m is true, otherwise false
    bool
    hasWriteDataInBuffer() const noexcept;

    /// @brief Get the length of the content in the buffer
    /// @returns Size of the content in the buffer in bytes
    size_t
    getBufferLength() const noexcept;

    /// @brief Get the current block ID represented by currentBlockId_m
    /// @returns ID number of the current block
    uint64_t
    getCurrentBlockId() const noexcept;

private:
    // This class is due to be refactored (#34906), therefore the following methods are not fully documented

    // Overrided methods
    virtual int_type
    underflow() override;
    virtual int_type
    overflow(int_type c = EOF) override;
    virtual int
    sync() override;
    /* RULECHECKER_comment(4, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    virtual pos_type
    seekoff(off_type off,
            std::ios_base::seekdir dir,
            std::ios_base::openmode which = std::ios_base::in | std::ios_base::out) override;
    /* RULECHECKER_comment(2, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    virtual pos_type
    seekpos(pos_type pos, std::ios_base::openmode which = std::ios_base::in | std::ios_base::out) override;
    virtual std::streamsize
    xsputn(const char_type* putdata, std::streamsize count) override;

    // private seek operations
    pos_type
    seekop(off_type pos, std::ios_base::seekdir dir, std::ios_base::openmode which);

    // Block handling
    ara::core::Result<uint32_t>
    readBlock(std::size_t id, ara::core::Vector<char>& buf);
    ara::core::Result<uint32_t>
    writeBlock();
    ara::core::Result<uint32_t>
    CheckWriteAndReadBlock(std::size_t id, ara::core::Vector<char>& buf);

    // Member variables
    IPipeMediator* m_pipeMediator;
    ara::core::Vector<char> buffer_m;
    std::size_t currentBlockId_m;
    std::size_t nextReadBlockId_m;
    const std::size_t blockSize_m;
    bool writeDataInBuffer_m;
    bool initialFlag_m;

    // TODO: how to obtain it
    uint32_t fileSize_m;
};

}  // namespace pipeline

#endif  // PIPELINE_STREAM_BUFFER_H
