/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_PIPE_H
#define PIPELINE_PIPE_H

#include "pipeline/idriver.h"
#include "pipeline/ioctl.h"

#include "ara/core/result.h"

#include <utility>

namespace pipeline
{

/// @brief A pipe element to be attached to the beginning of the pipeline
///
/// @details Not to be confused with the concept of pipes in POSIX. These pipe elements are intended to construct the
/// first portion of the pipeline. Pipes can be connected to one another using the connectPipe() API, which links the
/// next pipe element to the m_next pointer.
///
/// To move down the pipeline, each pipe element shall check if there is another pipe element to advance to, or if not,
/// to advance to the first driver in the pipeline. Drivers can be connected to the pipeline via connectDriver(), which
/// links the first driver element to the last pipe element by storing it in m_driver.
class CIPipe
{
public:
    CIPipe() : m_next(nullptr) {};
    virtual ~CIPipe() = default;
    CIPipe(const CIPipe&) = delete;
    CIPipe&
    operator=(const CIPipe&) = delete;
    CIPipe(CIPipe&&) = delete;
    CIPipe&
    operator=(CIPipe&&) = delete;

    virtual ara::core::Result<void>
    connectDriver(std::shared_ptr<CIDriver> driver) = 0;
    virtual ara::core::Result<void>
    connectPipe(std::unique_ptr<CIPipe> pipe) = 0;

    virtual ara::core::Result<uint32_t>
    read(uint8_t* block, const uint32_t blockId, bool appInitiatedRecoveryInProgress) = 0;
    virtual ara::core::Result<uint32_t>
    recover(uint8_t* block, const uint32_t blockId, bool appInitiatedRecoveryInProgress) = 0;
    virtual ara::core::Result<uint32_t>
    write(uint8_t* block, const uint32_t blockId, uint32_t datasize, bool appInitiatedRecoveryInProgress) = 0;

    virtual ara::core::Result<void>
    ioctl(PipeIoctl cmd, void* args = nullptr) = 0;

    virtual ara::core::Result<void>
    seek_p(const uint32_t blockId) = 0;
    virtual ara::core::Result<uint32_t>
    tell_p() = 0;

    virtual ara::core::Result<bool>
    getRecoveredFlag() = 0;
    virtual ara::core::Result<void>
    clearRecoveredFlag() = 0;

    virtual uint64_t
    getExtendedSize(const uint64_t masterFileSize) const = 0;

protected:
    std::shared_ptr<CIDriver> m_driver {};  // pointer to a driver, connected via connectDriver
    std::unique_ptr<CIPipe> m_next {};      // pointer to the nest pipe, connected via connectPipe
};

}  // namespace pipeline

#endif  // PIPELINE_PIPE_H
