/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_PERSISTENCY_ELEMENT_HELPER_H
#define UTILS_PERSISTENCY_ELEMENT_HELPER_H

#include "config/redundancy.h"
#include "utils/pmr.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/instance_specifier.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"
#include <ara/core/pmr/memory_resource.h>

namespace utils
{

/**
 *  @brief helper class with static functions for setting up or deleting persistency element for KVS and File Storage
 */
class PerElementHelper
{
private:
    /**
     * @brief construct that internals path of persistency element for KVS and File Array as per configuration
     * @param[in] perElementPath path to the persistency element
     * @param[in] cfgN no of redundant copies, 0 - if not configured
     * @param[in] cfgCrc CRC is configured or not
     * @param[out] perElementInternals list of the computed internal files path
     * @return true -> path of internals are computed correctly , if not false
     */
    static void
    computeInternalFiles(const utils::pmr::String perElementPath,
                         const unsigned int cfgN,
                         const bool cfgCrc,
                         utils::pmr::Vector<utils::pmr::String>& perElementInternals);

public:
    static constexpr const char* masterFileName { "master" };
    static constexpr const char* fillupFileName { "filler" };
    static constexpr const char* crcFileName { "crc" };
    static constexpr const char* fileSep { "/" };
    static constexpr const char* userDataDirName { "user_data" };
    static constexpr const char* backupDirName { "backup" };
    static constexpr const char* workTransactionDirName { "work_transaction" };

    /**
     * @brief setup blank persistency element for KVS and File Array if not exist
     * @param[in] perElementPath path where persistency element to be setup
     * @param[in] cfgN no of redundant copies, 0 - if not configured
     * @param[in] cfgCrc CRC is configured or not
     * @return true -> if able to setup or already existing
     */
    static bool
    setup(const utils::pmr::String perElementPath,
          const unsigned int cfgN,
          const bool cfgCrc);

    /**
     * @brief setup a persistency element for a FileStorage from an initial file
     * @details Creates a master file and redundant copies from the initial file, then calculates the CRC and stores it
     * @param[in] perElementPath path where the persistency element is to be setup
     * @param[in] initFilePath path where the initial file is located
     * @param[in] cfgN no of redundant copies, 0 - if not configured
     * @param[in] cfgCrc CRC configuration
     * @return true -> if able to setup or already existing
     */
    static bool
    setupFromInitFile(const utils::pmr::String& perElementPath,
                      ara::core::StringView initFilePath,
                      const std::uint32_t cfgN,
                      ara::core::Optional<config::RedundancyHandling> cfgCrc);

    /**
     * @brief verify that internals of persistency element for KVS and File Array are as expected
     * @param[in] perElementPath path to the persistency element
     * @param[in] cfgM no of minimum valid redundant copies, 0 - if not configured
     * @param[in] cfgN no of redundant copies, 0 - if not configured
     * @param[in] cfgCrc CRC is configured or not
     * @return true -> if all internal files are as configured
     */
    static bool
    verify(const utils::pmr::String perElementPath,
           const unsigned int cfgM,
           const unsigned int cfgN,
           const bool cfgCrc);

    /**
     * @brief delete exisitng persistency element for KVS and File Array if not exist
     * @param[in] perElementPath path where persistency element to be setup
     * @return true -> if able to delete
     */
    static bool
    remove(const utils::pmr::String perElementPath);

    /**
     * @brief computes the meta file path of specific file name for persistency element, it does not check if it exists
     * @param[in] perElementPath path of the persistency element
     * @param[in] perMetaFile name of the meta file name (1 to N, crc, ...)
     * @return path of meta file name
     */
    static utils::pmr::String
    computePerMetaFilePath(const utils::pmr::String perElementPath,
                           const utils::pmr::String perMetaFile);

    /**
     * @brief computes the master alias golden copy file path of specific file name for persistency element, it does not
     * check if it exists
     * @param[in] perElementPath path of the persistency element
     * @return path of master alias golden copy file name
     */
    static utils::pmr::String
    computePerMasterFilePath(const utils::pmr::String perElementPath);

    /**
     * @brief computes the path to the user data directory for the given storage, it does not check if it exists
     * @param[in] storagePath    path to a storage
     * @return path to the user data for a storage
     */
    static utils::pmr::String
    getStorageUserDataPath(const utils::pmr::String storagePath);

    /**
     * @brief computes the path to the work_transaction directory for the given storage, it does not check if it exists
     * @param[in] storagePath    path to a storage
     * @return path to the work_transaction directory for a storage
     */
    static utils::pmr::String
    getStorageWorkTransactionPath(const utils::pmr::String storagePath);

    /**
     * @brief computes the path to the backup directory for the given storage, it does not check if it exists
     * @param[in] storagePath    path to a storage
     * @return path to the work_transaction directory for a storage
     */
    static utils::pmr::String
    getStorageBackupDirPath(const utils::pmr::String storagePath);
};

}  // namespace utils

#endif  // UTILS_PERSISTENCY_ELEMENT_HELPER_H
