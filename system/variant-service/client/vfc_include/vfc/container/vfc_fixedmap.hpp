/// @copyright Copyright (C) 2018-2021 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file
/// @brief Contains a TFixedMap class.

#ifndef RB_VFC_FIXEDMAP_HPP_INCLUDED
#define RB_VFC_FIXEDMAP_HPP_INCLUDED

#include "vfc/core/vfc_types.hpp"           // For VFC types
#include "vfc/container/vfc_fixedmap.inl"

namespace vfc
{
    //============================================================================
    //  TFixedMap
    //----------------------------------------------------------------------------
    /// @details The FixedMap is a store of key/value pairs with a fixed maximum memory size implemented
    /// using a self-balancing tree.
    /// Keys are used to sort and uniquely identify the elements.
    /// Mapped values store the content associated to the key.
    /// FixedMap provides lookup, removal and insertion operations having logarithmic complexity.
    /// Bi-directional iterators are implemented to access the key-value pairs.
    ///
    /// @par Implementation
    /// Keys and values are stored in contiguous manner in TCArray using TObjectStorage.
    /// Balancing of tree is guaranteed. Node balance is -1 in case of left heavy subtree,
    /// +1 in case of right heavy subtree and 0 in case of balanced subtree.
    /// TFixedMap class provides API level function prototypes.
    /// Functionalities are implemented at impl level in class TFixedMapImpl.
    /// TFixedMap is not dynamic container and does not provide hint versions of insertion and emplace,
    /// observers, swap, merge, eraseif, extract functions as std::map.
    ///
    /// @par Design alternatives
    /// FixedMap does not need hash function to place the elements hence fixedMap can take elements with complex
    /// keys compare to hash map. When used hash map user need to write own hash function.
    /// FixedVector with sorting is not a viable alternative as removal and updates have linear time complexity
    /// but the self balancing tree has log n time complexity.
    ///
    /// @par References
    /// The implementation is based on the book "Algorithmen und Datenstrukturen"
    /// (3rd edition) by T. Ottmann and P. Widmayer (ISBN-13: 978-3827428035),
    /// chapter 5.2.1 pages 260-273.
    ///
    /// @tparam KeyType          Data type of keys to be stored.
    ///                          Keys must be copyable, movable and comparable via <, <=.
    /// @tparam MappedType       Data type of values to be stored. Mapped values must be copyable and movable.
    /// @tparam CapacityValue    Capacity of the map
    /// @ingroup                 vfc_group_containers
    //============================================================================
    template< class KeyType, class MappedType, vfc::int32_t CapacityValue >
    class TFixedMap
    {
        static_assert( CapacityValue > 0, "Capacity must be more than 0" );
        using assertLevel = typename vfc::attributes::SoftwareQualifiedType<KeyType>::Asil_B::type_t;
        using Impl = intern::TFixedMapImpl< KeyType, MappedType, CapacityValue >;

        /// Type that provides a key-value pair of KeyType and MappedType type.
        using keyValPair = typename Impl::keyValPair;

        /// Container type.
        using map_type = TFixedMap< KeyType, MappedType, CapacityValue >;

    public:
        /// Type used for map size.
        using size_type = vfc::uint32_t;
        /// Type used for indices in the map structure.
        using index_type = vfc::int32_t;
        /// Type used for key definitions in the map structure.
        using key_type = KeyType;
        /// Type used for mapped values in the map structure.
        using mapped_type = MappedType;
        /// Constant iterator type.
        using const_iterator = vfc::intern::TConstMapIterator< KeyType, MappedType, CapacityValue >;
        /// Iterator type.
        using iterator = vfc::intern::TMapIterator< KeyType, MappedType, CapacityValue >;
        /// Reverse iterator type.
        using reverse_iterator = vfc::intern::TMapReverseIterator< KeyType, MappedType, CapacityValue >;
        /// Const reverse iterator type.
        using const_reverse_iterator = vfc::intern::TConstMapReverseIterator< KeyType, MappedType, CapacityValue >;
        /// A type that provides a pair of iterator and bool variable.
        using iterBoolPair = vfc::TPair<iterator, bool>;
        /// A type that provides a pair of iterator.
        using iterPair = vfc::TPair<iterator, iterator>;
        /// A type that provides a pair of constant_iterators.
        using const_iterPair = vfc::TPair<const_iterator, const_iterator>;

        /// @brief          Default constructor.
        /// @details        Constructs new empty container.
        /// @dspec{4015}    The SW component "VFC" shall be able to construct a new empty Fixedmap instance.
        /// @dsphinx{TFixedMap - default constructor, FUNC_SW_VFC_FIXED_MAP_DEFAULT_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_MAP}
        TFixedMap() = default;

        /// @brief          Copy constructor.
        /// @details        Constructs new container of key-value pairs from other container.
        ///                 Initializes contents only from the same type container.
        /// @param          f_otherMap identical type another container.
        /// @dspec{4016}    The SW component "VFC" shall be able to construct a new Fixedmap
        ///                 instance from given Fixedmap instance by copying its contents.
        /// @dsphinx{TFixedMap - copy constructor, FUNC_SW_VFC_FIXED_MAP_COPY_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_MAP}
        TFixedMap(const TFixedMap& f_otherMap) = default;

