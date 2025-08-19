#ifndef ARA_COM_SECOC_FVM_ERROR_DOMAIN_H_
#define ARA_COM_SECOC_FVM_ERROR_DOMAIN_H_

#include "ara/core/error_code.h"
#include "ara/core/error_domain.h"
#include "ara/core/exception.h"

// AUTOSAR Adaptive Platform namespace.
namespace ara
{
// COM namespace
namespace com
{
// SecOC namespace    
namespace secoc
{
	
/**
 * @brief The enumeration class defines the error codes for the SecOcFvmErrorDomain
 * @domainid{0x8000'0000'0000'1271}
 * @traceid{SWS_CM_11342}@tracestatus{draft}
 * @uptrace{RS_AP_00130}
 */
enum class SecOcFvmErrc : ara::core::ErrorDomain::CodeType
{
	kFVNotAvailable = 1,	 ///< Recoverable Error meaning the Freshness Value not available
	kFVInitializeFailed = 2 ///< Unrecoverable Error meaning the Freshness Value Manager could not be used
};

}  // namespace secoc
}  // namespace com
}  // namespace ara

#endif  // ARA_COM_SECOC_FVM_ERROR_DOMAIN_H_


