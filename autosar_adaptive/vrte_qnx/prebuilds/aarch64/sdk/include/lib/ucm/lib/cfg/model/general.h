//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/cfg/model/general.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__GENERALFBS_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__GENERALFBS_H_

#include "ucm/lib/fun/string.h"
#include "ucm/lib/cfg/fbs/flat_cfg.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/string_view.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class General general.h ucm/lib/cfg/model/general.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class General final
{
public:
    explicit General(const UCMSFlatBuffer::General& general) noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    General(General&&)      = default;
    General(const General&) = delete;

    General& operator=(General&&)      = delete;
    General& operator=(const General&) = delete;

    ~General() = default;

    lib::err::Error parse() const noexcept;

    /// @brief Retrieves the path to the scratch folder
    /// @return A string view representing the path to the scratch folder
    lib::fun::string_view scratch_folder() const noexcept;

    /// @brief Retrieves the path to the database folder
    /// @return A string view representing the path to the SWC DB folder
    lib::fun::string_view swc_db_folder() const noexcept;

#ifdef UCMS_CONTAINER_TAR_SUPPORT_ENABLED
    /// @brief Indicates whether the software package (SWP) format is tar or bin
    /// @return A boolean value: true if SWP format is tar, false otherwise
    bool swp_format() const noexcept;
#endif

    /// @brief Indicates whether the FC Crypto is enabled
    /// @return A boolean value: true if FC Crypto is enabled, false otherwise
    bool fc_crypto_enable() const noexcept;

    /// @brief Indicates whether the IPC Device is enabled
    /// @return A boolean value: true if IPC Device is enabled, false otherwise
    bool ipc_device_enable() const noexcept;

    /// @brief Indicates where is located the update manifest to be used for db initialization
    /// @return A string view representing the path to the initial update manifest folder
    lib::fun::string_view initial_update_manifest_folder() const noexcept;

    /// @brief Block size used for transfers
    /// @return A 32-bit unsigned integer value: The block size used for transfers
    uint32_t transfer_block_size() const noexcept;

    /// @brief For each transfer_persist_frequency blocks, persist progress
    /// @return A 64-bit unsigned integer value: The number of blocks.
    uint64_t transfer_persist_frequency() const noexcept;

    /// @brief Maximum number of transactions
    /// @return A 32-bit unsigned integer value: The maximum number of transactions
    uint32_t mem_maximum_number_of_transactions() const noexcept;

    /// @brief Gets the config of when to do WriteVerification
    /// @return An enum of WriteVerificationEnum
    UCMSFlatBuffer::WriteVerificationEnum write_verification() const noexcept;

    /// @brief Max. number of artefacts. Required to pre-allocate memory during initialization
    /// @return A 32-bit unsigned integer value: Max. number of artefacts
    uint32_t mem_maximum_number_of_artefacts() const noexcept;

    /// @brief Max. number of transactions. Each transaction represents an active or completed transfer of the SW Package. Required to pre-allocate memory during initialization
    /// @return A 32-bit unsigned integer value: Max. number of transactions
    uint32_t mem_maximum_size_of_update_manifest() const noexcept;

    /// @brief Number of retries for method UpdateRequest.prepareUpdate() in case of timeout
    /// @return A 32-bit unsigned integer value: Number of retries
    uint32_t tmo_prepare_update_maximum_number_of_retries() const noexcept;

    /// @brief Delay between retries for method UpdateRequest.prepareUpdate()
    /// @return A 32-bit unsigned integer value: Delay between retries
    uint32_t tmo_prepare_update_retry_interval_time() const noexcept;

    /// @brief Number of retries for method UpdateRequest.verifyUpdate() in case of timeout
    /// @return A 32-bit unsigned integer value: Number of retries
    uint32_t tmo_verify_update_maximum_number_of_retries() const noexcept;

    /// @brief Delay between retries for method UpdateRequest.verifyUpdate()
    /// @return A 32-bit unsigned integer value: Delay between retries
    uint32_t tmo_verify_update_retry_interval_time() const noexcept;

    /// @brief Number of retries for method UpdateRequest.prepareRollback() in case of timeout
    /// @return A 32-bit unsigned integer value: Number of retries
    uint32_t tmo_prepare_rollback_maximum_number_of_retries() const noexcept;

    /// @brief Delay between retries for method UpdateRequest.prepareRollback()
    /// @return A 32-bit unsigned integer value: Delay between retries
    uint32_t tmo_prepare_rollback_retry_interval_time() const noexcept;

    /// @brief ARA Instance Identifier for COM
    /// @return A string view representing string for InstanceIdentifier for COM
    lib::fun::string_view dep_update_management() const noexcept;

    /// @brief ARA Instance Identifier for STM
    /// @return A string view representing string for InstanceIdentifier for STM
    lib::fun::string_view dep_update_request() const noexcept;

    /// @brief UCMS processing mode
    /// @return An enum of APIProcessingModeEnum type.
    UCMSFlatBuffer::APIProcessingModeEnum api_processing_mode() const noexcept;

private:
    const UCMSFlatBuffer::General& general_;
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCM_AAP_LIBRARY__UCM_LIB_CFG__GENERALFBS_H_
