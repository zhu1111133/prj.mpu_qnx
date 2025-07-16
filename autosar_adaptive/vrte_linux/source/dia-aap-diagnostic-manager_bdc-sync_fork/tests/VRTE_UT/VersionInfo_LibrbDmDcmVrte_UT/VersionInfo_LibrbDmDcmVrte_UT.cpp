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

#include "VersionInfo_LibrbDmDcmVrte.h"


TEST(VersionInfo_LibrbDmDcmVrte, getVersionInfo) {
    ASSERT_STREQ(VersionInfo_LibrbDmDcmVrte(), "{\"name\":\"librb-dm-dcm-vrte\",\"version\":\"1.0.0\"}");
}