        /// @brief          Move constructor.
        /// @details        Constructs new container of key-value pairs from other container.
        ///                 Moves contents only from the same type container.
        /// @param          f_otherMap identical type another container.
        /// @dspec{3019}    The SW component "VFC" shall be able to construct a new Fixed map
        ///                 instance from given Fixedmap instance by moving its contents.
        /// @dsphinx{TFixedMap - move constructor, FUNC_SW_VFC_FIXED_MAP_MOVE_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_MAP}
        TFixedMap(TFixedMap&& f_otherMap) = default;

        /// @brief          Copy assignment operator.
        /// @details        Assigns content of the same type container to the already constructed container.
        /// @param          f_otherMap identical type another container.
        /// @dspec{3017}    The SW component "VFC" shall be able to assign the content of the given
        ///                 Fixedmap instance to already constructed Fixedmap instance.
        /// @dsphinx{TFixedMap - copy assignment operator, FUNC_SW_VFC_FIXED_MAP_COPY_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_FIXED_MAP}
        TFixedMap& operator=(const TFixedMap& f_otherMap) = default;

        /// @brief          Move assignment operator.
        /// @details        Moves content of the same type container to the already constructed container.
        /// @param          f_otherMap identical type another container.
        /// @dspec{3018}    The SW component "VFC" shall be able to move the content of the given
        ///                 Fixedmap instance to already constructed Fixedmap instance.
        /// @dsphinx{TFixedMap - move assignment operator, FUNC_SW_VFC_FIXED_MAP_MOVE_ASSIGNMENT_OPERATOR, closed, REQ_SW_VFC_FIXED_MAP}
        TFixedMap& operator=(TFixedMap&& f_otherMap) = default;

        /// @brief          Range constructor.
        /// @details        Constructs new container of key-value pairs from the given range. If multiple
        ///                 elements in the range have keys that compare equivalent, the first element gets inserted.
        /// @param          [f_first, f_end) iterator range to construct new container.
        /// @pre            The key-value pair range should not have more elements than the capacity of the container.
        /// @dspec{3020}    The SW component "VFC" shall be able to construct the new Fixedmap instance from the
        ///                 given iterator range [first, end).
        /// @dsphinx{TFixedMap - range constructor, FUNC_SW_VFC_FIXED_MAP_RANGE_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_MAP}
        // qacpp-2009-R2: Size of argument unknown in template context.
        template< typename IterType >
        TFixedMap(IterType f_first, IterType f_end):m_impl(f_first, f_end) // PRQA S 2009 # R2
        {
            // Intentionally left blank.
        }

        /// @brief          Initializer list constructor.
        /// @details        Constructs new container of key-value pairs from the given initializer list. If multiple
        ///                 elements in the list have keys that compare equivalent, the first element gets inserted.
        /// @param          f_list `std::initializer_list<>`, to construct new container.
        /// @pre            The initializer list should not have more elements than the capacity of the container.
        /// @dspec{3021}    The SW component "VFC" shall be able to construct a new Fixedmap instance from the
        ///                 contents of the initializer list.
        /// @dsphinx{TFixedMap - initializer list constructor, FUNC_SW_VFC_FIXED_MAP_INITIALIZER_LIST_CONSTRUCTOR, closed, REQ_SW_VFC_FIXED_MAP}
        // qacpp-2009-R2: Size of argument unknown in template context.
        explicit TFixedMap(std::initializer_list<keyValPair> f_list):m_impl(f_list) // PRQA S 2009 # R2
        {
            // Intentionally left blank.
        }

        /// @brief          Destructor.
        /// @details        Destructs stored elements, if any, and makes slots available.
        ~TFixedMap() = default;


        /// @brief          Clears the container.
        /// @details        Clears stored elements, if any, and makes slots available.
        ///                 It makes the container size zero.
        /// @dspec{3022}    The SW component "VFC" shall be able to clear the Fixedmap instance.
        /// @dsphinx{TFixedMap - clear(), FUNC_SW_VFC_FIXED_MAP_CLEAR, closed, REQ_SW_VFC_FIXED_MAP}
        void clear()
        {
            m_impl.clear();
        }

        /// @brief          Checks for an empty container.
        /// @details        Checks if the size of the container is zero and begin() == end().
        /// @return         True if the container is empty, false otherwise.
        /// @dspec{3023}    The SW component "VFC" shall be able to check if the Fixedmap instance has no elements. It
        ///                 shall return boolean value "true" if map is empty otherwise return boolean value "false".
        /// @dsphinx{TFixedMap - empty(), FUNC_SW_VFC_FIXED_MAP_EMPTY, closed, REQ_SW_VFC_FIXED_MAP}
        bool empty() const
        {
            return m_impl.empty();
        }

