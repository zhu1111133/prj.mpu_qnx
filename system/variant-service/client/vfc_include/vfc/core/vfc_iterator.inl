/// @copyright Copyright (C) 2023 Robert Bosch GmbH. All rights reserved.
/// The reproduction, distribution and utilization of this file as well as the
/// communication of its contents to others without express authorization is
/// prohibited. Offenders will be held liable for the payment of damages. All
/// rights reserved in the event of the grant of a patent, utility model or design.

#ifndef RB_VFC_ITERATOR_INL_INCLUDED
#define RB_VFC_ITERATOR_INL_INCLUDED

namespace vfc
{
namespace intern
{
    template<typename IterType1, typename IterType2>
    struct TContainerCheck
    {
        /// default implementation always returns true
        static inline bool isSame(IterType1, IterType2)
        {
            return true;
        }
    };

} // namespace intern

    /// Generic function for checking if two iterators are pointing to the same
    /// container. If it can not be determined due to missing information the
    /// is "true".
    // qacpp-2009-R2: Size of argument unknown in template context.
    template<typename IterType1, typename IterType2>
    inline bool isSameContainerWeak(IterType1 it1, IterType2 it2) // PRQA S 2009 # R2
    {
        return vfc::intern::TContainerCheck<IterType1,IterType2>::isSame(it1, it2);
    }

} // namespace vfc

#endif // RB_VFC_ITERATOR_INL_INCLUDED
