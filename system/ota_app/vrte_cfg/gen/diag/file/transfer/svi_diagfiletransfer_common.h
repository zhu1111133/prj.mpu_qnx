

/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved. 
* The reproduction, distribution and utilization of this document as well as the communication of its contents to 
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages. 
* All rights reserved in the event of the grant of a patent, utility model or design. 
* 
**********************************************************************************************************************
*/
/**
 * \\file  svi_diagfiletransfer_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Svi_DiagFileTransfer
 *
 */
#ifndef DIAG_FILE_TRANSFER_SVI_DIAGFILETRANSFER_H_INCLUDED
#define DIAG_FILE_TRANSFER_SVI_DIAGFILETRANSFER_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_string.h"
#include "diag/file/transfer/impl_type_vectoruint8type.h"


namespace diag {
namespace file {
namespace transfer {

/**
 * Definition of output structures for methods.
 */
/** Output structure for FileTransferUpload. **/
using OutputFileTransferUpload = struct OutputFileTransferUpload {
	  uint64_t fileSize{};
	  uint8_t result{};
	};
/** Output structure for FileTransferDelete. **/
using OutputFileTransferDelete = struct OutputFileTransferDelete {
	  uint8_t result{};
	};
/** Output structure for FileTransferData. **/
using OutputFileTransferData = struct OutputFileTransferData {
	  diag::file::transfer::VectorUint8Type transfer_data{};
	  uint8_t result{};
	};
/** Output structure for FileTransferExit. **/
using OutputFileTransferExit = struct OutputFileTransferExit {
	  uint8_t result{};
	};

class Svi_DiagFileTransfer
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("diag.file.transfer.Svi_DiagFileTransfer")};
        return identifier;
    }
};

} // namespace transfer
} // namespace file
} // namespace diag

#endif