        /// @details        isFull() returns true if the fixed map cannot hold additional elements.
        ///                 Otherwise returns false.
        /// @return         True if the container is full, false otherwise.
        /// @dspec{3141}    The SW component "vfc" shall return the boolean value "true" if the given Fixedmap
        ///                 instance is full otherwise it shall return the boolean value "false".
        /// @dsphinx{TFixedMap - isFull(), FUNC_SW_VFC_FIXED_MAP_IS_FULL, closed, REQ_SW_VFC_FIXED_MAP}
        bool isFull() const
        {
            return m_impl.isFull();
        }


        /// @details        notFull() returns true if the fixed map can still hold additional elements.
        ///                 Otherwise returns false.
        /// @return         True if the container is not yet full, false otherwise.
        /// @dspec{3142}    The SW component "vfc" shall return the boolean value "true" if the given Fixedmap
        ///                 instance is not full otherwise it shall return the boolean value "false".
        /// @dsphinx{TFixedMap - notFull(), FUNC_SW_VFC_FIXED_MAP_NOT_FULL, closed, REQ_SW_VFC_FIXED_MAP}
        bool notFull() const
        {
            return m_impl.notFull();
        }

        /// @brief          Checks for size of the container.
        /// @details        Checks the total elements available in the container from begin() to end().
        /// @return         The number of elements in the container.
        /// @dspec{3024}    The SW component "VFC" shall be able to return the current number of elements
        ///                 in the Fixedmap instance.
        /// @dsphinx{TFixedMap - size(), FUNC_SW_VFC_FIXED_MAP_SIZE, closed, REQ_SW_VFC_FIXED_MAP}
        auto size() const -> size_type
        {
            return m_impl.size();
        }

        /// @brief          Checks for the capacity of the container.
        /// @details        Checks the maximum elements the container can hold.
        /// @return         The maximum number of elements possible in the container.
        /// @dspec{3025}    The SW component "VFC" shall be able to return the maximum number of elements
        ///                 the Fixedmap instance can hold.
        /// @dsphinx{TFixedMap - max_size(), FUNC_SW_VFC_FIXED_MAP_MAX_SIZE, closed, REQ_SW_VFC_FIXED_MAP}
        auto max_size() const -> size_type
        {
            return m_impl.maxSize();
        }

        /// @brief          Counts the number of key-value pairs of the given key in container.
        /// @details        Counts number of elements with key that compares equivalent to the given key,
        ///                 which is either 1 or 0 since this container does not allow duplicate keys.
        /// @param          f_key Key to be looked up.
        /// @return         1 if the container contains a element with key equivalent to f_key, 0 otherwise.
        /// @dspec{3026}    The SW component "VFC" shall be able to count and return the number of elements,
        ///                 either 1 or 0, with key that compares equivalent to the given key in Fixedmap instance.
        /// @dsphinx{TFixedMap - count(), FUNC_SW_VFC_FIXED_MAP_COUNT, closed, REQ_SW_VFC_FIXED_MAP}
        auto count(const key_type& f_key) const -> size_type
        {
            bool isValidIdx = !m_impl.isInvalidIdx(m_impl.lookupIndex(f_key));
            return ( static_cast<size_type>(isValidIdx) );
        }

        /// @brief          Checks for the key availability.
        /// @details        Checks if there is a key-value pair present in the container with key that compares
        ///                 equivalent to the given key.
        /// @param          f_key Key to be looked up.
        /// @return         True if element with key that compares equivalent to f_key, false otherwise.
        /// @dspec{3027}    The SW component "VFC" shall be able to return boolean value "true"
        ///                 if key is contained in the fixedmap otherwise boolean value "false".
        /// @dsphinx{TFixedMap - contains(), FUNC_SW_VFC_FIXED_MAP_CONTAINS, closed, REQ_SW_VFC_FIXED_MAP}
        bool contains(const key_type &f_key) const
        {
            return static_cast<bool>(count(f_key) > 0);
        }

        /// @brief          Finds the key.
        /// @details        Finds an element with key that compares equivalent to the given key.
        /// @param          f_key Key to be looked up.
        /// @return         Iterator to a key-value pair with key equivalent to f_key, or end() iterator.
        /// @dspec{3046}    The SW component "VFC" shall be able to find an element with key that compares equivalent
        ///                 to the given key and return iterator of the given key in the Fixedmap instance. Return
        ///                 end() iterator if key is not found.
        /// @dsphinx{TFixedMap - find(), FUNC_SW_VFC_FIXED_MAP_FIND, closed, REQ_SW_VFC_FIXED_MAP}
        auto find(const key_type& f_key) -> iterator
        {
            return m_impl.find(f_key);
        }

        /// @brief          Finds the key.
        /// @details        Finds an element with key that compares equivalent to the given key.
        /// @param          f_key Key to be looked up.
        /// @return         constant_iterator to a key-value pair with key equivalent to f_key, or end() iterator.
        /// @dspecref{3046}
        auto find(const key_type& f_key) const -> const_iterator
        {
            return m_impl.find(f_key);
        }

