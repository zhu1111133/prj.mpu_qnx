#include "AraCoreInitializer.hpp"
#include "gtest/gtest.h"

int main(int argc, char** argv)
{
    ara::crypto::AraCoreInitializer aci;
    if (!aci.Init())
    {
        return 1;
    }

    ::testing::InitGoogleTest(&argc, argv);

    return RUN_ALL_TESTS();
}
