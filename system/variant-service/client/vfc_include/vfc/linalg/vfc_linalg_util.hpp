/// @copyright (C) 2006-2022 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.
/// @file

#ifndef VFC_LINALG_UTIL_HPP_INCLUDED
#define VFC_LINALG_UTIL_HPP_INCLUDED


#include "vfc/core/vfc_static_assert.hpp"
#include "vfc/core/vfc_types.hpp"
#include "vfc/core/vfc_type_traits.hpp"
#include "vfc/core/vfc_metaprog.hpp"

namespace vfc
{  // namespace vfc opened

    namespace linalg
    {  // namespace linalg opened

        //-------------------------------------------------------------------------
        // conditional doxygen documentation
        /// @cond VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

        namespace intern
        {  // namespace intern opened

            //=====================================================================
            // TMetaprogUnroll
            //---------------------------------------------------------------------
            /// Based on the given Shape Type, type is set to true_t or false_t
            /// This class is used to decide if unrolling is required or not
            /// @param RowValue      Number of rows
            /// @param ColValue      Number of columns
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_util.hpp $
            //=====================================================================
            template<vfc::int32_t RowValue, vfc::int32_t ColValue>
            struct TMetaprogUnroll
            {
            private:
                static const vfc::int32_t MaxMetaprogUnrollSize = vfc::intern::TMetaprogUnrollConstant<true>::MaxUnrollSize;
            public:
                enum { value = RowValue*ColValue <= MaxMetaprogUnrollSize };
                using type = typename vfc::TIf<value, vfc::true_t,
                    vfc::false_t>::type;
            };

            //=====================================================================
            // TScalarWrapper
            //---------------------------------------------------------------------
            /// Wrapper class to wrap the scalar value
            /// used for scalar multiplication/division
            /// @param ValueType      Data type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_util.hpp $
            //=====================================================================
            template<class ValueType>
            struct TScalarWrapper
            {
                using size_type = vfc::int32_t;
                using value_type = ValueType;
                explicit inline TScalarWrapper(const ValueType& f_value_r)
                    : m_value(f_value_r) { }

                inline
                const value_type& operator()(size_type, size_type) const
                {
                    return m_value;
                }

                inline
                const value_type& operator[](size_type) const
                {
                    return m_value;
                }
            private:
                const ValueType m_value;

                //Dummy function for suppression of QAC++ msg 2141
                //Msg 2141 : The subscript 'operator []' is not available in a non-const version.
                value_type& operator[](size_type);

            };

            //=====================================================================
            // TCopyFunctor
            //---------------------------------------------------------------------
            /// Used to copy single element from Source to Destination
            /// @param Value1Type      Data type
            /// @param Value2Type      Data type
            /// @author  jat2hi
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_util.hpp $
            //=====================================================================
            template<class Value1Type, class Value2Type>
            struct TCopyFunctor
            {
                inline TCopyFunctor() { } // PRQA S 2628 # Technical debt L2 id=00c1ce3dc355ebbf44a4-d4f9f7a7d3afac41
                inline
                Value1Type operator()(const Value2Type& f_value_r) // PRQA S 4211 # Technical debt L4 id=00c191ef5fc83a324734-bf30875756640da8
                {
                    return f_value_r;
                }
            };

            /// helper structure for loading/storing two floats
            /// using struct for loading produces inexplicably high speedups with GHS on Aurix
            struct CFloat32Pair
            {
                vfc::float32_t f0;
                vfc::float32_t f1;
            };

            //=====================================================================
            // TMemBlock
            //---------------------------------------------------------------------
            /// Use larger datatypes for fetching and storing data from memory to reduce
            /// instruction count and speed up operations.
            /// @param ValueType       Data type to read
            /// @param NumValues       number of ValueType items to read
            /// @author  hrp2lr
            /// @ingroup vfc_group_linalg
            /// $Source: vfc_linalg_util.hpp $
            //=====================================================================
            template<typename ValueType, vfc::int32_t NumItems>
            struct TMemBlock
            {
                /// type for performing block access of data
                using AccessType = VFC_MEM_BLOCK_ACCESS_TYPE;

                VFC_STATIC_ASSERT(sizeof(AccessType) % sizeof(ValueType) == 0);

                enum {
                    NumAccess = (sizeof(ValueType)*NumItems) / sizeof(AccessType)
                };

                VFC_STATIC_ASSERT(sizeof(ValueType)*NumItems == sizeof(AccessType)*NumAccess);

                TMemBlock()
                {
                    // intentionally left blank
                }

                /// constructor performs fetch
                explicit TMemBlock(const ValueType* f_values)
                {
                    load(f_values);
                }

                inline
                void load(const ValueType* f_values)
                {
                    const void* const l_void = static_cast<const void*>(f_values);
                    const AccessType* l_fetch = static_cast<const AccessType*>(l_void); // PRQA S 3038 # Technical debt L2 id=00c1736d3868032140dd-50b6b8d8473ddd1e
                    for (vfc::uint32_t count=0; count < static_cast<vfc::uint32_t>(NumAccess); ++count) // PRQA S 4687 # Technical debt L2 id=00c1011d98b2b26949dd-ee58435c2dec3f58
                    {
                        m_access[count] = *l_fetch;
                        ++l_fetch;
                    }

                }

                inline
                const ValueType& operator[](const vfc::uint32_t f_index) const // PRQA S 2141 # Technical debt L2 id=00c18a0d2fcff0df48a1-b63dd40bfa926622
                {
                    return m_values[f_index];
                }

                union { // PRQA S 2176 # Technical debt L2 id=00c10d96a72a42d242bc-a723c4b8385ac23d
                    ValueType m_values[NumItems];
                    AccessType m_access[NumAccess];
                };
            };

        }   // namespace intern closed

        //-------------------------------------------------------------------------
        /// @endcond
        // of VFC_DOXY_INTERN
        //-------------------------------------------------------------------------

    }   // namespace linalg closed

}   // namespace vfc closed


#endif // VFC_LINALG_UTIL_HPP_INCLUDED