        /// @brief          Access specified element.
        /// @details        Access the element with key that compares equivalent to the given key and returns
        ///                 the reference of the mapped value.
        /// @param          f_key Key to be looked up.
        /// @return         Constant reference to the mapped value of the f_key.
        /// @pre            Key must be contained in the container.
        /// @dspec{3028}    The SW component "VFC" shall return a reference to the mapped value of the key
        ///                 that compares equivalent to the given key in the Fixedmap instance.
        /// @dsphinx{TFixedMap - subscript operator, FUNC_SW_VFC_FIXED_MAP_SUBSCRIPT_OPERATOR, closed, REQ_SW_VFC_FIXED_MAP}
        auto operator[](const key_type &f_key) const -> const mapped_type&
        {
            // This operator overload is tagged as a QM-level function:
            vfc::attributes::SoftwareQualification::Qm();
            return m_impl.unsafeAt(f_key);
        }

        /// @brief          Access specified element.
        /// @details        Access the element with key that compares equivalent to the given key and returns
        ///                 the reference of the mapped value.
        /// @param          f_key Key to be looked up.
        /// @return         Reference to the mapped value of the f_key.
        /// @pre            Key must be contained in the container.
        /// @dspecref{3028}
        auto operator[](const key_type &f_key) -> mapped_type&
        {
            // This operator overload is tagged as a QM-level function:
            vfc::attributes::SoftwareQualification::Qm();
            return m_impl.unsafeAt(f_key);
        }

        /// @brief          Inserts a key-value pair.
        /// @details        Inserts the key-value pair from r value reference if container doesn't already
        ///                 contain an element with an equivalent key.
        /// @param          f_keyValPair an r value pair of a key and a mapped value.
        /// @return         A pair consisting of an iterator to the inserted element or to the element
        ///                 that prevented the insertion and a bool denoting whether the insertion takes place.
        /// @pre            Container must not be full.
        /// @dspec{3030}    The SW component "VFC" shall be able to insert a key-value pair into the Fixedmap instance,
        ///                 if container doesn't already contain an element with an equivalent key. If insertion takes
        ///                 place it shall return a pair of an iterator to the inserted element and a boolean value
        ///                 "true" otherwise a pair of an iterator that prevented the insertion and boolean value
        ///                 "false".
        /// @dsphinx{TFixedMap - insert() pair, FUNC_SW_VFC_FIXED_MAP_INSERT_PAIR, closed, REQ_SW_VFC_FIXED_MAP}
        auto insert(keyValPair&& f_keyValPair) -> iterBoolPair
        {
            return m_impl.insertMove(vfc::forward<key_type>(f_keyValPair.first()),
                                      vfc::forward<mapped_type>(f_keyValPair.second()));
        }

        /// @brief          Inserts a key-value pair.
        /// @details        Inserts the key-value pair from l value reference if container doesn't already
        ///                 contain an element with an equivalent key.
        /// @param          f_keyValPair an l value pair of a key and a mapped value.
        /// @return         A pair consisting of an iterator to the inserted element or to the element
        ///                 that prevented the insertion and a bool denoting whether the insertion took place.
        /// @pre            Container must not be full.
        /// @dspecref{3030}
        /// @dsphinx{TFixedMap - insert() const pair, FUNC_SW_VFC_FIXED_MAP_INSERT_CONST_PAIR, closed, REQ_SW_VFC_FIXED_MAP}
        auto insert(const keyValPair& f_keyValPair) -> iterBoolPair
        {
            return m_impl.insertCopy(f_keyValPair.first(), f_keyValPair.second());
        }

        /// @brief          Inserts key-value pairs.
        /// @details        Inserts the key-value pair from the given initializer list. If multiple
        ///                 elements in the list have keys that compare equivalent, the first element gets inserted.
        /// @param          f_list `std::initializer_list<>`, initializer list to insert the elements from.
        /// @pre            Container must not be full.
        ///                 The initializer list should not have more elements than the capacity of the container.
        /// @dspec{3036}    The SW component "VFC" shall be able to insert key-value pairs into the Fixedmap instance from
        ///                 the initializer list, if container doesn't already contain elements with an equivalent key.
        /// @dsphinx{TFixedMap - insert() list, FUNC_SW_VFC_FIXED_MAP_INSERT_LIST, closed, REQ_SW_VFC_FIXED_MAP}
        // qacpp-2009-R2: Size of argument unknown in template context.
        void insert(std::initializer_list<keyValPair> f_list) // PRQA S 2009 # R2
        {
            m_impl.insert(f_list);
        }

