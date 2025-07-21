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

#ifndef COM_SD_SECOND_LEVEL_REGISTRY_HPP
#define COM_SD_SECOND_LEVEL_REGISTRY_HPP

#include <array>
#include <cstddef>

namespace com
{
namespace sd
{
/**
 * @brief Class used to store a fixed size number of key-values entries, where multiple values exist for a single key.
 *
 * For each key, we create double-linked lists with all the values associated to that key.
 *
 * @tparam FirstLevelKey Type of registry keys.
 * @tparam Member Type of registry values.
 * @tparam MaxMembers Size of the registry.
 */
template<typename FirstLevelKey, typename Member, size_t MaxMembers>
// coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
class SecondLevelRegistry
{
public:
    /** @brief Node of a double linked list. */
    struct EntryInfo final
    {
        /** @brief Default constructor for members of structs used as template parameter to std::array. */
        EntryInfo() = default;

        /** @brief Constructor with value. */
        EntryInfo(const Member& value) : value{value}, occupied{true}
        {
        }

        /** @brief Constructor with all fields. */
        // RULECHECKER_comment(1, 1, check_max_parameters, "Constructor of the EntryInfo class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        EntryInfo(FirstLevelKey* key, const Member& value, EntryInfo* prev, EntryInfo* next, bool occupied)
            : key{key}, value{value}, prev{prev}, next{next}, occupied{occupied}
        {
        }

        FirstLevelKey* key{nullptr};
        Member value{};
        EntryInfo* prev{nullptr};
        EntryInfo* next{nullptr};
        bool occupied{false};
    };

    /** @brief Custom iterator for member access. */
    struct Iterator
    {
        /** @brief Default constructor for members of structs used as template parameter to std::array. */
        Iterator() = default;

        /** @brief Constructor with an entry and the end of the registry. */
        Iterator(EntryInfo& current, EntryInfo& end) : value{&current}, end{&end}
        {
        }

        /**
         * @brief Prefix increment operator.
         *
         * @return Iterator to the next node of the list or end of the registry in case no more entries.
         */
        Iterator& operator++()
        {
            if (value->next)
            {
                value = value->next;
            }
            else
            {
                value = end;
            }

            return *this;
        }

        /**
         * @brief Suffix increment operator.
         *
         * @return Iterator to the next node of the list or end of the registry in case no more entries.
         */
        Iterator operator++(int)
        {
            Iterator otherIdx{*value, *end};
            ++*this;
            return otherIdx;
        }

        /** @brief Equality operator. */
        bool operator==(Iterator otherIdx) const
        {
            return value == otherIdx.value;
        }

        /** @brief Inequality operator. */
        bool operator!=(Iterator otherIdx) const
        {
            return !(*this == otherIdx);
        }

        /** @brief Difference operator. */
        std::ptrdiff_t operator-(Iterator otherIdx) const
        {
            // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic difference allowed on members of same array.
            // coverity[autosar_cpp14_m5_0_17_violation] Iterators point to the same array.
            return value - otherIdx.value;
        }

        /** @brief Dereference operator. */
        EntryInfo& operator*()
        {
            return *value;
        }

        /** @brief Arrow operator. */
        EntryInfo* operator->()
        {
            return value;
        }

        /** @brief Pointer to the current entry pointed by iterator. */
        EntryInfo* value{nullptr};
        /** @brief Pointer to the end of the registry. */
        EntryInfo* end{nullptr};
    };

public:
    /**
     * @brief Add a new node with a value to the list which the key points.
     *
     * @note Node insertion is done at the head of the list in O(1) but O(MaxMembers) is needed for searching a
     * non-occupied index. Maintaining a double linked list for the free entries could reduce the TC to O(1)
     * but it was intentionally not done to save implementation effort.
     *
     * @return Iterator to the added entry in registry or invalidIt in case of full registry.
     */
    Iterator addMember(FirstLevelKey& key, const Member& value)
    {
        // Start the search from were we left off
        size_t startIndex{index_};
        do
        {
            // Increase with wrap around
            // coverity[autosar_cpp14_a4_7_1_violation] MaxMembers shouldn't be SIZE_T_MAX, so no wrap.
            index_ = (index_ + 1UL) % MaxMembers;
        } while (startIndex != index_ && entries_[index_].occupied == true);

        // Registry full
        if (startIndex == index_ && entries_[index_].occupied == true)
        {
            return invalidIt_;
        }

        // Insert the value in front
        auto currentHead{key.template getFirstEntry<Member>()};
        auto& newHead = entries_[index_];
        // The list might be empty, so check before updating pointers
        if (currentHead != nullptr)
        {
            currentHead->prev = &newHead;
        }
        newHead = {&key, value, nullptr, currentHead, true};
        size_++;
        // Update the head pointer
        key.setFirstEntry(&newHead);

        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{newHead, entries_[MaxMembers]};
    }

