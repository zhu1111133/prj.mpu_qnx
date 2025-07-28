

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020-2025. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  packagemanagement_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PackageManagement
 *
 */
#ifndef ARA_UCM_PACKAGEMANAGEMENT_H_INCLUDED
#define ARA_UCM_PACKAGEMANAGEMENT_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//------------------
#include <cstdint>
#include "ara/ucm/impl_type_bytevectortype.h"
#include "ara/ucm/impl_type_packagemanagementstatustype.h"
#include "ara/ucm/impl_type_transferidtype.h"
#include "ara/ucm/impl_type_ucmidentifiertype.h"
#include "ara/ucm/impl_type_gethistoryvectortype.h"
#include "ara/ucm/impl_type_swclusterinfovectortype.h"
#include "ara/ucm/impl_type_swdescvectortype.h"
#include "ara/ucm/impl_type_swpackageinfovectortype.h"

// Include directories for known error domains
#include "ara/ucm/ucmerror_error_domain.hpp"

namespace ara {
namespace ucm {

/**
 * Definition of output structures for methods.
 */
/** Output structure for Activate. **/
using OutputActivate = void;
/** Output structure for Cancel. **/
using OutputCancel = void;
/** Output structure for DeleteTransfer. **/
using OutputDeleteTransfer = void;
/** Output structure for Finish. **/
using OutputFinish = void;
/** Output structure for GetHistory. **/
using OutputGetHistory = struct OutputGetHistory {
	  ara::ucm::GetHistoryVectorType history{};
	};
/** Output structure for GetId. **/
using OutputGetId = struct OutputGetId {
	  ara::ucm::UCMIdentifierType id{};
	};
/** Output structure for GetSwClusterChangeInfo. **/
using OutputGetSwClusterChangeInfo = struct OutputGetSwClusterChangeInfo {
	  ara::ucm::SwClusterInfoVectorType SwInfo{};
	};
/** Output structure for GetSwClusterDescription. **/
using OutputGetSwClusterDescription = struct OutputGetSwClusterDescription {
	  ara::ucm::SwDescVectorType SwCluster{};
	};
/** Output structure for GetSwClusterInfo. **/
using OutputGetSwClusterInfo = struct OutputGetSwClusterInfo {
	  ara::ucm::SwClusterInfoVectorType SwInfo{};
	};
/** Output structure for GetSwPackages. **/
using OutputGetSwPackages = struct OutputGetSwPackages {
	  ara::ucm::SwPackageInfoVectorType Packages{};
	};
/** Output structure for GetSwProcessProgress. **/
using OutputGetSwProcessProgress = struct OutputGetSwProcessProgress {
	  uint8_t progress{};
	};
/** Output structure for ProcessSwPackage. **/
using OutputProcessSwPackage = void;
/** Output structure for RevertProcessedSwPackages. **/
using OutputRevertProcessedSwPackages = void;
/** Output structure for Rollback. **/
using OutputRollback = void;
/** Output structure for TransferData. **/
using OutputTransferData = void;
/** Output structure for TransferExit. **/
using OutputTransferExit = void;
/** Output structure for TransferStart. **/
using OutputTransferStart = struct OutputTransferStart {
	  ara::ucm::TransferIdType id{};
	  uint32_t BlockSize{};
	};

class PackageManagement
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("ara.ucm.PackageManagement")};
        return identifier;
    }
};

} // namespace ucm
} // namespace ara

#endif
