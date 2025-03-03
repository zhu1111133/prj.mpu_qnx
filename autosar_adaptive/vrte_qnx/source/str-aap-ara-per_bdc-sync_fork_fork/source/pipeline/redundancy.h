/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_REDUNDANCY_H
#define PIPELINE_REDUNDANCY_H

#include "pipe.h"

#include "config/storage.h"
#include "utils/icrc.h"

#include <ara/core/array.h>
#include <ara/core/pmr/memory_resource.h>

#include <atomic>
#include <memory>
#include <mutex>

namespace pipeline
{
/// @brief Redundancy - implements the redundancy and recovery business logic
///
/// @details Does the M out of N and CRC redundancy concept defined in Adaptive Autosar
/// It is implemented as Pipe interface and requires the ECUCFG configuration and performs the logic on construction
///
/// The recovery executed via this class's implicitRecovery() function uses two separate CRC classes:
///     1. m_elementCrc - constructed with a user-configured CRC algorithm, used to match an element's block against the
///        CRC cached in physical storage
///     2. m_blockCrc - constructed with hardcoded CrcAlgo::CRC_ETHERNET, used to compare the contents of redundant
///        copies for M-out-of-N redundancy
/// This is done so that we have a reliable comparison using a known algorithm for M-out-of-N matching, while also
/// allowing the user of the library to configure their own CRC algorithm as per ara::per specification.
///
/// Despite the name of the function implicitRecovery(), the same function is used for explicit recovery as well.
/// Both types of recovery are seen as the same within this class. Any difference between them is done outside of
/// this class (e.g. reset to initial state if recovery fails).
class Redundancy : public CIPipe
{
public:
    Redundancy(const ara::core::pmr::polymorphic_allocator<void>& alloc);
    ~Redundancy() override = default;
    Redundancy(const Redundancy&) = delete;
    Redundancy&
    operator=(const Redundancy&) = delete;
    Redundancy(Redundancy&&) = delete;
    Redundancy&
    operator=(Redundancy&&) = delete;

    /// @brief Parses the storage configuration and creates the helper elements as per configuration
    /// @details Creates the necessary elements for M out of N and CRC helpers as per configuration
    /// @param [in] storageConfig Storage configuration instance
    /// @return A Result, or in case of error, contains one of the errors defined for Persistency in PerErrc
    ara::core::Result<void>
    parseConfig(const config::Storage& storageConfig);

    /// @brief CIPipe interface to connect CIDriver
    /// @param [in] driver pointer to driver
    /// @return A Result, or in case of error, contains one of the errors defined for Persistency in PerErrc
    ara::core::Result<void>
    connectDriver(std::shared_ptr<CIDriver> driver) override;

    /// @brief CIPipe interface to connect next CIPipe
    /// @param [in] pipe pointer to next pipe
    /// @return A Result, or in case of error, contains one of the errors defined for Persistency in PerErrc
    ara::core::Result<void>
    connectPipe(std::unique_ptr<CIPipe> pipe) override;

    /// @brief CIPipe interface to read operation. Performs redundancy checks and recovery on read data as per
    /// configuration
    /// @details Reads the master/golden copy and checks that CRC matches if configured. If MOutOfN redundancy is
    /// configured, checks the MOutOfN file copies and implicitly recovers if it is configured. Each pipe performs
    /// its specialized operation and propagates to next CIPipe if connected. Uses the connected CIDriver to access data
    /// from the OS.
    /// @param [in] block buffer into which data is to be read
    /// @param [in] blockId identifier to the block index to be read
    /// @param [in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return A Result, contains number of bytes read, or one of the errors defined for Persistency in PerErrc in case
    /// of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: Redundancy_read.puml
    /// @endverbatim
    ara::core::Result<uint32_t>
    read(uint8_t* block, uint32_t blockId, CheckValidity checkValidity) override;

    /// @brief CIPipe interface to recover operation. Performs redundancy checks and best effort recovery on read data
    /// as per configuration
    /// @details Reads the master and redundant files and recovers the data using the bestEffortRecovery() function
    /// @param [in] block buffer into which data to be recovered
    /// @param [in] blockId identifier to the block index to be recovered
    /// @return A Result, contains number of bytes recovered, or one of the errors defined for Persistency in PerErrc in
    /// case of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///   .. uml:: Redundancy_recover.puml
    /// @endverbatim
    ara::core::Result<uint32_t>
    recover(uint8_t* block, uint32_t blockId) override;

