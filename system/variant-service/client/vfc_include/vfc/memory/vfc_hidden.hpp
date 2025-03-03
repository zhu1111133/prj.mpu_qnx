/// @copyright (C) 2020 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
///
/// @file vfc/include/vfc/memory/vfc_hidden.hpp
/// @brief Provides THidden, a fast-pimpl idiom

#ifndef RB_VFC_THIDDEN_HPP_INCLUDED
#define RB_VFC_THIDDEN_HPP_INCLUDED

#include <new> // operator new()
#include "vfc/core/vfc_metaprog.hpp"
#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_assert.hpp"
#include "vfc/core/vfc_functionattributes.hpp"
#include "vfc/core/vfc_version.hpp"
#include "vfc/core/vfc_util.hpp"

namespace vfc {


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// THidden
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/// Helper to 'hide' a type from 'includers' of a class. See also 'Pimpl-ideom'.
///
/// What is THidden?
/// * Technically, just a class containing a typeless char-array, but doing the reinterpret_cast to a user type on each
///   usage.
/// * A 'compiler-firewall', i.e. it hides the type from the compiler, but provides the size. All implementation details
///   can be in a struct which is just forward declared. With THidden the compiler still knows how big the whole class
///   is.
/// * A 'fast Pimpl-ideom', i.e. similar to the Pimpl-ideom hiding away implementation details from the header, but
///   opposed to it not involving heap, exceptions or a pointer indirection.
/// * A speed-up of compilation times, as headers don't have to be included anymore, which have been just needed for
///   private members.
/// * An architectural aid. Hiding away implementation details into the cpp and cleaning up #includes from the public
///   API header means also no exposure of private types and functions, which would have to be in the public API include
///   folder otherwise, too.
/// * Safe to use. Any method of THidden needs the full user-type and checks the size and alignment, no misuse possible.
///   Being a template, methods are only instantiated on call. When all calls are done from the cpp, in the hpp it is
///   possible to instantiate the THidden with just the forward-declared user-type.
/// * Just a wrapper: the lifetime of the wrapped object is bound to the lifetime of THidden.
///
/// What does THidden cost?
/// * Memory: nothing is added.
/// * Runtime: No inlining is possible (defeats the purpose) when using that private type. Anything using the THidden
///   has to be in the cpp.
/// * Maintainance: The size is explicitely stated in the header and has to be adapted, when the private type changes.
///   Would this be automatic, it wouldn't hide the type. There is a 'relaxed' feature possible, but not yet
///   implemented: When it is active, the size (NumBytes) and the alignment (AlignVal) has to be equal or bigger than
///   needed. This reduces maintanance with the cost of memory. Can make sense during development.
/// * Debugging convenience: For the debugger the object appears just as an opaque array of chars. The real type is only
///   revealed when stepping into methods of the MimicType (this-pointer), casting the array to the MimicType in the
///   debugger view, or writing a debugger visualizer.
///
/// Example:
///
///     // file a.hpp:
///     class A {
///     public:
///         A();
///         ~A();
///         void method();
///     private:
///         struct Impl;
///         vfc::THidden< Impl, 8, 4 > m_impl;
///     }
///
///     // file a.cpp:
///     // Implementing the forward-declared struct:
///     struct A::Impl {
///         vfc::uint32_t m_somethingComplex;
///         vfc::uint32_t m_somethingElse;
///     };
///     // These methods just have to be out-of-line in cpp, nothing else:
///     A::A() {}
///     A::~A() {}
///     void A::method() {
///         m_impl->m_somethingComplex = 55;
///     }
///
///     // file c.cpp:
///     #include "a.hpp"
///     void foo() {
///         A a; // compiler knows how to instantiate and how to construct.
///         a.method();
///     }
///
/// @tparam MimicType   Type of the wrapped object. A forward declaration is sufficient at this point.
/// @tparam NumBytes    Size of the wrapped object in bytes.
/// @tparam AlignVal    Alignment requirement of MimicType in bytes.
template< typename MimicType, vfc::size_t NumBytes, vfc::size_t AlignVal >
class THidden
{
public:
    using Version = TSemanticVersion< 1, 0, 0 >;

