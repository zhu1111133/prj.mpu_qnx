//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include "VersionInfo_LibrbDmVrteRbdiagDiagnosticservices.h"

TEST( VersionInfo_LibrbDmVrteRbdiagDiagnosticservices, getVersionInfo )
{
   ASSERT_STREQ( VersionInfo_LibrbDmVrteRbdiagDiagnosticservices(), "{\"name\":\"librb-dm-rbdiag-diagnosticservices-vrte\",\"version\":\"1.0.0\"}" );
}