    /// @brief CIPipe interface to write operation. Writes redundant copies and CRC data as per configuration
    /// @details Each pipe performs its specialized operation and propagates to next CIPipe if connected. Uses the
    /// connected CIDriver to access data from file system when required.
    /// @param [in] block buffer from which data is to be written
    /// @param [in] blockId identifier to the block index to be written to
    /// @param [in] datasize size of data to write, in bytes
    /// @param [in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return A Result, contains number of bytes written, or of the errors defined for Persistency in PerErrc in
    /// case of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: Redundancy_write.puml
    /// @endverbatim
    ara::core::Result<uint32_t>
    write(uint8_t* block, uint32_t blockId, uint32_t datasize, CheckValidity checkValidity) override;

    /// @brief CIPipe interface to ioctl operation. Performs specific input/output operations
    /// @details Each pipe performs its specialized operation and propagates to next CIPipe if connected where required
    /// uses the connected CIDriver to access data from file system
    /// @param [in] cmd ioctl command to be executed
    /// @param [in] args arguments to be passed to the command (optional)
    /// @return A Result, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    ioctl(PipeIoctl cmd, void* args = nullptr) override;

    /// @brief CIPipe interface to seek operation. Seek to the given block
    /// @details Seek to be performed by CIDriver, propagates to the next CIPipe if connected. The final pipe invokes
    /// the CIDriver
    /// @param [in] blockId identifier to the block index to seek to
    /// @return A Result, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    seek_p(uint32_t blockId) override;

    /// @brief CIPipe interface to tell operation. Tells the current position.
    /// @details Tell to be performed by CIDriver, propagates to the next CIPipe if connected. The final pipe invokes
    /// the CIDriver
    /// @return A Result, contains current position, or one of the errors defined for Persistency in PerErrc in case of
    /// error
    ara::core::Result<uint32_t>
    tell_p() override;

    /// @brief Get the state of the recovered flag
    /// @details Get the flag state of m_recoveredFlag
    /// @return A Result, contains the state of recovered flag
    ara::core::Result<bool>
    getRecoveredFlag() override;

    /// @brief Clear the recovered flag
    /// @details The flag m_recoveredFlag is set to false
    /// @return A Result of void
    ara::core::Result<void>
    clearRecoveredFlag() override;

private:
    static const int32_t CRC_DEFAULT_LENGTH_BITS { 32 };

    static const int32_t DRIVER_FILE_INDEX_ORIG { 0 };
    static const int32_t DRIVER_FILE_INDEX_CRC { -1 };

    ara::core::pmr::polymorphic_allocator<void> m_alloc;

    /// @brief Reads the CRC data from the metadata file
    /// @return A Result, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    readBlockCrcTable();

    /// @brief Checks to see if the master copy or one of the redundant copies matches the CRC file.
    /// @details The contents in the "block" param will be either:
    ///     1. The contents of the master copy if the master copy's block had a CRC match
    ///     2. The contents of a redundant copy if the redundant copy's block had a CRC match
    ///     3. The contents of the last redundant copy read in this function if there was no CRC match (function returns
    ///        an error). This data should be disregarded, as it is invalid.
    /// @param [in] block buffer containing the block data from the master copy, after returning, may contain block data from another copy.
    /// @param [in] blockId identifier to the block index being checked
    /// @param [in] origResult result from reading the master file
    /// @param [in] masterFileElementCrc result from computing the master file's CRC value with m_elementCrc
    /// @return The length of the content in the given block, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<uint32_t>
    checkBlockCrc(uint8_t* block,
                  uint32_t blockId,
                  ara::core::Result<uint32_t> origResult,
                  ara::core::Result<uint64_t> masterFileElementCrc) const;

    /// @brief Checks MOutOfN for the given block
    /// @details The contents in the "block" param will be either:
    ///     1. The contents of the last redundant copy read when M number of matching copies were found
    ///     2. The contents of the last redundant copy read in this function if M identical copies were not found
    ///       (function returns an error). This data should be disregarded, as it is invalid.
    /// @param [in] block buffer containing the block data from the master copy, after returning, may contain block data from another copy
    /// @param [in] blockId identifier to the block index being checked
    /// @param [in] masterFileBlockCrc result from computing the master file's CRC value with m_blockCrc
    /// @return The length of the content in the given block, or one of the errors defined for Persistency in
    /// PerErrc in case of error
    ara::core::Result<uint32_t>
    checkBlockMOutOfN(uint8_t* block, uint32_t blockId, ara::core::Result<uint64_t> masterFileBlockCrc) const;

