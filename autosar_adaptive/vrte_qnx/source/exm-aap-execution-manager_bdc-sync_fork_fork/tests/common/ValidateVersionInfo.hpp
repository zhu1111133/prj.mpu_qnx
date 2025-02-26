//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      ValidateVersionInfo.hpp
/// @brief     Class ValidateVersionInfo Declaration/Definition
/// @author    Christopher Serr
//====================================================================================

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