/*!
 * \file
 *
 * \brief      Feature Toggle class -- To enable/disable different Features
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_DEM_FEATURE_TOGGLE_H_INCLUDED
#define DIA_COREPLUGIN_DEM_DEM_FEATURE_TOGGLE_H_INCLUDED

#include <dia_core_macros.h>

namespace dia {

namespace dem {

//! This class encapsulate all Feature Toggle (Flags)
//!
//! - "#if feaature_1" (notice the typo in 'feaature') would just exclude some code silentely
//! - but "if (FeatureToggle::feaature_1)" (same typo) produces a compile error, which is better
class FeatureToggle
{
public:
//! All these defines can be read from configuration file!
//! Do we support clear DTC mask
#if defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK is defined" )
   static constexpr bool FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK { true }; // This would also work with 'const' instead of 'constexpr' actually.
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK not defined" )
   static constexpr bool FEATURE_DEM_EVENT_MEMORY_DISABLE_CLEAR_DTC_BY_MASK { false }; // This would also work with 'const' instead of 'constexpr' actually.
#endif

#if defined( DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG is defined" )
   static constexpr bool FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG { true }; // This would also work with 'const' instead of 'constexpr' actually.
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG not defined" )
   static constexpr bool FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG { false }; // This would also work with 'const' instead of 'constexpr' actually.
#endif

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 is defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_DATA_V1 { true };
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 not defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_DATA_V1 { false };
#endif

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA is defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA { true };
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA not defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_SNAPSHOTDATA { false };
#endif

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA is defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA { true };
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA not defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA { false };
#endif

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD is defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD { true };
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD not defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_SAVE_AND_LOAD { false };
#endif

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE is defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE { true };
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE not defined" )
   static constexpr bool FEATURE_DEM_EVENT_RECORD_IMMEDIATE_STORAGE { false };
#endif
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_DEM_FEATURE_TOGGLE_H_INCLUDED