        /// @brief          Inserts key-value pairs.
        /// @details        Inserts the key-value pair from the given iterator range. If multiple
        ///                 elements in the range have keys that compare equivalent, the first element gets inserted.
        /// @param          [f_first, f_end) range of elements to insert.
        /// @pre            Container must not be full.
        ///                 The range should not have more elements than the capacity of the container.
        /// @dspec{3029}    The SW component "VFC" shall be able to insert key-value pairs into the Fixedmap instance from
        ///                 the range [first, end), if container doesn't already contain elements with an equivalent key.
        /// @dsphinx{TFixedMap - insert() range, FUNC_SW_VFC_FIXED_MAP_INSERT_RANGE, closed, REQ_SW_VFC_FIXED_MAP}
        // qacpp-2009-R2: Size of argument unknown in template context.
        template< typename IterType >
        void insert(IterType f_first, IterType f_end) // PRQA S 2009 # R2
        {
            m_impl.insert(f_first, f_end);
        }

        /// @brief          Inserts a new key-value pair or assigns new mapped value to the already contained key.
        /// @details        Inserts the key-value pair if container doesn't already contain an element with an
        ///                 equivalent key otherwise assigns new mapped value to the corresponding key in the container.
        /// @param          f_key key to be looked up or inserted.
        /// @param          f_val mapped value to be assigned or inserted.
        /// @return         A pair consisting of an iterator to the inserted element or updated element and a
        ///                 bool denoting true if the insertion took place or false if the assignment took place.
        /// @pre            Container must not be full in case new key is passed.
        /// @dspec{3031}    The SW component "VFC" shall be able to assign mapped value corresponding to the key,
        ///                 if the key already exists, otherwise inserts the new key-value pair in the Fixedmap
        ///                 instance. If insertion takes place it shall return a pair of an iterator to the inserted
        ///                 element and a boolean value "true" otherwise a pair of an iterator that prevented the
        ///                 insertion and boolean value "false".
        /// @dsphinx{TFixedMap - insert_or_assign(), FUNC_SW_VFC_FIXED_MAP_INSERT_OR_ASSIGN, closed, REQ_SW_VFC_FIXED_MAP}
        auto insert_or_assign(const key_type &f_key, const mapped_type &f_val) -> iterBoolPair
        {
            return m_impl.insertOrAssign(f_key, f_val);
        }

        /// @brief          Erase key-value pair.
        /// @details        Erase the key-value pair with key that compares equivalent to the given key, if contained
        ///                 in container.
        /// @param          f_key key to be removed.
        /// @return         Number of elements removed (0 or 1).
        /// @pre            Since removed node slot has to be filled with the last element,
        ///                 It requires movable/copyable objects.
        /// @note           erase() is expensive with bigger or complex payloads.
        ///                 Iterators are invalidated after.
        /// @dspec{3032}    The SW component "VFC" shall be able to erase the element with key equivalent to the given
        ///                 key if contained in the Fixed  map instance. It shall return 1 if an element is erased
        ///                 otherwise 0.
        /// @dsphinx{TFixedMap - erase() key, FUNC_SW_VFC_FIXED_MAP_ERASE_KEY, closed, REQ_SW_VFC_FIXED_MAP}
        auto erase(const key_type &f_key) -> size_type
        {
            index_type l_index = m_impl.lookupIndex(f_key);
            if( m_impl.isInvalidIdx(l_index) )
            {
                return 0;
            }
            else
            {
                m_impl.remove(l_index);
                return 1;
            }
        }

        /// @brief          Erase key-value pair.
        /// @details        Erase the key-value pair of the given valid and dereferenceable iterator.
        /// @param          f_itr Position to be removed.
        /// @return         Iterator following the last removed element.
        /// @pre            Since removed node slot has to be filled with the last element,
        ///                 It requires movable/copyable objects.
        ///                 The iterator must be valid and dereferenceable. end() can not be used to erase an element.
        /// @note           erase() is expensive with bigger or complex payloads.
        ///                 Iterators are invalidated after.
        /// @dspec{3038}    The SW component "VFC" shall be able to erase the element at particular position
        ///                 in the Fixedmap instance. It shall return iterator following the erased element.
        /// @dsphinx{TFixedMap - erase() position, FUNC_SW_VFC_FIXED_MAP_ERASE_ITERATOR, closed, REQ_SW_VFC_FIXED_MAP}
        // qacpp-2008-R3: Size of argument unknown in template context.
        auto erase(iterator f_itr) -> iterator // PRQA S 2008 # R3
        {
            return m_impl.erase(f_itr);
        }

        /// @brief          Erase key-value pairs.
        /// @details        Erase the key-value pair from the given iterator range.
        /// @param          [f_firstItr, f_endIter) range of elements to remove.
        /// @return         Iterator following the last removed element.
        /// @pre            Since removed node slot has to be filled with the last element,
        ///                 It requires movable/copyable objects.
        /// @note           erase() is expensive with bigger or complex payloads.
        ///                 Iterators are invalidated after.
        /// @dspec{3040}    The SW component "VFC" shall be able to erase elements within the specified range,
        ///                 [first, end), in the Fixedmap instance. It shall return iterator following the
        ///                 erased element.
        /// @dsphinx{TFixedMap - erase() range, FUNC_SW_VFC_FIXED_MAP_ERASE_RANGE, closed, REQ_SW_VFC_FIXED_MAP}
        // qacpp-2009-R2: Size of argument unknown in template context.
        auto erase(iterator f_firstItr, iterator f_endIter) -> iterator // PRQA S 2009 # R2
        {
           return m_impl.erase(f_firstItr,f_endIter);
        }

