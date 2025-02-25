/// @copyright Copyright (C) 2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file

#ifndef RB_VFC_MEMORY_OBJECTSTORAGE_HPP
#define RB_VFC_MEMORY_OBJECTSTORAGE_HPP

#include "vfc/core/vfc_functionattributes.hpp"
#include "vfc/core/vfc_metaprog.hpp" // vfc::forward
#include "vfc/core/vfc_type_traits.hpp" // vfc::TIsArray
#include <new> // operator new

namespace vfc {
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


// TObjectStorage

/// Template class for allowing manual construction and destruction of objects. As a building block for containers, this
/// class is simply wrapping any user provided type, but does NOT automatically construct the payload when this class is
/// constructed, and not destroy the payload when this class is destroyed. This is needed for containers, as they
/// usually need to manage memory with wrt. construction and destruction. Opposed to an anonymous chunk of bytes, this
/// storage is typed, simplifying implementation and debugging. The user has to ensure, that the lifetime of the payload
/// is contained in the lifetime of this class.
/// @note As the bookkeeping about the lifetime of the payload object is external to this class, care has to be taken to
/// avoid undefined behaviour.
/// @note The Greenhills compiler has a peculiarity: objects of size greater 1 have also an alignment greater 1. This
/// means, that if `ValueType` is e.g. an array of two bytes (which have alignment of 1 each, so the array, too), the
/// `TObjectStorage` has an alignment requirement of 2, although unneeded.
/// @tparam ValueType       Wrapped type.
template< typename ValueType >
class TObjectStorage
{
public:
    using assertLevel = typename vfc::attributes::SoftwareQualifiedType<ValueType>::Asil_B::type_t;

    /// The wrapped payload type.
    using value_type = ValueType;

    /// Default constructor does NOT construct the payload!
    TObjectStorage() = default;

    /// Default destructor does NOT destroy the payload!
    ~TObjectStorage() = default;

    /// Getter for access to the payload.
    /// @pre The referenced object may only be used when constructed!
    /// @return The reference to the payload object.
    auto getObj() -> value_type&
    { return m_union.m_val; }

    /// Getter - const version.
    /// @pre The referenced object may only be used when constructed!
    /// @return The const-reference to the payload object.
    auto getObj() const -> const value_type&
    { return m_union.m_val; }

    /// It is not defined to copy or assign this class.
    TObjectStorage( const TObjectStorage& oth ) = delete;
    TObjectStorage& operator=( const TObjectStorage& oth ) = delete;

private:
    /// A union with just one member, to use the fact that members are not automatically constructed or destroyed.
    // qacpp-2176-R1: Member shall have a type but not be constructed automatically. Union has only one member.
    union ValUnion // PRQA S 2176 # R1
    {
        ValueType m_val;

        /// Implicit special member functions of ValUnion are deleted when ValueType has them.
        /// We declare them empty since we want to call ctor/dtor manually.
        ValUnion() {} // PRQA S 2628 # Technical debt L2 id=00c1c8bef93f9a614012-5f3fcbc8eceb2b94

        // d'tor cannot be defaulted, as ValueType can have a non trivial d'tor
        // in that case defaulted d'tors are deleted as defined in the standard
        ~ValUnion() { static_cast<void>(this); }
        /// Other special methods are not wanted.
        ValUnion( const ValUnion& ) = delete;
        ValUnion& operator=( const ValUnion& ) = delete;
    };

    ValUnion m_union;
};



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
} // NS vfc
#endif // RB_VFC_MEMORY_OBJECTSTORAGE_HPP
