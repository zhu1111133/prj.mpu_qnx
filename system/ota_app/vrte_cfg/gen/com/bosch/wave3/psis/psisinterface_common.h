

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
 * \\file  psisinterface_common.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator 
 * 
 * \\brief  Function block model for PsisInterface
 *
 */
#ifndef COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_H_INCLUDED
#define COM_BOSCH_WAVE3_PSIS_PSISINTERFACE_H_INCLUDED

#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils/HashFnv1a.hpp"
//#include "ara/com/exceptions.hpp"
//------------------
#include "impl_type_string.h"
#include "impl_type_psisresettype.h"
#include "impl_type_psisresult.h"
#include "impl_type_psisfilecommonreq.h"
#include "impl_type_psisfilereadreq.h"
#include "impl_type_psisfilewritebinaryreq.h"
#include "impl_type_psisfilewritetextreq.h"
#include "impl_type_psiskeyreadreq.h"
#include "impl_type_psiskeyresetreq.h"
#include "impl_type_psisfilecommonres.h"
#include "impl_type_psisfilegetpositionres.h"
#include "impl_type_psisfilegetsizeres.h"
#include "impl_type_psisfileopenreq.h"
#include "impl_type_psisfilereadbinaryres.h"
#include "impl_type_psisfilereadtextres.h"
#include "impl_type_psisfilewriteres.h"
#include "impl_type_psiskeywriteres.h"
#include "impl_type_psiskeyreadres.h"
#include "impl_type_psiskeyresetres.h"
#include "impl_type_psiskeywritereq.h"
#include "impl_type_psiskeyupdate.h"


namespace com {
namespace bosch {
namespace wave3 {
namespace psis {

/**
 * Definition of output structures for methods.
 */
/** Output structure for PsisWriteKey. **/
using OutputPsisWriteKey = struct OutputPsisWriteKey {
	  PsisKeyWriteRes result{};
	};
/** Output structure for PsisReadKey. **/
using OutputPsisReadKey = struct OutputPsisReadKey {
	  PsisKeyReadRes result{};
	};
/** Output structure for PsisResetKey. **/
using OutputPsisResetKey = struct OutputPsisResetKey {
	  PsisKeyResetRes result{};
	};
/** Output structure for PsisResetModule. **/
using OutputPsisResetModule = struct OutputPsisResetModule {
	  PsisResult result{};
	};
/** Output structure for PsisResetLevel. **/
using OutputPsisResetLevel = struct OutputPsisResetLevel {
	  PsisResult result{};
	};
/** Output structure for PsisProgKey. **/
using OutputPsisProgKey = struct OutputPsisProgKey {
	  PsisKeyWriteRes result{};
	};
/** Output structure for PsisOpenFile. **/
using OutputPsisOpenFile = struct OutputPsisOpenFile {
	  PsisFileCommonRes result{};
	};
/** Output structure for PsisDeleteFile. **/
using OutputPsisDeleteFile = struct OutputPsisDeleteFile {
	  PsisFileCommonRes result{};
	};
/** Output structure for PsisResetFile. **/
using OutputPsisResetFile = struct OutputPsisResetFile {
	  PsisFileCommonRes result{};
	};
/** Output structure for PsisFileExists. **/
using OutputPsisFileExists = struct OutputPsisFileExists {
	  PsisFileCommonRes result{};
	};
/** Output structure for PsisGetFilePosition. **/
using OutputPsisGetFilePosition = struct OutputPsisGetFilePosition {
	  PsisFileGetPositionRes result{};
	};
/** Output structure for PsisGetFileSize. **/
using OutputPsisGetFileSize = struct OutputPsisGetFileSize {
	  PsisFileGetSizeRes result{};
	};
/** Output structure for PsisFileWriteText. **/
using OutputPsisFileWriteText = struct OutputPsisFileWriteText {
	  PsisFileWriteRes result{};
	};
/** Output structure for PsisFileReadText. **/
using OutputPsisFileReadText = struct OutputPsisFileReadText {
	  PsisFileReadTextRes result{};
	};
/** Output structure for PsisFileWriteBinary. **/
using OutputPsisFileWriteBinary = struct OutputPsisFileWriteBinary {
	  PsisFileWriteRes result{};
	};
/** Output structure for PsisFileReadBinary. **/
using OutputPsisFileReadBinary = struct OutputPsisFileReadBinary {
	  PsisFileReadBinaryRes result{};
	};
/** Output structure for PsisFileSync. **/
using OutputPsisFileSync = struct OutputPsisFileSync {
	  PsisFileCommonRes result{};
	};

class PsisInterface
{
public:
    static uint64_t GetServiceIdentifier()
    {
        uint64_t identifier{::com::utils::HashFnv1a64("com.bosch.wave3.psis.PsisInterface")};
        return identifier;
    }
};

} // namespace psis
} // namespace wave3
} // namespace bosch
} // namespace com

#endif