        /// @brief          Construct a key-value pair in-place.
        /// @details        Inserts a new key-value pair into the container constructed in-place with the given
        ///                 arguments if there is no element with the equivalent key in the container. It may allow
        ///                 the new element to be constructed while avoiding unnecessary copy or move operations.
        ///                 The constructor of the new element is called with exactly the same arguments as supplied
        ///                 to emplace, forwarded via std::forward<Args>(args)... .
        /// @param          f_args arguments to forward to the constructor of the element.
        /// @return         A pair consisting of an iterator to the inserted element or to the element
        ///                 that prevented the insertion and a bool denoting whether the insertion took place.
        /// @pre            Container must not be full.
        /// @dspec{3034}    The SW component "VFC" shall be able to insert a new key-value pair constructed
        ///                 in-place if there is no element with the equivalent key in the Fixedmap instance.
        ///                 If insertion takes place it shall return a pair of an iterator to the inserted element
        ///                 and a boolean value"true" otherwise a pair of an iterator that prevented the insertion
        ///                 and boolean value "false".
        /// @dsphinx{TFixedMap - emplace(), FUNC_SW_VFC_FIXED_MAP_EMPLACE, closed, REQ_SW_VFC_FIXED_MAP}
        template< typename... TArgs >
        auto emplace(TArgs&&... f_args) -> iterBoolPair
        {
            return m_impl.emplace(vfc::forward<TArgs>(f_args)...);
        }

        /// @brief          Finds the range of the key.
        /// @details        Finds the range containing all elements with the given key in the container. The range
        ///                 is defined by two iterators, one pointing to the first element that is not less than key
        ///                 and another pointing to the first element greater than key.
        /// @param          f_key Key to be looked up.
        /// @return         A pair of iterators pointing to the first element that is not less than key
        ///                 and the first element greater than key, if key is found.
        ///                 end() if key is greater than the last element key.
        /// @dspec{3044}    The SW component "VFC" shall return a range(pair of iterators) containing all
        ///                 elements with the given key in the Fixedmap instance.
        /// @dsphinx{TFixedMap - equal_range(), FUNC_SW_VFC_FIXED_MAP_EQUAL_RANGE, closed, REQ_SW_VFC_FIXED_MAP}
        auto equal_range(const key_type &f_key) -> iterPair
        {
            return m_impl.equalRange(f_key);
        }

        /// @brief          Finds the range of the key.
        /// @details        Finds the range containing all elements with the given key in the container. The range
        ///                 is defined by two iterators, one pointing to the first element that is not less than key
        ///                 and another pointing to the first element greater than key.
        /// @param          f_key Key to be looked up.
        /// @return         A pair of constant_iterators pointing to the first element that is not less than key
        ///                 and the first element greater than key, if key is found.
        ///                 end() if key is greater than the last element key.
        /// @dspecref{3044}
        auto equal_range(const key_type &f_key) const -> const_iterPair
        {
            return m_impl.equalRange(f_key);
        }

        /// @brief          Finds the upper bound of the key.
        /// @details        Finds for the first element greater than the given key in the container.
        /// @param          f_key Key to be looked up.
        /// @return         Iterator of the next element, if f_key is found.
        ///                 end() if key is greater than the last element key.
        /// @dspec{3045}    The SW component "VFC" shall return an iterator pointing to the
        ///                 first element that is greater than the given key in Fixedmap instance.
        /// @dsphinx{TFixedMap - upper_bound(), FUNC_SW_VFC_FIXED_MAP_UPPER_BOUND, closed, REQ_SW_VFC_FIXED_MAP}
        auto upper_bound(const key_type &f_key) -> iterator
        {
            return m_impl.upperBound(f_key);
        }

        /// @brief          Finds the upper bound of the key.
        /// @details        Finds for the first element greater than the given key in the container.
        /// @param          f_key Key to be looked up.
        /// @return         const_iterator of the next element, if f_key is found.
        ///                 end() if key is greater than the last element key.
        /// @dspecref{3045}
        auto upper_bound(const key_type &f_key) const -> const_iterator
        {
            return m_impl.upperBound(f_key);
        }

        /// @brief          Finds the lower bound of the key.
        /// @details        Finds for the first element that is not less than the given key in the container.
        /// @param          f_key Key to be looked up.
        /// @return         Iterator of the element not less than the f_key, if given key is found.
        ///                 end() if key is greater than the last element key.
        /// @dspec{3043}    The SW component "VFC" shall return an iterator pointing to the first
        ///                 element that is not less than the given key in Fixedmap instance.
        /// @dsphinx{TFixedMap - lower_bound(), FUNC_SW_VFC_FIXED_MAP_LOWER_BOUND, closed, REQ_SW_VFC_FIXED_MAP}
        auto lower_bound(const key_type &f_key) -> iterator
        {
            return m_impl.lowerBound(f_key);
        }

