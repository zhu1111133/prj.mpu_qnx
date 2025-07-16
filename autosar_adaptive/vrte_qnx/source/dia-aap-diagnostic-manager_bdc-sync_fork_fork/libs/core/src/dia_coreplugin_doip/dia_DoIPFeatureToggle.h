/*!
 * \file
 *
 * \brief      Feature Toggle class -- To enable/disable different Features
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DOIP_FEATURE_TOGGLE_H_INCLUDED
#define DIA_COREPLUGIN_DOIP_FEATURE_TOGGLE_H_INCLUDED

#include <dia_core_macros.h>

namespace dia {

namespace doip {

//! This class encapsulate all Feature Toggle (Flags)
//!
//! - "#if feaature_1" (notice the typo in 'feaature') would just exclude some code silentely
//! - but "if (FeatureToggle::feaature_1)" (same typo) produces a compile error, which is better
class FeatureToggle
{
public:
// mrd6hi: All these if define will be moved into configuration file later!

#define TOSTRING( x )    STRINGIFY( x )

#if defined( DEFINE_FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE is defined" )
   static constexpr char FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE[] = TOSTRING( DEFINE_FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE );
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE not defined" )
   static constexpr char FEATURE_COMMCHANNEL_DOIP_ETHERNETNAME_INIT_VALUE[] = "lo";
#endif

#if defined( DEFINE_FEATURE_STATIC_TARGETSA_TO_ROUTING_ACTIVATION_TARGET )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_STATIC_TARGETSA_TO_ROUTING_ACTIVATION_TARGET is defined" )
   static constexpr bool FEATURE_STATIC_TARGETSA_TO_ROUTING_ACTIVATION_TARGET = true;
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_STATIC_TARGETSA_TO_ROUTING_ACTIVATION_TARGET not defined" )
   static constexpr bool FEATURE_STATIC_TARGETSA_TO_ROUTING_ACTIVATION_TARGET = false;
#endif

#if defined( DEFINE_FEATURE_DOIP_AUTO_START ) && ( DEFINE_FEATURE_DOIP_AUTO_START == 1 )
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DOIP_AUTO_START is defined" )
   static constexpr bool FEATURE_DOIP_AUTO_START { true };
#else
   DIA_PRAGMA_MESSAGE( "DEFINE_FEATURE_DOIP_AUTO_START not defined" )
   static constexpr bool FEATURE_DOIP_AUTO_START { false };
#endif

};

} // namespace doip

} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_FEATURE_TOGGLE_H_INCLUDED
