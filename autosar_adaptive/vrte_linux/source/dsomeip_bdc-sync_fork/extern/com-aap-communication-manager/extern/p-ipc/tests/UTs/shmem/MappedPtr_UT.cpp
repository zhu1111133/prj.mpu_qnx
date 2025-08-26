/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/psx/Psx.hpp"

// File under Test
#define private public
#include "pipc/shmem/MappedPtr.hpp"
#undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc;
using namespace shmem;
using namespace ::testing;

namespace test
{
namespace shmem_ut
{
/**
 * @brief Basic function test.
 */
class MappedPtr_UT : public ::testing::Test
{
public:
    MappedPtr_UT()
    {
        pipc::psx::mock::MockPsx = &psxMock;
    }

    /** @brief posix Mock. */
    pipc::psx::mock::Mock_Psx psxMock;

    /** @brief Unit Under Test. */
    MappedPtr<int> mappedPtr;

    const char* defaultName = "NEW_MAP_PTR";
    mode_t defaultMode      = 0666;
};

/**
 * @test Test mappedPtr creation Ok.
 */
TEST_F(MappedPtr_UT, createMappedPtrOk)
{
    // Create with prior call to init
    mappedPtr.init(defaultName);

    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(1));
    EXPECT_CALL(psxMock, ftruncate).WillOnce(Return(0));
    int data;
    EXPECT_CALL(psxMock, mmap).WillOnce(Return(&data));
    EXPECT_CALL(psxMock, mlock).WillOnce(Return(1));
    EXPECT_EQ(mappedPtr.create(defaultMode), ReturnCode::kOk);

    // Calls during mapping destructor
    EXPECT_CALL(psxMock, close(_)).Times(1);
    EXPECT_CALL(psxMock, munmap(_, _)).Times(1);
    EXPECT_CALL(psxMock, shm_unlink(_)).Times(1);
}

/**
 * @test Test mappedPtr creation NOk.
 */
TEST_F(MappedPtr_UT, createMappedPtrNOk)
{
    // Create with prior call to init
    mappedPtr.init(defaultName);
    errno = EINVAL;
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(-1));
    EXPECT_NE(mappedPtr.create(defaultMode), ReturnCode::kOk);
}

/**
 * @test Test mappedPtr constructor with name.
 */
TEST_F(MappedPtr_UT, constructorWithName)
{
    MappedPtr<int> newMappedPtr(defaultName);
    std::string expectedMappingName("/");
    expectedMappingName.append(defaultName);

    EXPECT_EQ(newMappedPtr.mapping_.name_, expectedMappingName);
}

/**
 * @test Test mappedPtr opening, good case.
 */
TEST_F(MappedPtr_UT, openMappedPtrOk)
{
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(1));
    EXPECT_CALL(psxMock, mmap).WillOnce(Return(nullptr));
    EXPECT_CALL(psxMock, mlock).WillOnce(Return(1));
    EXPECT_EQ(mappedPtr.open(), ReturnCode::kOk);
}

/**
 * @test Test mappedPtr opening, fail case.
 */
TEST_F(MappedPtr_UT, openMappedPtrFail)
{
    errno = EINVAL;
    EXPECT_CALL(psxMock, shm_open).WillOnce(Return(-1));
    EXPECT_NE(mappedPtr.open(), ReturnCode::kOk);
}

/**
 * @test Test get operator.
 */
TEST_F(MappedPtr_UT, getOperator)
{
    // Initially no address mapping
    EXPECT_EQ(mappedPtr.get(), nullptr);

    // Set start adress of the mapping
    int data;
    mappedPtr.mapping_.addr_ = &data;
    EXPECT_EQ(mappedPtr.get(), &data);

    // Calls during mapping destructor
    EXPECT_CALL(psxMock, close(_)).Times(1);
    EXPECT_CALL(psxMock, munmap(_, _)).Times(1);
}

/**
 * @test Test dereference operator.
 */
TEST_F(MappedPtr_UT, dereferenceOperator)
{
    // Set start adress of the mapping
    int data;
    mappedPtr.mapping_.addr_ = &data;
    EXPECT_EQ(*mappedPtr, data);

    // Calls during mapping destructor
    EXPECT_CALL(psxMock, close(_)).Times(1);
    EXPECT_CALL(psxMock, munmap(_, _)).Times(1);
}

} // namespace shmem_ut
} // namespace test
