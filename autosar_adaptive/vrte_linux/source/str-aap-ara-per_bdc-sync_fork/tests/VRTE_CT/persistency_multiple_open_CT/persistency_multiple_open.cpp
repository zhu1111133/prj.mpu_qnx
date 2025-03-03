/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/key_value_storage.h"

#include "ara/core/initialization.h"

#include <gtest/gtest.h>

using namespace std;
using namespace ara::per;
using namespace ara::core;

constexpr auto database_path = "KVS_01";

void
FillDatabase()
{
    ara::core::InstanceSpecifier instSpec(database_path);
    auto kvsHdl = ara::per::OpenKeyValueStorage(instSpec);
    if (!kvsHdl)
    {
        std::cout << "KeyValueStorage open failed" << std::endl;
        return;
    }

    auto kvs = std::move(kvsHdl.Value());
    kvs->RemoveAllKeys();
    kvs->SetValue("int16value", -100);
    kvs->SetValue("uint16value", 200);
    kvs->SetValue("booleanvalue", true);
    kvs->SetValue("stringvalue", ara::core::String("Hi Hallo the user of the Storage management!"));
    kvs->SyncToStorage();
}

class persistency_multiple_open_CT : public ::testing::Test
{
protected:
    void
    SetUp() override
    {
        FillDatabase();
    }
};

//@below test cases are added to verify no of operation
// on filestorage and kvs open/close passess successfully
// without getting filedescriptor being overfull
TEST_F(persistency_multiple_open_CT, KvsOpenClose)
{
    for (int i = 0; i < 100; i++)
    {
        ara::core::InstanceSpecifier instSpec(database_path);
        auto kvs = ara::per::OpenKeyValueStorage(instSpec);
        ASSERT_TRUE(kvs);
    }
}

int
main(int argc, char** argv)
{
    ara::core::Result<void> rt;

    // Set env variables for logging parameters
    setenv("LOGTRACEDEFAULTLOGLEVEL", "verbose", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "persistency_multiple_open_CT", 1);
    setenv("LOGTRACEPROCESSID", "TEST", 1);

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    rt = ara::core::Initialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();

    rt = ara::core::Deinitialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return result;
}
