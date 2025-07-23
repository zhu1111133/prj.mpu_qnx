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

#include "VersionInfo_LibrbDmDemVrte.h"


TEST(VersionInfo_LibrbDmDemVrte, getVersionInfo) {
    ASSERT_STREQ(VersionInfo_LibrbDmDemVrte(), "{\"name\":\"librb-dm-dem-vrte\",\"version\":\"1.0.0\"}");
}
