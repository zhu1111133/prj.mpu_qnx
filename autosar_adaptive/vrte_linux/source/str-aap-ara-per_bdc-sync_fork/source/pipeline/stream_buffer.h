/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_STREAM_BUFFER_H
#define PIPELINE_STREAM_BUFFER_H

#include "pipeline/ipipe_mediator.h"
#include "pipeline/pipe.h"
#include "utils/global_constants.h"

#include <ios>
#include <streambuf>
#include <vector>

namespace pipeline
{

class cstreambuffer : public std::streambuf
{
public:
    cstreambuffer() = delete;
    cstreambuffer(IPipeMediator* pipeMediator, std::size_t block_size = utils::GlobalConstants::driverBlockSize);
    ~cstreambuffer() override = default;
    cstreambuffer(const cstreambuffer&) = delete;
    cstreambuffer&
    operator=(const cstreambuffer&) = delete;
    cstreambuffer(cstreambuffer&&) = delete;
    cstreambuffer&
    operator=(cstreambuffer&&) = delete;

    void
    reset();

private:
    // Overrided methods
    virtual int_type
    underflow() override;
    virtual int_type
    overflow(int_type c = EOF) override;
    virtual int
    sync() override;
    virtual pos_type
    seekoff(off_type off,
            std::ios_base::seekdir dir,
            std::ios_base::openmode which = std::ios_base::in | std::ios_base::out) override;
    virtual pos_type
    seekpos(pos_type pos, std::ios_base::openmode which = std::ios_base::in | std::ios_base::out) override;
    virtual std::streamsize
    xsputn(const char_type* putdata, std::streamsize count) override;

    // private seek operations
    pos_type
    seekop(off_type pos, std::ios_base::seekdir dir, std::ios_base::openmode which);

    // Block handling
    ara::core::Result<uint32_t>
    readBlock(std::size_t id, std::vector<char>& buf);
    ara::core::Result<uint32_t>
    writeBlock();
    ara::core::Result<uint32_t>
    CheckWriteAndReadBlock(std::size_t id, std::vector<char>& buf);

    // Member variables
    IPipeMediator* m_pipeMediator;
    std::vector<char> buffer_m;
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
