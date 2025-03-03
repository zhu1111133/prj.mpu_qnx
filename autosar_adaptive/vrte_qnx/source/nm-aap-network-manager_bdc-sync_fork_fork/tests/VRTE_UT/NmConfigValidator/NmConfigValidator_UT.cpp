
#include <gtest/gtest.h>

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

#define private public
#include <NmConfigValidator.h>
#undef private

#include "jsonPathString.h"

using namespace ::testing;

using namespace nm;
/// @defgroup NmConfigValidator_UT_Tests CNmConfigValidator tests.
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: NmConfigValidator_UT
///     :id: TS_UT_NmConfigValidator
///     :status: accepted
///     :tests: SC_NM_NETWORK_MANAGEMENT
///     :tags: test_req_based, test_boundary, test_equi_class
///
///         **Test Design**
///             Testing that member functions of CNmConfigValidator class work correctly.
///
///         **bool CNmConfigValidator::checkCbvPosition(const int32_t f_value) const**
///
///         ============ =============================== ======================================== ================= ==========================================
///         Pattern No.   test case                      test pattern                             expected           test name
///         ============ =============================== ======================================== ================= ==========================================
///         1            boundary values                 f_value = -1                             FALSE
///         2                                            f_value =  0                             TRUE              checkValidation_int32_nmCbvPosition
///         3                                            f_value =  1                             TRUE              checkValidation_int32_nmCbvPosition
///         4                                            f_value =  0x7FFFFFFE                    FALSE
///         5                                            f_value =  0x7FFFFFFF                    TRUE              checkValidation_int32_nmCbvPosition
///         6                                            f_value =  2                             FALSE             checkValidation_int32_nmCbvPosition
///         ============ =============================== ======================================== ================= ==========================================
///
///         **bool CNmConfigValidator::checkNidPosition(const int32_t f_value) const**
///
///         ============= =============================== ======================================== ================= ===========================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= ===========================================
///         1             boundary values                 f_value = -1                             FALSE
///         2                                             f_value =  0                             TRUE              checkValidation_int32_nmNidPosition
///         3                                             f_value =  1                             TRUE              checkValidation_int32_nmNidPosition
///         4                                             f_value =  0x7FFFFFFE                    FALSE
///         5                                             f_value =  0x7FFFFFFF                    TRUE              checkValidation_int32_nmNidPosition
///         6             equivalence class partitioning  f_value =  3                             FALSE             checkValidation_int32_nmNidPosition
///         ============= =============================== ======================================== ================= ===========================================
///
///         **bool CNmConfigValidator::checkNmUserDataLength(const int32_t f_value) const**
///
///         ============= =============================== ======================================== ================= ===========================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= ===========================================
///         1             boundary values                 f_value = -1                             FALSE
///         2                                             f_value =  0                             TRUE              checkValidation_int32_nmUserDataLength
///         3                                             f_value =  1                             FALSE             checkValidation_int32_nmUserDataLength
///         ============= =============================== ======================================== ================= ===========================================
///
///         **bool CNmConfigValidator::checkNmNodeId(const int32_t f_value) const**
///
///         ============= =============================== ======================================== ================= ===========================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= ===========================================
///         1             boundary values                 f_value = -1                             FALSE             checkValidation_int32_nmNodeId
///         2                                             f_value =  0                             TRUE              checkValidation_int32_nmNodeId
///         3                                             f_value =  255                           TRUE
///         4                                             f_value =  256                           TRUE
///         5             equivalence class partitioning  f_value =  1                             TRUE
///         6                                             f_value =  512                           TRUE
///         ============= =============================== ======================================== ================= ===========================================
///
///         **bool CNmConfigValidator::checkServiceInstanceId(const uint32_t) const**
///
///         ============= =============================== =================================================================================== ================= =================================================
///         Pattern No.   test case                       test pattern                                                                        expected          test name
///         ============= =============================== =================================================================================== ================= =================================================
///         1             boundary values                 f_value =  0                                                                        TRUE              checkValidation_uint32_serviceInstanceId
///         2                                             f_value =  1                                                                        TRUE
///         3                                             f_value =  4294967295(UINT_MAX)                                                     ---               ---
///         4                                             f_value =  4294967296(UINT_MAX + 1) (Cannot be tested because it is over max value) ---               ---
///         5             equivalence class partitioning  f_value = -1 (Cannot be tested because it is an unsigned type)                      ---               ---
///         6                                             f_value =  100                                                                      TRUE
///         ============= =============================== =================================================================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkUdpPort(const uint32_t f_value) const**
///
///         ============= =============================== ======================================== ================= ========================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= ========================================
///         1             boundary values                 f_value =  65535                         TRUE              checkValidation_uint32_udpPort
///         2                                             f_value =  65536                         FALSE             checkValidation_uint32_udpPort
///         3             equivalence class partitioning  f_value =  0                             TRUE              checkValidation_uint32_udpPort
///         4                                             f_value =  32000                         TRUE
///         5                                             f_value =  100000                        FALSE
///         ============= =============================== ======================================== ================= ========================================
///
///         **bool CNmConfigValidator::checkNmImmediateNmTransmissions(const uint32_t) const**
///
///         ============= =============================== =================================================================================== ================= =================================================
///         Pattern No.   test case                       test pattern                                                                        expected          test name
///         ============= =============================== =================================================================================== ================= =================================================
///         1             boundary values                 f_value =  0                                                                        TRUE
///         2                                             f_value =  1                                                                        TRUE              checkValidation_uint32_nmImmediateNmTransmissions
///         3                                             f_value =  4294967295(UINT_MAX)                                                     ---               ---
///         4                                             f_value =  4294967296(UINT_MAX + 1) (Cannot be tested because it is over max value) ---               ---
///         5             equivalence class partitioning  f_value = -1 (Cannot be tested because it is an unsigned type)                      ---               ---
///         6                                             f_value =  100                                                                      TRUE
///         ============= =============================== =================================================================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkNmUserDataOffset(const uint32_t f_value) const**
///
///         ============= =============================== ============================================================== ================= ========================================
///         Pattern No.   test case                       test pattern                                                   expected          test name
///         ============= =============================== ============================================================== ================= ========================================
///         1             boundary values                 f_value =  0                                                   TRUE              checkValidation_uint32_nmUserDataOffset
///         2                                             f_value = -1 (Cannot be tested because it is an unsigned type) ---               ---
///         3                                             f_value =  1                                                   FALSE             checkValidation_uint32_nmUserDataOffset
///         ============= =============================== ============================================================== ================= ========================================
///
///         **bool CNmConfigValidator::checkPncVectorLength(const uint32_t f_value) const**
///
///         ============= =============================== ============================================================== ================= =======================================
///         Pattern No.   test case                       test pattern                                                   expected          test name
///         ============= =============================== ============================================================== ================= =======================================
///         1             boundary values                 f_value =  0                                                   FALSE
///         2                                             f_value =  1                                                   TRUE              checkValidation_uint32_pncVectorLength
///         3                                             f_value =  63                                                  TRUE              checkValidation_uint32_pncVectorLength
///         4                                             f_value =  64                                                  TRUE              checkValidation_uint32_pncVectorLength
///         5             equivalence class partitioning  f_value =  32                                                  TRUE
///         6                                             f_value =  128                                                 FALSE
///         7                                             f_value = -1 (Cannot be tested because it is an unsigned type) ---               ---
///         ============= =============================== ============================================================== ================= =======================================
///
///         **bool CNmConfigValidator::checkPncVectorOffset(const uint32_t f_value) const**
///
///         ============= =============================== ============================================================== ================= =================================================
///         Pattern No.   test case                       test pattern                                                   expected          test name
///         ============= =============================== ============================================================== ================= =================================================
///         1             boundary values                 f_value =  0                                                   FALSE
///         2                                             f_value =  1                                                   TRUE              checkValidation_uint32_pncVectorOffset
///         3                                             f_value =  63                                                  TRUE              checkValidation_uint32_pncVectorOffset
///         4                                             f_value =  64                                                  TRUE              checkValidation_uint32_pncVectorOffset
///         5             equivalence class partitioning  f_value =  32                                                  TRUE
///         6                                             f_value =  128                                                 FALSE
///         7                                             f_value = -1 (Cannot be tested because it is an unsigned type) ---               ---
///         ============= =============================== ============================================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkPncIdentifier(const uint32_t f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value =  7                             FALSE             checkValidation_uint32_pncIdentifier
///         2                                             f_value =  8                             TRUE              checkValidation_uint32_pncIdentifier
///         3                                             f_value =  511                           TRUE              checkValidation_uint32_pncIdentifier
///         4                                             f_value =  512                           FALSE             checkValidation_uint32_pncIdentifier
///         5             equivalence class partitioning  f_value =  1                             FALSE
///         6                                             f_value =  256                           TRUE
///         7                                             f_value =  1024                          FALSE
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkPncPrepareSleepTimer(const double f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value = -0.1                           FALSE
///         2                                             f_value =  0                             TRUE
///         3             equivalence class partitioning  f_value = -1.0                           FALSE             checkValidation_double_pncPrepareSleepTimer
///         4                                             f_value =  1.0                           TRUE              checkValidation_double_pncPrepareSleepTimer
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkPnResetTimer(const double f_value) const**
///
///         ============= =============================== ======================================== ================= ========================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= ========================================
///         1             boundary values                 f_value =  0                             FALSE             checkValidation_double_pnResetTimer
///         2                                             f_value =  0.1                           TRUE
///         3             equivalence class partitioning  f_value = -1.0                           FALSE
///         4                                             f_value =  1.0                           TRUE              checkValidation_double_pnResetTimer
///         ============= =============================== ======================================== ================= ========================================
///
///         **bool CNmConfigValidator::checkNmImmediateNmCycleTime(const double f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value = -0.1                           FALSE             checkValidation_double_nmImmediateNmCycleTime
///         2                                             f_value =  0                             TRUE
///         3             equivalence class partitioning  f_value = -1.0                           FALSE
///         4                                             f_value =  1.0                           TRUE              checkValidation_double_nmImmediateNmCycleTime
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkNmMsgCycleTime(const double f_value) const**
///
///         ============= =============================== ======================================== ================= =========================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =========================================
///         1             boundary values                 f_value =  0                             FALSE             checkValidation_double_nmMsgCycleTime
///         2                                             f_value =  0.1                           TRUE
///         3             equivalence class partitioning  f_value = -1.0                           FALSE
///         4                                             f_value =  1.0                           TRUE              checkValidation_double_nmMsgCycleTime
///         ============= =============================== ======================================== ================= =========================================
///
///         **bool CNmConfigValidator::checkNmNetworkTimeout(const double f_value) const**
///
///         ============= =============================== ======================================== ================= ===========================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= ===========================================
///         1             boundary values                 f_value =  0                             FALSE             checkValidation_double_nmNetworkTimeout
///         2                                             f_value =  0.1                           TRUE
///         3             equivalence class partitioning  f_value = -1.0                           FALSE
///         4                                             f_value =  1.0                           TRUE              checkValidation_double_nmNetworkTimeout
///         ============= =============================== ======================================== ================= ===========================================
///
///         **bool CNmConfigValidator::checkNmRepeatMessageTime(const double f_value) const**
///
///         ============= =============================== ======================================== ================= ==============================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= ==============================================
///         1             boundary values                 f_value =  0                             FALSE             checkValidation_double_nmRepeatMessageTime
///         2                                             f_value =  0.1                           TRUE
///         3             equivalence class partitioning  f_value = -1.0                           FALSE
///         4                                             f_value =  1.0                           TRUE              checkValidation_double_nmRepeatMessageTime
///         ============= =============================== ======================================== ================= ==============================================
///
///         **bool CNmConfigValidator::checkNmWaitBusSleepTime(const double f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value = -0.1                           FALSE
///         2                                             f_value =  0                             TRUE
///         3             equivalence class partitioning  f_value = -1.0                           FALSE             checkValidation_double_nmWaitBusSleepTime
///         4                                             f_value =  1.0                           TRUE              checkValidation_double_nmWaitBusSleepTime
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkNmMsgCycleOffset(const double f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value = -1.0                           FALSE
///         2                                             f_value =  0                             TRUE              checkValidation_double_nmMsgCycleOffset
///         3                                             f_value =  1.0                           FALSE             checkValidation_double_nmMsgCycleOffset
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkPnIdent(const ara::core::String& f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value =  ""                            FALSE             checkValidation_stringFail
///         2                                             f_value =  "a"                           TRUE              checkValidation_string
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkPncMappingIdent(const ara::core::String& f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value =  ""                            FALSE
///         2                                             f_value =  "a"                           TRUE              checkValidation_string
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkVlanIpv4Addr(const ara::core::String& f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value =  "0.0.0.0"                     TRUE              checkValidation_string
///         2                                             f_value =  "223.255.255.255"             TRUE              checkValidation_string
///         3                                             f_value =  "224.0.0.0"                   FALSE
///         4                                             f_value =  "256.0.0.0"                   FALSE             checkValidation_stringFail
///         5                                             f_value =  "0.256.0.0"                   FALSE             checkValidation_stringFail
///         6                                             f_value =  "0.0.256.0"                   FALSE             checkValidation_stringFail
///         7                                             f_value =  "0.0.0.256"                   FALSE             checkValidation_stringFail
///         8             equivalence class partitioning  f_value =  "101.102.103.104"             TRUE              checkValidation_string
///         9                                             f_value =  "234.0.0.0"                   FALSE             checkValidation_stringFail
///         10                                            f_value =  "257.0.0.0"                   FALSE
///         11                                            f_value =  "0.257.0.0"                   FALSE
///         12                                            f_value =  "0.0.257.0"                   FALSE
///         13                                            f_value =  "0.0.0.257"                   FALSE
///         14                                            f_value =  "0.0.0.0.0"                   FALSE             checkValidation_stringFail
///         15                                            f_value =  "0.0.0"                       FALSE
///         16                                            f_value =  "0.0"                         FALSE
///         17                                            f_value =  "0"                           FALSE
///         18                                            f_value =  "a.0.0.0"                     FALSE             checkValidation_stringFail
///         19                                            f_value =  "0.a.0.0"                     FALSE
///         20                                            f_value =  "0.0.a.0"                     FALSE
///         21                                            f_value =  "0.0.0.a"                     FALSE
///         22                                            f_value =  ""                            FALSE             checkValidation_stringFail
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkIpv4MulticastIpAddress(const ara::core::String& f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value =  "233.255.255.255"             FALSE
///         2                                             f_value =  "224.0.0.0"                   TRUE              checkValidation_string
///         3                                             f_value =  "239.255.255.255"             TRUE
///         4                                             f_value =  "240.0.0.0"                   FALSE
///         5                                             f_value =  "224.256.0.0"                 FALSE             checkValidation_stringFail
///         6                                             f_value =  "224.0.256.0"                 FALSE             checkValidation_stringFail
///         7                                             f_value =  "224.0.0.256"                 FALSE             checkValidation_stringFail
///         8             equivalence class partitioning  f_value =  "223.0.0.0"                   FALSE             checkValidation_stringFail
///         9                                             f_value =  "231.121.122.123"             TRUE              checkValidation_string
///         10                                            f_value =  "255.0.0.0"                   FALSE
///         11                                            f_value =  "257.0.0.0"                   FALSE
///         12                                            f_value =  "224.257.0.0"                 FALSE
///         13                                            f_value =  "224.0.257.0"                 FALSE
///         14                                            f_value =  "224.0.0.257"                 FALSE
///         15                                            f_value =  "256.0.0.0"                   FALSE             checkValidation_stringFail
///         16                                            f_value =  "240.0.0.0.0"                 FALSE             checkValidation_stringFail
///         17                                            f_value =  "224.0.0.0.0"                 FALSE             checkValidation_stringFail
///         18                                            f_value =  "224.0.0"                     FALSE
///         19                                            f_value =  "224.0"                       FALSE
///         20                                            f_value =  "224"                         FALSE
///         21                                            f_value =  "a.0.0.0"                     FALSE             checkValidation_stringFail
///         22                                            f_value =  "224.a.0.0"                   FALSE
///         23                                            f_value =  "224.0.a.0"                   FALSE
///         24                                            f_value =  "224.0.0.a"                   FALSE
///         25                                            f_value =  ""                            FALSE
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkCommunicationConnectorIpv4Addr(const ara::core::String& f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value =  "0.0.0.0"                     TRUE              checkValidation_string
///         2                                             f_value =  "223.255.255.255"             TRUE              checkValidation_string
///         3                                             f_value =  "224.0.0.0"                   FALSE
///         4                                             f_value =  "256.0.0.0"                   FALSE             checkValidation_stringFail
///         5                                             f_value =  "0.256.0.0"                   FALSE             checkValidation_stringFail
///         6                                             f_value =  "0.0.256.0"                   FALSE             checkValidation_stringFail
///         7                                             f_value =  "0.0.0.256"                   FALSE             checkValidation_stringFail
///         8             equivalence class partitioning  f_value =  "116.126.127.128"             TRUE              checkValidation_string
///         9                                             f_value =  "234.0.0.0"                   FALSE             checkValidation_stringFail
///         10                                            f_value =  "257.0.0.0"                   FALSE
///         11                                            f_value =  "0.257.0.0"                   FALSE
///         12                                            f_value =  "0.0.257.0"                   FALSE
///         13                                            f_value =  "0.0.0.257"                   FALSE
///         14                                            f_value =  "0.0.0.0.0"                   FALSE             checkValidation_stringFail
///         15                                            f_value =  "0.0.0"                       FALSE
///         16                                            f_value =  "0.0"                         FALSE
///         17                                            f_value =  "0"                           FALSE
///         18                                            f_value =  "a.0.0.0"                     FALSE             checkValidation_stringFail
///         19                                            f_value =  "0.a.0.0"                     FALSE
///         20                                            f_value =  "0.0.a.0"                     FALSE
///         21                                            f_value =  "0.0.0.a"                     FALSE
///         22                                            f_value =  ""                            FALSE             
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkPncMappingIpv4Addr(const ara::core::String& f_value) const**
///
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             boundary values                 f_value =  "0.0.0.0"                     TRUE              checkValidation_string
///         2                                             f_value =  "223.255.255.255"             TRUE              checkValidation_string
///         3                                             f_value =  "224.0.0.0"                   FALSE
///         4                                             f_value =  "256.0.0.0"                   FALSE             checkValidation_stringFail
///         5                                             f_value =  "0.256.0.0"                   FALSE             checkValidation_stringFail
///         6                                             f_value =  "0.0.256.0"                   FALSE             checkValidation_stringFail
///         7                                             f_value =  "0.0.0.256"                   FALSE             checkValidation_stringFail
///         8             equivalence class partitioning  f_value =  "116.126.127.128"             TRUE              checkValidation_string
///         9                                             f_value =  "234.0.0.0"                   FALSE             checkValidation_stringFail
///         10                                            f_value =  "257.0.0.0"                   FALSE
///         11                                            f_value =  "0.257.0.0"                   FALSE
///         12                                            f_value =  "0.0.257.0"                   FALSE
///         13                                            f_value =  "0.0.0.257"                   FALSE
///         14                                            f_value =  "0.0.0.0.0"                   FALSE             checkValidation_stringFail
///         15                                            f_value =  "0.0.0"                       FALSE
///         16                                            f_value =  "0.0"                         FALSE
///         17                                            f_value =  "0"                           FALSE
///         18                                            f_value =  "a.0.0.0"                     FALSE             checkValidation_stringFail
///         19                                            f_value =  "0.a.0.0"                     FALSE
///         20                                            f_value =  "0.0.a.0"                     FALSE
///         21                                            f_value =  "0.0.0.a"                     FALSE
///         22                                            f_value =  ""                            FALSE             
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkNmPncParticipation(const bool) const**
///
///                 Only return TRUE.
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             equivalence class partitioning  f_value = false                          TRUE              checkValidation_bool_nmPncParticipation
///         2                                             f_value = true                           TRUE              checkValidation_bool_nmPncParticipation
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkAllNmMessagesKeepAwake(const bool) const**
///
///                 Only return TRUE.
///         ============= =============================== ======================================== ================= =================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= =================================================
///         1             equivalence class partitioning  f_value = false                          TRUE              checkValidation_bool_allNmMessagesKeepAwake
///         2                                             f_value = true                           TRUE              checkValidation_bool_allNmMessagesKeepAwake
///         ============= =============================== ======================================== ================= =================================================
///
///         **bool CNmConfigValidator::checkNmPnHandleMultipleNetworkRequests(const bool) const**
///
///                 Only return TRUE.
///         ============= =============================== ======================================== ================= ======================================================
///         Pattern No.   test case                       test pattern                             expected          test name
///         ============= =============================== ======================================== ================= ======================================================
///         1             equivalence class partitioning  f_value = false                          TRUE              checkValidation_bool_nmPnHandleMultipleNetworkRequests
///         2                                             f_value = true                           TRUE              checkValidation_bool_nmPnHandleMultipleNetworkRequests
///         ============= =============================== ======================================== ================= ======================================================
///
///         .. doxygengroup:: NmConfigValidator_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim

class CNmConfigValidator_UT : public CNmConfigValidatorExt
{
public:
    CNmConfigValidator_UT() : CNmConfigValidatorExt()
    {
    }
};

class NmConfigValidator_UT : public testing::Test
{
public:
    explicit NmConfigValidator_UT() : m_configValidator()
    {
    }

	virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

    CNmConfigValidator_UT m_configValidator;

};

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmCbvPosition**
///  Test checkCbvPosition by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: 0
///      | Pattern3: 1
///      | Pattern5: CFG_OFF_HEX (0x7FFFFFFF)
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern6: 2
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_int32_nmCbvPosition)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Pattern2
    result = m_configValidator.checkValidation( path, (int32_t)0 );
    EXPECT_TRUE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path, (int32_t)1 );  
    EXPECT_TRUE(result);    
    // Pattern5   
    result = m_configValidator.checkValidation( path, (int32_t)CFG_OFF_HEX );
    EXPECT_TRUE(result);
    // Pattern6
    result = m_configValidator.checkValidation( path, (int32_t)2 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmNidPosition**
///  Test checkNidPosition by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: 0 
///      | Pattern3: 1 
///      | Pattern5: CFG_OFF_HEX(0x7FFFFFFF)
///
///  **Test Case : INVALID(equivalence class partitioning)**
///      | Pattern6: 3
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_int32_nmNidPosition)
{
    bool result;
    const ara::core::String path = CS_NID_POSITION_PATH;
    // Pattern2
    result = m_configValidator.checkValidation( path, (int32_t)0 );
    EXPECT_TRUE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path, (int32_t)1 );
    EXPECT_TRUE(result);
    // Pattern5
    result = m_configValidator.checkValidation( path, (int32_t)CFG_OFF_HEX );
    EXPECT_TRUE(result);
    // Pattern6
    result = m_configValidator.checkValidation( path, (int32_t)3 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **checkNmUserDataLength**
///  Test UserDataLength by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: 0
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern3: 1 
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_int32_nmUserDataLength)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_LENGTH_PATH;
    // Pattern2
    result = m_configValidator.checkValidation( path , (int32_t)0 );
    EXPECT_TRUE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path , (int32_t)1 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmNodeId**
///  Test checkNmNodeId by changing parameter f_value.
///
///  **Test Case : INVALID(boundary value)**
///      | Pattern1: -1
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern2: 0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_int32_nmNodeId)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_ID_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path , (int32_t)-1 );
    EXPECT_FALSE(result);
    // Pattern2
    result = m_configValidator.checkValidation( path , (int32_t)0 );
    EXPECT_TRUE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_int32_Unexpected)
{
    bool result;
    const ara::core::String path = "a";
    result = m_configValidator.checkValidation( path , (int32_t)0 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **serviceInstanceId**
///  Test checkServiceInstanceId by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern1: 0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_uint32_serviceInstanceId)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (uint32_t)0 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **udpPort**
///  Test checkUdpPort by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern1: 65535 
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern2: 65536
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern3: 0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_uint32_udpPort)
{
    bool result;
    const ara::core::String path = CS_UDP_PORT_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (uint32_t)65535 );
    EXPECT_TRUE(result);
    // Pattern2
    result = m_configValidator.checkValidation( path, (uint32_t)65536 );
    EXPECT_FALSE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path, (uint32_t)0 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmImmediateNmTransmissions**
///  Test checkNmImmediateNmTransmissions by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: 1
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_uint32_nmImmediateNmTransmissions)
{
    bool result;
    const ara::core::String path = CS_IMMEDIATE_TRANSMISSIONS_PATH;
    // Pattern2
    result = m_configValidator.checkValidation( path, (uint32_t)1 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmUserDataOffset**
///  Test checkNmUserDataOffset by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern1: 0
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern3: 1 
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_uint32_nmUserDataOffset)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_OFFSET_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (uint32_t)0 );
    EXPECT_TRUE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path, (uint32_t)1 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **pncVectorLength**
///  Test checkPncVectorLength by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: 1
///      | Pattern3: 63 
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern4: 64 
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_uint32_pncVectorLength)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_LENGTH_PATH;
    // Pattern2
    result = m_configValidator.checkValidation( path, (uint32_t)1 );
    EXPECT_TRUE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path, (uint32_t)63 );
    EXPECT_TRUE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (uint32_t)64 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **pncVectorOffset**
