//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author    Christopher Serr
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#ifndef ValidateVersionInfo_HPP_INCLUDED
#define ValidateVersionInfo_HPP_INCLUDED

#include "rapidjson/document.h"
#include "gtest/gtest.h"
#include <cstdio>
#include <fcntl.h>
#include <limits.h>
#include <memory>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

namespace exm
{

namespace testing
{

static void ValidateVersionInfo(const char* versionInfo)
{
    rapidjson::Document document;
    document.Parse(versionInfo);
    ASSERT_EQ(rapidjson::ParseErrorCode::kParseErrorNone, document.GetParseError());

    ASSERT_TRUE(document.HasMember("name"));
    rapidjson::Value const& name = document["name"];
    ASSERT_TRUE(name.IsString());

    ASSERT_TRUE(document.HasMember("version"));
    rapidjson::Value const& version = document["version"];
    ASSERT_TRUE(version.IsString());

    // Dependency definition is currently optional
    if (document.HasMember("dependencies"))
    {
        rapidjson::Value const& dependencies = document["dependencies"];
        ASSERT_TRUE(dependencies.IsArray());

        for (auto const& dependency : dependencies.GetArray())
        {
            ASSERT_TRUE(dependency.IsObject());

            ASSERT_TRUE(dependency.HasMember("name"));
            rapidjson::Value const& dependencyName = dependency["name"];
            ASSERT_TRUE(dependencyName.IsString());

            ASSERT_TRUE(dependency.HasMember("version"));
            rapidjson::Value const& dependencyVersion = dependency["version"];
            ASSERT_TRUE(dependencyVersion.IsString());
        }
    }
}

} // namespace testing
} // namespace exm

#endif