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

#include "ara/per/file_storage.h"

int mock_file_psis_flag = 0;
namespace ara
{
namespace per
{

/// @brief Opens a File Storage.
///
/// OpenFileStorage will fail with kResourceBusy when the File Storage is currently being modified by a call from
/// another thread to UpdatePersistency, ResetPersistency, RecoverAllFiles, or ResetAllFiles.
///
/// Because multiple threads can access the same File Storage concurrently, the File Storage might not be closed when
/// the SharedHandle returned by this function goes out of scope. It will only be closed when all SharedHandles that
/// refer to the same File Storage went out of scope.
///
/// @traceid{SWS_PER_00116}@tracestatus{valid}
/// @uptrace{RS_PER_00001}
/// @uptrace{RS_PER_00004}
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
/// @param[in] fs The shortName path of a PortPrototype typed by a PersistencyFileStorageInterface.
/// @returns A Result containing a SharedHandle for the File Storage. In case of an error, it contains any of the errors
///          defined below, or a vendor specific error.
/// @error PerErrc::kStorageNotFound Returned if the passed InstanceSpecifier does not match any
///                                  PersistencyFileStorageInterface configured for this Executable.
/// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
/// @error PerErrc::kIntegrityCorrupted Returned if stored data cannot be read because the structural integrity is
///                                     corrupted.
/// @error PerErrc::kValidationFailed Returned if the validity of stored data cannot be ensured.
/// @error PerErrc::kEncryptionFailed Returned if the decryption of stored data fails.
/// @error PerErrc::kResourceBusy Returned if UpdatePersistency or ResetPersistency is currently being executed, or if
///                               RecoverAllFiles or ResetAllFiles is currently being executed for the same File
///                               Storage.
/// @error PerErrc::kOutOfStorageSpace Returned if the available storage space is insufficient for the added/updated
///                                    files.
/// @verbatim embed:rst:leading-slashes
/// .. uml:: ../../../../source/ara/per/docs/AraPer_OpenFileStorage_AD.puml
/// @endverbatim
ara::core::Result<SharedHandle<FileStorage>>
OpenFileStorage(const ara::core::InstanceSpecifier& fs) noexcept
{
    if (mock_file_psis_flag == 1)
    {
        return ara::core::Result<SharedHandle<FileStorage>>::FromError(ara::core::MakeErrorCode(
                                            static_cast<ara::core::optional_errc>(1U), 0));
    }

    SharedHandle<FileStorage> t(new FileStorage());
    return t;
}

}  // namespace per
}  // namespace ara
