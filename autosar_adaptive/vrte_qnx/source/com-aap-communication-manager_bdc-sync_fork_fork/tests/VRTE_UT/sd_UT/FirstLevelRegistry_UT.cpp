//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#include "sd/FirstLevelRegistry.hpp"
#undef private

#include "gtest/gtest.h"

using namespace ::testing;
using namespace ::com::sd;

namespace com
{
namespace testing
{
/// @defgroup FirstLevelRegistry_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FirstLevelRegistry_UT
///     :id: TS_UT_FirstLevelRegistry
///     :status: accepted
///     :tests: SC_COM_SD
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Method Rationale**
///
///     - equivalence class testing: applicable, 2 classes: non-full and full registry method calls.
///     - boundary testing: applicable, right boundary for behaviour of full registry.
///     - requirements testing: not applicable, no requirements defined for helper sd classes.
///     - interface testing: applicable, all registry methods are tested.
///
///      **Test Scope**
///
///          Testing of FirstLevelRegistry methods.
///
///      **Test Design**
///
///          Create a test registry and execute "real" scenarios that might happen.
///
///     .. doxygengroup:: FirstLevelRegistry_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class FirstLevelRegistry_UT : public ::testing::Test
{
public:
    struct Entry;
    using TestRegistry = FirstLevelRegistry<int, Entry, 10>;

    FirstLevelRegistry_UT()
    {
    }

    // Member struct for our registry
    struct Entry
    {
        ~Entry()
        {
            destructorCalls++;
        }

        bool operator==(Entry other) const
        {
            return val == other.val;
        }

        int val{0};
    };

    // Helper method to add a key to registry
    void addNewValue(int key)
    {
        size_t initialSize = registry.getUsedSize();
        auto it            = registry.addMember(key);
        ASSERT_NE(it, registry.end());
        EXPECT_EQ(it->first, key);
        EXPECT_EQ(it->second, Entry{0});
        EXPECT_EQ(it->occupied, true);
        EXPECT_EQ(initialSize, registry.getUsedSize() - 1UL);
    }

    // Helper method to add a key with a value to registry
    void addNewValue(int key, Entry value)
    {
        size_t initialSize = registry.getUsedSize();
        auto it            = registry.addMember(key, value);
        ASSERT_NE(it, registry.end());
        EXPECT_EQ(it->first, key);
        EXPECT_EQ(it->second, value);
        EXPECT_EQ(it->occupied, true);
        EXPECT_EQ(initialSize, registry.getUsedSize() - 1UL);
    }

    // Helper method to check what happens when an existing key gets added
    void addExistingValue(int key, Entry value)
    {
        auto initialIt = registry.find(key);
        ASSERT_NE(initialIt, registry.end());
        Entry initialVal = (*initialIt).second;

        size_t initialSize = registry.getUsedSize();
        auto it            = registry.addMember(key, value);

        ASSERT_NE(it, registry.end());
        EXPECT_EQ(it->first, key);
        EXPECT_EQ(it->second, initialVal);
        EXPECT_EQ(it->occupied, true);

        EXPECT_EQ(initialSize, registry.getUsedSize());
    }

    // Helper method to check erasing of an iterator
    TestRegistry::Iterator removeKey(int key)
    {
        auto keyIt = registry.find(key);
        EXPECT_NE(keyIt, registry.end());
        int initialDestructorCalls = destructorCalls;

        auto retIt = registry.erase(keyIt);

        EXPECT_EQ(destructorCalls, initialDestructorCalls + 1);
        EXPECT_EQ(keyIt->occupied, false);

        return retIt;
    }

    // Helper method to check the current values of the registry
    void checkValues(std::vector<std::pair<int, Entry>> expectedValues)
    {
        std::vector<std::pair<int, Entry>> values;
        // Ranged-for
        for (auto entry : registry)
        {
            values.push_back({entry.first, entry.second});
        }
        EXPECT_EQ(values, expectedValues);

        values.clear();

        // Const Ranged-for
        for (auto entry : static_cast<const TestRegistry&>(registry))
        {
            values.push_back({entry.first, entry.second});
        }
        EXPECT_EQ(values, expectedValues);

        values.clear();

        // For using iterators
        for (auto it = registry.begin(); it != registry.end(); it++)
        {
            values.push_back({it->first, it->second});
        }
        EXPECT_EQ(values, expectedValues);
    }

    // static variable to check the number of destructor calls
    static int destructorCalls;

    // test registry
    TestRegistry registry;
};

int FirstLevelRegistry_UT::destructorCalls = 0;

/// @addtogroup FirstLevelRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test registry methods full scenario.**
///
/// **Test Steps**
///
///  #. Add some values to registry and check that regsitry contains those values.
///  #. Remove some values and check that they are no longer there.
///  #. Add some other values and check that the registry gets filled from the start.
///  #. Remove every element and check that registry is empty.
///
/// **Expected Result**
///
///  #. Method operations behave as expected.
///
/// @endverbatim
TEST_F(FirstLevelRegistry_UT, NotFullTest)
{
    // Check first idx is last
    EXPECT_EQ(registry.begin(), registry.end());

    // Add some values
    {
        addNewValue(0);
        EXPECT_EQ(registry.begin(), registry.find(0));
        addNewValue(1);
        addNewValue(2, Entry{2});
        addNewValue(3, Entry{3});
        addNewValue(4, Entry{4});
    }

    // Adding same key doesn't override
    addExistingValue(4, Entry{-1});

    checkValues({{0, Entry{0}}, {1, Entry{0}}, {2, Entry{2}}, {3, Entry{3}}, {4, Entry{4}}});

    // Erase element and check returned iterator
    {
        auto entryIt = registry.find(2);
        auto keyIt   = removeKey(2);
        EXPECT_EQ(registry.begin(), registry.find(0));
        EXPECT_EQ(keyIt->second, Entry{3});
        EXPECT_EQ(registry.erase(entryIt), registry.end());
    }

    // Erase first element and check first idx getting updated
    {
        removeKey(0);
        EXPECT_EQ(registry.begin(), registry.find(1));
    }

    checkValues({{1, Entry{0}}, {3, Entry{3}}, {4, Entry{4}}});

    // Add new value and check first idx getting updated
    {
        addNewValue(5, Entry{5});
        EXPECT_EQ(registry.begin(), registry.find(5));
    }

    addNewValue(6, Entry{6});
    checkValues({{5, Entry{5}}, {1, Entry{0}}, {6, Entry{6}}, {3, Entry{3}}, {4, Entry{4}}});

    // Clean registry and check it's empty
    {
        removeKey(1);
        removeKey(3);
        removeKey(4);
        removeKey(5);
        removeKey(6);
        checkValues({});
        EXPECT_EQ(registry.begin(), registry.end());
    }
}

/// @addtogroup FirstLevelRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test registry methods when it is full.**
///
/// **Test Steps**
///
///  #. Add MaxMembers values to registry to make it full.
///  #. Check that no new value can be added.
///  #. Remove one element and check that now a new value can be added.
///
/// **Expected Result**
///
///  #. Method operations behave as expected.
///
/// @endverbatim
TEST_F(FirstLevelRegistry_UT, FullTest)
{
    std::vector<std::pair<int, Entry>> values;
    for (int i = 0; i < 10; ++i)
    {
        addNewValue(i);
        values.push_back({i, Entry{0}});
    }

    auto it = registry.addMember(10);
    EXPECT_EQ(it, registry.end());
    EXPECT_EQ(registry.find(10), registry.end());

    removeKey(9);
    values.pop_back();

    addNewValue(10);
    values.push_back({10, Entry{0}});
    checkValues(values);
}

} // namespace testing
} // namespace com
