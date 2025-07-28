//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      SkeletonEvent.hpp
/// @brief     Front end class for skeleton events
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe
//=============================================================================

#ifndef ARA_COM_SKELETON_EVENT_HPP
#define ARA_COM_SKELETON_EVENT_HPP

#include "ara/com/ISkeletonEvent.hpp"

namespace com
{
namespace service_deployment
{
/** \brief Forward declaration of the SkeletonFactory class. */
template<ara::com::NetworkBindingEnum NetworkBinding>
class SkeletonFactory;

/** \brief Forward declaration of the Skeleton class. */
class Skeleton;

} // namespace service_deployment
} // namespace com

namespace ara
{
namespace com
{
/**
 * \brief Front end class for \see ISkeletonEvent.
 *
 * The bridge pattern is used to enable access to event methods without a pointer
 * derefence, as required per AR API specification.
 *
 */
template<typename SampleType_T>
class SkeletonEvent
{
    // Make the Skeleton Factory & Skeleton a friend class
    
    // clang-format off
    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - skeleton factory implements the factory pattern which allows the creation of multiple skeletons (of their
    //   different types), and the current class is a specialization of the general Skeleton concept, thus it
    //   needs to be able to create different Skeleton instances of different types to work with.
    // - skeleton, as an object's type, is used as different instances in the skeleton factory class, and in order
    //   for the current class to properly operate with the skeletons, also the protected methods of the skeleton
    //   need to be available in this case.
    // clang-format on
    
    template<ara::com::NetworkBindingEnum NetworkBinding>
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of SkeletonFactory.", true)
    // clang-format on
    friend class ::com::service_deployment::SkeletonFactory;
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of Skeleton.", true)
    // clang-format on
    friend class ::com::service_deployment::Skeleton;

public:
    using SampleType          = SampleType_T;
    using ParentTypeUniquePtr = UniquePtr<ISkeletonEvent<SampleType>>;

    /** \brief Default constructor */
    SkeletonEvent() = default;

    /** \brief Constructor for taking over concrete implementation of ISkeletonEvent */
    SkeletonEvent(ParentTypeUniquePtr&& f_pImpl) : pImpl(std::move(f_pImpl))
    {
    }

    /** \brief Redirection to the event implementation's \see Send() method */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    ara::core::Result<void> Send(const SampleType& data)
    {
        return pImpl->Send(data);
    }

    /** \brief Redirection to the event implementation's \see Send() method */
    ara::core::Result<void> Send(ara::com::SampleAllocateePtr<SampleType> data)
    {
        return pImpl->Send(std::move(data));
    }

    /** \brief Redirection to the event implementation's \see Allocate() method */
    ara::core::Result<ara::com::SampleAllocateePtr<SampleType>> Allocate()
    {
        return pImpl->Allocate();
    }

protected:
    ParentTypeUniquePtr pImpl{};
};

} // namespace com
} // namespace ara

#endif // ARA_COM_SKELETON_EVENT_HPP
