/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// File under Test
#include "pipc/shmem/Mapping.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace shmem;
using namespace ::testing;

namespace test
{
namespace shmem_ct
{
/**
 * @brief Basic function test for the Mapping class. It uses system include headers of the test system.
 */
class Mapping_CT : public ::testing::Test
{
public:
    Mapping_CT()
    {
    }

    /** @brief Initialize a Mapping. */
    ReturnCode init()
    {
        return mapping.create(defaultName, O_RDWR, defaultMode, defaultSize);
    }

    /** @brief Unit Under Test. */
    Mapping mapping;

    const char* defaultName = "NEW_MAP";
    mode_t defaultMode      = 0666;
    size_t defaultSize      = 4096;
};

/**
 * @test Test mapping creation.
 */
TEST_F(Mapping_CT, createMapping)
{
    // Create new mapping
    ReturnCode isCreated = init();
    EXPECT_EQ(isCreated, ReturnCode::kOk);

    // Create mapping with wrong name equal to shmem_open returns -1
    isCreated = mapping.create("/", O_RDWR, defaultMode, defaultSize);
    EXPECT_NE(isCreated, ReturnCode::kOk);
}

/**
 * @test Test constructor with name.
 */
TEST_F(Mapping_CT, constructorCall)
{
    const utils::String name = "NEW_NAME";
    Mapping newMapping(name);

    EXPECT_EQ(newMapping.getName(), "/" + name);
}

/**
 * @test Test move constructor.
 */
TEST_F(Mapping_CT, moveConstructor)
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
TEST_F(Mapping_CT, moveAssignment)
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
TEST_F(Mapping_CT, copyOperations)
{
    ASSERT_FALSE(std::is_copy_assignable<Mapping>::value);
    ASSERT_FALSE(std::is_copy_constructible<Mapping>::value);
}

/**
 * @test Test get file descriptor.
 */
TEST_F(Mapping_CT, getFd)
{
    // Create new mapping
    init();
    EXPECT_TRUE(mapping.getFd() >= 0);

    // Get shm_open error by opening unexisting mapping.
    mapping.open("notExistingName", O_RDWR, defaultSize);
    EXPECT_EQ(mapping.getFd(), -1);
}

/**
 * @test Test set name.
 */
TEST_F(Mapping_CT, setName)
{
    const utils::String name = "NEW_NAME";

    mapping.setName(name);

    EXPECT_EQ(mapping.getName(), "/" + name);
}

/**
 * @test Test mapping opening.
 */
TEST_F(Mapping_CT, openMapping)
{
    ReturnCode isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_EQ(isOpened, ReturnCode::kOk);

    EXPECT_EQ(init(), ReturnCode::kOk);
    isOpened = mapping.open(defaultName, O_RDWR, defaultSize);
    EXPECT_NE(isOpened, ReturnCode::kOk);
}
} // namespace shmem_ct
} // namespace test
