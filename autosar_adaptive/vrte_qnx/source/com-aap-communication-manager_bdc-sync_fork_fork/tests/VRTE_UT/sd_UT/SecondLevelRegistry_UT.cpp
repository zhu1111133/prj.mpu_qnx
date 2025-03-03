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
#include "sd/SecondLevelRegistry.hpp"
#undef private

#include "gtest/gtest.h"
#include <algorithm>

using namespace ::testing;
using namespace ::com::sd;

namespace com
{
namespace testing
{
/// @defgroup SecondLevelRegistry_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SecondLevelRegistry_UT
///     :id: TS_UT_SecondLevelRegistry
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
///          Testing of SecondLevelRegistry methods.
///
///      **Test Design**
///
///          Create a test registry and execute "real" scenarios that might happen.
///
///     .. doxygengroup:: SecondLevelRegistry_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class SecondLevelRegistry_UT : public ::testing::Test
{
public:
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

        bool operator==(int x) const
        {
            return val == x;
        }

        int val{0};
    };

    struct Key;
    using TestRegistry = SecondLevelRegistry<Key, Entry, 10>;

    SecondLevelRegistry_UT()
    {
        destructorCalls = 0;
    }

    struct Key
    {
        template<typename T, typename std::enable_if_t<std::is_same<T, Entry>::value, int> = 0>
        typename TestRegistry::EntryInfo* getFirstEntry() const
        {
            return keyEntry;
        }

        void setFirstEntry(TestRegistry::EntryInfo* entry)
        {
            keyEntry = entry;
        }

        bool operator==(Key other) const
        {
            return keyEntry == other.keyEntry;
        }

        bool operator<(Key other) const
        {
            return keyEntry < other.keyEntry;
        }

        TestRegistry::EntryInfo* keyEntry{nullptr};
    };

    // Helper method to add a key with a value to registry
    void addEntries(Key& key, int n)
    {
        std::vector<Entry> expectedValuesList{};
        for (int i = 0; i < n; ++i)
        {
            Entry entry{i};
            auto retIt = registry.addMember(key, entry);
            ASSERT_NE(retIt, registry.getInvalidIterator());

            size_t entryIdx = registry.index_;
            EXPECT_EQ(entryIdx, registry.getIndexFromIterator(retIt));
            EXPECT_EQ(retIt, registry.createIteratorFromIndex(entryIdx));

            expectedValuesList.push_back(entry);
            checkValues(key, expectedValuesList);
        }
    }

    // Helper method to check the current values of the registry
    void checkValues(Key& key, std::vector<Entry> expectedValues)
    {
        ASSERT_EQ(expectedValues.size(), registry.keySize(key));

        auto firstIt = registry.getFirstMember(key);
        auto lastIt  = registry.getInvalidIterator();

        std::vector<Entry> values;
        TestRegistry::EntryInfo* prevEntry = nullptr;
        for (auto it = firstIt; it != lastIt; ++it)
        {
            EXPECT_EQ(*(it->key), key);
            values.push_back(it->value);
            EXPECT_EQ(prevEntry, it->prev);
            EXPECT_TRUE(it->occupied);

            prevEntry = &(*it);
        }

        // Values are reversed since insertion is done in head
        std::reverse(values.begin(), values.end());
        EXPECT_EQ(values, expectedValues);

        values.clear();

        auto firstConstIt = static_cast<const TestRegistry&>(registry).getFirstMember(key);
        auto lastConstIt  = static_cast<const TestRegistry&>(registry).getInvalidIterator();

        prevEntry = nullptr;
        for (auto it = firstConstIt; it != lastConstIt; ++it)
        {
            EXPECT_EQ(*(it->key), key);
            values.push_back(it->value);
            EXPECT_EQ(prevEntry, it->prev);
            EXPECT_TRUE(it->occupied);

            prevEntry = &(*it);
        }

        // Values are reversed since insertion is done in head
        std::reverse(values.begin(), values.end());
        EXPECT_EQ(values, expectedValues);
    }

    // static variable to check the number of destructor calls
    static int destructorCalls;

