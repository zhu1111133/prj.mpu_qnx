//! @copyright 2023 ETAS GmbH. All rights reserved.

// depending on location of Header-File the include path needs to be adapted manually
#include "VersionInfo_LibrbDmVrteRbdiagDiagnosticservices.h"

#ifdef __GNUC__
// locate to .VersionInfo section
    #define RB_VERSIONINFO_SEC   __attribute__( ( section( ".VersionInfo" ) ) ) __attribute__( ( used ) )
#else
// char field will be located to .rodata section
    #define RB_VERSIONINFO_SEC
#endif //__GNUC__

#ifdef __cplusplus
extern "C" {
#endif

// Null terminated version info
static const char VersionInfo[] RB_VERSIONINFO_SEC = {
   "{\"name\":\"librb-dm-rbdiag-diagnosticservices-vrte\",\"version\":\"1.0.0\"}"
};


const char* VersionInfo_LibrbDmVrteRbdiagDiagnosticservices( void )
{
   return VersionInfo;
}

#ifdef __cplusplus
}
#endif
