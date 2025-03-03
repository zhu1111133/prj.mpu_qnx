/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/psx/Psx.hpp"

// File under Test
#define private public
#include "pipc/shmem/Mapping.hpp"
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
 * @brief Unit tests for the Mapping class.
 */
class Mapping_UT : public ::testing::Test
{
public:
    Mapping_UT()
    {
        pipc::psx::mock::MockPsx = &mockPsx;
        testing::Mock::AllowLeak(&mockPsx);
        setMockDefaults();
    }

    /** @brief Initialize a Mapping. */
    ReturnCode init()
    {
        return mapping.create(defaultName, O_RDWR, defaultMode, defaultSize);
    }

    /** @brief Set Expectations of psx mock to correct default return values. */
    void setMockDefaults()
    {
        EXPECT_CALL(mockPsx, close).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, shm_open).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, ftruncate).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, mmap).Times(AnyNumber()).WillRepeatedly(Return((void*)1));
        EXPECT_CALL(mockPsx, munmap).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, mlock).Times(AnyNumber()).WillRepeatedly(Return(0));
        EXPECT_CALL(mockPsx, shm_unlink).Times(AnyNumber()).WillRepeatedly(Return(0));
    }

    /** @brief The mocked(-in) posix callouts. */
    pipc::psx::mock::Mock_Psx mockPsx;

    /** @brief Unit Under Test. */
    Mapping mapping;

    const char* defaultName = "NEW_MAP";
    mode_t defaultMode      = 0666;
    size_t defaultSize      = 4096;
};

/**
 * @test Test constructor with name.
 */
TEST_F(Mapping_UT, constructorCall)
{
    const utils::String name = "NEW_NAME";
    Mapping newMapping(name);

    EXPECT_EQ(newMapping.getName(), "/" + name);
}

/**
 * @test Test move constructor.
 */
TEST_F(Mapping_UT, moveConstructor)
{
    ASSERT_TRUE(std::is_move_constructible<Mapping>::value);

    init();

    const utils::String name = mapping.getName();
    void* address            = mapping.get();
    Mapping newMapping(std::move(mapping));

    EXPECT_EQ(newMapping.getName(), name);
    EXPECT_EQ(newMapping.get(), address);
    EXPECT_EQ(mapping.get(), nullptr);
}

/**
 * @test Test move assignment operator.
 */
TEST_F(Mapping_UT, moveAssignment)
{
    ASSERT_TRUE(std::is_move_assignable<Mapping>::value);

    init();

    // Self moving
    const utils::String name = mapping.getName();
    mapping                  = std::move(mapping);

    EXPECT_EQ(mapping.getName(), name);

    // Moving to a new variable
    void* address = mapping.get();
    Mapping newMapping;
    newMapping = std::move(mapping);

    EXPECT_EQ(newMapping.getName(), name);
    EXPECT_EQ(newMapping.get(), address);
    EXPECT_EQ(mapping.get(), nullptr);
}

/**
 * @test Test deleted copy constructor and copy assignment operator.
 */
TEST_F(Mapping_UT, copyOperations)
{
    ASSERT_FALSE(std::is_copy_assignable<Mapping>::value);
    ASSERT_FALSE(std::is_copy_constructible<Mapping>::value);
}

/**
 * @test Test set name.
 */
TEST_F(Mapping_UT, setName)
{
    const utils::String name = "NEW_NAME";

    mapping.setName(name);

    EXPECT_EQ(mapping.getName(), "/" + name);
}

/**
 * @test Test mapping creation, Ok case.
 */
TEST_F(Mapping_UT, createMappingOk)
{
    // Create new mapping
    ReturnCode isCreated = init();
    EXPECT_EQ(isCreated, ReturnCode::kOk);

    EXPECT_CALL(mockPsx, shm_open).WillOnce(Return(1));
    EXPECT_CALL(mockPsx, ftruncate).WillOnce(Return(0));
    EXPECT_CALL(mockPsx, mmap).WillOnce(Return(nullptr));
    EXPECT_CALL(mockPsx, mlock).WillOnce(Return(1));
    isCreated = mapping.create("/", O_RDWR, defaultMode, defaultSize);
    EXPECT_EQ(isCreated, ReturnCode::kOk);
}

/**
 * @test Test mapping creation, error cases.
 */
TEST_F(Mapping_UT, createMappingFail)
{
    // Create new mapping
    ReturnCode isCreated = init();
    EXPECT_EQ(isCreated, ReturnCode::kOk);

    // Create mapping with wrong name equal to shmem_open returns -1
    EXPECT_CALL(mockPsx, shm_open).WillOnce(Return(-1));
    isCreated = mapping.create("/", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
    setMockDefaults();

    // ftruncate returns error
    EXPECT_CALL(mockPsx, ftruncate).Times(1).WillOnce(Return(-1));
    isCreated = mapping.create("mapping1", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
    setMockDefaults();

    // mmap returns error
    EXPECT_CALL(mockPsx, mmap).Times(1).WillOnce(Return(MAP_FAILED));
    isCreated = mapping.create("mapping3", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
    setMockDefaults();

    // mlock return error
    EXPECT_CALL(mockPsx, mlock).Times(1).WillOnce(Return(-1));
    isCreated = mapping.create("mapping4", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
}

/**
 * @test Test get file descriptor.
 */
TEST_F(Mapping_UT, getFd)
{
    // Create new mapping
    init();
    EXPECT_TRUE(mapping.getFd() >= 0);

    // Get shm_open error by opening unexisting mapping, simulated by mocked return -1.
    EXPECT_CALL(mockPsx, shm_open).WillOnce(Return(-1));
    mapping.open("notExistingName", O_RDWR, defaultSize);
    EXPECT_EQ(mapping.getFd(), -1);
}

/**
 * @test Test mapping opening, Ok case.
 */
TEST_F(Mapping_UT, openMappingOk)
{
    auto isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_EQ(isOpened, ReturnCode::kOk);
}

/**
 * @test Test mapping opening, error cases.
 */
TEST_F(Mapping_UT, openMappingFail)
{
    // Create mapping with wrong name equal to shmem_open returns -1
    EXPECT_CALL(mockPsx, shm_open).WillOnce(Return(-1));
    auto isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
    setMockDefaults();

    // mmap returns error
    EXPECT_CALL(mockPsx, mmap).Times(1).WillOnce(Return(MAP_FAILED));
    isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
    setMockDefaults();

    // mlock return error
    EXPECT_CALL(mockPsx, mlock).Times(1).WillOnce(Return(-1));
    isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
}

/**
 * @test Test mapping close.
 */
TEST_F(Mapping_UT, close)
{
    mapping.addr_    = (void*)0;
    mapping.created_ = true;
    EXPECT_EQ(mapping.close(), ReturnCode::kOk);

    // shm_unlink return error
    EXPECT_CALL(mockPsx, shm_unlink).Times(1).WillRepeatedly(Return(-1));
    mapping.addr_    = (void*)1;
    mapping.created_ = true;
    EXPECT_NE(mapping.close(), ReturnCode::kOk);
    EXPECT_EQ(mapping.addr_, nullptr);
}
} // namespace shmem_ut
} // namespace test
