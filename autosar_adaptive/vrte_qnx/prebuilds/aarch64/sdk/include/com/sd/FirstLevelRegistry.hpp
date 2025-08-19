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

#ifndef COM_SD_FIRST_LEVEL_REGISTRY_HPP
#define COM_SD_FIRST_LEVEL_REGISTRY_HPP

#include <array>
#include <cstddef>

namespace com
{
namespace sd
{
/**
 * @brief Class used to store a fixed size Key-Member pair entries, with a single member per key.
 *
 * @tparam Key Type of registry keys.
 * @tparam Member Type of registry values.
 * @tparam MaxMembers Size of the registry.
 */
template<typename Key, typename Member, size_t MaxMembers>
// coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
class FirstLevelRegistry
{
private:
    /** @brief Helper struct to store key-member pairs, with an additional bool value to check if an entry is occupied. */
    struct EntryInfo final
    {
        Key first{};
        Member second{};
        bool occupied{false};
    };

    /** @brief Custom iterator for member access. */
    struct Iterator
    {
        /** @brief Constructor with an entry and the end of the registry. */
        Iterator(EntryInfo& current, EntryInfo& end) : value{&current}, end{&end}
        {
        }

        /**
         * @brief Prefix increment operator.
         *
         * @return Iterator to the next occupied entry or end of the registry in case no more entries.
         */
        Iterator& operator++()
        {
            // Pointer addition until the end is reached or an occupied entry is found
            do
            {
                // coverity[autosar_cpp14_m5_0_15_violation] The pointer arithmetic is used to get the next memory location of the allocated array with overflow checking.
                value++;
            } while (value != end && !value->occupied);

            return *this;
        }

        /**
         * @brief Suffix increment operator.
         *
         * @return Iterator to the next occupied entry or end of the registry in case no more entries.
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
        EntryInfo* value;
        /** @brief Pointer to the end of the registry. */
        EntryInfo* end;
    };

public:
    /**
     * @brief Add key-value pair to registry.
     *
     * @return Iterator to the added entry in registry or invalidIt in case of full registry.
     * If a key was already added, an iterator to that occupied entry is returned.
     */
    Iterator addMember(const Key& key, const Member& value)
    {
        size_t firstUnoccupied{MaxMembers};
        for (size_t i = 0UL; i < MaxMembers; ++i)
        {
            // If we have already the key, return it
            // We don't update the value here since the method might have been called with a dummy one!
            if (entries_[i].occupied && entries_[i].first == key)
            {
                // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
                return Iterator{entries_[i], entries_[MaxMembers]};
            }

            // Store the first unoccupied entry index
            if (!entries_[i].occupied && firstUnoccupied == MaxMembers)
            {
                firstUnoccupied = i;
            }
        }

        // Registry is full
        if (firstUnoccupied == MaxMembers)
        {
            return invalidIt_;
        }

        entries_[firstUnoccupied] = {key, value, true};
        size_++;
        // Update the index of first entry if needed
        if (firstUnoccupied < firstIdx_)
        {
            firstIdx_ = firstUnoccupied;
        }

        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{entries_[firstUnoccupied], entries_[MaxMembers]};
    }

    /**
     * @brief Create an entry with a key to the registry.
     *
     * @return Iterator to the added entry in registry or invalidIt in case of full registry.
     * If a key was already added, an iterator to that occupied entry is returned.
     */
    Iterator addMember(const Key& key)
    {
        Member dummyValue{};
        return addMember(key, dummyValue);
    }

    /**
     * @brief Find an entry by a key.
     *
     * @return Iterator to an existing entry if the key is found and occupied, and invalidIt otherwise.
     */
    Iterator find(const Key& key)
    {
        for (size_t i = firstIdx_; i < MaxMembers; ++i)
        {
            if (entries_[i].occupied && entries_[i].first == key)
            {
                // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
                return Iterator{entries_[i], entries_[MaxMembers]};
            }
        }

        return invalidIt_;
    }

    /**
     * @brief Erase an entry by an iterator.
     *
     * @return Iterator to the next occupied entry or an invalid one in case the iterator cannot be erased.
     */
    Iterator erase(Iterator it)
    {
        // Invalid values
        if (it == invalidIt_ || it->occupied == false)
        {
            return invalidIt_;
        }

        auto& entry = *it;
        // Direct destructor call for non-POD entries
        entry.second.~Member();
        entry.occupied = false;
        size_--;

        // In case we delete the first occupied entry
        if (it == begin())
        {
            updateFirstIndex();
        }

        // Return next entry
        return ++it;
    }

    /** @brief Getter for the number of occupied entries. */
    size_t getUsedSize() const
    {
        return size_;
    }

    /** @brief Iterator support for range-based loops. */
    Iterator begin()
    {
        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{entries_[firstIdx_], entries_[MaxMembers]};
    }

    /** @brief Const Iterator support for range-based loops. */
    const Iterator begin() const
    {
        // coverity[autosar_cpp14_a5_2_5_violation] The MaxMembers index is used to check for the end of std::array.
        return Iterator{entries_[firstIdx_], entries_[MaxMembers]};
    }

    /** @brief Iterator support for range-based loops. */
    Iterator end()
    {
        return invalidIt_;
    }

    /** @brief Const Iterator support for range-based loops. */
    const Iterator end() const
    {
        return invalidIt_;
    }

private:
    /** @brief Helper method to update the index of the first registry entry. */
    void updateFirstIndex()
    {
        // We can update fast if there are no occupied entries
        if (size_ == 0UL)
        {
            firstIdx_ = MaxMembers;
            return;
        }

        // We assume that the next entry cannot be to the left, since it'd been updated in the addMember() method, so
        // check entries to the right.
        while (firstIdx_ < MaxMembers && !entries_[firstIdx_].occupied)
        {
            firstIdx_++;
        }
    }

    /** @brief Index for the first occupied entry. */
    size_t firstIdx_{MaxMembers};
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

#endif // COM_SD_FIRST_LEVEL_REGISTRY_HPP
