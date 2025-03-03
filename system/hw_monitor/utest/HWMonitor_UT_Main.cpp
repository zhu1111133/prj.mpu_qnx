#include<gtest/gtest.h>
#include<gmock/gmock.h>

#include "ara/phm/supervised_entity.h"

namespace ara
{

// Runtime* Runtime::mpInstance{nullptr};

namespace phm
{
SupervisedEntityMock<ara::phm::Checkpoint>* supervisedEntityMockPtr;
}  // namespace phm
}  // namespace ara

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);

    int status = RUN_ALL_TESTS();
    return status;
}