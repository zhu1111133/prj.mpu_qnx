//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================


#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "VersionInfo_LibrbDmServiceInterfacesVrte.h"


TEST(VersionInfo_LibrbDmServiceInterfacesVrte, getVersionInfo) {
    ASSERT_STREQ(VersionInfo_LibrbDmServiceInterfacesVrte(), "{\"name\":\"librb-dm-service-interfaces-vrte\",\"version\":\"1.0.0\"}");
}