    // test registry
    TestRegistry registry;
};

int SecondLevelRegistry_UT::destructorCalls = 0;

/// @addtogroup SecondLevelRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test registry methods full scenario.**
///
/// **Test Steps**
///
///  #. Add 2 keys to the registry and check that values are added correctly
///  #. Remove values one by one from one list and check that double linked list pointers are correct
///
/// **Expected Result**
///
///  #. Method operations behave as expected.
///
/// @endverbatim
TEST_F(SecondLevelRegistry_UT, NotFullTest)
{
    // Add some values to list 1
    Key key1;
    addEntries(key1, 3);

    // Add some values to list 2
    Key key2;
    addEntries(key2, 5);

    // List 1 remains unchanged
    checkValues(key1, {Entry{0}, Entry{1}, Entry{2}});

    // First list should look like this: 2 - 1 - 0
    // We delete 1, then 0, then 2:

    // We get to 1 by incrementing the first pointer
    auto entryIt = registry.getFirstMember(key1);
    ASSERT_NE(entryIt, registry.getInvalidIterator());
    entryIt++;
    ASSERT_NE(entryIt, registry.getInvalidIterator());
    EXPECT_EQ(entryIt->value, 1);

    // Erasing 1 should make the list look like: 2 - 0
    TestRegistry::EntryInfo *nextNode = entryIt->next, *prevNode = entryIt->prev;
    int prevDestrCalls = destructorCalls;
    entryIt            = registry.erase(entryIt);
    EXPECT_EQ(destructorCalls, prevDestrCalls + 1);
    ASSERT_NE(entryIt, registry.getInvalidIterator());
    EXPECT_EQ(entryIt->value, 0);
    ASSERT_NE(nextNode, nullptr);
    ASSERT_NE(prevNode, nullptr);
    EXPECT_EQ(entryIt.value, nextNode);
    EXPECT_EQ(nextNode->prev, prevNode);
    EXPECT_EQ(prevNode->next, nextNode);
    checkValues(key1, {Entry{0}, Entry{2}});

    // Erasing 2 should make the list look like: 2
    nextNode = entryIt->next, prevNode = entryIt->prev;
    prevDestrCalls = destructorCalls;
    entryIt        = registry.erase(entryIt);
    EXPECT_EQ(destructorCalls, prevDestrCalls + 1);
    EXPECT_EQ(entryIt, registry.getInvalidIterator());
    EXPECT_EQ(nextNode, nullptr);
    EXPECT_EQ(prevNode->next, nullptr);
    checkValues(key1, {Entry{2}});

    // Erasing 0 should make the list empty
    entryIt        = registry.getFirstMember(key1);
    prevDestrCalls = destructorCalls;
    entryIt        = registry.erase(entryIt);
    EXPECT_EQ(destructorCalls, prevDestrCalls + 1);
    EXPECT_EQ(entryIt, registry.getInvalidIterator());
    EXPECT_EQ(registry.getFirstMember(key1), registry.getInvalidIterator());
    checkValues(key1, {});

    // Nothing happens when we erase the invalid It
    prevDestrCalls = destructorCalls;
    EXPECT_EQ(registry.erase(entryIt), registry.getInvalidIterator());
    EXPECT_EQ(destructorCalls, prevDestrCalls);

    // List 2 still has the unmodified values
    checkValues(key2, {Entry{0}, Entry{1}, Entry{2}, Entry{3}, Entry{4}});

    // Empty list
    registry.eraseAll(key2);
    checkValues(key2, {});
}

/// @addtogroup SecondLevelRegistry_UT_Test_Cases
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
TEST_F(SecondLevelRegistry_UT, FullTest)
{
    // Add some values to list 1
    Key key1;
    addEntries(key1, 3);

    // Add some values to list 2
    Key key2;
    addEntries(key2, 5);

    // Add 2 values to list 3
    Key key3;
    addEntries(key3, 2);

    // Try to add one more and see that it fails
    auto it = registry.addMember(key3, Entry{9});
    EXPECT_EQ(it, registry.getInvalidIterator());

    // Remove some element from registry
    registry.erase(registry.getFirstMember(key2));

    // Now add is successful
    it = registry.addMember(key3, Entry{11});
    EXPECT_NE(it, registry.getInvalidIterator());

    checkValues(key3, {Entry{0}, Entry{1}, Entry{11}});
}

} // namespace testing
} // namespace com