    THidden();
    ~THidden() VFC_NOEXCEPT;
    THidden( const THidden& rhs );

    /// Perfectly forwarding constructor
    template< typename... Args> explicit
    THidden(Args&&... args);

    /// Access to the object via reinterpret_cast.
    ///
    /// As a method of a class template this function is only instantiated when called. This means the full definition
    /// of MimicType is only needed then, e.g. when getObj() is called from the cpp file. The reinterpret_cast has no
    /// aliasing problem, as the only alias is of type MimicType and thats also the only object living at the aliased
    /// address.
    inline MimicType&           getObj() { return *(reinterpret_cast< MimicType* >( &m_object )); } // PRQA S 3030 # Technical debt L4 id=00c19abbd0a38c1542f8-ee9c499b17eb23d9

    /// Const version of getObj.
    inline const MimicType&     getObj() const { return *(reinterpret_cast< const MimicType* >( &m_object )); } // PRQA S 3030 # Technical debt L4 id=00c18873487d14e74f0d-df9702110a5e0281

    /// Delete assignment-operator. Move-assignment and move-copy-construction are not implicitely defined. It is easy to
    /// do the operation on call site in surrounding class.
    THidden&            operator=(const THidden& oth) = delete;

private:
    static inline void checkConditions();
    alignas(AlignVal) char m_object[ NumBytes ];
};



///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
template< typename MimicType, vfc::size_t NumBytes, vfc::size_t AlignVal >
THidden<MimicType,NumBytes,AlignVal>::THidden() // PRQA S 2023 # Technical debt L2 id=00c16c9c7e5ce4e24d53-c3935d887c6abe2b // PRQA S 3800 # Technical debt L4 id=00c14beec36396d345a5-a50e2473ea908284
{
    checkConditions();
    const MimicType* const pObj = ::new( &getObj() ) MimicType;
    vfc::nop(pObj); // Dont need return value.
}


template< typename MimicType, vfc::size_t NumBytes, vfc::size_t AlignVal >
THidden<MimicType,NumBytes,AlignVal>::THidden( const THidden& rhs ) // PRQA S 2023 # Technical debt L2 id=00c1073d17002aa14751-eabef96d3b92e1e0
{
    checkConditions();
    MimicType* pObj = ::new( &getObj() ) MimicType(rhs.getObj());
    vfc::nop(pObj); // Dont need return value.
}


template< typename MimicType, vfc::size_t NumBytes, vfc::size_t AlignVal >
template< typename... Args>
THidden<MimicType,NumBytes,AlignVal>::THidden(Args&&... args)
{
    checkConditions();
    const MimicType* const pObj = ::new( &getObj() ) MimicType( vfc::forward<Args>(args)... );
    vfc::nop(pObj); // Dont need return value.
}


template< typename MimicType, vfc::size_t NumBytes, vfc::size_t AlignVal >
THidden<MimicType, NumBytes, AlignVal>::~THidden() VFC_NOEXCEPT
{
    checkConditions();
    getObj().~MimicType(); // PRQA S 3803 # Technical debt L2 id=00c10cbde29093f34d00-7d62da4eccff5c47 // PRQA S 3804 # Technical debt L2 id=00c16abe0791a4b144db-8f0323579d60479a
}


template< typename MimicType, vfc::size_t NumBytes, vfc::size_t AlignVal >
inline void
THidden<MimicType,NumBytes,AlignVal>::checkConditions()
{
    vfc::attributes::SoftwareQualification::Asil_B(); // ASIL-B class
    static_assert( sizeof(MimicType) == NumBytes, "THidden size of object mismatch.");
    static_assert( alignof(MimicType) == AlignVal, "THidden alignment error." );
}




} // NS vfc
#endif // RB_VFC_THIDDEN_HPP_INCLUDED