    /** @brief Create an iterator from an existing entry. */
    Iterator createIteratorFromEntry(EntryInfo& entry)
    {
        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{entry, entries_[MaxMembers]};
    }

    /** @brief Create an iterator from an index to an existing entry. */
    Iterator createIteratorFromIndex(size_t idx)
    {
        if (idx >= MaxMembers || entries_[idx].occupied == false)
        {
            return invalidIt_;
        }
        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{entries_[idx], entries_[MaxMembers]};
    }

    /**
     * @brief Erase an entry by an iterator.
     *
     * @return Iterator to the next occupied entry or an invalid one in case the iterator cannot be erased.
     */
    Iterator erase(Iterator it)
    {
        // Invalid value
        if (it == invalidIt_)
        {
            return invalidIt_;
        }

        // Case when first node is deleted
        EntryInfo* entry = it.value;
        if (entry == entry->key->template getFirstEntry<Member>())
        {
            entry->key->setFirstEntry(entry->next);
        }
        else // Some other node is deleted
        {
            // prev cannot be null
            entry->prev->next = entry->next;
            // next can be null
            if (entry->next)
            {
                entry->next->prev = entry->prev;
            }
        }

        entry->value.~Member();
        entry->occupied = false;
        size_--;

        // In case we delete the last node, we return the end of the registry.
        if (entry->next == nullptr)
        {
            return invalidIt_;
        }

        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{*entry->next, entries_[MaxMembers]};
    }

    /** @brief Erase all entries pointed by a key. */
    void eraseAll(const FirstLevelKey& key)
    {
        for (Iterator it = getFirstMember(key); it != invalidIt_;)
        {
            it = erase(it);
        }
    }

    /** @brief Getter for the number of occupied entries. */
    size_t size() const
    {
        return size_;
    }

    /** @brief Count the number of occupied entries by a key. */
    size_t keySize(const FirstLevelKey& key) const
    {
        EntryInfo* entryPtr = key.template getFirstEntry<Member>();
        size_t sizeOfKey{0UL};

        while (entryPtr != nullptr)
        {
            ++sizeOfKey;
            entryPtr = entryPtr->next;
        }

        return sizeOfKey;
    }

    /** @brief Getter for the position in entries of an iterator. */
    size_t getIndexFromIterator(Iterator it)
    {
        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return static_cast<size_t>(it - Iterator{entries_[0UL], entries_[MaxMembers]});
    }

    /** @brief Getter for the head of the list referenced by the key. */
    Iterator getFirstMember(const FirstLevelKey& key)
    {
        // We assume that FirstLevelKey supports the getFirstEntry entry which should return a pointer to the head of the list
        EntryInfo* firstEntryPtr = key.template getFirstEntry<Member>();

        // List may be empty, return the invalid iterator.
        if (firstEntryPtr == nullptr)
        {
            return invalidIt_;
        }

        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{*firstEntryPtr, entries_[MaxMembers]};
    }

    /** @brief Const Getter for the head of the list referenced by the key. */
    const Iterator getFirstMember(const FirstLevelKey& key) const
    {
        // We assume that FirstLevelKey supports the getFirstEntry entry which should return a pointer to the head of the list
        EntryInfo* firstEntryPtr = key.template getFirstEntry<Member>();

        // List may be empty, return the invalid iterator.
        if (firstEntryPtr == nullptr)
        {
            return invalidIt_;
        }

        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{*firstEntryPtr, entries_[MaxMembers]};
    }

    /** @brief Getter for the invalid iterator. */
    Iterator getInvalidIterator()
    {
        return invalidIt_;
    }

    /** @brief Const Getter for the invalid iterator. */
    const Iterator getInvalidIterator() const
    {
        return invalidIt_;
    }

private:
    /** @brief Variable to keep track what is the current index in the entries_. */
    size_t index_{0UL};
    /** @brief Number of occupied entries. */
    size_t size_{0UL};
    /** @brief Iterator to the end of the array. */
    // coverity[autosar_cpp14_a5_2_5_violation] The invalidIt_ iterator is intentionally set to an out-of-bounds state (entries_[MaxMembers]) to represent an invalid iterator, which aligns with its intended use as indicated by its name.
    Iterator invalidIt_{entries_[MaxMembers], entries_[MaxMembers]};
    /** @brief Entries array. */
    mutable std::array<EntryInfo, MaxMembers> entries_{};
};

} // namespace sd
} // namespace com

#endif // COM_SD_SECOND_LEVEL_REGISTRY_HPP
