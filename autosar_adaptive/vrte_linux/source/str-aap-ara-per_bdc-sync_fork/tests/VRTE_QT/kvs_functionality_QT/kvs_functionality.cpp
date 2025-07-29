/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "kvs_functionality.h"

#include "ara/core/initialization.h"

#include "tests/common/PersistencyElementSetup.h"

using namespace std;
using namespace ara::per;
using namespace ara::core;

// kvs_functionality_QT member function definition
void
kvs_functionality_QT::SetUp()
{
    ara::core::InstanceSpecifier instSpec(database_path);
    auto kvsHdl = ara::per::OpenKeyValueStorage(instSpec);
    ASSERT_TRUE(kvsHdl) << "OpenKeyValueStorage failed";
    kvs = std::move(kvsHdl.Value());
}

void
kvs_functionality_QT::TearDown()
{ }

int
main(int argc, char** argv)
{
    ara::core::Result<void> rt;

    // Set env variables for logging parameters
    setenv("LOGTRACEDEFAULTLOGLEVEL", "verbose", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "kvs_functionality", 1);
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
