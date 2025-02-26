/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef KVS_FUNCTIONALITY_QT_KVS_FUNCTIONALITY_H
#define KVS_FUNCTIONALITY_QT_KVS_FUNCTIONALITY_H

#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include <gtest/gtest.h>

#include <cstdint>

constexpr auto database_path = "DB1_R_PORT";
const std::string databasePhysicalPath = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test";

const ara::core::StringView Key_non_existent("This key does not exist");

class kvs_functionality_QT : public ::testing::Test
{
protected:
    void
    SetUp() override;

    void
    TearDown() override;

    template <typename T>
    void
    SimpleDataSetValueHelper(const ara::core::Map<ara::core::StringView, T>&);

    template <typename T>
    void
    SimpleDataGetValueHelper(const ara::core::Map<ara::core::StringView, T>&, const bool isKeyPresent = true);

    void
    SimpleDataKeyExistsHelper(const ara::core::Vector<ara::core::StringView>&);

    template <typename T>
    void
    ComplexDataGetValueHelper(const ara::core::StringView, T&, const bool isKeyPresent = true);

    ara::per::SharedHandle<ara::per::KeyValueStorage> kvs;
};

#endif  // KVS_FUNCTIONALITY_QT_KVS_FUNCTIONALITY_H
