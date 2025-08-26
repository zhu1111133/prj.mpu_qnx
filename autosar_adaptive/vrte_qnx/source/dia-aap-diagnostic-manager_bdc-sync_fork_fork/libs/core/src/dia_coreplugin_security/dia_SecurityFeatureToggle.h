/*!
 * \file
 *
 * \brief      Feature Toggle class -- To enable/disable different Features
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_SECURITY_DIA_SECURITY_FEATURE_TOGGLE_H_INCLUDED
#define DIA_PLUGIN_SECURITY_DIA_SECURITY_FEATURE_TOGGLE_H_INCLUDED

#include <dia_core_macros.h>

namespace dia {

namespace security {

//! This class encapsulate all Feature Toggle (Flags)
//!
//! - "#if feaature_1" (notice the typo in 'feaature') would just exclude some code silentely
//! - but "if (FeatureToggle::feaature_1)" (same typo) produces a compile error, which is better
class FeatureToggle
{
public:
//! All these defines can be read from configuration file!
//! Do we support session change after receiving TxConfirmation of a Positive response sent to tester
#if ( defined( DEFINE_FEATURE_SECURITY_STORE_FAILED_ATTEMPTS ) && ( 1 == DEFINE_FEATURE_SECURITY_STORE_FAILED_ATTEMPTS ) )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_SECURITY_STORE_FAILED_ATTEMPTS is defined" )
   static constexpr bool FEATURE_SECURITY_STORE_FAILED_ATTEMPTS = true; // This would also work with 'const' instead of 'constexpr' actually.
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_SECURITY_STORE_FAILED_ATTEMPTS not defined" )
   static constexpr bool FEATURE_SECURITY_STORE_FAILED_ATTEMPTS = false; // This would also work with 'const' instead of 'constexpr' actually.
#endif
};

} // namespace security

} // namespace dia

#endif // DIA_PLUGIN_SECURITY_DIA_SECURITY_FEATURE_TOGGLE_H_INCLUDED
