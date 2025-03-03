/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_PIPE_H
#define PIPELINE_PIPE_H

#include "pipeline/idriver.h"
#include "pipeline/ioctl.h"
#include "utils/common.h"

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

    /// @brief interface to connect CIDriver to this pipe
    /// @param [in] driver pointer to driver to be connected
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    connectDriver(std::shared_ptr<CIDriver> driver) = 0;

    /// @brief interface to connect next CIPipe to this pipe
    /// @param [in] pipe pointer to next pipe to be connected
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    connectPipe(std::unique_ptr<CIPipe> pipe) = 0;

    /// @brief interface to the read operation
    /// @param [in] block pointer to the buffer to be read into
    /// @param [in] blockId id of the block index to be read
    /// @param[in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return ara::core::Result<uint32_t> containing the number of bytes read
    virtual ara::core::Result<uint32_t>
    read(uint8_t* block, const uint32_t blockId, CheckValidity checkValidity) = 0;

    /// @brief interface to the recover operation
    /// @param [in] block pointer to the buffer to be recovered into
    /// @param [in] blockId id of the block index to be recovered
    /// @return ara::core::Result<uint32_t> containing the number of bytes recovered
    virtual ara::core::Result<uint32_t>
    recover(uint8_t* block, const uint32_t blockId) = 0;

    /// @brief interface to the write operation
    /// @param [in] block pointer to the buffer to be written from
    /// @param [in] blockId id of the block index to be written
    /// @param[in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return ara::core::Result<uint32_t> containing the number of bytes written
    virtual ara::core::Result<uint32_t>
    write(uint8_t* block, const uint32_t blockId, uint32_t datasize, CheckValidity checkValidity) = 0;

    /// @brief interface to the ioctl operation
    /// @param [in] cmd ioctl command to be executed
    /// @param [in] args pointer to the arguments to be passed to the ioctl command
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    ioctl(PipeIoctl cmd, void* args = nullptr) = 0;

    /// @brief interface to the seek operation
    /// @param [in] blockId id of the block index to be seeked to
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    seek_p(const uint32_t blockId) = 0;

    /// @brief interface to the tell operation
    /// @return ara::core::Result<uint32_t> containing the current block index
    virtual ara::core::Result<uint32_t>
    tell_p() = 0;

    /// @brief interface to get the state of the recovered flag
    /// @return ara::core::Result<bool> containing the state of the recovered flag
    virtual ara::core::Result<bool>
    getRecoveredFlag() = 0;

    /// @brief interface to set the state of the recovered flag
    /// @return ara::core::Result<void> indicating success or failure
    virtual ara::core::Result<void>
    clearRecoveredFlag() = 0;

protected:
    std::shared_ptr<CIDriver> m_driver {};  // pointer to a driver, connected via connectDriver
    std::unique_ptr<CIPipe> m_next {};      // pointer to the nest pipe, connected via connectPipe
};

}  // namespace pipeline

#endif  // PIPELINE_PIPE_H