///  Test checkPncVectorOffset by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: 1
///      | Pattern3: 63
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern4: 64
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_uint32_pncVectorOffset)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_OFFSET_PATH;
    // Pattern2
    result = m_configValidator.checkValidation( path, (uint32_t)1 );
    EXPECT_TRUE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path, (uint32_t)63 );
    EXPECT_TRUE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (uint32_t)64 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **pncIdentifier**
///  Test checkPncIdentifier by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: 8
///      | Pattern3: 511
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern1: 7
///      | Pattern4: 512
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_uint32_pncIdentifier)
{
    bool result;
    const ara::core::String path = CS_PNC_IDENTIFIER_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (uint32_t)7 );
    EXPECT_FALSE(result);
    // Pattern2
    result = m_configValidator.checkValidation( path, (uint32_t)8 );
    EXPECT_TRUE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path, (uint32_t)511 );
    EXPECT_TRUE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (uint32_t)512 );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_uint32_Unexpected)
{
    bool result;
    const ara::core::String path = "a";
    result = m_configValidator.checkValidation( path, (uint32_t)0 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **pncPrepareSleepTimer**
///  Test checkPncPrepareSleepTimer by changing parameter f_value.
///
///  **Test Case : INVALID(equivalence class partitioning)**   
///      | Pattern3: -1.0
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern4: 1.0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_double_pncPrepareSleepTimer)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Pattern3
    result = m_configValidator.checkValidation( path, (double)-1.0 );
    EXPECT_FALSE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **pnResetTimer**
///  Test checkPnResetTimer by changing parameter f_value.
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern1: 0
///
///  **Test Case : VALID(equivalence class partitioning)**  
///      | Pattern4: 1.0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_double_pnResetTimer)
{
    bool result;
    const ara::core::String path = CS_RESET_TIMER_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmImmediateNmCycleTime**
///  Test checkNmImmediateNmCycleTime by changing parameter f_value.
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern1: -0.1
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern4: 1.0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_double_nmImmediateNmCycleTime)
{
    bool result;
    const ara::core::String path = CS_IMMEDIATE_CYCLE_TIME_PATH;
    
    // Pattern4
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_double_nmImmediateNmCycleTimeFail)
{
    bool result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (double)-0.1 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmMsgCycleTime**
///  Test checkNmMsgCycleTime by changing parameter f_value.
///
///  **Test Case :INVALID(boundary values)**
///      | Pattern1: 0
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern4: 1.0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_double_nmMsgCycleTime)
{
    bool result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmNetworkTimeout**
///  Test checkNmNetworkTimeout by changing parameter f_value.
///
///  **Test Case :INVALID(boundary values)**
///      | Pattern1: 0
///
///  **Test Case : VALID(equivalence class partitioning)**  
///      | Pattern4: 1.0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_double_nmNetworkTimeout)
{
    bool result;
    const ara::core::String path = CS_NW_TIMEOUT_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmRepeatMessageTime**
///  Test checkNmRepeatMessageTime by changing parameter f_value.
///
///  **Test Case : INVALID(boundary values)**  
///      | Pattern1: 0
///
///  **Test Case : INVALID(equivalence class partitioning)**   
///      | Pattern4: 1.0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_double_nmRepeatMessageTime)
{
    bool result;
    const ara::core::String path = CS_REP_MSG_TIME_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmWaitBusSleepTime**
///  Test checkNmWaitBusSleepTime by changing parameter f_value.
///
///  **Test Case : INVALID(equivalence class partitioning)**   
///      | Pattern3: -1.0
///
///  **Test Case : VALID(equivalence class partitioning)**  
///      | Pattern4: 1.0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_double_nmWaitBusSleepTime)
{
    bool result;
    const ara::core::String path = CS_BUS_SLEEP_TIME_PATH;
    // Pattern3
    result = m_configValidator.checkValidation( path, (double)-1.0 );
    EXPECT_FALSE(result);
    // Pattern4
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmMsgCycleOffset**
///  Test checkNmMsgCycleOffset by changing parameter f_value.
///
///  **Test Case : VALID(boundary values)**  
///      | Pattern2: 0
///
///  **Test Case : INVALID(boundary values)**
///      | Pattern3: 1.0
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_double_nmMsgCycleOffset)
{
    bool result;
    const ara::core::String path = CS_COM_MSG_OFFSET_PATH;
    // Pattern2
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_TRUE(result);
    // Pattern3
    result = m_configValidator.checkValidation( path, (double)1 );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_double_Unexpected)
{
    bool result;
    const ara::core::String path = "a";
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **PnIdent**
///  Test checkPnIdent by changing parameter f_value to a valid value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: "a"
///
/// - **PncMappingIdent**
///  Test checkPncMappingIdent by changing parameter f_value to a valid value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: "a"
///
/// - **VlanIpv4Addr**
///  Test checkVlanIpv4Addr by changing parameter f_value to a valid value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern1: "0.0.0.0"
///      | Pattern2: "223.255.255.255"
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern8: "101.102.103.104"
///
/// - **Ipv4MulticastIpAddress**
///  Test checkIpv4MulticastIpAddress by changing parameter f_value to a valid value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern2: "224.0.0.0"
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern9: "231.121.122.123"
///
/// - **CommunicationConnectorIpv4Addr**
///  Test checkCommunicationConnectorIpv4Addr by changing parameter f_value to a valid value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern1: "0.0.0.0"
///      | Pattern2: "233.255.255.255"
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern8: "116.126.127.128"
///
/// - **PncMappingIpv4Addr**
///  Test checkPncMappingIpv4Addr by changing parameter f_value to a valid value.
///
///  **Test Case : VALID(boundary values)**
///      | Pattern1: "0.0.0.0"
///      | Pattern2: "233.255.255.255"
///
///  **Test Case : VALID(equivalence class partitioning)**
///      | Pattern8: "116.126.127.128"
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_string)
{
    bool result;
    ara::core::Vector<std::pair<ara::core::String,ara::core::String>>  normalValues = {
        // Pattern2(PnIdent)
        { CS_IDENT_PATH, "a" },
        // Pattern1(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "0.0.0.0" },
        // Pattern8(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "101.102.103.104" },
        // Pattern2(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "223.255.255.255" },
        // Pattern2(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "224.0.0.0" },
        // Pattern9(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "231.121.122.123" },
        // Pattern1(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "0.0.0.0" },
        // Pattern8(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "116.126.127.128" },
        // Pattern2(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "223.255.255.255" },
        // Pattern2(PncMappingIdent)
        { CS_PNC_MAPPING_IDENT_PATH, "a" },
        // Pattern1(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.0.0.0"},
        // Pattern8(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "116.126.127.128" },
        // Pattern2(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "223.255.255.255" }
    };

    for( auto& value : normalValues ) {
        result = m_configValidator.checkValidation( value.first, value.second );
        if( result == false ) {
            std::cout << "ERROR DETECT " << value.first << " , " << value.second << std::endl;
        }
        EXPECT_TRUE(result);
    }
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **PnIdent**
///  Test checkPnIdent by changing parameter f_value to an invalid value.
///
///  **Test Case : INVALID(boundary values)**   
///      | Pattern1: ""
///
/// - **VlanIpv4Addr**
///  Test checkVlanIpv4Addr by changing parameter f_value to an invalid value.
///
///  **Test Case : INVALID(boundary values)**   
///      | Pattern4: "256.0.0.0"
///      | Pattern5: "0.256.0.0"
///      | Pattern6: "0.0.256.0"
///      | Pattern7: "0.0.0.256"
///      | Pattern9: "234.0.0.0"
///
///  **Test Case : INVALID(equivalence class partitioning)**
///      | Pattern14: "0.0.0.0.0"
///      | Pattern18: "a.0.0.0"
///      | Pattern22: ""
///
/// - **Ipv4MulticastIpAddress**
///  Test checkIpv4MulticastIpAddress by changing parameter f_value to an invalid value.
///
///  **Test Case : INVALID(boundary values)**   
///      | Pattern5: "224.256.0.0"
///      | Pattern6: "224.0.256.0"
///      | Pattern7: "224.0.0.256"
///
///  **Test Case : INVALID(equivalence class partitioning)**
///      | Pattern8: "223.0.0.0"
///      | Pattern15: "256.0.0.0"
///      | Pattern16: "240.0.0.0.0"
///      | Pattern17: "224.0.0.0.0"
///      | Pattern21: "a.0.0.0"
///
/// - **CommunicationConnectorIpv4Addr**
///  Test checkCommunicationConnectorIpv4Addr by changing parameter f_value to an invalid value.
///
///  **Test Case : INVALID(boundary values)**   
///      | Pattern4: "256.0.0.0"
///      | Pattern5: "0.256.0.0"
///      | Pattern6: "0.0.256.0"
///      | Pattern7: "0.0.0.256"
///
///  **Test Case : INVALID(equivalence class partitioning)**
///      | Pattern9: "234.0.0.0"
///      | Pattern14: "0.0.0.0.0"
///      | Pattern18: "a.0.0.0"
///
/// - **PncMappingIpv4Addr**
///  Test checkPncMappingIpv4Addr by changing parameter f_value to an invalid value.
///
///  **Test Case : INVALID(boundary values)**   
///      | Pattern4: "256.0.0.0"
///      | Pattern5: "0.256.0.0"
///      | Pattern6: "0.0.256.0"
///      | Pattern7: "0.0.0.256"
///
///  **Test Case : INVALID(equivalence class partitioning)**
///      | Pattern9: "234.0.0.0"
///      | Pattern14: "0.0.0.0.0"
///      | Pattern18: "a.0.0.0"
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_stringFail)
{
    bool result;
    ara::core::Vector<std::pair<ara::core::String,ara::core::String>>  errorValues = {
        // Pattern1(PnIdent)
        { CS_IDENT_PATH, "" }, 
        // Pattern9(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "234.0.0.0" },
        // Pattern4(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "256.0.0.0" },
        // Pattern5(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "0.256.0.0" },
        // Pattern6(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "0.0.256.0" },
        // Pattern7(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "0.0.0.256" },
        // Pattern14(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "0.0.0.0.0" },
        // Pattern18(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "a.0.0.0" },
        // Pattern22(VlanIpv4Addr)
        { CS_IPV4ADDR_PATH, "" },
        // Pattern8(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "223.0.0.0" },
        // Pattern15(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "256.0.0.0" },
        // Pattern5(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "224.256.0.0" },
        // Pattern6(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "224.0.256.0" },
        // Pattern7(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "224.0.0.256" },
        // Pattern17(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "224.0.0.0.0" },
        // Pattern16(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "240.0.0.0.0" },
        // Pattern21(Ipv4MulticastIpAddress)
        { CS_IPV4MADDR_PATH, "a.0.0.0" },
        // Pattern9(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "234.0.0.0" },
        // Pattern4(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "256.0.0.0" },
        // Pattern5(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "0.256.0.0" },
        // Pattern6(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "0.0.256.0" },
        // Pattern7(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "0.0.0.256" },
        // Pattern14(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "0,0.0.0.0" },
        // Pattern18(CommunicationConnectorIpv4Addr)
        { CS_COM_IPV4ADDR_PATH, "a.0.0.0" },
        { "a", "0.0.0.0" },
        // Pattern9(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "234.0.0.0"},
        // Pattern4(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "256.0.0.0" },
        // Pattern5(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.256.0.0" },
        // Pattern6(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.0.256.0" },
        // Pattern7(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.0.0.256" },
        // Pattern14(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.0.0.0.0" },
        // Pattern18(PncMappingIpv4Addr)
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "a.0.0.0" }
    };

    for( auto& value : errorValues ) {
        result = m_configValidator.checkValidation( value.first, value.second );
        if( result == true ) {
            std::cout << "ERROR DETECT " << value.first << " , " << value.second << std::endl;
        }
        EXPECT_FALSE(result);
    }
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmPncParticipation**
///  Test checkNmPncParticipation by changing parameter f_value.
///
///  **Test Case : VALID**
///      | Pattern1: FALSE
///      | Pattern2: TRUE
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_bool_nmPncParticipation)
{
    bool result;
    const ara::core::String path = CS_PARTICIPATION_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, false );
    EXPECT_TRUE(result);
    // Pattern2
    result = m_configValidator.checkValidation( path, true );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **allNmMessagesKeepAwake**
///  Test checkAllNmMessagesKeepAwake by changing parameter f_value.
///
///  **Test Case : VALID**  
///      | Pattern1: FALSE
///      | Pattern2: TRUE
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_bool_allNmMessagesKeepAwake)
{
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, false );
    EXPECT_TRUE(result);
    // Pattern2
    result = m_configValidator.checkValidation( path, true );
    EXPECT_TRUE(result);
}

/// @addtogroup NmConfigValidator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// - **nmPnHandleMultipleNetworkRequests**
///  Test checkNmPnHandleMultipleNetworkRequests by changing parameter f_value.
///
///  **Test Case : VALID**
///      | Pattern1: FALSE
///      | Pattern2: TRUE
///
/// @endverbatim
TEST_F(NmConfigValidator_UT, checkValidation_bool_nmPnHandleMultipleNetworkRequests)
{
    bool result;
    const ara::core::String path = CS_MULTIPLE_NETWORK_REQUESTS_PATH;
    // Pattern1
    result = m_configValidator.checkValidation( path, false );
    EXPECT_TRUE(result);
    // Pattern2
    result = m_configValidator.checkValidation( path, true );
    EXPECT_TRUE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_bool_Unexpected)
{
    bool result;
    result = m_configValidator.checkValidation( "a", true );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_Normal)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.12";
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_TRUE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_CnNormal)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = false;
    udpNmClusterArray.back().m_nmCbvPosition = CFG_OFF_HEX;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.12";
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_TRUE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_CbvUndefFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;   // Verification target
    udpNmClusterArray.back().m_nmCbvPosition = CFG_OFF_HEX; // Verification target
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_VOffCbvFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    systemCfg.m_pncVectorOffset = 2;                        // Verification target
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;   // Verification target
    udpNmClusterArray.back().m_nmCbvPosition = 2;           // Verification target
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_VOffNidFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    systemCfg.m_pncVectorOffset = 2;                        // Verification target
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;   // Verification target
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 2;           // Verification target
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_CbvEqNidFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;           // Verification target
    udpNmClusterArray.back().m_nmNidPosition = 0;           // Verification target
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_NidEqOFF)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_TRUE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_RstTimLessThanEqCycTimFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;                  // Verification target
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 3.0;        // Verification target
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_SlpTimPulusRstTimIsTimeoutOrMoreFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;      // Verification target
    MachineDesignCfg.m_pnResetTimer = 3.0;              // Verification target
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 2.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 6.0;  // Verification target
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_mappingCfgEmptyFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_Normal_messageEmptyFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 0;                            // Verification target
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = false;
    udpNmClusterArray.back().m_nmCbvPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmNidPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_nmUserDataLength = 0;            // Verification target
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_CnNormal_messageEmptyFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = false;      // Verification target
    udpNmClusterArray.back().m_nmCbvPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmNidPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_nmUserDataLength = 0;            // Verification target
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_TimoutLessThanEqCycTimFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = -2.0;             // Normal=3.0
    MachineDesignCfg.m_pnResetTimer = 8.0;                      // Normal=3.0
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 7.0;            // Verification target (Normal=1.0)
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;          // Verification target 
    udpNmClusterArray.back().m_nmUserDataLength = 0;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_TimoutCycTimNotIntegerMultipleFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = -2.0;             // Normal=3.0
    MachineDesignCfg.m_pnResetTimer = 8.0;                      // Normal=3.0
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 7.0;            // Verification target (Normal=1.0)
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.1;          // Verification target (Normal=7.0)
    udpNmClusterArray.back().m_nmUserDataLength = 0;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}


TEST_F(NmConfigValidator_UT, checkValidation_obj_RptMsgTimCycTimNotIntegerMultipleFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = false;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 2.0;            // Verification target (Normal=10)
    udpNmClusterArray.back().m_nmNetworkTimeout = 8.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 9.0;       // Verification target (Normal=1.0)
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_CycTimLessThanEqCycOffFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;            // Verification target
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 1.0; // Verification target (Normal=0)
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.12";
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_NetWorkHandle)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    nmInstantiationArray.back().m_vlanList.emplace_back();
    nmInstantiationArray.back().m_vlanList.back().m_ipv4Address = "192.168.2.14";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID0";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.0.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.0.12";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.12";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.13";
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_TRUE(result);
}

TEST_F(NmConfigValidator_UT, checkValidation_obj_NetWorkHandleFail)
{
    struct CMachineDesignConfig               MachineDesignCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesignCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesignCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    nmInstantiationArray.back().m_vlanList.emplace_back();
    nmInstantiationArray.back().m_vlanList.back().m_ipv4Address = "192.168.2.13";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID0";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.0.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.0.12";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.12";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.13";
    result = m_configValidator.checkValidation( MachineDesignCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

