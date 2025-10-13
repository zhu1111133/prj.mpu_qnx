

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
 * \\file  swdl_interface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for Swdl_Interface
 *
 */
#ifndef SW_UPDATE_INTERFACES_SWDL_INTERFACE_H_INCLUDED
#define SW_UPDATE_INTERFACES_SWDL_INTERFACE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include <cstdint>
#include "impl_type_string.h"
#include "sw/update/interfaces/impl_type_vectoruint8type.h"


namespace sw {
namespace update {
namespace interfaces {

/**
 * Definition of output structures for methods.
 */
/** Output structure for ReadDataById. **/
using OutputReadDataById = struct OutputReadDataById {
	  sw::update::interfaces::VectorUint8Type data{};
	  uint8_t result{};
	};
/** Output structure for WriteDataById. **/
using OutputWriteDataById = struct OutputWriteDataById {
	  uint8_t result{};
	};
/** Output structure for RoutineControl. **/
using OutputRoutineControl = struct OutputRoutineControl {
	  sw::update::interfaces::VectorUint8Type data{};
	  uint8_t result{};
	};
/** Output structure for TransferDataRequest. **/
using OutputTransferDataRequest = struct OutputTransferDataRequest {
	  uint8_t result{};
	};
/** Output structure for TransferData. **/
using OutputTransferData = struct OutputTransferData {
	  sw::update::interfaces::VectorUint8Type outdata{};
	  uint8_t result{};
	};
/** Output structure for TransferExit. **/
using OutputTransferExit = struct OutputTransferExit {
	  sw::update::interfaces::VectorUint8Type outdata{};
	  uint8_t result{};
	};
/** Output structure for FileTransferUpload. **/
using OutputFileTransferUpload = struct OutputFileTransferUpload {
	  uint64_t fileSize{};
	  uint8_t result{};
	};
/** Output structure for FileTransferDelete. **/
using OutputFileTransferDelete = struct OutputFileTransferDelete {
	  uint8_t result{};
	};

class Swdl_Interface
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("sw.update.Interfaces.Swdl_Interface")};
        return identifier;
    }
};

} // namespace interfaces
} // namespace update
} // namespace sw

#endif