        /// @brief          Finds the lower bound of the key.
        /// @details        Finds for the first element that is not less than the given key in the container.
        /// @param          f_key Key to be looked up.
        /// @return         const_iterator of the element not less than the f_key, if given key is found.
        ///                 end() if key is greater than the last element key.
        /// @dspecref{3043}
        auto lower_bound(const key_type &f_key) const -> const_iterator
        {
            return m_impl.lowerBound(f_key);
        }

        /// @brief          Begin iterator.
        /// @details        Iterator pointing to the first element of the container. In case of empty container
        ///                 begin() is invalid and will be equal to end().
        /// @return         Iterator addressing the first element in the container.
        /// @dspec{3035}    The SW component "VFC" shall return the iterator to the first element of the
        ///                 Fixedmap instance.
        /// @dsphinx{TFixedMap - begin(), FUNC_SW_VFC_FIXED_MAP_BEGIN, closed, REQ_SW_VFC_FIXED_MAP}
        auto begin() -> iterator
        {
            return m_impl.begin();
        }

        /// @brief          Begin iterator.
        /// @details        Iterator pointing to the first element of the container. In case of empty container
        ///                 begin() is invalid and will be equal to end().
        /// @return         Constant Iterator addressing the first element in the container.
        /// @dspecref{3035}
        auto begin() const -> const_iterator
        {
            return m_impl.begin();
        }

        /// @brief          Constant begin iterator.
        /// @details        Iterator pointing to the first element of the container. In case of empty container
        ///                 cbegin() is invalidate and will be equal to end().
        /// @return         Constant Iterator addressing the first element in the container.
        /// @dspecref{3035}
        auto cbegin() const -> const_iterator
        {
            return m_impl.begin();
        }

        /// @brief          End iterator.
        /// @details        Iterator pointing to the past the end element of the container. It is not a valid iterator.
        /// @return         Iterator addressing the element following last element in the container.
        /// @note           The end iterator always points to unallocated and potentially uninitialized memory,
        ///                 therefore it shall never be dereferenced.
        /// @dspec{3037}    The SW component "VFC" shall return the iterator after the last element
        ///                 of the Fixedmap instance.
        /// @dsphinx{TFixedMap - end(), FUNC_SW_VFC_FIXED_MAP_END, closed, REQ_SW_VFC_FIXED_MAP}
        auto end() -> iterator
        {
            return m_impl.end();
        }

        /// @brief          End iterator.
        /// @details        Iterator pointing to the past the end element of the container. It is not a valid iterator.
        /// @return         const_iterator addressing the element following last element in the container.
        /// @note           The end iterator always points to unallocated and potentially uninitialized memory,
        ///                 therefore it shall never be dereferenced.
        /// @dspecref{3037}
        auto end() const -> const_iterator
        {
            return m_impl.end();
        }

        /// @brief          Constant end iterator.
        /// @details        Constant iterator pointing to the past the end element of the container.
        ///                 It is not a valid iterator.
        /// @return         Constant Iterator addressing the element following last element in the container.
        /// @note           The end iterator always points to unallocated and potentially uninitialized memory,
        ///                 therefore it shall never be dereferenced.
        /// @dspecref{3037}
        auto cend() const -> const_iterator
        {
            return m_impl.end();
        }

        /// @brief          Reverse begin iterator.
        /// @details        Reverse iterator pointing to the last element of the container. In case of empty container
        ///                 rbegin() is invalidate and will be equal to rend().
        /// @return         Reverse iterator addressing the last element in the container.
        /// @dspec{3039}    The SW component "VFC" shall return a reverse iterator to the
        ///                 last element of the Fixedmap instance.
        /// @dsphinx{TFixedMap - rbegin(), FUNC_SW_VFC_FIXED_MAP_RBEGIN, closed, REQ_SW_VFC_FIXED_MAP}
        auto rbegin() -> reverse_iterator
        {
            return m_impl.rbegin();
        }

        /// @brief          Reverse begin iterator.
        /// @details        Reverse iterator pointing to the last element of the container. In case of empty container
        ///                 rbegin() is invalidate and will be equal to rend().
        /// @return         Constant reverse iterator addressing the last element in the container.
        /// @dspecref{3039}
        auto rbegin() const -> const_reverse_iterator
        {
            return m_impl.rbegin();
        }

        /// @brief          Constant reverse begin iterator.
        /// @details        Reverse iterator pointing to the last element of the container. In case of empty container
        ///                 crbegin() is invalidate and will be equal to crend().
        /// @return         Constant reverse iterator addressing the last element in the container.
        /// @dspecref{3039}
        auto crbegin() const -> const_reverse_iterator
        {
            return m_impl.rbegin();
        }

