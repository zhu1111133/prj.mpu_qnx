/*!
 * \file
 *
 * \brief      Feature Toggle class -- To enable/disable different Features
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FEATURE_TOGGLE_H_INCLUDED
#define DIA_UCORE_FEATURE_TOGGLE_H_INCLUDED
// project headers
#include <dia_LogLevel.h>


namespace dia {

namespace ukernel {

// \TODO: move NRC related parts into Engine plugin
// already defined inside of core\src\dia_coreplugin_engine\dia_defsUds.h
// but uCore should not have any dependencies to other plugins
constexpr uint8_t DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT { 0x22U };
constexpr uint8_t DIA_E_U8_UDS_GENERAL_REJECT { 0x10U };


//! This class encapsulate all Feature Toggle (Flags)
//!
//! - "#if feaature_1" (notice the typo in 'feature') would just exclude some code silently
//! - but "if (FeatureToggle::feaature_1)" (same typo) produces a compile error, which is better
class FeatureToggle
{
public:

//! Which LogLevel we want to start at Startup
#if !defined( DEFINE_FEATURE_LOGGER_START_LOG_LEVEL )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_LOGGER_START_LOG_LEVEL not defined" )
   static constexpr LogLevel DEFINE_FEATURE_LOGGER_START_LOG_LEVEL = LogLevel::Debug;
#endif
   static constexpr LogLevel FEATURE_LOGGER_START_LOG_LEVEL = static_cast<LogLevel>( DEFINE_FEATURE_LOGGER_START_LOG_LEVEL );

//! Should the Logger be enabled at Startup
#if defined( DEFINE_FEATURE_LOGGER_START_ENABLED ) && ( 1 == DEFINE_FEATURE_LOGGER_START_ENABLED )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_LOGGER_START_ENABLED is set to true" )
   static constexpr bool FEATURE_LOGGER_START_ENABLED = true;
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_LOGGER_START_ENABLED is set to false" )
   static constexpr bool FEATURE_LOGGER_START_ENABLED = false;
#endif

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   DIA_PRAGMA_MESSAGE( "DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT is set to DIA_E_U8_UDS_GENERAL_REJECT" )
   static constexpr uint8_t DEFAULT_U8_UDS_NRC_ERROR_CODE = DIA_E_U8_UDS_GENERAL_REJECT;
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT is set to DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT" )
   static constexpr uint8_t DEFAULT_U8_UDS_NRC_ERROR_CODE = DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT;
#endif
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FEATURE_TOGGLE_H_INCLUDED
