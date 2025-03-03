// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------

#include "ara/per/key_value_storage.h"
#include "ara/core/core_error_domain.h"

int mock_psis_open_key_flag = 0;
int mock_psis_open_key_2_flag = 0;
int mock_psis_recovery_key_flag = 0;
int mock_psis_reset_key_flag = 0;
namespace ara
{
namespace per
{
/// @brief Opens a Key-Value Storage.
///
/// OpenKeyValueStorage will fail with kResourceBusy when the Key-Value Storage is currently being modified by a call
/// from another thread to UpdatePersistency, ResetPersistency, RecoverKeyValueStorage, or ResetKeyValueStorage.
///
/// Because multiple threads can access the same Key-Value Storage concurrently, the Key-Value Storage might not be
/// closed when the SharedHandle returned by this function goes out of scope. It will only be closed when all
/// SharedHandles that refer to the same Key-Value Storage went out of scope.
///
/// @traceid{SWS_PER_00052}@tracestatus{valid}
/// @uptrace{RS_PER_00003}
/// @uptrace{RS_PER_00010}
/// @uptrace{RS_AP_00119}
/// @uptrace{RS_AP_00120}
/// @uptrace{RS_AP_00121}
/// @uptrace{RS_AP_00127}
/// @uptrace{RS_AP_00128}
/// @uptrace{RS_AP_00129}
/// @uptrace{RS_AP_00132}
/// @uptrace{RS_AP_00144}
/// @threadsafety{re-entrant}
/// @param[in] kvs The shortName path of a PortPrototype typed by a PersistencyKeyValueStorageInterface.
/// @returns A Result containing a SharedHandle for the KeyValueStorage. In case of an error, it contains any of the
///          errors defined below, or a vendor specific error.
/// @error PerErrc::kStorageNotFound Returned if the passed InstanceSpecifier does not match any
///                                  PersistencyKeyValueStorageInterface configured for this Executable.
/// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
/// @error PerErrc::kIntegrityCorrupted Returned if stored data cannot be read because the structural integrity is
///                                     corrupted.
/// @error PerErrc::kValidationFailed Returned if the validity of stored data cannot be ensured.
/// @error PerErrc::kEncryptionFailed Returned if the decryption of stored data fails.
/// @error PerErrc::kResourceBusy Returned if UpdatePersistency or ResetPersistency is currently being executed, or if
///                               RecoverKeyValueStorage or ResetKeyValueStorage is currently being executed for the
///                               same Key-Value Storage.
/// @error PerErrc::kOutOfStorageSpace Returned if the available storage space is insufficient for the added/updated values.
/// @verbatim embed:rst:leading-slashes
/// .. uml:: ../../../../source/ara/per/docs/AraPer_OpenKeyValueStorage_AD.puml
/// @endverbatim
ara::core::Result<SharedHandle<KeyValueStorage>>
OpenKeyValueStorage(const ara::core::InstanceSpecifier& kvs) noexcept
{
    SharedHandle<KeyValueStorage> t = std::make_shared<KeyValueStorage>();

    bool res = false;

    if(mock_psis_open_key_flag == 0 )
    {
        res = true;
    }
    else if(mock_psis_open_key_flag == 1)
    {
        res = false;
        if(mock_psis_open_key_2_flag == 1)
        {
            res = true;
        }
        else
        {
            res = false;
        }
    }

    if(res)
    {
        return ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue(t);
    }
    else
    {
        return ara::core::Result<SharedHandle<KeyValueStorage>>::FromError(ara::core::CoreErrc::kInvalidArgument); 
    }
}

/// @brief Recovers a Key-ValueStorage.
///
/// RecoverKeyValueStorage allows to recover a Key-Value Storage when the redundancy checks fail.
///
/// It will fail with kResourceBusy when the Key-Value Storage is currently open, or when it is modified by a call from
/// another thread to UpdatePersistency, ResetPersistency, RecoverKeyValueStorage, or ResetKeyValueStorage.
///
/// This method does a best-effort recovery of all key-value pairs. After recovery, keys might show outdated or initial
/// value, or might be lost.
///
/// @traceid{SWS_PER_00333}@tracestatus{valid}
/// @uptrace{RS_PER_00003}
/// @uptrace{RS_PER_00009}
/// @uptrace{RS_PER_00010}
/// @uptrace{RS_AP_00119}
/// @uptrace{RS_AP_00120}
/// @uptrace{RS_AP_00121}
/// @uptrace{RS_AP_00127}
/// @uptrace{RS_AP_00128}
/// @uptrace{RS_AP_00129}
/// @uptrace{RS_AP_00132}
/// @threadsafety{re-entrant}
/// @param[in] kvs The shortName path of a PortPrototype typed by a PersistencyKeyValueStorageInterface.
/// @returns A Result of void. In case of an error, it contains any of the errors defined below, or a vendor specific
///          error.
/// @error PerErrc::kStorageNotFound Returned if the passed InstanceSpecifier does not match any
///                                  PersistencyKeyValueStorageInterface configured for this Executable.
/// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
/// @error PerErrc::kEncryptionFailed Returned if the encryption of stored data fails.
/// @error PerErrc::kResourceBusy Returned if UpdatePersistency or ResetPersistency is currently being executed, or if
///                               ResetKeyValueStorage is currently being executed for the same Key-Value Storage, or a
///                               SharedHandle of the same Key-Value Storage is currently in use.
/// @error PerErrc::kOutOfStorageSpace Returned if the available storage space is insufficient for the added/updated
///                                    values.
ara::core::Result<void>
RecoverKeyValueStorage(const ara::core::InstanceSpecifier& kvs) noexcept
{
    if(mock_psis_recovery_key_flag == 1)
    {
        mock_psis_open_key_2_flag = 1;
        return ara::core::Result<void>::FromError(ara::core::CoreErrc::kInvalidArgument);;
    }
    mock_psis_open_key_2_flag = 0;
    return ara::core::Result<void>();
}

/// @brief Resets a Key-Value Storage to the initial state.
///
/// ResetKeyValueStorage allows to reset a Key-Value Storage to the initial state, containing only key-value pairs which
/// were deployed from the manifest, with their initial values. Afterwards, the Key-Value Storage will appear as if it
/// was newly installed from the current manifest.
///
/// It will fail with kResourceBusy when the Key-Value Storage is currently open, or when it is modified by a call from
/// another thread to UpdatePersistency, ResetPersistency, RecoverKeyValueStorage, or ResetKeyValueStorage.
///
/// @traceid{SWS_PER_00334}@tracestatus{valid}
/// @uptrace{RS_PER_00003}
/// @uptrace{RS_PER_00009}
/// @uptrace{RS_PER_00010}
/// @uptrace{RS_AP_00119}
/// @uptrace{RS_AP_00120}
/// @uptrace{RS_AP_00121}
/// @uptrace{RS_AP_00127}
/// @uptrace{RS_AP_00128}
/// @uptrace{RS_AP_00129}
/// @uptrace{RS_AP_00132}
/// @threadsafety{re-entrant}
/// @param[in] kvs The shortName path of a PortPrototype typed by a PersistencyKeyValueStorageInterface.
/// @returns A Result of void. In case of an error, it contains any of the errors defined below, or a vendor specific
///          error.
/// @error PerErrc::kStorageNotFound Returned if the passed InstanceSpecifier does not match any
///                                  PersistencyKeyValueStorageInterface configured for this Executable.
/// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
/// @error PerErrc::kEncryptionFailed Returned if the encryption of stored data fails.
/// @error PerErrc::kResourceBusy Returned if UpdatePersistency or ResetPersistency is currently being executed, or if
///                               RecoverKeyValueStorage is currently being executed for the same Key-Value Storage, or
///                               a SharedHandle of the same Key-Value Storage is currently in use.
/// @error PerErrc::kOutOfStorageSpace Returned if the available storage space is insufficient for the added/updated
///                                    values.
/// @verbatim embed:rst:leading-slashes
/// .. uml:: ../../../../source/ara/per/docs/AraPer_ResetKeyValueStorage_AD.puml
/// @endverbatim
ara::core::Result<void>
ResetKeyValueStorage(const ara::core::InstanceSpecifier& kvs) noexcept
{
    if(mock_psis_reset_key_flag == 1)
    {
        std::cout << "ResetKeyValueStorage return false " <<std::endl;
        return ara::core::Result<void>::FromError(ara::core::CoreErrc::kInvalidArgument);
    }
    std::cout << "ResetKeyValueStorage return true " <<std::endl;
    return ara::core::Result<void>::FromValue();
}

/// @brief Returns the space in bytes currently occupied by a Key-Value Storage.
///
/// The returned size includes all meta data and the space used for redundancy and backups.
///
/// The returned size is only accurate if no other operation on the Key-Value Storage takes place at the same time.
///
/// @traceid{SWS_PER_00405}@tracestatus{valid}
/// @uptrace{RS_PER_00017}
/// @uptrace{RS_AP_00119}
/// @uptrace{RS_AP_00120}
/// @uptrace{RS_AP_00121}
/// @uptrace{RS_AP_00127}
/// @uptrace{RS_AP_00128}
/// @uptrace{RS_AP_00129}
/// @uptrace{RS_AP_00132}
/// @threadsafety{re-entrant}
/// @param[in] kvs The shortName path of a PortPrototype typed by a PersistencyKeyValueStorageInterface.
/// @returns A Result containing the occupied space in bytes. In case of an error, it contains any of the errors defined
///          below, or a vendor specific error.
/// @error PerErrc::kStorageNotFound Returned if the passed InstanceSpecifier does not match any
///                                  PersistencyKeyValueStorageInterface configured for this Executable.
/// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
// ara::core::Result<std::uint64_t>
// GetCurrentKeyValueStorageSize(const ara::core::InstanceSpecifier& kvs) noexcept;

}  // namespace per
}  // namespace ara
