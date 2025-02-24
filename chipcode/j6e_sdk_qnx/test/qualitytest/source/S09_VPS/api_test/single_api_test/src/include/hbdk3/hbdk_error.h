//===----- hbdk_error.h - Error handling function ---*- C -*-===//
//
//                     The HBDK Compiler Infrastructure
//
// This file is subject to the terms and conditions defined in file
// 'LICENSE.txt', which is part of this source code package.
//
///===----------------------------------------------------------------------===
/// @file
/// Error handling related features\n
///===----------------------------------------------------------------------===

#ifndef HBDK_ERROR_H_
#define HBDK_ERROR_H_
#pragma once

#include "hbdk_config.h"

#ifdef __cplusplus
extern "C" {
#endif

enum enumhbrtError {

  /// The API call returned with no errors.
  hbrtSuccess = 0,

  /// The file path passed to the API is invalid.
  hbrtErrorCannotOpenFile,

  /// The API is trying to load a hbm to a memory chunk which is already occupied by another hbm.
  hbrtErrorHBMIdIsBusy,

  /// The number of loaded hbm has exceeded limit.
  hbrtErrorHBMSlotIsFull,

  /// The API is trying to load a hbm which is already loaded before.
  hbrtErrorHBMAlreadyLoaded,

  /// The API is trying to laod a hbm compiled for a different march.
  hbrtErrorHBMCCForDifferentMARCH,

  /// The crc32 checksum is not same as what is recorded in it.
  hbrtErrorHBMCRC32VerifyFail,

  /// The malloc api called inside a API returned null_ptr.
  hbrtErrorMemoryAllocationFail,

  /// The memory passed to a API is too small to contain data.
  hbrtErrorMemoryOverflow,

  /// A numeric overflow occurred inside the API
  hbrtErrorNumericOverflow,

  /// The core mask passed to a API is illegal.
  hbrtErrorIllegalCoreMask,

  /// The march passed to a API or decoded from hbm is illegal.
  hbrtErrorIllegalMARCH,

  /// The input hbm to the API is illegal.
  hbrtErrorIllegalHBM,

  /// The hbm handle passed to the API is illegal.
  hbrtErrorIllegalHBMHandle,

  /// The element type passed to the API or decoded from hbm is illegal.
  hbrtErrorIllegalElementType,

  /// The input source passed to the API or decoded from hbm is illegal.
  hbrtErrorIllegalInputSourceType,

  /// The region type passed to the API or decoded from hbm is illegal.
  hbrtErrorIllegalRegionType,

  /// The ri_id passed to the API or grabbed from handle is illegal.
  hbrtErrorIllegalRIID,

  /// The register value decoded from hbm or determined by runtime is illegal.
  hbrtErrorIllegalRegisterValue,

  /// The output region passed to the API or created by runtime is illegal.
  hbrtErrorIllegalOutputRegion,

  /// The intermediate region created by runtime is illegal.
  hbrtErrorIllegalIntermediateRegion,

  /// The heap region created by runtime is illegal.
  hbrtErrorIllegalHeapRegion,

  /// The RI configuration passed to the API or grabbed from handle is illegal.
  hbrtErrorIllegalRIConfig,

  /// The register type decoded from hbm is illegal.
  hbrtErrorIllegalRegisterType,

  /// The CPU operator parameters decoded from hbm is illegal.
  hbrtErrorIllegalCPUOperator,

  /// The layout passed to a API or grabbed from handle is illegal.
  hbrtErrorIllegalLayout,

  /// A illegal memory access occurred inside the API.
  hbrtErrorIllegalMemoryRead,

  /// Try to execute a model which can not be accessed by corresponding API.
  hbrtErrorIllegalModel,

  /// The hbm handle passed to the API is invalid.
  hbrtErrorInvalidHBMHandle,

  /// The input model handle passed to the API is invalid.
  hbrtErrorInvalidModelHandle,

  /// The feature handle passed to the API is invalid.
  hbrtErrorInvalidFeatureHandle,

  /// The model name passed to the API is invalid or the hbm does not contain a model with that name.
  hbrtErrorInvalidModelName,

  /// The input index passed to the API is invalid or exceeded the model input number.
  hbrtErrorInvalidInputIndex,

  /// The output index passed to the API is invalid or exceeded the model input number.
  hbrtErrorInvalidOutputIndex,

  /// The output number exceeds the max number
  hbrtErrorInvalidOutputNumber,

  /// The batch count decoded from hbm is invalid.
  hbrtErrorInvalidBatchCount,

  /// The segment index grabbed from ri or another structure is invalid.
  hbrtErrorInvalidSegmentIndex,

  /// The interrupt number passed to the API is invalid.
  hbrtErrorInvalidInterruptNum,

  /// The resizer parameters passed to the API is invalid.
  hbrtErrorInvalidResizerParam,

  /// The data work passed to the API is invalid.
  hbrtErrorInvalidDataWork,

  /// The address passed to the API or grabbed from other structures is invalid.
  hbrtErrorInvalidAddress,

  /// An error occurred during RLE decoding.
  hbrtErrorInvalidRle,

  /// The ROI passed to RoiAlign is invalid.
  hbrtErrorInvalidRoi,

  /// The memory pool is broken somewhere.
  hbrtErrorInvalidMemoryPool,

  /// The global config is unset or invalid.
  hbrtErrorInvalidConfig,

  /// The bpu_memcpy returned non-zero value inside the API.
  hbrtErrorBPUCPUMemcpyFail,

  /// The bpu_mem_alloc returned null_ptr inside the API.
  hbrtErrorBPUMemAllocFail,

  /// The bpu_cpumem_alloc returned null_ptr inside the API.
  hbrtErrorBPUCPUMemAllocFail,

  /// The ri id passed to the API is not bound with any model
  hbrtErrorRiIsNotInUse,

  /// The API is trying to start a ri with ri id which is not destroyed yet.
  hbrtErrorRiIsInUse,

  /// The memory to store function call is to small to contain generated function calls.
  hbrtErrorFunccallSlotNotEnough,

  /// The API is not implemented in current version yet.
  hbrtErrorFunctionNotImplemented,

  /// The version is incompatible
  hbrtErrorIncompatibleVersion,

  /// The license is not match
  hbrtErrorInvalidLicense,

  /// Access to empty data, (data to accessed is not in HBM)
  hbrtErrorAccessToEmptyData,

  /// The argument to API is invalid
  hbrtErrorOutputCrc32VerifyFail,

  /// The output data received is invalid
  hbrtErrorInvalidOutputData,

  /// The error code reserved for developer
  hbrtErrorForDeveloper,

  /// The simulator executor failed
  hbrtErrorSimExecutorFail,

  /// Invalid funccall
  hbrtErrorInvalidFunccall,

  /// Invalid instruction
  hbrtErrorInvalidInstruction,

  hbrtErrorInvalidField,

  /// dynamic load library failde
  hbrtErrorLibOpenFail,
};

typedef enum enumhbrtError hbrt_error_t;

/// Convert hbrt_error_t to readable string
static inline const char* hbrtGetErrorName(hbrt_error_t error) {
  switch (error) {
    case hbrtSuccess:
      return "hbrtSuccess";
    case hbrtErrorMemoryAllocationFail:
      return "hbrtErrorMemoryAllocationFail";
    case hbrtErrorCannotOpenFile:
      return "hbrtErrorCannotOpenFile";
    case hbrtErrorHBMAlreadyLoaded:
      return "hbrtErrorHBMAlreadyLoaded";
    case hbrtErrorIllegalCoreMask:
      return "hbrtErrorIllegalCoreMask";
    case hbrtErrorHBMIdIsBusy:
      return "hbrtErrorHBMIdIsBusy";
    case hbrtErrorHBMSlotIsFull:
      return "hbrtErrorHBMSlotIsFull";
    case hbrtErrorIllegalHBM:
      return "hbrtErrorIllegalHBM";
    case hbrtErrorHBMCRC32VerifyFail:
      return "hbrtErrorHBMCRC32VerifyFail";
    case hbrtErrorIllegalHBMHandle:
      return "hbrtErrorIllegalHBMHandle";
    case hbrtErrorBPUCPUMemcpyFail:
      return "hbrtErrorBPUCPUMemcpyFail";
    case hbrtErrorInvalidHBMHandle:
      return "hbrtErrorInvalidHBMHandle";
    case hbrtErrorInvalidModelHandle:
      return "hbrtErrorInvalidModelHandle";
    case hbrtErrorInvalidFeatureHandle:
      return "hbrtErrorInvalidFeatureHandle";
    case hbrtErrorInvalidModelName:
      return "hbrtErrorInvalidModelName";
    case hbrtErrorIllegalElementType:
      return "hbrtErrorIllegalElementType";
    case hbrtErrorIllegalInputSourceType:
      return "hbrtErrorIllegalInputSourceType";
    case hbrtErrorIllegalRegionType:
      return "hbrtErrorIllegalRegionType";
    case hbrtErrorIllegalRIID:
      return "hbrtErrorIllegalRIID";
    case hbrtErrorRiIsNotInUse:
      return "hbrtErrorRiIsNotInUse";
    case hbrtErrorRiIsInUse:
      return "hbrtErrorRiIsInUse";
    case hbrtErrorHBMCCForDifferentMARCH:
      return "hbrtErrorHBMCCForDifferentMARCH";
    case hbrtErrorBPUMemAllocFail:
      return "hbrtErrorBPUMemAllocFail";
    case hbrtErrorBPUCPUMemAllocFail:
      return "hbrtErrorBPUCPUMemAllocFail";
    case hbrtErrorInvalidInputIndex:
      return "hbrtErrorInvalidInputIndex";
    case hbrtErrorInvalidOutputIndex:
      return "hbrtErrorInvalidOutputIndex";
    case hbrtErrorInvalidOutputNumber:
      return "hbrtErrorInvalidOutputNumber";
    case hbrtErrorInvalidBatchCount:
      return "hbrtErrorInvalidBatchCount";
    case hbrtErrorIllegalRegisterValue:
      return "hbrtErrorIllegalRegisterValue";
    case hbrtErrorInvalidSegmentIndex:
      return "hbrtErrorInvalidSegmentIndex";
    case hbrtErrorFunccallSlotNotEnough:
      return "hbrtErrorFunccallSlotNotEnough";
    case hbrtErrorInvalidInterruptNum:
      return "hbrtErrorInvalidInterruptNum";
    case hbrtErrorInvalidResizerParam:
      return "hbrtErrorInvalidResizerParam";
    case hbrtErrorIllegalOutputRegion:
      return "hbrtErrorIllegalOutputRegion";
    case hbrtErrorIllegalIntermediateRegion:
      return "hbrtErrorIllegalIntermediateRegion";
    case hbrtErrorIllegalHeapRegion:
      return "hbrtErrorIllegalHeapRegion";
    case hbrtErrorIllegalRIConfig:
      return "hbrtErrorIllegalRIConfig";
    case hbrtErrorFunctionNotImplemented:
      return "hbrtErrorFunctionNotImplemented";
    case hbrtErrorInvalidDataWork:
      return "hbrtErrorInvalidDataWork";
    case hbrtErrorIllegalRegisterType:
      return "hbrtErrorIllegalRegisterType";
    case hbrtErrorIllegalCPUOperator:
      return "hbrtErrorIllegalCPUOperator";
    case hbrtErrorInvalidAddress:
      return "hbrtErrorInvalidAddress";
    case hbrtErrorInvalidRle:
      return "hbrtErrorInvalidRle";
    case hbrtErrorIllegalLayout:
      return "hbrtErrorIllegalLayout";
    case hbrtErrorMemoryOverflow:
      return "hbrtErrorMemoryOverflow";
    case hbrtErrorIllegalMARCH:
      return "hbrtErrorIllegalMARCH";
    case hbrtErrorIllegalMemoryRead:
      return "hbrtErrorIllegalMemoryRead";
    case hbrtErrorInvalidRoi:
      return "hbrtErrorInvalidRoi";
    case hbrtErrorNumericOverflow:
      return "hbrtErrorNumericOverflow";
    case hbrtErrorIllegalModel:
      return "hbrtErrorIllegalModel";
    case hbrtErrorInvalidMemoryPool:
      return "hbrtErrorInvalidMemoryPool";
    case hbrtErrorInvalidConfig:
      return "hbrtErrorInvalidConfig";
    case hbrtErrorIncompatibleVersion:
      return "hbrtErrorIncompatibleVersion";
    case hbrtErrorInvalidLicense:
      return "hbrtErrorInvalidLicense";
    case hbrtErrorAccessToEmptyData:
      return "hbrtErrorAccessToEmptyData";
    case hbrtErrorOutputCrc32VerifyFail:
      return "hbrtErrorOutputCrc32VerifyFail";
    case hbrtErrorInvalidOutputData:
      return "hbrtErrorInvalidOutputData";
    case hbrtErrorForDeveloper:
      return "hbrtErrorForDeveloper";
    case hbrtErrorSimExecutorFail:
      return "hbrtErrorSimExecutorFail";
    case hbrtErrorInvalidFunccall:
      return "hbrtErrorInvalidFunccall";
    case hbrtErrorInvalidInstruction:
      return "hbrtErrorInvalidInstruction";
    case hbrtErrorInvalidField:
      return "hbrtErrorInvalidField";
    case hbrtErrorLibOpenFail:
      return "hbrtErrorLibOpenFail";
    default:
      return "unregistered error code.";
  }
}

#ifdef __cplusplus
}
#endif

#endif  // HBDK_ERROR_H_