        /// @brief          Reverse end iterator.
        /// @details        Iterator pointing to the element before the first element of the container.
        ///                 It is not a valid iterator.
        /// @return         Reverse iterator addressing the element before first element in the container.
        /// @note           The end iterator always points to unallocated and potentially uninitialized
        ///                 memory, therefore it shall never be dereferenced.
        /// @dspec{3041}    The SW component "VFC" shall return the reverse iterator pointing to the
        ///                 position before the first element of the Fixedmap instance.
        /// @dsphinx{TFixedMap - rend(), FUNC_SW_VFC_FIXED_MAP_REND, closed, REQ_SW_VFC_FIXED_MAP}
        auto rend() -> reverse_iterator
        {
            return m_impl.rend();
        }

        /// @brief          Reverse end iterator.
        /// @details        Iterator pointing to the element before the first element of the container.
        ///                 It is not a valid iterator.
        /// @return         Constant reverse iterator addressing the element before first element in the container.
        /// @note           The end iterator always points to unallocated and potentially uninitialized
        ///                 memory, therefore it shall never be dereferenced.
        /// @dspecref{3041}
        auto rend() const -> const_reverse_iterator
        {
            return m_impl.rend();
        }

        /// @brief          Constant reverse end iterator.
        /// @details        Iterator pointing to the element before the first element of the container.
        ///                 It is not a valid iterator.
        /// @return         Constant reverse iterator addressing the element before first element in the container.
        /// @note           The end iterator always points to unallocated and potentially uninitialized
        ///                 memory, therefore it shall never be dereferenced.
        /// @dspecref{3041}
        auto crend() const -> const_reverse_iterator
        {
            return m_impl.rend();
        }

        template< typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue >
        friend bool operator==(TFixedMap<TKeyType,TMappedType,TCapacityValue> const& f_lMap,
                               TFixedMap<TKeyType,TMappedType,TCapacityValue> const& f_rMap);

        template< typename TKeyType, typename TMappedType, vfc::int32_t TCapacityValue >
        friend bool operator!=(TFixedMap<TKeyType,TMappedType,TCapacityValue> const& f_lMap,
                               TFixedMap<TKeyType,TMappedType,TCapacityValue> const& f_rMap);

    private:
        Impl                    m_impl;
    }; // class TFixedMap closed

    /// @brief          Equality comparison operator.
    /// @details        Compares the key-value pairs in the map. Checks if the contents of given
    ///                 containers are equal in terms of size, keys, mapped values and position of elements.
    /// @param          f_lMap is of TFixedMap type.
    /// @param          f_rMap is of TFixedMap type.
    /// @return         True if both the containers are identical, false otherwise.
    /// @dspec{3047}    The SW component "VFC" shall be able to check equality of two same type
    ///                 Fixedmap instances. It shall return boolean value "true" if maps compare equal otherwise
    ///                 return boolean value "false".
    /// @dsphinx{TFixedMap - operator==(), FUNC_SW_VFC_FIXED_MAP_OPERATOR_EQUAL, closed, REQ_SW_VFC_FIXED_MAP}
    template< typename KeyType, typename MappedType, vfc::int32_t CapacityValue >
    bool operator==(TFixedMap<KeyType,MappedType,CapacityValue> const& f_lMap,
                    TFixedMap<KeyType,MappedType,CapacityValue> const& f_rMap)
    {
        if( f_lMap.size() != f_rMap.size() )
        {
            return false;
        }
        else
        {
            auto leftItr = f_lMap.begin();
            auto rightItr = f_rMap.begin();
            for( ; leftItr != f_lMap.end() ; ++leftItr,++rightItr )
            {
                if( (leftItr->first() != rightItr->first()) || (leftItr->second() != rightItr->second()) )
                {
                    return false;
                }
            }
        }
        return true;
    }

    /// @brief          Inequality comparison operator.
    /// @details        Compares the key-value pairs in the map. Checks if the contents of given
    ///                 containers are not equal in terms of size, keys, mapped values and position of elements.
    /// @param          f_lMap is of TFixedMap type.
    /// @param          f_rMap is of TFixedMap type.
    /// @return         True if both the containers are not identical, false otherwise.
    /// @dspec{3048}    The SW component "VFC" shall be able to check inequality of two same type of
    ///                 Fixedmap instances. It shall return boolean value "true" if maps do not compare equal
    ///                 otherwise return boolean value "false".
    /// @dsphinx{TFixedMap - operator!=(), FUNC_SW_VFC_FIXED_MAP_OPERATOR_NOT_EQUAL, closed, REQ_SW_VFC_FIXED_MAP}
    template< typename KeyType, typename MappedType, vfc::int32_t CapacityValue >
    bool operator!=(TFixedMap<KeyType,MappedType,CapacityValue> const& f_lMap,
                    TFixedMap<KeyType,MappedType,CapacityValue> const& f_rMap)
    {
        return ! operator==(f_lMap,f_rMap);
    }

} // namespace vfc closed

#endif // RB_VFC_FIXEDMAP_HPP_INCLUDED
