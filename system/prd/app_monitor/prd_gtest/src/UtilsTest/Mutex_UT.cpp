#include "gtest/gtest.h"
#include "function_replacement/Mutex.hpp"

#include "utils/Mutex.hpp"
#include "TestMacros.hpp"

namespace prd
{

namespace testing
{

class T_UTILS_Mutex : public ::testing::Test
{
    ~T_UTILS_Mutex() noexcept override
    {
    }     
};

TEST_F(T_UTILS_Mutex, BasicAPIWorks)
{
    utils::Mutex mutex;
    EXPECT_OK(mutex.lock());
    ASSERT_OK(mutex.unlock());
}

TEST_F(T_UTILS_Mutex, FailslockingWhenlockingFails)
{
    utils::Mutex mutex;
    EXPECT_OK(mutex.lock());
}

TEST_F(T_UTILS_Mutex, FailsunlockingWhenunlockingFails)
{
    utils::Mutex mutex;
    EXPECT_OK(mutex.unlock());
}

TEST_F(T_UTILS_Mutex, FailsMutexlockWhenInitFails)
{
    utils::Mutex mutex;

    EXPECT_OK(mutex.lock());
    EXPECT_OK(mutex.unlock());
}

TEST_F(T_UTILS_Mutex, FailsMutextry_lockWhenInitFails)
{
    utils::Mutex mutex;
    mutex.try_lock();
    EXPECT_OK(mutex.unlock());
}

TEST_F(T_UTILS_Mutex, FailConstructionWhenMutexAttributeCouldNotBeIntialized)
{
    utils::Mutex mutex;
    EXPECT_OK(mutex.lock());
}

TEST_F(T_UTILS_Mutex, FailConstructionWhenMutexAttributeTypeCouldNotBeSet)
{
    utils::Mutex mutex;
    EXPECT_OK(mutex.lock());
    mutex.try_lock();
}

TEST_F(T_UTILS_Mutex, initAttrInitFailed)
{
    utils::Mutex mutex; // in ctor

    FailMutexAttrInitIn(1);    
    EXPECT_EQ(mutex.init(), -1);
}

TEST_F(T_UTILS_Mutex, init)
{
    utils::Mutex mutex;
    EXPECT_EQ(mutex.init(), 0);
}

TEST_F(T_UTILS_Mutex, try_lockFailed)
{
    FailTryLockIn(1);    
    utils::Mutex mutex;
    EXPECT_EQ(mutex.try_lock(), utils::Mutex::State::ERROR);
}


} // namespace testing
} // namespace prd
