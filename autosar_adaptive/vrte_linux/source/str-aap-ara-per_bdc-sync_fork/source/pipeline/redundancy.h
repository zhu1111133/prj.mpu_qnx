/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PIPELINE_REDUNDANCY_H
#define PIPELINE_REDUNDANCY_H

#include "pipe.h"

#include "config/storage.h"
#include "utils/icrc.h"

#include <ara/core/array.h>

#include <atomic>
#include <memory>
#include <mutex>

namespace pipeline
{
/// @brief Redundancy - implements the redundancy and recovery business logic
///
/// @details Does the M out of N and CRC redundancy concept defined in Adaptive Autosar
/// It is implemented as Pipe interface and requires the ECUCFG configuration and performs the logic on construction
class Redundancy : public CIPipe
{
public:
    Redundancy();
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
    /// @return A Result, contains number of bytes read, or one of the errors defined for Persistency in PerErrc in case
    /// of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: Redundancy_read.puml
    /// @endverbatim
    ara::core::Result<uint32_t>
    read(uint8_t* block, uint32_t blockId, bool appInitiatedRecoveryInProgress = false) override;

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
    recover(uint8_t* block, uint32_t blockId, bool appInitiatedRecoveryInProgress) override;

    /// @brief CIPipe interface to write operation. Writes redundant copies and CRC data as per configuration
    /// @details Each pipe performs its specialized operation and propagates to next CIPipe if connected. Uses the
    /// connected CIDriver to access data from file system when required.
    /// @param [in] block buffer from which data is to be written
    /// @param [in] blockId identifier to the block index to be written to
    /// @param [in] datasize size of data to write, in bytes
    /// @return A Result, contains number of bytes written, or of the errors defined for Persistency in PerErrc in
    /// case of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: Redundancy_write.puml
    /// @endverbatim

    ara::core::Result<uint32_t>
    write(uint8_t* block, uint32_t blockId, uint32_t datasize, bool appInitiatedRecoveryInProgress = false) override;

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

    /// @brief Get total extended file size from master file size
    /// @param [in] masterFileSize Size of master file
    /// @return Total size of extended files for the given master file
    uint64_t
    getExtendedSize(uint64_t masterFileSize) const override;

private:
    static const int32_t CRC_DEFAULT_LENGTH_BITS = 32;

    static const int32_t DRIVER_FILE_INDEX_ORIG = 0;
    static const int32_t DRIVER_FILE_INDEX_CRC = -1;

    /// @brief Reads the CRC data from the metadata file
    /// @return A Result, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    readBlockCrcTable();

    /// @brief Checks the master/golden copy matches the CRC data for the given block
    /// @param [in] block buffer containing the block data from the master copy
    /// @param [in] blockId identifier to the block index being checked
    /// @param [in] origResult result from reading the original file
    /// @return A Result, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    checkBlockCrc(uint8_t* block, uint32_t blockId, ara::core::Result<uint32_t> origResult) const;

    /// @brief Checks MOutOfN for the given block
    /// @details Reads available redundant copies for the block until the minimum number of valid copies (m_redunM) have
    /// been found. Each redundant copy's CRC value is checked against the master file's CRC value to validate.
    /// @param [in] block buffer to read recovered data to
    /// @param [in] blockId identifier to the block index being checked
    /// @param [in] origResult result from reading the original file
    /// @return A Result, length of minimum identical copies contains one of the errors defined for Persistency in
    /// PerErrc in case of error
    ara::core::Result<uint32_t>
    checkBlockMOutOfN(uint8_t* block, uint32_t blockId, ara::core::Result<uint32_t> origResult) const;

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
    /// @return True if initialization succeeded or already initialized, false on error
    bool
    open(bool appInitiatedRecoveryInProgress = false);

    /// @brief Checks the integrity of the file
    /// @details Three integrity checks are made:
    /// - There are no unexpected redundant files
    /// - The CRC file exists (if it was configured)
    /// - Minimum valid redundant copies (N) of the file exist (if it was configured)
    /// Obtains information on the opened files from CIDriver.
    /// @return True if all expected files are present, false on error
    bool
    checkIntegrity(bool appInitiatedRecoveryInProgress = false) const;

    /// @brief Calculate number of CRC blocks from Master file size for the CRC file
    /// @param [in] masterFileSize Size of master file
    /// @return Number of CRC blocks for the given master file
    static uint64_t
    calcBlockNum(uint64_t masterFileSize);

    /// @brief Calculate total redundancy file size from master file
    /// @param [in] masterFileSize Size of master file
    /// @return Total size of redundant files for the given master file
    uint64_t
    calcExtendedSize(uint64_t masterFileSize) const;

    ara::core::Vector<uint64_t> m_crcBlockVector {};         ///< m_crcBlockVector contains the data from CRC meta file

    std::shared_ptr<utils::CICrc> m_elementCrc { nullptr };  ///< m_elementCrc used for CRC redundnacy
    std::shared_ptr<utils::CICrc> m_blockCrc { nullptr };    ///< m_blockCrc used for M out of N redundancy

    bool m_crcEnabled { false };
    std::size_t m_redunM { 0U };
    std::size_t m_redunN { 0U };
    bool m_redunEnabled { false };
    mutable bool m_recoveredFlag { false };

    std::atomic<bool> m_isOpen { false };  ///< indicates if the module is initialized or not
    std::mutex m_openLock {};              ///< thread-safety during initialization

    uint32_t m_crcAlgoLenBits { 0U };
    ara::core::StringView m_storageName;
};

}  // namespace pipeline

#endif  // PIPELINE_REDUNDANCY_H