    /// @brief Writes the CRC data using CIDriver
    /// @details The CRC data is written to a file at index DRIVER_FILE_INDEX_CRC. The file path is held in CIDriver
    /// @param [in] block buffer containing the block data from the master copy
    /// @param [in] blockId identifier to the block index to write to
    /// @param [in] length size of data to write
    /// @return A Result, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    writeBlockCrc(uint8_t* block, uint32_t blockId, uint32_t length);

    /// @brief Writes the configured N redundant copies using CIDriver
    /// @param [in] block buffer containing the block data from the master copy
    /// @param [in] blockId identifier to the block index to write to
    /// @param [in] length size of data to write
    /// @return A Result, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    writeBlockMOutOfN(uint8_t* block, uint32_t blockId, uint32_t length) const;

    /// @brief Performs an implicit recovery, calls MOutOfN or CRC calls based on configuration
    /// @details Calls checkBlockCrc and checkBlockMOutOfN internally
    /// @param [in] block buffer to read recovered data to
    /// @param [in] blockId identifier to the block index being checked
    /// @param [in] origResult result from reading the original file
    /// @return A Result, contains number of bytes verified or recovered and one of the errors defined for Persistency
    /// in PerErrc in case of error
    /// @verbatim embed:rst:leading-asterisk
    ///   **Decision Table:**
    ///
    ///   .. include:: ImplicitDecisionTable.rst.inc
    ///   .. uml:: Redundancy_ImplicitRecovery.puml
    /// @endverbatim
    ara::core::Result<uint32_t>
    implicitRecovery(uint8_t* block, uint32_t blockId, ara::core::Result<uint32_t> origResult);

    /// @brief Performs best effort recovery for a block
    /// @details The given block is read from the OS, and its CRC value is calculated. If the CRC value is the same as
    /// the one stored in m_crcBlockVector, the recovery is considered a success.
    /// Can only be performed if both CRC and MOutOfN are configured.
    /// @param [in] block buffer to recover the block into
    /// @param [in] blockId identifier to the block index being recovered
    /// @return A Result, contains number of bytes verified or recovered and one of the errors defined for Persistency
    /// in PerErrc in case of error
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: Redundancy_bestEffortRecovery.puml
    /// @endverbatim
    ara::core::Result<uint32_t>
    bestEffortRecovery(uint8_t* block, uint32_t blockId);

    /// @brief Initializes the redundancy module
    /// @details Uses double checked locking to work more efficiently
    /// @param[in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return True if initialization succeeded or already initialized, false on error
    bool
    open(const CheckValidity checkValidity);

    /// @brief Checks the integrity of the file
    /// @details Three integrity checks are made:
    /// - There are no unexpected redundant files
    /// - The CRC file exists (if it was configured)
    /// - Minimum valid redundant copies (N) of the file exist (if it was configured)
    /// Obtains information on the opened files from CIDriver.
    /// @param[in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return True if all expected files are present, false on error
    bool
    checkIntegrity(const CheckValidity checkValidity) const;

    utils::pmr::Vector<uint64_t> m_crcBlockVector { m_alloc };  ///< m_crcBlockVector contains the data from CRC meta file

    std::shared_ptr<utils::CICrc> m_elementCrc { nullptr };  ///< m_elementCrc used for CRC redundancy
    std::shared_ptr<utils::CICrc> m_blockCrc { nullptr };    ///< m_blockCrc used for M out of N redundancy

    bool m_crcEnabled { false };
    std::size_t m_redunM { 0U };
    std::size_t m_redunN { 0U };
    bool m_redunEnabled { false };
    mutable bool m_recoveredFlag { false };

    std::atomic<bool> m_isOpen { false };  ///< indicates if the module is initialized or not
    std::mutex m_openLock {};              ///< thread-safety during initialization

    uint32_t m_crcAlgoLenBits { 0U };
};

}  // namespace pipeline

#endif  // PIPELINE_REDUNDANCY_H
