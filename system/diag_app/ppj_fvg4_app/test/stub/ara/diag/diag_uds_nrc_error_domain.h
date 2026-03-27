#ifndef ARA_DIAG_UDS_NRC_ERROR_DOMAIN_H_INCLUDED
#define ARA_DIAG_UDS_NRC_ERROR_DOMAIN_H_INCLUDED

#include <cstdint>
namespace ara {

namespace diag {

/**
 * @brief Specifies the types of internal errors that can occur upon calling
 * Offer or ReportMonitorAction.
 *
 * @traceid{SWS_DM_00526}@tracestatus{draft}
 * @uptrace{RS_AP_00119}
 * @uptrace{RS_AP_00125}
 */
enum class DiagUdsNrcErrc : int32_t
{
   kSubfunctionNotSupported                                = 0x12, ///< According to ISO.
   kConditionsNotCorrect                                   = 0x22, ///< According to ISO.
                                       
};




} //namespace diag

} //namespace ara
#endif
