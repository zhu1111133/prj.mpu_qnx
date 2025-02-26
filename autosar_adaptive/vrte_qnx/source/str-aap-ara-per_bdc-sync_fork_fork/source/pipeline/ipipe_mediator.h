/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_IPIPE_MEDIATOR_H
#define PIPELINE_IPIPE_MEDIATOR_H

#include "ioctl.h"

#include "ara/core/result.h"

namespace pipeline
{

/// @brief   IPipeMediator - provides an interface to tap into the pipe
/// @details It follows the Mediator pattern. And only declares methods used by components to do a action via the
///          mediator
class IPipeMediator
{
public:
    IPipeMediator() = default;
    virtual ~IPipeMediator() = default;
    IPipeMediator(const IPipeMediator&) = delete;
    IPipeMediator&
    operator=(const IPipeMediator&) = delete;
    IPipeMediator(IPipeMediator&&) = delete;
    IPipeMediator&
    operator=(IPipeMediator&&) = delete;

    /// @brief   Interface to forward the read operation to a pipe
    /// @details Interface will be derived the actual mediator and used by other components to perform read operation
    ///          call via the pipe
    /// @param [in] block buffer into which data to be read
    /// @param [in] blockId block number to be read
    /// @return A Result, contains number of bytes read and one of the errors defined for Persistency in PerErrc in
    ///         case of error
    virtual ara::core::Result<uint32_t>
    PipeReadFwd(uint8_t* block, const uint32_t blockId) = 0;

    /// @brief   Interface to forward the write operation to a pipe
    /// @details Interface will be derived the actual mediator and used by other components to perform write operation
    ///          call via the pipe
    /// @param [in] block buffer into which data to write
    /// @param [in] blockId block number to write
    /// @param [in] datasize size of data to write
    /// @return A Result, contains number of bytes written and one of the errors defined for Persistency in PerErrc in
    ///         case of error
    virtual ara::core::Result<uint32_t>
    PipeWriteFwd(uint8_t* block, const uint32_t blockId, uint32_t datasize) = 0;

    /// @brief   Interface to forward the ioctl operation to a pipe
    /// @details Interface will be derived the actual mediator and used by other components to perform ioctl operation
    ///          call via the pipe
    /// @param [in] cmd defined ioctl cmd
    /// @return A Result, contains one of the errors defined for Persistency in PerErrc in case of error
    virtual ara::core::Result<void>
    PipeIoctlFwd(PipeIoctl cmd) = 0;

    /// @brief   Get the size of the contents in the file
    /// @return Size of the file content in bytes
    virtual uint64_t
    GetFileContentSize() const noexcept = 0;
};

}  // namespace pipeline

#endif  // PIPELINE_IPIPE_MEDIATOR_H
