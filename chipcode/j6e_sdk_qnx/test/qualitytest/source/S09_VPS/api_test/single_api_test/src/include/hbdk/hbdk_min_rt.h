//
// Created by lijun on 11/29/21.
//

#ifndef HBDK3_PUBLIC_INCLUDE_HBDK_MIN_RT_H_
#define HBDK3_PUBLIC_INCLUDE_HBDK_MIN_RT_H_

#include "hbdk_config.h"
#include "hbdk_error.h"
#include "hbdk_hbrt.h"
#include "hbdk_layout.h"
#include "hbdk_march.h"

#ifdef __cplusplus
#include <cstddef>
#include <cstdio>
#else
#include <stddef.h>
#include <stdio.h>
#endif  // __cplusplus

#ifndef bpu_addr_t
#define bpu_addr_t uint64_t
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*
 * HBM info query API
 */
HBDK_PUBLIC extern hbrt_error_t hbrtMSGetModelNumberInHBM(uint32_t* model_number, const void* hbm_vaddr);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetModelNameInHBM(const char** model_names, const void* hbm_vaddr,
                                                        uint32_t model_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetVersion(hbrt_version_info_t* version);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetHbmHbrtVersion(hbrt_version_info_t* version, const void* hbm_vaddr);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetHbmTag(const char** tag, const void* hbm_vaddr);

/*
 * Model info query API
 */
HBDK_PUBLIC extern hbrt_error_t hbrtMSGetModelHbrtVersion(hbrt_version_info_t* version, const void* hbm_vaddr,
                                                          const char* model_name);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetModelDescription(const char** description, const void* hbm_vaddr,
                                                          const char* model_name);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetInputFeatureNumber(uint32_t* input_number, const void* hbm_vaddr,
                                                            const char* model_name);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetOutputFeatureNumber(uint32_t* output_number, const void* hbm_vaddr,
                                                             const char* model_name);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetModelHeapMemoryByteSize(uint32_t* size, const void* hbm_vaddr,
                                                                 const char* model_name);

/*
 * Input/output feature info query API
 */
#define HBRT_FEATURE_TYPE_INPUT (0x01)
#define HBRT_FEATURE_TYPE_OUTPUT (0x02)
HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureName(const char** name, const void* hbm_vaddr, const char* model_name,
                                                     int32_t feature_type, uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureOperatorType(hbrt_output_operator_type_t* type, const void* hbm_vaddr,
                                                             const char* model_name, int32_t feature_type,
                                                             uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureDescription(const char** desc, const void* hbm_vaddr,
                                                            const char* model_name, int32_t feature_type,
                                                            uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureAlignedDimension(hbrt_dimension_t* dim, const void* hbm_vaddr,
                                                                 const char* model_name, int32_t feature_type,
                                                                 uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureValidDimension(hbrt_dimension_t* dim, const void* hbm_vaddr,
                                                               const char* model_name, int32_t feature_type,
                                                               uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureAlignedTotalByteSize(uint32_t* size, const void* hbm_vaddr,
                                                                     const char* model_name, int32_t feature_type,
                                                                     uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureShiftValues(const uint8_t** shift, const void* hbm_vaddr,
                                                            const char* model_name, int32_t feature_type,
                                                            uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureScaleValues(const float** scale, const void* hbm_vaddr,
                                                            const char* model_name, int32_t feature_type,
                                                            uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureQuantiType(hbrt_feature_quanti_type_t* type, const void* hbm_vaddr,
                                                           const char* model_name, int32_t feature_type,
                                                           uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureElementType(hbrt_element_type_t* element_type, const void* hbm_vaddr,
                                                            const char* model_name, int32_t feature_type,
                                                            uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetFeatureLayoutType(hbrt_layout_type_t* layout, const void* hbm_vaddr,
                                                           const char* model_name, int32_t feature_type,
                                                           uint32_t feature_index);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetInputFeatureSource(hbrt_input_source_t* input_source, const void* hbm_vaddr,
                                                            const char* model_name, int32_t feature_type,
                                                            uint32_t feature_index);

/*
 * BPU functioncall generation API
 */

HBDK_PUBLIC extern hbrt_error_t hbrtMSGetModelFunctioncallNum(uint32_t* fc_num, const void* hbm_vaddr,
                                                              const char* model_name);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGenBpuContextDumpFunccall(void* fc_buffer, uint32_t interrupt_number,
                                                                bpu_addr_t bpu_context_paddr,
                                                                uint32_t bpu_context_available_size,
                                                                hbrt_march_t march);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGenBpuContextRestoreFunccall(void* fc_buffer, uint32_t interrupt_number,
                                                                   bpu_addr_t bpu_context_paddr,
                                                                   uint32_t bpu_context_available_size,
                                                                   hbrt_march_t march);

HBDK_PUBLIC extern hbrt_error_t hbrtMSGenModelFunctioncall(
    void* fc_buffer, const void* hbm_vaddr, bpu_addr_t hbm_phy_addr, const char* model_name,
    const hbrt_ri_input_info_t** model_input_infos, const uint32_t* model_input_batch_size, uint32_t input_number,
    const bpu_addr_t* model_output_paddrs, const uint32_t* model_output_size, uint32_t output_number,
    bpu_addr_t core0_heap_paddr, uint32_t core0_heap_size, bpu_addr_t core1_heap_paddr, uint32_t core1_heap_size,
    uint32_t interrupt_number);

#ifdef __cplusplus
}
#endif

#endif  // HBDK3_PUBLIC_INCLUDE_HBDK_MIN_RT_H_
