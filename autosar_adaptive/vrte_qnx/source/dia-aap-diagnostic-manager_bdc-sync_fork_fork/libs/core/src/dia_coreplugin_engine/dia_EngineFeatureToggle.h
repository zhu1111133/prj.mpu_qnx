/*!
 * \file
 *
 * \brief      Feature Toggle class -- To enable/disable different Features
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2021-2023 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_ENGINE_FEATURE_TOGGLE_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_ENGINE_FEATURE_TOGGLE_H_INCLUDED

#include <dia_core_macros.h>

namespace dia {

namespace engine {

//! This class encapsulate all Feature Toggle (Flags)
//!
//! - "#if feaature_1" (notice the typo in 'feaature') would just exclude some code silentely
//! - but "if (FeatureToggle::feaature_1)" (same typo) produces a compile error, which is better
class FeatureToggle
{
public:
//! All these defines can be read from configuration file!
//! Do we support session change after receiving TxConfirmation of a Positive response sent to tester
#if ( defined( DEFINE_FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF ) && ( 1 == DEFINE_FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF ) )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF is defined" )
   static constexpr bool FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF = true; // This would also work with 'const' instead of 'constexpr' actually.
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF not defined" )
   static constexpr bool FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF = false; // This would also work with 'const' instead of 'constexpr' actually.
#endif

#if ( defined( DEFINE_FEATURE_READ_MULTIPLE_DID ) && ( 1 == DEFINE_FEATURE_READ_MULTIPLE_DID ) )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_READ_MULTIPLE_DID is defined" )
   static constexpr bool FEATURE_READ_MULTIPLE_DID = true; // This would also work with 'const' instead of 'constexpr' actually.
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_READ_MULTIPLE_DID not defined" )
   static constexpr bool FEATURE_READ_MULTIPLE_DID = false; // This would also work with 'const' instead of 'constexpr' actually.
#endif

// mrd6hi: All these if define will be moved into configuration file later!
//! Read P2Timer form ConfigTree or PropertyManager
#if defined( DEFINE_FEATURE_P2COUNTERMAX_FROM_CONFIG ) && ( 1 == DEFINE_FEATURE_P2COUNTERMAX_FROM_CONFIG )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_P2COUNTERMAX_FROM_CONFIG is defined" )
   static constexpr bool FEATURE_P2COUNTERMAX_FROM_CONFIG = true;
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_P2COUNTERMAX_FROM_CONFIG not defined" )
   static constexpr bool FEATURE_P2COUNTERMAX_FROM_CONFIG = false;
#endif

#if ( defined( DEFINE_FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT ) && ( 1 == DEFINE_FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT ) )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT is defined" )
   static constexpr bool FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT = true; // This would also work with 'const' instead of 'constexpr' actually.
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT not defined" )
   static constexpr bool FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT = false; // This would also work with 'const' instead of 'constexpr' actually.
#endif

#if ( defined( DEFINE_SERVICE_IS_SUPPORTED_AUTHENTICATION ) && ( 1 == DEFINE_SERVICE_IS_SUPPORTED_AUTHENTICATION ) )
   DIA_PRAGMA_MESSAGE( "DEFINE_SERVICE_IS_SUPPORTED_AUTHENTICATION is defined" )
   static constexpr bool FEATURE_SERVICE_IS_SUPPORTED_AUTHENTICATION = true;
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_SERVICE_IS_SUPPORTED_AUTHENTICATION is not defined" )
   static constexpr bool FEATURE_SERVICE_IS_SUPPORTED_AUTHENTICATION = false;
#endif

#if ( defined( DEFINE_DUMMY_VALIDATOR_AUTHENTICATION ) && ( 1 == DEFINE_DUMMY_VALIDATOR_AUTHENTICATION ) )
   DIA_PRAGMA_MESSAGE( "DEFINE_DUMMY_VALIDATOR_AUTHENTICATION is defined" )
   static constexpr bool FEATURE_DUMMY_VALIDATOR_AUTHENTICATION = true;
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_DUMMY_VALIDATOR_AUTHENTICATION is not defined" )
   static constexpr bool FEATURE_DUMMY_VALIDATOR_AUTHENTICATION = false;
#endif
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_ENGINE_FEATURE_TOGGLE_H_INCLUDED
