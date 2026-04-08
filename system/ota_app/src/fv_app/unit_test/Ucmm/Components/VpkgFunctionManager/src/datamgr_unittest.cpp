#include "gtest/gtest.h"

#include "datamgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(DataMgrTest, ConstructorDoesNotThrow)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    EXPECT_NO_THROW({ DataMgr mgr(logger); });
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
